// Modulo camera: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_00158CA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 159620, 1597F0, 15E490. Evidencia: traduccion. Confianza: baja.
bool camera_rig_sample_animation_00158CA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, v1, ld32((reg(c, a0) + controlador_camara::animacion)));
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.r[v0].d[0] = ld16((reg(c, v1) + 8u));
            li(c, a0, sp0 + 80u);
            li(c, a2, sp0 + 108u);
            st32((sp0 + 108u), reg(c, v0));
            li(c, a1, ld32((reg(c, s0) + controlador_camara::claves_ojo)));
            c.budget -= 7;
            li(c, a3, reg(c, s0) + controlador_camara::tiempo); CALL(0x00159620u, 0x00158CD4u);
            li(c, v0, ld32((reg(c, s0) + controlador_camara::animacion)));
            li(c, a0, sp0 + 64u);
            li(c, a2, sp0 + 104u);
            c.r[v0].d[0] = ld16((reg(c, v0) + 10u));
            st32((sp0 + 104u), reg(c, v0));
            li(c, a1, ld32((reg(c, s0) + controlador_camara::claves_objetivo)));
            c.budget -= 8;
            li(c, a3, reg(c, s0) + controlador_camara::tiempo); CALL(0x00159620u, 0x00158CF4u);
            li(c, v0, ld32((reg(c, s0) + controlador_camara::claves_giro)));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00158EE0; } }
            li(c, a0, ld32((reg(c, s0) + controlador_camara::animacion)));
            c.f[1] = ld32((reg(c, s0) + controlador_camara::tiempo));
            c.r[v1].d[0] = ld16((reg(c, v0) + 4u));
            c.r[a1].d[0] = ld16((reg(c, a0) + 12u));
            c.budget -= 6;
            { const bool t = c.r[v1].sd[0] < 0; c.r[a2].d[0] = 0ull + 0ull;
                if (!t) {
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
            }
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 3;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0015918C; } }
            { bool again;
            do {
                li(c, a2, reg(c, a2) + 1u);
                c.r[at].d[0] = c.r[a2].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_0015918C; } }
                li(c, v0, reg(c, v0) + 8u);
                c.r[v1].d[0] = ld16((reg(c, v0) + 4u));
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
                again = !(c.fcr31 & kFpuCondition);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00158D4Cu | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_0015918C; } }
L_00158DAC:;
            c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
            c.budget -= 3;
            if (c.r[v1].d[0] == 0ull) {
                c.r[v1].d[0] = ld16((reg(c, v0) - 2u));
                c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                c.budget -= 4;
                if (c.r[v1].d[0] == 0ull) {
                    c.r[a2].d[0] = ld16((reg(c, v0) + 4u));
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.f[2] = reg(c, v1);
                    c.budget -= 5;
                    { const bool t = c.r[a2].sd[0] < 0; c.f[3] = ld32((reg(c, v0) - 8u));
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
                    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                    c.budget -= 3;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.r[a1].d[0] = ld16((reg(c, v0) - 4u));
                        c.budget -= 3;
                        if (c.r[a1].sd[0] >= 0) {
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
                        c.budget -= 2;
                        { const bool t = c.r[a2].sd[0] < 0; c.f[2] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                            if (!t) {
                                c.f[0] = reg(c, a2);
                                c.budget -= 3;
                                c.f[1] = fp::cvt_s_w(c.f[0]);
                            } else {
                                li(c, a0, reg(c, a2) >> 1);
                                c.r[v1].d[0] = c.r[a2].d[0] & 1ull;
                                c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                                c.f[0] = reg(c, a0);
                                c.f[1] = fp::cvt_s_w(c.f[0]);
                                c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                                c.budget -= 7;
                            }
                        }
                        c.budget -= 2;
                        if (c.r[a1].sd[0] >= 0) {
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
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
                        c.budget -= 3;
                    }
                    c.f[1] = ld32((reg(c, v0)));
                    c.f[0] = 0u;
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
                    c.budget -= 7;
                    { const bool t = 0ull == 0ull; c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[2]);  if (t) { goto L_00158ED0; } }
                }
            }
            c.f[0] = ld32((reg(c, v0)));
            c.budget -= 1;
L_00158ED0:;
            c.budget -= 2;
            { const bool t = 0ull == 0ull; st32((reg(c, s0) + controlador_camara::giro), c.f[0]);  if (t) { goto L_00158EE0; } }
L_00158ED8:;
            c.f[0] = ld32((reg(c, v0)));
            st32((reg(c, s0) + controlador_camara::giro), c.f[0]);
            c.budget -= 2;
L_00158EE0:;
            li(c, v0, ld32((reg(c, s0) + controlador_camara::claves_fov)));
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00159100; } }
            li(c, a0, ld32((reg(c, s0))));
            c.budget -= 3;
            { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_00159100; } }
            li(c, a1, ld32((reg(c, s0) + controlador_camara::animacion)));
            c.f[1] = ld32((reg(c, s0) + controlador_camara::tiempo));
            c.r[v1].d[0] = ld16((reg(c, v0) + 4u));
            c.r[a2].d[0] = ld16((reg(c, a1) + 14u));
            c.budget -= 6;
            { const bool t = c.r[v1].sd[0] < 0; c.r[a3].d[0] = 0ull + 0ull;
                if (!t) {
                    c.f[0] = reg(c, v1);
                    c.budget -= 3;
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, a1, reg(c, v1) >> 1);
                    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                    c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                    c.f[0] = reg(c, a1);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                    c.budget -= 7;
                }
            }
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 3;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_0015919C; } }
            { bool again;
            do {
                li(c, a3, reg(c, a3) + 1u);
                c.r[at].d[0] = c.r[a3].sd[0] < c.r[a2].sd[0] ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_0015919C; } }
                li(c, v0, reg(c, v0) + 8u);
                c.r[v1].d[0] = ld16((reg(c, v0) + 4u));
                c.budget -= 4;
                if (c.r[v1].sd[0] >= 0) {
                    c.f[0] = reg(c, v1);
                    c.budget -= 3;
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, a1, reg(c, v1) >> 1);
                    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                    c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                    c.f[0] = reg(c, a1);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                    c.budget -= 7;
                }
                fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                c.budget -= 3;
                again = !(c.fcr31 & kFpuCondition);
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00158F44u | kUnwind; return true; } }
            } while (again); }
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_0015919C; } }
L_00158FA4:;
            c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
            c.budget -= 3;
            if (c.r[v1].d[0] == 0ull) {
                c.r[v1].d[0] = ld16((reg(c, v0) - 2u));
                c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
                c.budget -= 4;
                if (c.r[v1].d[0] == 0ull) {
                    c.r[a3].d[0] = ld16((reg(c, v0) + 4u));
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    c.f[2] = reg(c, v1);
                    c.budget -= 5;
                    { const bool t = c.r[a3].sd[0] < 0; c.f[3] = ld32((reg(c, v0) - 8u));
                        if (!t) {
                            c.f[0] = reg(c, a3);
                            c.budget -= 3;
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                        } else {
                            li(c, a1, reg(c, a3) >> 1);
                            c.r[v1].d[0] = c.r[a3].d[0] & 1ull;
                            c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                            c.f[0] = reg(c, a1);
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                            c.budget -= 7;
                        }
                    }
                    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                    c.budget -= 3;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.r[a2].d[0] = ld16((reg(c, v0) - 4u));
                        c.budget -= 3;
                        if (c.r[a2].sd[0] >= 0) {
                            c.f[0] = reg(c, a2);
                            c.budget -= 3;
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                        } else {
                            li(c, a1, reg(c, a2) >> 1);
                            c.r[v1].d[0] = c.r[a2].d[0] & 1ull;
                            c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                            c.f[0] = reg(c, a1);
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                            c.budget -= 7;
                        }
                        c.budget -= 2;
                        { const bool t = c.r[a3].sd[0] < 0; c.f[2] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                            if (!t) {
                                c.f[0] = reg(c, a3);
                                c.budget -= 3;
                                c.f[1] = fp::cvt_s_w(c.f[0]);
                            } else {
                                li(c, a1, reg(c, a3) >> 1);
                                c.r[v1].d[0] = c.r[a3].d[0] & 1ull;
                                c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                                c.f[0] = reg(c, a1);
                                c.f[1] = fp::cvt_s_w(c.f[0]);
                                c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
                                c.budget -= 7;
                            }
                        }
                        c.budget -= 2;
                        if (c.r[a2].sd[0] >= 0) {
                            c.f[0] = reg(c, a2);
                            c.budget -= 3;
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                        } else {
                            li(c, a1, reg(c, a2) >> 1);
                            c.r[v1].d[0] = c.r[a2].d[0] & 1ull;
                            c.r[a1].d[0] = c.r[a1].d[0] | c.r[v1].d[0];
                            c.f[0] = reg(c, a1);
                            c.f[0] = fp::cvt_s_w(c.f[0]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                            c.budget -= 7;
                        }
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
                        c.budget -= 3;
                    }
                    c.f[1] = ld32((reg(c, v0)));
                    c.f[0] = 0u;
                    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[3]);
                    c.budget -= 7;
                    { const bool t = 0ull == 0ull; c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[2]);  if (t) { goto L_001590C8; } }
                }
            }
            c.f[2] = ld32((reg(c, v0)));
            c.budget -= 1;
L_001590C8:;
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x40000000u);  if (t) { goto L_001590D8; } }
L_001590D0:;
            c.f[2] = ld32((reg(c, v0)));
            c.r[v0].sd[0] = sx(0x40000000u);
            c.budget -= 2;
L_001590D8:;
            c.f[1] = reg(c, v0);
            c.f[0] = ld32((reg(c, a0) + 916u));
            c.f[12] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
            fpu_compare(c, fp::key(c.f[12]) == fp::key(c.f[0]));
            c.budget -= 8;
            if ((c.fcr31 & kFpuCondition) == 0) {
                c.budget -= 2;
                CALL(0x0015E490u, 0x00159100u);
            }
L_00159100:;
            c.f[5] = ld32((reg(c, s0) + controlador_camara::origen + 8u));
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[4] = ld32((sp0 + 88u));
            st32((sp0 + 60u), reg(c, v0));
            c.f[3] = ld32((reg(c, s0) + controlador_camara::origen + 4u));
            st32((sp0 + 44u), reg(c, v0));
            c.f[2] = ld32((sp0 + 84u));
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.f[1] = ld32((reg(c, s0) + controlador_camara::origen));
            c.f[0] = ld32((sp0 + 80u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[5]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32((sp0 + 56u), c.f[4]);
            st32((sp0 + 52u), c.f[2]);
            st32((sp0 + 48u), c.f[0]);
            ld128((sp0 + 48u) & ~15u, c.r[v0]);
            st128((reg(c, s0) + controlador_camara::ojo) & ~15u, c.r[v0]);
            c.f[5] = ld32((reg(c, s0) + controlador_camara::origen + 8u));
            c.f[4] = ld32((sp0 + 72u));
            c.f[3] = ld32((reg(c, s0) + controlador_camara::origen + 4u));
            c.f[2] = ld32((sp0 + 68u));
            c.f[1] = ld32((reg(c, s0) + controlador_camara::origen));
            c.f[0] = ld32((sp0 + 64u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[5]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[3]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32((sp0 + 40u), c.f[4]);
            st32((sp0 + 36u), c.f[2]);
            st32((sp0 + 32u), c.f[0]);
            ld128((sp0 + 32u) & ~15u, c.r[v0]);
            c.budget -= 33;
            st128((reg(c, s0) + controlador_camara::objetivo) & ~15u, c.r[v0]); CALL(0x001597F0u, 0x00159184u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 16u));
            ld128((sp0) & ~15u, c.r[s0]);
            c.budget -= 3;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
L_0015918C:;
            c.budget -= 2;
            { const bool t = c.r[a2].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00158ED8u | kUnwind; return true; } goto L_00158ED8; } }
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld16((reg(c, v0) + 6u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00158DACu | kUnwind; return true; } goto L_00158DAC; } }
L_0015919C:;
            c.budget -= 2;
            { const bool t = c.r[a3].d[0] == 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x001590D0u | kUnwind; return true; } goto L_001590D0; } }
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld16((reg(c, v0) + 6u));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00158FA4u | kUnwind; return true; } goto L_00158FA4; } }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 16u));
    c.budget -= 1;
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// ---- bloque 47 ---------------------------------------------------------------------------------------------------------

// FUN_00159460(a0, a1, a2, a3): guarda en sp+16 la Vec4 (*a1, *(a1+4), *(a1+8), 1.0). Si u16(a1+14) o u16(a2+14) tienen el bit 0 puesto, escribe en a0
// (0, 0, 0, 1.0) y despues los 16 bytes de sp+16. Si no: k = 1.0; con p = (float)u16(a1+12), q = (float)u16(a2+12) y f = *a3, si f < p entonces
// k = (f - q) / (p - q) (FPU). Escribe en a0 las componentes d_i = (0.0 + w_i) + k * (v_i - w_i) con v = sp+16 (los valores de a1) y w = a2 (madd de la FPU),
// y w = 1.0 en a0+12. Las ramas de enteros negativos de la traduccion no se alcanzan porque ld16 no da negativos. Sin llamadas.
// Evidencia: traduccion. Confianza: baja.
bool object_interpolate_vec3_between_entries(Cpu &c, std::uint32_t depth) {
    (void)depth;
    li(c, sp, reg(c, sp) - 32u);
    const std::uint32_t t = reg(c, sp);
    li(c, v1, 0x3F800000u);
    c.f[7] = reg(c, v1);
    st32(t + 28u, reg(c, v1));
    c.f[2] = ld32(reg(c, a1) + 8u);
    c.r[v1].d[0] = ld16(reg(c, a1) + 14u);
    c.f[1] = ld32(reg(c, a1) + 4u);
    c.f[0] = ld32(reg(c, a1));
    st32(t + 24u, c.f[2]);
    c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
    st32(t + 20u, c.f[1]);
    c.budget -= 13;
    st32(t + 16u, c.f[0]);
    bool zero_path = c.r[v1].d[0] != 0ull;
    if (!zero_path) {
        c.r[v1].d[0] = ld16(reg(c, a2) + 14u);
        c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
        c.budget -= 4;
        zero_path = c.r[v1].d[0] != 0ull;
    }
    if (!zero_path) {
        c.r[t0].d[0] = ld16(reg(c, a1) + 12u);
        c.budget -= 3;
        c.f[1] = ld32(reg(c, a3));
        c.f[0] = reg(c, t0);
        c.budget -= 3;
        c.f[0] = fp::cvt_s_w(c.f[0]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 3;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.r[a3].d[0] = ld16(reg(c, a2) + 12u);
            c.budget -= 3;
            c.f[0] = reg(c, a3);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.budget -= 2;
            c.f[2] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.f[0] = reg(c, t0);
            c.budget -= 3;
            c.f[1] = fp::cvt_s_w(c.f[0]);
            c.budget -= 2;
            c.f[0] = reg(c, a3);
            c.budget -= 3;
            c.f[0] = fp::cvt_s_w(c.f[0]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.f[7] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
            c.budget -= 3;
        }
        c.f[6] = ld32(reg(c, a2) + 8u);
        li(c, v1, 0x3F800000u);
        c.f[3] = ld32(t + 24u);
        st32(t + 12u, reg(c, v1));
        c.f[5] = ld32(reg(c, a2) + 4u);
        c.f[1] = ld32(t + 20u);
        c.f[4] = ld32(reg(c, a2));
        c.f[0] = ld32(t + 16u);
        c.f[2] = 0u;
        c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[6]);
        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[6]);
        c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[3]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[5]);
        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[5]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[1]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[4]);
        c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[0]);
        st32(reg(c, a0), c.f[0]);
        st32(reg(c, a0) + 4u, c.f[1]);
        st32(reg(c, a0) + 8u, c.f[3]);
        st32(t + 8u, c.f[6]);
        st32(reg(c, a0) + 12u, reg(c, v1));
        st32(t + 4u, c.f[5]);
        c.budget -= 27;
        st32(t, c.f[4]);
    } else {
        st32(reg(c, a0), 0u);
        li(c, v1, 0x3F800000u);
        st32(reg(c, a0) + 4u, 0u);
        st32(reg(c, a0) + 8u, 0u);
        st32(reg(c, a0) + 12u, reg(c, v1));
        ld128((t + 16u) & ~15u, c.r[v1]);
        st128(reg(c, a0) & ~15u, c.r[v1]);
        c.budget -= 7;
    }
    c.budget -= 2;
    return leave(c, 32);
}

// FUN_001597F0: si *a0 no es 0, arma en la pila una Mat4 compuesta a partir de las matrices de a0 (FUN_00316D30, object_apply_
// transform_and_notify, FUN_001599B0, FUN_00322B90, mat4_multiply_00322740, FUN_00159950 y FUN_00159920) y la deja en *(*a0) llamando
// a FUN_00316CE0(pila, -1). Evidencia: traduccion de 0x1597F0. Confianza: baja.
bool camera_rig_look_at_001597F0(Cpu &c, std::uint32_t depth) {
    enter(c, 496, 16);
    save(c, s0, 0);
    li(c, a1, ld32(reg(c, a0)));
    c.budget -= 6;
    move(c, s0, a0);
    if (c.r[a1].d[0] != 0ull) {
        const std::uint32_t t = reg(c, sp);
        c.budget -= 2;
        li(c, a0, t + 416u);
        CALL(0x00316D30u, 0x00159810u);
        ld128((reg(c, s0) + controlador_camara::ojo) & ~15u, c.r[v1]);
        li(c, v0, 1u);
        li(c, a0, t + 416u);
        st128((t + 416u) & ~15u, c.r[v1]);
        ld128((reg(c, s0) + controlador_camara::objetivo) & ~15u, c.r[v1]);
        st128((t + 448u) & ~15u, c.r[v1]);
        c.budget -= 8;
        st8(t + 468u, static_cast<std::uint8_t>(reg(c, v0)));
        CALL(0x00316A50u, 0x00159830u);
        c.budget -= 2;
        li(c, a0, t + 352u);
        CALL(0x00322CE0u, 0x00159838u);
        c.budget -= 2;
        li(c, a0, t + 352u);
        CALL(0x00322CE0u, 0x00159840u);
        c.budget -= 2;
        li(c, a0, t + 32u);
        CALL(0x001599B0u, 0x00159848u);
        c.f[12] = ld32(reg(c, s0) + controlador_camara::giro);
        c.budget -= 3;
        move(c, a0, v0);
        CALL(0x00322B90u, 0x00159854u);
        move(c, a1, v0);
        li(c, a0, t + 96u);
        c.budget -= 4;
        li(c, a2, t + 352u);
        CALL(0x00322740u, 0x00159864u);
        li(c, a0, t + 160u);
        c.budget -= 3;
        li(c, a1, t + 96u);
        CALL(0x00159950u, 0x00159870u);
        move(c, a1, v0);
        c.budget -= 3;
        li(c, a0, t + 352u);
        CALL(0x00159920u, 0x0015987Cu);
        li(c, a1, ld32(reg(c, s0)));
        li(c, a0, t + 224u);
        c.budget -= 4;
        li(c, a2, t + 352u);
        CALL(0x00322740u, 0x0015988Cu);
        c.budget -= 2;
        li(c, a0, t + 288u);
        CALL(0x00322CE0u, 0x00159894u);
        li(c, v0, t + 224u);
        li(c, t0, t + 288u);
        ld128(reg(c, v0) & ~15u, c.r[a3]);
        li(c, a0, t + 416u);
        ld128((reg(c, v0) + 16u) & ~15u, c.r[a2]);
        li(c, a1, 0u - 1u);
        ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
        st128(reg(c, t0) & ~15u, c.r[a3]);
        st128((reg(c, t0) + 16u) & ~15u, c.r[a2]);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        st128((reg(c, t0) + 32u) & ~15u, c.r[v1]);
        ld128((t + 288u) & ~15u, c.r[a3]);
        ld128((t + 304u) & ~15u, c.r[a2]);
        ld128((t + 320u) & ~15u, c.r[v1]);
        st128((reg(c, t0) + 48u) & ~15u, c.r[v0]);
        ld128((t + 336u) & ~15u, c.r[v0]);
        st128((t + 352u) & ~15u, c.r[a3]);
        st128((t + 368u) & ~15u, c.r[a2]);
        st128((t + 384u) & ~15u, c.r[v1]);
        st128((t + 400u) & ~15u, c.r[v0]);
        li(c, v1, ld32(reg(c, s0)));
        ld128((t + 352u) & ~15u, c.r[v0]);
        st128(reg(c, v1) & ~15u, c.r[v0]);
        ld128((t + 368u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
        ld128((t + 384u) & ~15u, c.r[v0]);
        st128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
        ld128((t + 400u) & ~15u, c.r[v0]);
        c.budget -= 30;
        st128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
        CALL(0x00316CE0u, 0x0015990Cu);
    }
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 496);
}

// FUN_0015E260: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D1F8, 31A480, 322CE0, 352700. Evidencia: traduccion. Confianza: baja.
bool vec_func_0015E260(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    li(c, s2, ld32((reg(c, a1) + 248u)));
    c.f[20] = ld32((reg(c, a1) + 916u));
    li(c, s1, ld32((reg(c, a1) + 252u)));
    c.budget -= 11;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x00352700u, 0x0015E28Cu);
    c.f[2] = reg(c, s2);
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    c.f[2] = fp::cvt_s_w(c.f[2]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[0]);
    c.f[12] = c.f[20];
    c.f[20] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 11;
    CALL(0x0011D1F8u, 0x0015E2B8u);
    c.f[12] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0x47800000u);
    li(c, a0, sp0 + 80u);
    c.f[1] = reg(c, s2);
    c.f[0] = reg(c, s1);
    c.f[13] = fp::cvt_s_w(c.f[1]);
    c.f[15] = reg(c, v1);
    c.f[16] = reg(c, v0);
    c.budget -= 14;
    c.f[14] = fp::cvt_s_w(c.f[0]); CALL(0x0031A480u, 0x0015E2F0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00322CE0u, 0x0015E2F8u);
    li(c, a0, sp0 + 80u);
    ld128((reg(c, a0)) & ~15u, c.r[v1]);
    st128((reg(c, s0)) & ~15u, c.r[v1]);
    ld128((reg(c, a0) + 16u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 16u) & ~15u, c.r[v1]);
    ld128((reg(c, a0) + 32u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 32u) & ~15u, c.r[v1]);
    ld128((reg(c, a0) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 16;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_0015E4C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 317330, 3526C0, 3526F0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_0015E4C0(Cpu &c, std::uint32_t depth) {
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
    li(c, s2, sp0 + 104u);
    st128((sp0) & ~15u, c.r[s0]);
    ld128((reg(c, a1)) & ~15u, c.r[v0]);
    c.budget -= 13;
    st128((sp0 + 96u) & ~15u, c.r[v0]); CALL(0x003526F0u, 0x0015E4F4u);
    c.f[1] = ld32((reg(c, s2)));
    c.f[1] = fp::cvt_s_w(c.f[1]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        CALL(0x003526C0u, 0x0015E59Cu);
        c.budget -= 2;
        li(c, v0, ld32((reg(c, gp) - 28672u)));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015E50Cu | kUnwind; return true; }
    } else {
        li(c, v0, ld32((reg(c, gp) - 28672u)));
        c.budget -= 1;
    }
    li(c, s0, ld32((reg(c, v0) + 60u)));
    c.budget -= 3;
    { const bool t = c.r[s3].d[0] != 0ull; li(c, s1, ld32((reg(c, v0) + 56u)));
        if (t) {
            li(c, a0, reg(c, s4) + 192u);
            c.budget -= 3;
            li(c, a1, sp0 + 96u); CALL(0x00317330u, 0x0015E5B0u);
            li(c, t9, ld32((reg(c, s4) + 176u)));
            li(c, t9, ld32((reg(c, t9) + 52u)));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s4].d[0] + 0ull; VCALL(0x0015E5C0u);
            c.budget -= 2;
            li(c, v1, ld32((sp0 + 96u)));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0015E51Cu | kUnwind; return true; }
        } else {
            li(c, v1, ld32((sp0 + 96u)));
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    if (c.r[v1].sd[0] < 0) {
        li(c, v0, ld32((reg(c, s2))));
        st32((sp0 + 96u), 0u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        c.budget -= 5;
        st32((reg(c, s2)), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015E524u | kUnwind; return true; }
    }
    li(c, v1, ld32((sp0 + 96u)));
    li(c, v0, ld32((reg(c, s2))));
    li(c, v0, reg(c, v1) + reg(c, v0));
    c.r[at].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    if (c.r[at].d[0] != 0ull) {
        li(c, v0, reg(c, s1) - reg(c, v1));
        c.budget -= 3;
        st32((reg(c, s2)), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015E53Cu | kUnwind; return true; }
    }
    li(c, a1, sp0 + 100u);
    li(c, v1, ld32((reg(c, a1))));
    c.budget -= 4;
    if (c.r[v1].sd[0] < 0) {
        li(c, v0, ld32((sp0 + 108u)));
        st32((reg(c, a1)), 0u);
        li(c, v0, reg(c, v0) + reg(c, v1));
        c.budget -= 5;
        st32((sp0 + 108u), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015E54Cu | kUnwind; return true; }
    }
    li(c, a0, sp0 + 108u);
    li(c, v1, ld32((reg(c, a1))));
    li(c, v0, ld32((reg(c, a0))));
    li(c, v0, reg(c, v1) + reg(c, v0));
    c.r[at].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    if (c.r[at].d[0] != 0ull) {
        li(c, v0, reg(c, s0) - reg(c, v1));
        c.budget -= 3;
        st32((reg(c, a0)), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015E568u | kUnwind; return true; }
    }
    li(c, v0, ld32((reg(c, s2))));
    c.budget -= 3;
    if (c.r[v0].sd[0] <= 0) {
        li(c, v0, 0u - 1u);
        c.budget -= 3;
        st32((sp0 + 96u), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015E574u | kUnwind; return true; }
    }
    li(c, v0, ld32((reg(c, a0))));
    c.budget -= 3;
    if (c.r[v0].sd[0] <= 0) {
        li(c, v0, 0u - 1u);
        c.budget -= 3;
        st32((reg(c, a1)), reg(c, v0));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x0015E580u | kUnwind; return true; }
    }
    li(c, a0, reg(c, s4) + 192u);
    c.budget -= 3;
    li(c, a1, sp0 + 96u); CALL(0x00317330u, 0x0015E58Cu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64((sp0 + 80u));
    ld128((sp0 + 64u) & ~15u, c.r[s4]);
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 112u);  c.pc = to; return true; }
}

// FUN_00274EF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D1F8, 31A480, 322CE0, 352700; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00274EF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    st64((sp0 + 144u), c.r[ra].d[0]);
    st128((sp0 + 128u) & ~15u, c.r[s6]);
    st128((sp0 + 112u) & ~15u, c.r[s5]);
    st128((sp0 + 96u) & ~15u, c.r[s4]);
    st128((sp0 + 80u) & ~15u, c.r[s3]);
    st128((sp0 + 64u) & ~15u, c.r[s2]);
    st128((sp0 + 48u) & ~15u, c.r[s1]);
    st128((sp0 + 32u) & ~15u, c.r[s0]);
    st32((sp0 + 16u), c.f[20]);
    li(c, v0, ld32((reg(c, gp) - 28672u)));
    c.f[20] = ld32((reg(c, a0) + 916u));
    li(c, s4, ld32((reg(c, a0) + 240u)));
    li(c, s3, ld32((reg(c, a0) + 244u)));
    li(c, s2, ld32((reg(c, a0) + 248u)));
    li(c, s1, ld32((reg(c, a0) + 252u)));
    li(c, s6, ld32((reg(c, v0) + 56u)));
    li(c, s5, ld32((reg(c, v0) + 60u)));
    c.budget -= 20;
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull; CALL(0x00352700u, 0x00274F40u);
    c.f[2] = reg(c, s2);
    c.r[v0].sd[0] = sx(0x40000000u);
    c.f[1] = reg(c, v0);
    c.f[2] = fp::cvt_s_w(c.f[2]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[2], c.f[0]);
    c.f[12] = c.f[20];
    c.f[20] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 11;
    CALL(0x0011D1F8u, 0x00274F6Cu);
    c.f[20] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
    li(c, v0, reg(c, s6) - reg(c, s2));
    li(c, a0, static_cast<std::uint32_t>(sx(reg(c, v0)) >> 1));
    li(c, a1, reg(c, s4) + 2048u);
    li(c, a2, reg(c, a1) - reg(c, a0));
    li(c, v0, reg(c, s5) - reg(c, s1));
    li(c, v1, reg(c, s3) + 2048u);
    li(c, v0, static_cast<std::uint32_t>(sx(reg(c, v0)) >> 1));
    li(c, a1, reg(c, v1) - reg(c, v0));
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
    c.r[v0].sd[0] = sx(0x47800000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0), reg(c, v0));
    li(c, t9, ld32((reg(c, s0) + 176u)));
    c.r[v0].sd[0] = sx(0x4B7F0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
    li(c, t9, ld32((reg(c, t9) + 44u)));
    c.f[1] = reg(c, a2);
    c.f[0] = reg(c, a1);
    c.f[15] = fp::cvt_s_w(c.f[1]);
    c.f[16] = fp::cvt_s_w(c.f[0]);
    c.f[1] = reg(c, s2);
    c.f[0] = reg(c, s1);
    c.f[17] = reg(c, v1);
    c.f[1] = fp::cvt_s_w(c.f[1]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    c.f[12] = c.f[20];
    c.f[18] = reg(c, v0);
    c.f[19] = c.f[17];
    c.f[14] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.f[13] = fp::ee::div(c.fcr31, c.f[1], c.f[1]);
    c.budget -= 40;
    VCALL(0x0027500Cu);
    c.f[1] = reg(c, s2);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, s1);
    c.r[v0].sd[0] = sx(0x47800000u);
    c.f[13] = fp::cvt_s_w(c.f[1]);
    li(c, a0, sp0 + 160u);
    c.f[14] = fp::cvt_s_w(c.f[0]);
    c.f[15] = reg(c, v1);
    c.f[16] = reg(c, v0);
    c.budget -= 11;
    c.f[12] = c.f[20]; CALL(0x0031A480u, 0x00275038u);
    c.budget -= 2;
    li(c, a0, sp0 + 224u); CALL(0x00322CE0u, 0x00275040u);
    li(c, v1, sp0 + 160u);
    li(c, a3, sp0 + 224u);
    ld128((reg(c, v1)) & ~15u, c.r[a2]);
    ld128((reg(c, v1) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, v1) + 32u) & ~15u, c.r[a0]);
    st128((reg(c, a3)) & ~15u, c.r[a2]);
    st128((reg(c, a3) + 16u) & ~15u, c.r[a1]);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    st128((reg(c, a3) + 32u) & ~15u, c.r[a0]);
    st128((reg(c, a3) + 48u) & ~15u, c.r[v1]);
    ld128((sp0 + 224u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 1216u) & ~15u, c.r[v1]);
    ld128((sp0 + 240u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 1232u) & ~15u, c.r[v1]);
    ld128((sp0 + 256u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 1248u) & ~15u, c.r[v1]);
    ld128((sp0 + 272u) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 1264u) & ~15u, c.r[v1]);
    c.r[ra].d[0] = ld64((sp0 + 144u));
    c.f[20] = ld32((sp0 + 16u));
    ld128((sp0 + 128u) & ~15u, c.r[s6]);
    ld128((sp0 + 112u) & ~15u, c.r[s5]);
    ld128((sp0 + 96u) & ~15u, c.r[s4]);
    ld128((sp0 + 80u) & ~15u, c.r[s3]);
    ld128((sp0 + 64u) & ~15u, c.r[s2]);
    ld128((sp0 + 48u) & ~15u, c.r[s1]);
    ld128((sp0 + 32u) & ~15u, c.r[s0]);
    c.budget -= 29;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 288u);  c.pc = to; return true; }
}

// ---- bloque 61 ---------------------------------------------------------------------------------------------------------

// FUN_002750C0(a0, a1): si u8(a0+228) == 0, no hace nada. Si no: p = *(a0+236) (si es 0, p = a1); FUN_003178A0(a0, p); g = *(*(gp-28648)+40);
// e = *(*(gp-28632) + 4*(g^1)); h = *(a0+1036); *(sp+0) = a0+240 (u64, la direccion). Con X = ((*(*(e+48)+12)) >> 11) << 11 (aritmetico), llama
// FUN_00327C40(a0+928, X/64, *(e+56)/64, *(e+52), a0+240, *(**h+12) >> 6, *(*h+8)/64, *(e+52)) con "/64" = desplazamiento aritmetico de 6 sumando 63 antes si el valor es negativo
// (excepto *(**h+12) >> 6, que es solo el desplazamiento); luego (*(*(a0+936)+16))(a0+928, p) y (*(*(a0+1032)+16))(a0+1024, p). Despues escribe los u32 (offsets
// sp+0..56: 0 en +0, +8, +24, +48; 1.0 en +16 y +56; 0.5 en +32 y +40),
// llama FUN_00322D30(sp+304) con f12 = f17 = 1.0 y f13..f16, f18, f19 = 0.0, FUN_00322740(sp+112, a0, a0+1216), FUN_00322740(sp+176, sp+112, sp+304), FUN_00322CE0(sp+240),
// copia 64 bytes de sp+176 a sp+240 y luego 64 bytes de sp+240 a a0+1280. Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool object_resolve_via_table_and_build_matrices(Cpu &c, std::uint32_t depth) {
    enter(c, 368, 96);
    save(c, s1, 80);
    save(c, s0, 64);
    const std::uint32_t t = reg(c, sp);
    auto sra = [](std::uint32_t x, int n) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(x) >> n); };
    move(c, s1, a0);
    c.r[v1].d[0] = ld8(reg(c, a0) + 228u);
    c.budget -= 8;
    move(c, s0, a1);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, s1) + 236u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            move(c, s0, v0);
            c.budget -= 1;
        }
        move(c, a0, s1);
        c.budget -= 3;
        move(c, a1, s0);
        CALL(0x003178A0u, 0x002750FCu);
        li(c, a1, ld32(reg(c, gp) - 28648u));
        li(c, v0, reg(c, s1) + 240u);
        li(c, v1, ld32(reg(c, s1) + 1036u));
        li(c, a0, ld32(reg(c, gp) - 28632u));
        li(c, a1, ld32(reg(c, a1) + 40u));
        li(c, t0, ld32(reg(c, v1)));
        c.r[v1].d[0] = c.r[a1].d[0] ^ 1ull;
        li(c, v1, reg(c, v1) << 2);
        li(c, v1, reg(c, a0) + reg(c, v1));
        li(c, v1, ld32(reg(c, v1)));
        li(c, a3, ld32(reg(c, v1) + 52u));
        st64(t, c.r[v0].d[0]);
        li(c, v0, ld32(reg(c, v1) + 48u));
        li(c, v0, ld32(reg(c, v0) + 12u));
        li(c, v0, sra(reg(c, v0), 11));
        li(c, v0, reg(c, v0) << 11);
        c.budget -= 18;
        li(c, a1, sra(reg(c, v0), 6));
        if (c.r[v0].sd[0] < 0) {
            li(c, v0, reg(c, v0) + 63u);
            li(c, a1, sra(reg(c, v0), 6));
            c.budget -= 2;
        }
        li(c, v0, ld32(reg(c, v1) + 56u));
        c.budget -= 3;
        li(c, a2, sra(reg(c, v0), 6));
        if (c.r[v0].sd[0] < 0) {
            li(c, v0, reg(c, v0) + 63u);
            li(c, a2, sra(reg(c, v0), 6));
            c.budget -= 2;
        }
        li(c, v1, ld32(reg(c, t0)));
        li(c, v0, ld32(reg(c, t0) + 8u));
        li(c, v1, ld32(reg(c, v1) + 12u));
        li(c, t2, sra(reg(c, v0), 6));
        c.budget -= 6;
        li(c, t1, sra(reg(c, v1), 6));
        if (c.r[v0].sd[0] < 0) {
            li(c, v0, reg(c, v0) + 63u);
            li(c, t2, sra(reg(c, v0), 6));
            c.budget -= 2;
        }
        li(c, a0, reg(c, s1) + 928u);
        li(c, t0, reg(c, s1) + 240u);
        c.budget -= 4;
        move(c, t3, a3);
        CALL(0x00327C40u, 0x00275190u);
        li(c, t9, ld32(reg(c, s1) + 936u));
        li(c, a0, reg(c, s1) + 928u);
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 5;
        move(c, a1, s0);
        if (!jalv(c, 0x002751A4u, depth)) return true;
        li(c, t9, ld32(reg(c, s1) + 1032u));
        move(c, a1, s0);
        li(c, t9, ld32(reg(c, t9) + 16u));
        c.budget -= 5;
        li(c, a0, reg(c, s1) + 1024u);
        if (!jalv(c, 0x002751B8u, depth)) return true;
        st32(t, 0u);
        c.f[13] = 0u;
        li(c, v1, 0x3F800000u);
        st32(t + 8u, 0u);
        st32(t + 16u, reg(c, v1));
        c.f[12] = reg(c, v1);
        st32(t + 24u, 0u);
        li(c, v0, 0x3F000000u);
        st32(t + 32u, reg(c, v0));
        li(c, a0, t + 304u);
        st32(t + 40u, reg(c, v0));
        c.f[14] = c.f[13];
        st32(t + 48u, 0u);
        c.f[15] = c.f[13];
        st32(t + 56u, reg(c, v1));
        c.f[16] = c.f[13];
        c.f[17] = c.f[12];
        c.f[18] = c.f[13];
        c.budget -= 20;
        c.f[19] = c.f[13];
        CALL(0x00322D30u, 0x00275208u);
        li(c, a0, t + 112u);
        move(c, a1, s1);
        c.budget -= 4;
        li(c, a2, reg(c, s1) + 1216u);
        CALL(0x00322740u, 0x00275218u);
        li(c, a0, t + 176u);
        li(c, a1, t + 112u);
        c.budget -= 4;
        li(c, a2, t + 304u);
        CALL(0x00322740u, 0x00275228u);
        c.budget -= 2;
        li(c, a0, t + 240u);
        CALL(0x00322CE0u, 0x00275230u);
        li(c, v1, t + 176u);
        li(c, a3, t + 240u);
        ld128(reg(c, v1) & ~15u, c.r[a2]);
        ld128((reg(c, v1) + 16u) & ~15u, c.r[a1]);
        ld128((reg(c, v1) + 32u) & ~15u, c.r[a0]);
        st128(reg(c, a3) & ~15u, c.r[a2]);
        st128((reg(c, a3) + 16u) & ~15u, c.r[a1]);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
        st128((reg(c, a3) + 32u) & ~15u, c.r[a0]);
        st128((reg(c, a3) + 48u) & ~15u, c.r[v1]);
        ld128((t + 240u) & ~15u, c.r[v1]);
        st128((reg(c, s1) + 1280u) & ~15u, c.r[v1]);
        ld128((t + 256u) & ~15u, c.r[v1]);
        st128((reg(c, s1) + 1296u) & ~15u, c.r[v1]);
        ld128((t + 272u) & ~15u, c.r[v1]);
        st128((reg(c, s1) + 1312u) & ~15u, c.r[v1]);
        ld128((t + 288u) & ~15u, c.r[v1]);
        st128((reg(c, s1) + 1328u) & ~15u, c.r[v1]);
        c.budget -= 18;
    }
    restore_ra(c, 96);
    restore(c, s1, 80);
    restore(c, s0, 64);
    c.budget -= 5;
    return leave(c, 368);
}

// FUN_00284BA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 2B0C30, 3239D0, 323B10; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_mode_10_00284BA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 304u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    li(c, a0, ld32((reg(c, a0) + 8u)));
    c.budget -= 8;
    if (c.r[a0].d[0] == 0ull) {
        li(c, a0, ld32((reg(c, gp) - 28968u)));
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.r[v0].d[0] = 0ull | 65535ull;
        st32((reg(c, a0) + 104u), 0u);
        st32((reg(c, a0) + 100u), 0u);
        st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
        st32((reg(c, a0) + 84u), reg(c, v1));
        st16((reg(c, s0) + 228u), static_cast<std::uint16_t>(0u));
        st16((reg(c, s0) + 64u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, v0, ld32((reg(c, v0) + 132u)));
        li(c, v0, ld32((reg(c, v0))));
        li(c, a0, ld32((reg(c, v0) + 256u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 17;
        li(c, a1, 0u + 1u); VCALL(0x00284DBCu);
        st8((reg(c, s0) + 288u), static_cast<std::uint8_t>(0u));
        li(c, v1, 0u + 1u);
        st8((reg(c, s0) + 136u), static_cast<std::uint8_t>(reg(c, v1)));
        st32((reg(c, s0)), 0u);
        st32((reg(c, s0) + 4u), 0u);
        c.budget -= 7;
        st32((reg(c, s0) + 8u), 0u);
    } else {
        c.budget -= 2;
        CALL(0x002B0C30u, 0x00284BC8u);
        li(c, a0, ld32((reg(c, v0) + 96u)));
        c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 4;
        { const bool t = c.r[a0].d[0] == 0ull; c.r[v0].d[0] = 0ull + 0ull;
            if (!t) {
                c.budget -= 2;
                CALL(0x002B0C30u, 0x00284BE0u);
            }
        }
        c.budget -= 2;
        { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_00284DD8; } }
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_00284DD8; } }
        st8((reg(c, s0) + 136u), static_cast<std::uint8_t>(0u));
        c.r[v1].sd[0] = sx(0x3F000000u);
        li(c, a3, ld32((reg(c, s1) + 80u)));
        c.r[a2].sd[0] = sx(0x3F800000u);
        li(c, v0, ld32((reg(c, v0) + 80u)));
        c.f[12] = reg(c, v1);
        li(c, a0, sp0 + 240u);
        li(c, a1, sp0 + 288u);
        c.f[4] = ld32((reg(c, a3) + 56u));
        li(c, s1, reg(c, a3) + 48u);
        c.f[5] = ld32((reg(c, v0) + 56u));
        c.f[3] = ld32((reg(c, v0) + 52u));
        c.f[2] = ld32((reg(c, a3) + 52u));
        c.f[1] = ld32((reg(c, v0) + 48u));
        c.f[0] = ld32((reg(c, a3) + 48u));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        st32((sp0 + 300u), reg(c, a2));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 296u), c.f[4]);
        st32((sp0 + 292u), c.f[2]);
        c.budget -= 23;
        st32((sp0 + 288u), c.f[0]); CALL(0x00323B10u, 0x00284C4Cu);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 256u), 0u);
        st32((sp0 + 268u), reg(c, v0));
        c.f[5] = ld32((reg(c, s1) + 8u));
        st32((sp0 + 284u), reg(c, v0));
        c.f[3] = ld32((reg(c, s1) + 4u));
        ld128((sp0 + 240u) & ~15u, c.r[v0]);
        c.f[1] = ld32((reg(c, s1)));
        st32((sp0 + 260u), 0u);
        li(c, a0, sp0 + 48u);
        st32((sp0 + 264u), 0u);
        st128((sp0 + 256u) & ~15u, c.r[v0]);
        c.f[4] = ld32((sp0 + 264u));
        c.f[2] = ld32((sp0 + 260u));
        c.f[0] = ld32((sp0 + 256u));
        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 280u), c.f[4]);
        st32((sp0 + 276u), c.f[2]);
        st32((sp0 + 272u), c.f[0]);
        ld128((sp0 + 272u) & ~15u, c.r[v0]);
        c.budget -= 24;
        st128((reg(c, s0) + 256u) & ~15u, c.r[v0]); CALL(0x00137DB0u, 0x00284CACu);
        li(c, a0, sp0 + 48u);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - 30648u); CALL(0x00137D00u, 0x00284CB8u);
        c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
        c.budget -= 3;
        li(c, a0, sp0 + 112u); CALL(0x00137CA0u, 0x00284CC4u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        li(c, a0, sp0 + 176u);
        c.f[12] = reg(c, v0);
        c.budget -= 5;
        li(c, a1, sp0 + 288u); CALL(0x00323B10u, 0x00284CD8u);
        li(c, a0, sp0 + 192u);
        li(c, a1, sp0 + 176u);
        c.budget -= 4;
        li(c, a2, sp0 + 112u); CALL(0x003239D0u, 0x00284CE8u);
        c.r[a0].sd[0] = sx(0x3F800000u);
        c.r[v1].sd[0] = sx(0xC14B0000u);
        st32((sp0 + 220u), reg(c, a0));
        c.r[v1].d[0] = c.r[v1].d[0] | 13107ull;
        st32((sp0 + 236u), reg(c, a0));
        c.f[1] = reg(c, v1);
        ld128((sp0 + 192u) & ~15u, c.r[a0]);
        c.f[7] = ld32((sp0 + 272u));
        c.r[v1].sd[0] = sx(0xC1240000u);
        st32((sp0 + 208u), 0u);
        c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
        st32((sp0 + 212u), 0u);
        st32((sp0 + 216u), 0u);
        c.f[5] = ld32((sp0 + 276u));
        c.f[3] = ld32((sp0 + 280u));
        c.f[0] = reg(c, v1);
        st128((sp0 + 208u) & ~15u, c.r[a0]);
        c.f[6] = ld32((sp0 + 208u));
        c.f[4] = ld32((sp0 + 212u));
        c.f[2] = ld32((sp0 + 216u));
        c.f[6] = fp::ee::add(c.fcr31, c.f[7], c.f[6]);
        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        st32((sp0 + 224u), c.f[6]);
        st32((sp0 + 228u), c.f[4]);
        st32((sp0 + 232u), c.f[2]);
        ld128((sp0 + 224u) & ~15u, c.r[v1]);
        st128((reg(c, s0) + 240u) & ~15u, c.r[v1]);
        c.f[2] = ld32((reg(c, s0) + 260u));
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        st32((reg(c, s0) + 260u), c.f[1]);
        c.f[1] = ld32((reg(c, s0) + 244u));
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32((reg(c, s0) + 244u), c.f[0]);
        c.budget -= 34;
L_00284D70:;
        c.budget -= 2;
        c.r[ra].d[0] = ld64((sp0 + 32u));
        ld128((sp0 + 16u) & ~15u, c.r[s1]);
        ld128((sp0) & ~15u, c.r[s0]);
        c.budget -= 4;
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
L_00284DD8:;
        li(c, a0, ld32((reg(c, gp) - 28968u)));
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.r[v0].d[0] = 0ull | 65535ull;
        st32((reg(c, a0) + 104u), 0u);
        st32((reg(c, a0) + 100u), 0u);
        st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
        st32((reg(c, a0) + 84u), reg(c, v1));
        st16((reg(c, s0) + 228u), static_cast<std::uint16_t>(0u));
        st16((reg(c, s0) + 64u), static_cast<std::uint16_t>(reg(c, v0)));
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, v0, ld32((reg(c, v0) + 132u)));
        li(c, v0, ld32((reg(c, v0))));
        li(c, a0, ld32((reg(c, v0) + 256u)));
        li(c, t9, ld32((reg(c, a0) + 16u)));
        li(c, t9, ld32((reg(c, t9) + 28u)));
        c.budget -= 17;
        li(c, a1, 0u + 1u); VCALL(0x00284E1Cu);
        st8((reg(c, s0) + 288u), static_cast<std::uint8_t>(0u));
        li(c, v1, 0u + 1u);
        st8((reg(c, s0) + 136u), static_cast<std::uint8_t>(reg(c, v1)));
        st32((reg(c, s0)), 0u);
        st32((reg(c, s0) + 4u), 0u);
        c.budget -= 7;
        { const bool t = 0ull == 0ull; st32((reg(c, s0) + 8u), 0u);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00284D70u | kUnwind; return true; } goto L_00284D70; } }
    }
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.budget -= 1;
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 304u);  c.pc = to; return true; }
}

// FUN_00284EF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 145500, 145530, 15A280, 15F010, 288BA0, 289400, 28A690, 2B0C20, 2B0C30, 3239D0; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_mode_08_gauge_full_00284EF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 464u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, v0, ld32((reg(c, a0) + 8u)));
    c.budget -= 11;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            st32((reg(c, s3) + 128u), 0u);
            st32((reg(c, s3) + 132u), 0u);
            c.budget -= 4;
            li(c, a0, ld32((reg(c, s3) + 8u))); CALL(0x002B0C30u, 0x00284F2Cu);
            c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            li(c, v0, ld32((reg(c, gp) - 28968u)));
            c.f[12] = ld32((reg(c, gp) - 30656u));
            li(c, s0, ld32((reg(c, v0) + 132u)));
            li(c, v0, ld32((reg(c, s0) + 8u)));
            c.budget -= 7;
            li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x00284F48u);
            li(c, a0, ld32((reg(c, s0) + 8u)));
            li(c, t9, ld32((reg(c, a0) + 8u)));
            li(c, t9, ld32((reg(c, t9) + 36u)));
            c.budget -= 5;
            VCALL(0x00284F5Cu);
            li(c, v0, ld32((reg(c, s0))));
            li(c, a0, ld32((reg(c, v0) + 256u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 6;
            c.r[a1].d[0] = 0ull + 0ull; VCALL(0x00284F74u);
            c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a1, reg(c, gp) - 30760u); CALL(0x0015A280u, 0x00284F80u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002B0C20u, 0x00284F88u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0028A690u, 0x00284F90u);
            st32((reg(c, v0) + 40u), 0u);
            c.r[v1].sd[0] = sx(0x3D4C0000u);
            st32((reg(c, v0) + 36u), 0u);
            c.r[a0].d[0] = c.r[v1].d[0] | 52429ull;
            st8((reg(c, v0) + 32u), static_cast<std::uint8_t>(0u));
            c.r[v1].sd[0] = sx(0x00470000u);
            st32((reg(c, v0) + 20u), reg(c, a0));
            c.r[v0].sd[0] = sx(0x00470000u);
            c.r[v0].d[0] = ld16((reg(c, v0) - 1176u));
            c.budget -= 11;
            { const bool t = c.r[v0].sd[0] < 0; c.r[s0].d[0] = ld16((reg(c, v1) - 1176u));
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
            c.f[2] = ld32((reg(c, s3) + 68u));
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[8] = ld32((reg(c, v0) - 1152u));
            li(c, a3, ld32((reg(c, s3) + 8u)));
            li(c, t0, sp0 + 436u);
            c.r[a2].sd[0] = sx(0x004C0000u);
            c.f[6] = 0u;
            c.r[a1].sd[0] = sx(0x00470000u);
            c.r[v1].sd[0] = sx(0x00470000u);
            st32((sp0 + 432u), 0u);
            st32((sp0 + 440u), 0u);
            li(c, a2, reg(c, a2) - 26720u);
            c.f[9] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
            st32((reg(c, t0)), 0u);
            c.r[v0].sd[0] = sx(0x00470000u);
            li(c, s1, ld32((reg(c, a3) + 80u)));
            li(c, a0, sp0 + 456u);
            ld128((reg(c, s1) + 48u) & ~15u, c.r[a3]);
            c.f[1] = ld32((reg(c, v0) - 1144u));
            c.f[3] = ld32((reg(c, a1) - 1168u));
            c.f[2] = ld32((reg(c, v1) - 1160u));
            c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[8]);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[5] = ld32((reg(c, v0) - 1136u));
            c.f[7] = fp::ee::sub(c.fcr31, c.f[1], c.f[8]);
            c.f[21] = fp::ee::madd(c.fcr31, c.facc, c.f[9], c.f[7]);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[0] = ld32((reg(c, v0) - 1128u));
            c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
            c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[5]);
            c.r[v0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 444u), reg(c, v0));
            c.f[4] = fp::ee::sub(c.fcr31, c.f[0], c.f[5]);
            st128((sp0 + 432u) & ~15u, c.r[a3]);
            c.r[v0].sd[0] = sx(0x00470000u);
            c.f[20] = fp::ee::madd(c.fcr31, c.facc, c.f[9], c.f[4]);
            c.facc = fp::ee::add(c.fcr31, c.f[6], c.f[3]);
            c.f[0] = ld32((reg(c, v0) - 1120u));
            c.f[1] = ld32((reg(c, t0)));
            c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[9], c.f[2]);
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
            st32((reg(c, t0)), c.f[1]);
            ld128((sp0 + 432u) & ~15u, c.r[v0]);
            st128((reg(c, s3) + 256u) & ~15u, c.r[v0]);
            st32((sp0 + 460u), reg(c, a2));
            li(c, t9, ld32((reg(c, a0) + 4u)));
            li(c, t9, ld32((reg(c, t9) + 12u)));
            c.budget -= 49;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[9]); VCALL(0x002850A8u);
            li(c, v0, ld32((reg(c, s3) + 8u)));
            c.r[v1].d[0] = ld16((reg(c, gp) - 30652u));
            c.r[v0].d[0] = ld16((reg(c, v0) + 108u));
            c.budget -= 5;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[0] = ld32((sp0 + 456u));
                c.f[1] = ld32((reg(c, v0) - 1112u));
                c.budget -= 5;
                c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            } else {
                c.r[v0].sd[0] = sx(0x00470000u);
                c.f[2] = ld32((reg(c, v0) - 1112u));
                c.f[1] = ld32((sp0 + 456u));
                c.f[2] = c.f[2] ^ fp::kSign;
                c.r[v0].sd[0] = sx(0x3FC90000u);
                c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
                c.f[0] = reg(c, v0);
                c.f[12] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                c.budget -= 10;
            }
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, a0, sp0 + 448u);
            li(c, v0, reg(c, v0) - 26720u);
            st32((sp0 + 452u), reg(c, v0));
            li(c, t9, ld32((reg(c, a0) + 4u)));
            li(c, t9, ld32((reg(c, t9) + 12u)));
            c.budget -= 8;
            VCALL(0x00285118u);
            c.budget -= 2;
            li(c, a0, sp0 + 96u); CALL(0x00137DB0u, 0x00285120u);
            li(c, a0, sp0 + 96u);
            c.budget -= 3;
            li(c, a1, sp0 + 448u); CALL(0x00137D00u, 0x0028512Cu);
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 240u); CALL(0x00137CA0u, 0x00285138u);
            c.r[a1].d[0] = c.r[s1].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 160u); CALL(0x00137CA0u, 0x00285144u);
            c.budget -= 2;
            li(c, a0, sp0 + 160u); CALL(0x00145530u, 0x0028514Cu);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x00285154u);
            li(c, a0, sp0 + 304u);
            c.budget -= 3;
            li(c, a1, sp0 + 160u); CALL(0x00137CA0u, 0x00285160u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, a0, sp0 + 384u);
            st32((sp0 + 380u), reg(c, v0));
            li(c, a1, sp0 + 368u);
            li(c, a2, sp0 + 304u);
            st32((sp0 + 368u), 0u);
            st32((sp0 + 372u), c.f[21]);
            c.budget -= 9;
            st32((sp0 + 376u), c.f[20]); CALL(0x003239D0u, 0x00285184u);
            li(c, a0, sp0 + 400u);
            li(c, a1, sp0 + 384u);
            c.budget -= 4;
            li(c, a2, sp0 + 240u); CALL(0x003239D0u, 0x00285194u);
            c.r[a0].sd[0] = sx(0x3F800000u);
            st32((sp0 + 416u), 0u);
            st32((sp0 + 428u), reg(c, a0));
            c.f[5] = ld32((sp0 + 432u));
            st32((sp0 + 236u), reg(c, a0));
            c.f[3] = ld32((sp0 + 436u));
            ld128((sp0 + 400u) & ~15u, c.r[a0]);
            c.f[1] = ld32((sp0 + 440u));
            st32((sp0 + 420u), 0u);
            c.r[v1].sd[0] = sx(0x00510000u);
            st32((sp0 + 424u), 0u);
            st128((sp0 + 416u) & ~15u, c.r[a0]);
            c.f[4] = ld32((sp0 + 416u));
            c.f[2] = ld32((sp0 + 420u));
            c.f[0] = ld32((sp0 + 424u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 224u), c.f[4]);
            st32((sp0 + 228u), c.f[2]);
            st32((sp0 + 232u), c.f[0]);
            ld128((sp0 + 224u) & ~15u, c.r[a0]);
            st128((reg(c, s3) + 240u) & ~15u, c.r[a0]);
            c.f[0] = ld32((reg(c, v1) + 5904u));
            c.f[1] = ld32((reg(c, s3) + 68u));
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 28;
            { const bool t = c.r[s0].sd[0] < 0; st32((reg(c, s3) + 68u), c.f[1]);
                if (!t) {
                    c.f[0] = reg(c, s0);
                    c.budget -= 3;
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                } else {
                    li(c, a0, reg(c, s0) >> 1);
                    c.r[v1].d[0] = c.r[s0].d[0] & 1ull;
                    c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
                    c.f[0] = reg(c, a0);
                    c.f[0] = fp::cvt_s_w(c.f[0]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
                    c.budget -= 7;
                }
            }
            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
            c.budget -= 3;
            if (!(c.fcr31 & kFpuCondition)) {
                li(c, a1, ld32((reg(c, s3) + 8u)));
                c.budget -= 3;
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00288BA0u, 0x002852ACu);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00289400u, 0x002852B4u);
                li(c, v0, ld32((reg(c, gp) - 28968u)));
                li(c, v0, ld32((reg(c, v0) + 132u)));
                li(c, v0, ld32((reg(c, v0))));
                li(c, a0, ld32((reg(c, v0) + 256u)));
                li(c, t9, ld32((reg(c, a0) + 16u)));
                li(c, t9, ld32((reg(c, t9) + 28u)));
                c.budget -= 8;
                li(c, a1, 0u + 1u); VCALL(0x002852D4u);
                li(c, v1, ld32((reg(c, gp) - 28968u)));
                c.r[v0].sd[0] = sx(0x3F800000u);
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                st32((reg(c, v1) + 104u), 0u);
                st32((reg(c, v1) + 100u), 0u);
                st8((reg(c, v1) + 96u), static_cast<std::uint8_t>(0u));
                c.budget -= 8;
                st32((reg(c, v1) + 84u), reg(c, v0)); CALL(0x002B0C20u, 0x002852F4u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x0028A690u, 0x002852FCu);
                st32((reg(c, v0) + 40u), 0u);
                c.r[v1].sd[0] = sx(0x3F800000u);
                st32((reg(c, v0) + 36u), 0u);
                st8((reg(c, v0) + 32u), static_cast<std::uint8_t>(0u));
                st32((reg(c, v0) + 20u), reg(c, v1));
                li(c, v1, ld32((reg(c, gp) - 28968u)));
                c.budget -= 8;
                st8((reg(c, v1) + combate::control_bloqueado), static_cast<std::uint8_t>(0u));
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00285238u | kUnwind; return true; }
            }
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 80u));
        } else {
            li(c, a0, ld32((reg(c, gp) - 28968u)));
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.r[v0].d[0] = 0ull | 65535ull;
            st32((reg(c, a0) + 104u), 0u);
            st32((reg(c, a0) + 100u), 0u);
            st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
            st32((reg(c, a0) + 84u), reg(c, v1));
            st16((reg(c, s3) + 228u), static_cast<std::uint16_t>(0u));
            st16((reg(c, s3) + 64u), static_cast<std::uint16_t>(reg(c, v0)));
            li(c, v0, ld32((reg(c, gp) - 28968u)));
            li(c, v0, ld32((reg(c, v0) + 132u)));
            li(c, v0, ld32((reg(c, v0))));
            li(c, a0, ld32((reg(c, v0) + 256u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 17;
            li(c, a1, 0u + 1u); VCALL(0x00285284u);
            st8((reg(c, s3) + 288u), static_cast<std::uint8_t>(0u));
            li(c, v1, 0u + 1u);
            st8((reg(c, s3) + 136u), static_cast<std::uint8_t>(reg(c, v1)));
            st32((reg(c, s3)), 0u);
            st32((reg(c, s3) + 4u), 0u);
            c.budget -= 7;
            st32((reg(c, s3) + 8u), 0u);
            c.r[ra].d[0] = ld64((sp0 + 80u));
            c.budget -= 1;
        }
    }
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 464u);  c.pc = to; return true; }
}

// FUN_00285340: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_start_gauge_full_00285340(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    li(c, a2, 0u + 8u);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    c.r[v1].d[0] = ld16((reg(c, a0) + camara_pelea::modo));
    c.budget -= 9;
    { const bool t = c.r[v1].d[0] != c.r[a2].d[0]; c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
        if (t) {
            li(c, a0, ld32((reg(c, gp) - 28968u)));
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.r[v0].d[0] = 0ull | 65535ull;
            st32((reg(c, a0) + 104u), 0u);
            st32((reg(c, a0) + 100u), 0u);
            st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
            st32((reg(c, a0) + 84u), reg(c, v1));
            st16((reg(c, s1) + camara_pelea::modo), static_cast<std::uint16_t>(reg(c, a2)));
            st16((reg(c, s1) + camara_pelea::animacion), static_cast<std::uint16_t>(reg(c, v0)));
            li(c, v0, ld32((reg(c, gp) - 28968u)));
            li(c, v0, ld32((reg(c, v0) + 132u)));
            li(c, v0, ld32((reg(c, v0))));
            li(c, a0, ld32((reg(c, v0) + 256u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 17;
            li(c, a1, 0u + 1u); VCALL(0x00285438u);
            st8((reg(c, s1) + 288u), static_cast<std::uint8_t>(0u));
            li(c, v1, 0u + 1u);
            st8((reg(c, s1) + 136u), static_cast<std::uint8_t>(reg(c, v1)));
            st32((reg(c, s1)), 0u);
            c.budget -= 6;
            st32((reg(c, s1) + 4u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00285364u | kUnwind; return true; }
        }
    }
    st32((reg(c, s1) + camara_pelea::luchador), reg(c, s0));
    li(c, a1, 0u + 1u);
    st32((reg(c, s1) + 68u), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    li(c, t0, ld32((reg(c, gp) - 28968u)));
    st32((sp0 + 64u), 0u);
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    st32((sp0 + 76u), 0u);
    ld128((sp0 + 64u) & ~15u, c.r[a3]);
    li(c, a2, ld32((reg(c, t0) + 128u)));
    st32((sp0 + 48u), 0u);
    st32((sp0 + 52u), 0u);
    st32((sp0 + 56u), 0u);
    st32((sp0 + 60u), 0u);
    ld128((sp0 + 48u) & ~15u, c.r[a0]);
    li(c, a2, ld32((reg(c, a2))));
    st128((reg(c, a2) + 48u) & ~15u, c.r[a3]);
    li(c, a2, ld32((reg(c, t0) + 128u)));
    li(c, a3, ld32((reg(c, a2))));
    ld128((reg(c, a3) + 48u) & ~15u, c.r[a2]);
    st128((reg(c, a3) + 32u) & ~15u, c.r[a2]);
    st32((reg(c, a3)), 0u);
    st128((reg(c, a3) + 16u) & ~15u, c.r[a0]);
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    li(c, a0, ld32((reg(c, a0) + 128u)));
    li(c, a0, ld32((reg(c, a0))));
    st32((reg(c, a0) + 4u), 0u);
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    st8((reg(c, a0) + combate::control_bloqueado), static_cast<std::uint8_t>(reg(c, a1)));
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    st32((reg(c, a0) + 104u), 0u);
    st32((reg(c, a0) + 100u), 0u);
    st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
    c.budget -= 36;
    st32((reg(c, a0) + 84u), reg(c, v1));
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 80u);  c.pc = to; return true; }
}

// FUN_00285470: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 145500, 145530, 1474E0, 15A280, 15F010, 1FD0B0, 285F60, 285FA0, 286760, 288BA0, 2B0C30, 3239D0, 323B10; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_mode_06_bba_00285470(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1056u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, v0, ld32((reg(c, a0) + 8u)));
    c.budget -= 12;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            st32((reg(c, s3) + 128u), 0u);
            st32((reg(c, s3) + 132u), 0u);
            c.budget -= 4;
            li(c, a0, ld32((reg(c, s3) + 8u))); CALL(0x002B0C30u, 0x002854B0u);
            c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            { const bool t = c.r[s2].d[0] == 0ull;  if (t) { goto L_00285578; } }
            c.r[v1].d[0] = ld16((reg(c, gp) - 30664u));
            c.r[v0].d[0] = ld16((reg(c, s2) + 16818u));
            c.budget -= 4;
            { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00285578; } }
            li(c, a1, ld32((reg(c, s3) + 8u)));
            c.budget -= 3;
            c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00288BA0u, 0x002854D8u);
            li(c, v0, ld32((reg(c, gp) - 28968u)));
            li(c, v0, ld32((reg(c, v0) + 132u)));
            li(c, v0, ld32((reg(c, v0))));
            li(c, a0, ld32((reg(c, v0) + 256u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 8;
            li(c, a1, 0u + 1u); VCALL(0x002854F8u);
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
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
        }
    }
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[v0].d[0] = 0ull | 65535ull;
    st32((reg(c, a0) + 104u), 0u);
    st32((reg(c, a0) + 100u), 0u);
    st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 84u), reg(c, v1));
    st16((reg(c, s3) + 228u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s3) + 64u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, v0, ld32((reg(c, v0) + 132u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 17;
    li(c, a1, 0u + 1u); VCALL(0x00285544u);
    st8((reg(c, s3) + 288u), static_cast<std::uint8_t>(0u));
    li(c, v1, 0u + 1u);
    st8((reg(c, s3) + 136u), static_cast<std::uint8_t>(reg(c, v1)));
    st32((reg(c, s3)), 0u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((reg(c, s3) + 4u), 0u);
    st32((reg(c, s3) + 8u), 0u);
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    st32((reg(c, a0) + 104u), 0u);
    st32((reg(c, a0) + 100u), 0u);
    st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
    c.budget -= 13;
    st32((reg(c, a0) + 84u), reg(c, v1));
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
L_00285578:;
    li(c, a2, ld32((reg(c, gp) - 28968u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 816u), 0u);
    c.f[1] = reg(c, v1);
    st32((sp0 + 820u), 0u);
    c.f[0] = 0u;
    st32((sp0 + 824u), 0u);
    st32((sp0 + 828u), 0u);
    ld128((sp0 + 816u) & ~15u, c.r[a1]);
    li(c, a0, ld32((reg(c, a2) + 128u)));
    st32((sp0 + 800u), 0u);
    st32((sp0 + 804u), 0u);
    st32((sp0 + 808u), 0u);
    st32((sp0 + 812u), 0u);
    ld128((sp0 + 800u) & ~15u, c.r[v0]);
    li(c, a0, ld32((reg(c, a0))));
    st128((reg(c, a0) + 48u) & ~15u, c.r[a1]);
    li(c, a0, ld32((reg(c, a2) + 128u)));
    li(c, a1, ld32((reg(c, a0))));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[a0]);
    st128((reg(c, a1) + 32u) & ~15u, c.r[a0]);
    st32((reg(c, a1)), 0u);
    st128((reg(c, a1) + 16u) & ~15u, c.r[v0]);
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, v0, ld32((reg(c, v0) + 128u)));
    li(c, v0, ld32((reg(c, v0))));
    st32((reg(c, v0) + 4u), 0u);
    li(c, v0, ld32((reg(c, s3) + 8u)));
    st32((reg(c, v0) + 40u), 0u);
    st32((reg(c, v0) + 36u), 0u);
    st8((reg(c, v0) + 32u), static_cast<std::uint8_t>(0u));
    st32((reg(c, v0) + 20u), reg(c, v1));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    st32((reg(c, v0) + 104u), 0u);
    st32((reg(c, v0) + 100u), 0u);
    st8((reg(c, v0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, v0) + 84u), reg(c, v1));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    st32((reg(c, v0) + 316u), 0u);
    st32((reg(c, v0) + 312u), 0u);
    st8((reg(c, v0) + 308u), static_cast<std::uint8_t>(0u));
    st32((reg(c, v0) + 296u), reg(c, v1));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    st32((reg(c, v0) + 448u), 0u);
    st32((reg(c, v0) + 444u), 0u);
    st8((reg(c, v0) + 440u), static_cast<std::uint8_t>(0u));
    st32((reg(c, v0) + 428u), reg(c, v1));
    st32((sp0 + 1052u), reg(c, v1));
    st32((sp0 + 1040u), 0u);
    st32((sp0 + 1044u), 0u);
    st32((sp0 + 1048u), 0u);
    li(c, v0, ld32((reg(c, s3) + 8u)));
    li(c, a1, ld32((reg(c, v0) + 80u)));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[v1]);
    li(c, v0, ld32((reg(c, v0) + 96u)));
    c.budget -= 57;
    { const bool t = c.r[v0].d[0] == 0ull; st128((sp0 + 1024u) & ~15u, c.r[v1]);
        if (t) {
            c.budget -= 2;
            li(c, a0, sp0 + 416u); CALL(0x00137CA0u, 0x00285CE0u);
            c.budget -= 2;
            li(c, a0, sp0 + 416u); CALL(0x00145530u, 0x00285CE8u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x00285CF0u);
            li(c, a0, sp0 + 608u);
            c.budget -= 3;
            li(c, a1, sp0 + 416u); CALL(0x00137CA0u, 0x00285CFCu);
            c.r[v0].sd[0] = sx(0x41F00000u);
            li(c, a0, sp0 + 688u);
            st32((sp0 + 680u), reg(c, v0));
            li(c, a1, sp0 + 672u);
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, a2, sp0 + 608u);
            st32((sp0 + 684u), reg(c, v0));
            st32((sp0 + 672u), 0u);
            c.budget -= 10;
            st32((sp0 + 676u), 0u); CALL(0x003239D0u, 0x00285D24u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 704u), 0u);
            st32((sp0 + 716u), reg(c, v1));
            c.f[5] = ld32((sp0 + 1024u));
            st32((sp0 + 732u), reg(c, v1));
            c.f[3] = ld32((sp0 + 1028u));
            ld128((sp0 + 688u) & ~15u, c.r[v1]);
            c.f[1] = ld32((sp0 + 1032u));
            st32((sp0 + 708u), 0u);
            st32((sp0 + 712u), 0u);
            st128((sp0 + 704u) & ~15u, c.r[v1]);
            c.f[4] = ld32((sp0 + 704u));
            c.f[2] = ld32((sp0 + 708u));
            c.f[0] = ld32((sp0 + 712u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 720u), c.f[4]);
            st32((sp0 + 724u), c.f[2]);
            st32((sp0 + 728u), c.f[0]);
            ld128((sp0 + 720u) & ~15u, c.r[v1]);
            c.budget -= 23;
            st128((sp0 + 1040u) & ~15u, c.r[v1]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00285720u | kUnwind; return true; }
        } else {
            li(c, v1, ld32((reg(c, v0) + 80u)));
            li(c, s1, sp0 + 1028u);
            st32((sp0 + 1008u), c.f[0]);
            li(c, s0, sp0 + 1032u);
            st32((sp0 + 1012u), c.f[0]);
            li(c, a0, sp0 + 752u);
            st32((sp0 + 1016u), c.f[0]);
            li(c, a1, sp0 + 736u);
            st32((sp0 + 1020u), c.f[1]);
            c.f[2] = ld32((reg(c, s1)));
            c.r[v0].sd[0] = sx(0x3F000000u);
            c.f[12] = reg(c, v0);
            c.f[0] = ld32((reg(c, s0)));
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
            c.f[4] = ld32((sp0 + 1024u));
            st128((sp0 + 1008u) & ~15u, c.r[v0]);
            st32((sp0 + 748u), c.f[1]);
            c.f[5] = ld32((sp0 + 1008u));
            c.f[3] = ld32((sp0 + 1012u));
            c.f[1] = ld32((sp0 + 1016u));
            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 736u), c.f[4]);
            st32((sp0 + 740u), c.f[2]);
            c.budget -= 27;
            st32((sp0 + 744u), c.f[0]); CALL(0x00323B10u, 0x002856C8u);
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 768u), 0u);
            st32((sp0 + 780u), reg(c, v1));
            c.f[3] = ld32((reg(c, s1)));
            st32((sp0 + 796u), reg(c, v1));
            c.f[1] = ld32((reg(c, s0)));
            ld128((sp0 + 752u) & ~15u, c.r[v1]);
            c.f[5] = ld32((sp0 + 1024u));
            st32((sp0 + 772u), 0u);
            st32((sp0 + 776u), 0u);
            st128((sp0 + 768u) & ~15u, c.r[v1]);
            c.f[4] = ld32((sp0 + 768u));
            c.f[2] = ld32((sp0 + 772u));
            c.f[0] = ld32((sp0 + 776u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 784u), c.f[4]);
            st32((sp0 + 788u), c.f[2]);
            st32((sp0 + 792u), c.f[0]);
            ld128((sp0 + 784u) & ~15u, c.r[v1]);
            st128((sp0 + 1040u) & ~15u, c.r[v1]);
            c.budget -= 22;
        }
    }
    c.r[a0].d[0] = ld16((reg(c, s3) + 12u));
    li(c, v1, 0u + 4u);
    c.budget -= 4;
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
                    if (c.r[a0].d[0] != 0ull) {
                        c.budget -= 2;
                        c.budget -= 2;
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
                        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
                    }
                    li(c, v0, ld32((reg(c, s3) + 8u)));
                    li(c, a0, sp0 + 352u);
                    li(c, s0, ld32((reg(c, v0) + 80u)));
                    c.budget -= 5;
                    c.r[a1].d[0] = c.r[s0].d[0] + 0ull; CALL(0x00137CA0u, 0x00285778u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 352u); CALL(0x00145530u, 0x00285780u);
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x00285788u);
                    li(c, a0, sp0 + 944u);
                    c.budget -= 3;
                    li(c, a1, sp0 + 352u); CALL(0x00137CA0u, 0x00285794u);
                    ld128((reg(c, s0) + 48u) & ~15u, c.r[a3]);
                    c.r[t0].sd[0] = sx(0x3F800000u);
                    c.r[v1].sd[0] = sx(0xC1F00000u);
                    c.r[v0].sd[0] = sx(0xC1100000u);
                    li(c, a0, sp0 + 576u);
                    li(c, a1, sp0 + 560u);
                    li(c, a2, sp0 + 944u);
                    st128((sp0 + 928u) & ~15u, c.r[a3]);
                    st32((sp0 + 560u), reg(c, v1));
                    st32((sp0 + 564u), reg(c, v0));
                    st32((sp0 + 572u), reg(c, t0));
                    c.budget -= 13;
                    st32((sp0 + 568u), 0u); CALL(0x003239D0u, 0x002857C8u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    li(c, s1, sp0 + 932u);
                    st32((sp0 + 604u), reg(c, v0));
                    li(c, s0, sp0 + 936u);
                    st32((sp0 + 924u), reg(c, v0));
                    c.f[3] = ld32((reg(c, s1)));
                    st32((sp0 + 524u), reg(c, v0));
                    c.f[1] = ld32((reg(c, s0)));
                    c.r[v0].sd[0] = sx(0x41F00000u);
                    st32((sp0 + 592u), 0u);
                    st32((sp0 + 512u), reg(c, v0));
                    c.f[5] = ld32((sp0 + 928u));
                    c.r[v0].sd[0] = sx(0xC1100000u);
                    st32((sp0 + 596u), 0u);
                    st32((sp0 + 516u), reg(c, v0));
                    li(c, a0, sp0 + 528u);
                    ld128((sp0 + 576u) & ~15u, c.r[v0]);
                    li(c, a1, sp0 + 512u);
                    st32((sp0 + 600u), 0u);
                    li(c, a2, sp0 + 944u);
                    st32((sp0 + 520u), 0u);
                    st128((sp0 + 592u) & ~15u, c.r[v0]);
                    c.f[4] = ld32((sp0 + 592u));
                    c.f[2] = ld32((sp0 + 596u));
                    c.f[0] = ld32((sp0 + 600u));
                    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                    st32((sp0 + 912u), c.f[4]);
                    st32((sp0 + 916u), c.f[2]);
                    c.budget -= 32;
                    st32((sp0 + 920u), c.f[0]); CALL(0x003239D0u, 0x00285848u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((sp0 + 544u), 0u);
                    st32((sp0 + 556u), reg(c, v0));
                    c.f[4] = ld32((reg(c, s3) + 244u));
                    st32((sp0 + 908u), reg(c, v0));
                    c.f[1] = ld32((sp0 + 916u));
                    st32((sp0 + 508u), reg(c, v0));
                    c.f[3] = ld32((reg(c, s3) + 240u));
                    st32((sp0 + 492u), reg(c, v0));
                    c.f[2] = ld32((sp0 + 912u));
                    ld128((sp0 + 528u) & ~15u, c.r[v0]);
                    c.f[9] = ld32((reg(c, s1)));
                    st32((sp0 + 548u), 0u);
                    c.f[7] = ld32((reg(c, s0)));
                    st32((sp0 + 552u), 0u);
                    c.f[5] = ld32((reg(c, s3) + 248u));
                    c.f[1] = fp::ee::sub(c.fcr31, c.f[4], c.f[1]);
                    st128((sp0 + 544u) & ~15u, c.r[v0]);
                    c.f[8] = ld32((sp0 + 548u));
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                    c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
                    st32((sp0 + 500u), c.f[1]);
                    c.f[1] = fp::ee::add(c.fcr31, c.f[9], c.f[8]);
                    c.f[6] = ld32((sp0 + 552u));
                    c.f[11] = ld32((sp0 + 928u));
                    c.f[10] = ld32((sp0 + 544u));
                    c.f[0] = ld32((sp0 + 920u));
                    st32((sp0 + 496u), c.f[2]);
                    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[2]);
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[4], c.f[1]);
                    c.f[10] = fp::ee::add(c.fcr31, c.f[11], c.f[10]);
                    st32((sp0 + 900u), c.f[1]);
                    c.f[6] = fp::ee::add(c.fcr31, c.f[7], c.f[6]);
                    c.f[1] = fp::ee::sub(c.fcr31, c.f[5], c.f[0]);
                    c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[10]);
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[5], c.f[6]);
                    st32((sp0 + 504u), c.f[1]);
                    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
                    c.facc = fp::ee::mul(c.fcr31, c.f[2], c.f[2]);
                    st32((sp0 + 488u), c.f[0]);
                    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[3]);
                    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
                    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                    st32((sp0 + 896u), c.f[10]);
                    st32((sp0 + 904u), c.f[6]);
                    st32((sp0 + 480u), c.f[3]);
                    c.budget -= 48;
                    { const bool t = !(c.fcr31 & kFpuCondition); st32((sp0 + 484u), c.f[2]);
                        if (!t) {
                            ld128((sp0 + 912u) & ~15u, c.r[v0]);
                            c.budget -= 3;
                            st128((sp0 + 880u) & ~15u, c.r[v0]);
                        } else {
                            ld128((sp0 + 896u) & ~15u, c.r[v0]);
                            st128((sp0 + 880u) & ~15u, c.r[v0]);
                            c.budget -= 2;
                        }
                    }
                    c.f[2] = ld32((sp0 + 880u));
                    c.f[1] = ld32((sp0 + 884u));
                    c.f[0] = ld32((sp0 + 888u));
                    st32((reg(c, s3) + 40u), c.f[2]);
                    st32((reg(c, s3) + 44u), c.f[1]);
                    st32((reg(c, s3) + 48u), c.f[0]);
                    li(c, v0, ld32((reg(c, gp) - 28968u)));
                    c.f[12] = ld32((reg(c, gp) - 30660u));
                    li(c, s0, ld32((reg(c, v0) + 132u)));
                    li(c, v0, ld32((reg(c, s0) + 8u)));
                    c.budget -= 12;
                    li(c, a0, reg(c, v0) + 192u); CALL(0x0015F010u, 0x0028594Cu);
                    li(c, a0, ld32((reg(c, s0) + 8u)));
                    li(c, t9, ld32((reg(c, a0) + 8u)));
                    li(c, t9, ld32((reg(c, t9) + 36u)));
                    c.budget -= 5;
                    VCALL(0x00285960u);
                    li(c, v0, ld32((reg(c, s0))));
                    li(c, a0, ld32((reg(c, v0) + 256u)));
                    li(c, t9, ld32((reg(c, a0) + 16u)));
                    li(c, t9, ld32((reg(c, t9) + 28u)));
                    c.budget -= 6;
                    c.r[a1].d[0] = 0ull + 0ull; VCALL(0x00285978u);
                    c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
                    c.budget -= 3;
                    li(c, a1, reg(c, gp) - 30760u); CALL(0x0015A280u, 0x00285984u);
                    st32((reg(c, s3) + 68u), 0u);
                    c.r[v1].d[0] = ld16((reg(c, s3) + 12u));
                    li(c, v1, reg(c, v1) + 1u);
                    st16((reg(c, s3) + 12u), static_cast<std::uint16_t>(reg(c, v1)));
                    c.budget -= 4;
                }
                c.r[v1].sd[0] = sx(0x00510000u);
                c.r[a0].sd[0] = sx(0x3F000000u);
                c.f[0] = ld32((reg(c, v1) + 5904u));
                li(c, t1, ld32((reg(c, gp) - 28968u)));
                c.f[4] = reg(c, a0);
                c.r[t0].sd[0] = sx(0x3F800000u);
                c.r[a2].sd[0] = sx(0x447A0000u);
                li(c, a1, sp0 + 868u);
                c.r[a0].sd[0] = sx(0xC1200000u);
                c.f[1] = reg(c, a0);
                c.f[2] = 0u;
                st32((reg(c, t1) + 104u), 0u);
                c.r[v1].sd[0] = sx(0x3A030000u);
                st32((reg(c, t1) + 100u), 0u);
                c.f[20] = fp::ee::mul(c.fcr31, c.f[4], c.f[0]);
                c.r[a3].d[0] = c.r[v1].d[0] | 4719ull;
                st8((reg(c, t1) + 96u), static_cast<std::uint8_t>(0u));
                st32((reg(c, t1) + 84u), reg(c, a3));
                c.r[v1].sd[0] = sx(0x3ECC0000u);
                st32((reg(c, s2) + 40u), 0u);
                c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
                st32((reg(c, s2) + 36u), 0u);
                c.f[0] = reg(c, v1);
                st8((reg(c, s2) + 32u), static_cast<std::uint8_t>(0u));
                st32((reg(c, s2) + 20u), reg(c, a2));
                c.f[3] = reg(c, t0);
                li(c, v1, ld32((reg(c, s3) + 8u)));
                c.f[21] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
                fpu_compare(c, fp::key(c.f[21]) <= fp::key(c.f[2]));
                li(c, v1, ld32((reg(c, v1) + 80u)));
                st32((sp0 + 864u), 0u);
                st32((reg(c, a1)), 0u);
                st32((sp0 + 872u), 0u);
                st32((sp0 + 876u), reg(c, t0));
                ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
                st128((sp0 + 864u) & ~15u, c.r[v1]);
                c.f[0] = ld32((reg(c, a1)));
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                st32((reg(c, a1)), c.f[0]);
                c.f[2] = ld32((reg(c, s3) + 48u));
                c.f[1] = ld32((reg(c, s3) + 44u));
                c.f[0] = ld32((reg(c, s3) + 40u));
                st32((sp0 + 848u), c.f[0]);
                st32((sp0 + 860u), reg(c, t0));
                st32((sp0 + 852u), c.f[1]);
                c.budget -= 47;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((sp0 + 856u), c.f[2]);  if (t) { goto L_00285D8C; } }
                fpu_compare(c, fp::key(c.f[21]) < fp::key(c.f[3]));
                c.budget -= 3;
                { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00285D80; } }
                li(c, a0, sp0 + 336u);
                li(c, a1, sp0 + 848u);
                c.budget -= 4;
                li(c, a2, reg(c, s3) + 240u); CALL(0x00285FA0u, 0x00285A6Cu);
                li(c, a0, sp0 + 304u);
                li(c, a1, sp0 + 336u);
                c.budget -= 4;
                c.f[12] = c.f[21]; CALL(0x00323B10u, 0x00285A7Cu);
                li(c, a0, sp0 + 320u);
                c.budget -= 3;
                li(c, a1, sp0 + 304u); CALL(0x001FD0B0u, 0x00285A88u);
                li(c, a0, sp0 + 288u);
                li(c, a1, reg(c, s3) + 240u);
                c.budget -= 4;
                li(c, a2, sp0 + 320u); CALL(0x00285F60u, 0x00285A98u);
                li(c, a0, reg(c, s3) + 240u);
                c.budget -= 3;
                li(c, a1, sp0 + 288u); CALL(0x001474E0u, 0x00285AA4u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { goto L_00285D8C; } }
            }
            c.r[v0].sd[0] = sx(0x00510000u);
            c.r[a3].sd[0] = sx(0x3F800000u);
            c.f[4] = ld32((reg(c, v0) + 5904u));
            li(c, t0, ld32((reg(c, gp) - 28968u)));
            c.r[v1].sd[0] = sx(0xC1200000u);
            c.r[a1].sd[0] = sx(0x447A0000u);
            li(c, a0, sp0 + 836u);
            c.f[1] = reg(c, v1);
            c.f[3] = 0u;
            c.f[2] = reg(c, a3);
            st32((reg(c, t0) + 104u), 0u);
            c.r[v0].sd[0] = sx(0x3A830000u);
            st32((reg(c, t0) + 100u), 0u);
            c.r[a2].d[0] = c.r[v0].d[0] | 4719ull;
            st8((reg(c, t0) + 96u), static_cast<std::uint8_t>(0u));
            c.r[v0].sd[0] = sx(0x3ECC0000u);
            st32((reg(c, t0) + 84u), reg(c, a2));
            c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
            st32((reg(c, s2) + 40u), 0u);
            c.f[0] = reg(c, v0);
            st32((reg(c, s2) + 36u), 0u);
            st8((reg(c, s2) + 32u), static_cast<std::uint8_t>(0u));
            c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[4]);
            st32((reg(c, s2) + 20u), reg(c, a1));
            li(c, v0, ld32((reg(c, s3) + 8u)));
            fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[3]));
            li(c, v0, ld32((reg(c, v0) + 80u)));
            st32((sp0 + 844u), reg(c, a3));
            st32((sp0 + 832u), 0u);
            st32((reg(c, a0)), 0u);
            st32((sp0 + 840u), 0u);
            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
            st128((sp0 + 832u) & ~15u, c.r[v0]);
            c.f[0] = ld32((reg(c, a0)));
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 37;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, a0)), c.f[0]);  if (t) { goto L_00285E70; } }
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[2]));
            c.budget -= 3;
            { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00285E64; } }
            li(c, a0, sp0 + 208u);
            li(c, a1, sp0 + 832u);
            c.budget -= 4;
            li(c, a2, reg(c, s3) + 256u); CALL(0x00285FA0u, 0x00285B5Cu);
            c.f[12] = c.f[20];
            li(c, a0, sp0 + 176u);
            c.budget -= 4;
            li(c, a1, sp0 + 208u); CALL(0x00323B10u, 0x00285B6Cu);
            li(c, a0, sp0 + 192u);
            c.budget -= 3;
            li(c, a1, sp0 + 176u); CALL(0x001FD0B0u, 0x00285B78u);
            li(c, a0, sp0 + 160u);
            li(c, a1, reg(c, s3) + 256u);
            c.budget -= 4;
            li(c, a2, sp0 + 192u); CALL(0x00285F60u, 0x00285B88u);
            li(c, a0, reg(c, s3) + 256u);
            c.budget -= 3;
            li(c, a1, sp0 + 160u); CALL(0x001474E0u, 0x00285B94u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; li(c, a0, ld32((reg(c, s3) + 8u)));  if (t) { goto L_00285E74; } }
        }
        c.r[v1].sd[0] = sx(0x00470000u);
        c.r[v1].d[0] = ld16((reg(c, v1) + 328u));
        c.budget -= 4;
        if (c.r[v1].sd[0] >= 0) {
            c.f[0] = reg(c, v1);
            c.budget -= 3;
            c.f[22] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, a0, reg(c, v1) >> 1);
            c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
            c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
            c.f[0] = reg(c, a0);
            c.f[22] = fp::cvt_s_w(c.f[0]);
            c.f[22] = fp::ee::add(c.fcr31, c.f[22], c.f[22]);
            c.budget -= 7;
        }
        c.r[v1].sd[0] = sx(0x00510000u);
        li(c, a2, ld32((reg(c, gp) - 28968u)));
        c.f[20] = ld32((reg(c, v1) + 5904u));
        c.r[a0].sd[0] = sx(0x447A0000u);
        c.f[2] = 0u;
        c.r[v1].sd[0] = sx(0x3F800000u);
        st32((reg(c, a2) + 104u), 0u);
        c.f[1] = reg(c, v1);
        st32((reg(c, a2) + 100u), 0u);
        st8((reg(c, a2) + 96u), static_cast<std::uint8_t>(0u));
        c.r[v1].sd[0] = sx(0x3A830000u);
        c.r[a1].d[0] = c.r[v1].d[0] | 4719ull;
        c.r[v1].sd[0] = sx(0x3E4C0000u);
        st32((reg(c, a2) + 84u), reg(c, a1));
        c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
        st32((reg(c, s2) + 40u), 0u);
        c.f[0] = reg(c, v1);
        st32((reg(c, s2) + 36u), 0u);
        st8((reg(c, s2) + 32u), static_cast<std::uint8_t>(0u));
        c.f[21] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
        fpu_compare(c, fp::key(c.f[21]) <= fp::key(c.f[2]));
        c.budget -= 23;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s2) + 20u), reg(c, a0));  if (t) { goto L_00285EB8; } }
        fpu_compare(c, fp::key(c.f[21]) < fp::key(c.f[1]));
        c.budget -= 3;
        { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00285EAC; } }
        li(c, a0, sp0 + 144u);
        li(c, a1, sp0 + 1040u);
        c.budget -= 4;
        li(c, a2, reg(c, s3) + 256u); CALL(0x00285FA0u, 0x00285C4Cu);
        c.f[12] = c.f[21];
        li(c, a0, sp0 + 112u);
        c.budget -= 4;
        li(c, a1, sp0 + 144u); CALL(0x00323B10u, 0x00285C5Cu);
        li(c, a0, sp0 + 128u);
        c.budget -= 3;
        li(c, a1, sp0 + 112u); CALL(0x001FD0B0u, 0x00285C68u);
        li(c, a0, sp0 + 96u);
        li(c, a1, reg(c, s3) + 256u);
        c.budget -= 4;
        li(c, a2, sp0 + 128u); CALL(0x00285F60u, 0x00285C78u);
        li(c, a0, reg(c, s3) + 256u);
        c.budget -= 3;
        li(c, a1, sp0 + 96u); CALL(0x001474E0u, 0x00285C84u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.f[0] = ld32((reg(c, s3) + 68u));  if (t) { goto L_00285EBC; } }
    }
    c.r[v1].sd[0] = sx(0x00510000u);
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    c.f[20] = ld32((reg(c, v1) + 5904u));
    c.r[v1].d[0] = ld8((reg(c, a0) + combate::sin_entrada));
    c.budget -= 6;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(0x3DCC0000u);
        c.r[a0].d[0] = c.r[s3].d[0] + 0ull;
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
        c.budget -= 8;
        c.f[13] = c.f[12]; CALL(0x00286760u, 0x00285F28u);
        c.budget -= 2;
        c.f[1] = ld32((reg(c, s3) + 68u));
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00285CA8u | kUnwind; return true; }
    } else {
        c.f[1] = ld32((reg(c, s3) + 68u));
        c.budget -= 1;
    }
    c.r[v1].sd[0] = sx(0x41F00000u);
    c.f[0] = reg(c, v1);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s3) + 68u), c.f[1]);
        if (t) {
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
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
        }
    }
    li(c, a1, ld32((reg(c, s3) + 8u)));
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x00288BA0u, 0x00285CD0u);
    c.budget -= 2;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
L_00285D80:;
    li(c, a0, reg(c, s3) + 240u);
    c.budget -= 3;
    li(c, a1, sp0 + 848u); CALL(0x001474E0u, 0x00285D8Cu);
L_00285D8C:;
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[21]) <= fp::key(c.f[0]));
    c.budget -= 5;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[21]) < fp::key(c.f[0]));
        c.budget -= 6;
        if (!(!(c.fcr31 & kFpuCondition))) {
            li(c, a0, sp0 + 272u);
            li(c, a1, sp0 + 864u);
            c.budget -= 4;
            li(c, a2, reg(c, s3) + 256u); CALL(0x00285FA0u, 0x00285DC8u);
            c.f[12] = c.f[21];
            li(c, a0, sp0 + 240u);
            c.budget -= 4;
            li(c, a1, sp0 + 272u); CALL(0x00323B10u, 0x00285DD8u);
            li(c, a0, sp0 + 256u);
            c.budget -= 3;
            li(c, a1, sp0 + 240u); CALL(0x001FD0B0u, 0x00285DE4u);
            li(c, a0, sp0 + 224u);
            li(c, a1, reg(c, s3) + 256u);
            c.budget -= 4;
            li(c, a2, sp0 + 256u); CALL(0x00285F60u, 0x00285DF4u);
            li(c, a0, reg(c, s3) + 256u);
            c.budget -= 3;
            li(c, a1, sp0 + 224u); CALL(0x001474E0u, 0x00285E00u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.f[1] = ld32((reg(c, s3) + 68u));  if (t) { goto L_00285E18; } }
        }
        li(c, a0, reg(c, s3) + 256u);
        c.budget -= 3;
        li(c, a1, sp0 + 864u); CALL(0x001474E0u, 0x00285E14u);
    }
    c.f[1] = ld32((reg(c, s3) + 68u));
    c.budget -= 1;
L_00285E18:;
    c.r[v1].sd[0] = sx(0x41700000u);
    c.f[0] = reg(c, v1);
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s3) + 68u), c.f[1]);
        if (t) {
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
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
        }
    }
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, v0, ld32((reg(c, v0) + 132u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 8;
    li(c, a1, 0u + 1u); VCALL(0x00285E54u);
    c.r[v1].d[0] = ld16((reg(c, s3) + 12u));
    li(c, v1, reg(c, v1) + 1u);
    c.budget -= 4;
    st16((reg(c, s3) + 12u), static_cast<std::uint16_t>(reg(c, v1)));
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00285CD0u | kUnwind; return true; }
    c.budget -= 2;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
L_00285E64:;
    li(c, a0, reg(c, s3) + 256u);
    c.budget -= 3;
    li(c, a1, sp0 + 832u); CALL(0x001474E0u, 0x00285E70u);
L_00285E70:;
    li(c, a0, ld32((reg(c, s3) + 8u)));
    c.budget -= 1;
L_00285E74:;
    c.budget -= 2;
    CALL(0x002B0C30u, 0x00285E7Cu);
    c.f[1] = ld32((reg(c, v0) + 16868u));
    c.r[v1].sd[0] = sx(0x42080000u);
    c.f[0] = reg(c, v1);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    if ((c.fcr31 & kFpuCondition) != 0) {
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
        { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
    }
    c.r[v1].d[0] = ld16((reg(c, s3) + 12u));
    li(c, v1, reg(c, v1) + 1u);
    st16((reg(c, s3) + 12u), static_cast<std::uint16_t>(reg(c, v1)));
    c.budget -= 5;
    st32((reg(c, s3) + 68u), 0u);
    if (c.budget < 0 && preempt(c)) { c.pc = 0x00285CD0u | kUnwind; return true; }
    c.budget -= 2;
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
L_00285EAC:;
    li(c, a0, reg(c, s3) + 256u);
    c.budget -= 3;
    li(c, a1, sp0 + 1040u); CALL(0x001474E0u, 0x00285EB8u);
L_00285EB8:;
    c.f[0] = ld32((reg(c, s3) + 68u));
    c.budget -= 1;
L_00285EBC:;
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[22]));
    c.budget -= 4;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s3) + 68u), c.f[0]);
        if (!t) {
            c.r[a0].d[0] = ld16((reg(c, s3) + 12u));
            c.r[v1].sd[0] = sx(0x3F800000u);
            li(c, a0, reg(c, a0) + 1u);
            st16((reg(c, s3) + 12u), static_cast<std::uint16_t>(reg(c, a0)));
            st32((reg(c, s3) + 68u), 0u);
            li(c, a0, ld32((reg(c, gp) - 28968u)));
            st32((reg(c, a0) + 104u), 0u);
            st32((reg(c, a0) + 100u), 0u);
            st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
            st32((reg(c, a0) + 84u), reg(c, v1));
            st32((reg(c, s2) + 40u), 0u);
            st32((reg(c, s2) + 36u), 0u);
            st8((reg(c, s2) + 32u), static_cast<std::uint8_t>(0u));
            c.budget -= 15;
            st32((reg(c, s2) + 20u), reg(c, v1));
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00285CD0u | kUnwind; return true; }
            c.budget -= 2;
        }
    }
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1056u);  c.pc = to; return true; }
}

// FUN_002860B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D2A0, 137CA0, 137D00, 137DB0, 1474E0, 1FD0B0, 285F60, 285FA0, 288BA0, 3239D0, 323B10; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_mode_05_002860B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 448u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    c.f[6] = 0u;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    st32((reg(c, a0) + 128u), 0u);
    st32((reg(c, a0) + 132u), 0u);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.f[0] = ld32((reg(c, v1) + 100u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[6]));
    c.budget -= 13;
    { const bool t = !(c.fcr31 & kFpuCondition); c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.f[1] = ld32((reg(c, s1) + 232u));
            c.f[0] = ld32((reg(c, s1) + 16u));
            c.f[1] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32((reg(c, s1) + 16u), c.f[1]);
            c.f[0] = ld32((reg(c, s1) + 12u));
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 8;
            if ((c.fcr31 & kFpuCondition) != 0) {
                c.r[ra].d[0] = ld64((sp0 + 48u));
                c.budget -= 1;
                c.f[20] = ld32((sp0));
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 5;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
            }
            c.budget -= 2;
            li(c, a1, ld32((reg(c, s1) + 8u))); CALL(0x00288BA0u, 0x0028610Cu);
            st32((reg(c, s1) + 16u), 0u);
            c.budget -= 1;
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 48u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 5;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
        }
    }
    c.r[v0].sd[0] = sx(0xC1700000u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[3] = reg(c, v0);
    st32((sp0 + 396u), reg(c, v1));
    st32((sp0 + 384u), c.f[6]);
    li(c, s0, sp0 + 436u);
    c.r[v0].sd[0] = sx(0xC1200000u);
    st32((sp0 + 380u), reg(c, v1));
    c.f[2] = reg(c, v0);
    li(c, a0, reg(c, s1) + 72u);
    st32((sp0 + 388u), c.f[6]);
    c.r[v0].sd[0] = sx(0x3E4C0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[1] = reg(c, v0);
    st32((sp0 + 392u), c.f[6]);
    li(c, v0, ld32((reg(c, s1) + 8u)));
    st32((sp0 + 368u), c.f[6]);
    st32((sp0 + 372u), c.f[6]);
    st32((sp0 + 376u), c.f[6]);
    li(c, a1, ld32((reg(c, v0) + 80u)));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    st128((sp0 + 384u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 384u));
    st32((sp0 + 444u), reg(c, v1));
    c.f[4] = ld32((sp0 + 388u));
    c.f[0] = ld32((sp0 + 392u));
    c.f[5] = fp::ee::add(c.fcr31, c.f[5], c.f[6]);
    c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[6]);
    st32((sp0 + 432u), c.f[5]);
    st32((reg(c, s0)), c.f[3]);
    st32((sp0 + 440u), c.f[0]);
    ld128((reg(c, a1) + 48u) & ~15u, c.r[v0]);
    st128((sp0 + 368u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 368u));
    st32((sp0 + 428u), reg(c, v1));
    c.f[3] = ld32((sp0 + 372u));
    c.f[0] = ld32((sp0 + 376u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[6]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[6]);
    st32((sp0 + 416u), c.f[4]);
    st32((sp0 + 420u), c.f[2]);
    st32((sp0 + 424u), c.f[0]);
    li(c, t9, ld32((reg(c, s1) + 76u)));
    c.f[0] = ld32((reg(c, s1) + 232u));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 49;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x002861DCu);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x00286384u);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00286218u | kUnwind; return true; }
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
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x002863ACu);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00286218u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s1) + 76u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s1) + 72u); VCALL(0x00286228u);
    c.r[v0].sd[0] = sx(0xC2700000u);
    li(c, a0, sp0 + 192u);
    st32((sp0 + 408u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 400u), 0u);
    st32((sp0 + 412u), reg(c, v0));
    c.budget -= 8;
    st32((sp0 + 404u), 0u); CALL(0x00137DB0u, 0x00286248u);
    li(c, a0, sp0 + 192u);
    c.budget -= 3;
    li(c, a1, reg(c, s1) + 72u); CALL(0x00137D00u, 0x00286254u);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 272u); CALL(0x00137CA0u, 0x00286260u);
    li(c, a0, sp0 + 336u);
    li(c, a1, sp0 + 400u);
    c.budget -= 4;
    li(c, a2, sp0 + 272u); CALL(0x003239D0u, 0x00286270u);
    ld128((sp0 + 336u) & ~15u, c.r[a0]);
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.f[6] = ld32((sp0 + 416u));
    st32((sp0 + 268u), reg(c, v1));
    c.f[7] = reg(c, v1);
    c.f[4] = ld32((sp0 + 420u));
    c.r[v1].sd[0] = sx(0x41A00000u);
    c.f[2] = ld32((sp0 + 424u));
    st128((sp0 + 400u) & ~15u, c.r[a0]);
    c.f[0] = reg(c, v1);
    c.f[5] = ld32((sp0 + 400u));
    c.f[3] = ld32((sp0 + 404u));
    c.f[1] = ld32((sp0 + 408u));
    c.f[8] = 0u;
    c.f[5] = fp::ee::add(c.fcr31, c.f[6], c.f[5]);
    c.f[3] = fp::ee::add(c.fcr31, c.f[4], c.f[3]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
    st32((sp0 + 256u), c.f[5]);
    st32((sp0 + 260u), c.f[3]);
    st32((sp0 + 264u), c.f[1]);
    ld128((sp0 + 256u) & ~15u, c.r[v1]);
    st128((sp0 + 432u) & ~15u, c.r[v1]);
    c.f[1] = ld32((reg(c, s0)));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s0)), c.f[0]);
    ld128((sp0 + 432u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + 240u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, gp) - 28968u)));
    c.f[0] = ld32((reg(c, v1) + 100u));
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[8]));
    c.budget -= 32;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[0] = ld32((reg(c, s1) + 232u));
        c.r[v1].sd[0] = sx(0x3DCC0000u);
        c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
        c.f[1] = reg(c, v1);
        c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[8]));
        c.budget -= 9;
        if ((c.fcr31 & kFpuCondition) == 0) {
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[7]));
            c.budget -= 3;
            if (!(!(c.fcr31 & kFpuCondition))) {
                li(c, a0, sp0 + 176u);
                li(c, a1, sp0 + 416u);
                c.budget -= 4;
                li(c, a2, reg(c, s1) + 256u); CALL(0x00285FA0u, 0x00286330u);
                c.f[12] = c.f[20];
                li(c, a0, sp0 + 144u);
                c.budget -= 4;
                li(c, a1, sp0 + 176u); CALL(0x00323B10u, 0x00286340u);
                li(c, a0, sp0 + 160u);
                c.budget -= 3;
                li(c, a1, sp0 + 144u); CALL(0x001FD0B0u, 0x0028634Cu);
                li(c, a0, sp0 + 128u);
                li(c, a1, reg(c, s1) + 256u);
                c.budget -= 4;
                li(c, a2, sp0 + 160u); CALL(0x00285F60u, 0x0028635Cu);
                li(c, a0, reg(c, s1) + 256u);
                c.budget -= 3;
                li(c, a1, sp0 + 128u); CALL(0x001474E0u, 0x00286368u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.f[1] = ld32((reg(c, s1) + 232u));  if (t) { goto L_002863D0; } }
            }
            li(c, a0, reg(c, s1) + 256u);
            c.budget -= 3;
            li(c, a1, sp0 + 416u); CALL(0x001474E0u, 0x002863CCu);
        }
        c.f[1] = ld32((reg(c, s1) + 232u));
        c.budget -= 1;
L_002863D0:;
        c.r[v1].sd[0] = sx(0x3DCC0000u);
        c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
        c.f[2] = reg(c, v1);
        c.f[0] = 0u;
        c.f[20] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 9;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
            c.budget -= 6;
            if (!(!(c.fcr31 & kFpuCondition))) {
                li(c, a0, sp0 + 112u);
                li(c, a1, sp0 + 432u);
                c.budget -= 4;
                li(c, a2, reg(c, s1) + 240u); CALL(0x00285FA0u, 0x0028641Cu);
                c.f[12] = c.f[20];
                li(c, a0, sp0 + 80u);
                c.budget -= 4;
                li(c, a1, sp0 + 112u); CALL(0x00323B10u, 0x0028642Cu);
                li(c, a0, sp0 + 96u);
                c.budget -= 3;
                li(c, a1, sp0 + 80u); CALL(0x001FD0B0u, 0x00286438u);
                li(c, a0, sp0 + 64u);
                li(c, a1, reg(c, s1) + 240u);
                c.budget -= 4;
                li(c, a2, sp0 + 96u); CALL(0x00285F60u, 0x00286448u);
                li(c, a0, reg(c, s1) + 240u);
                c.budget -= 3;
                li(c, a1, sp0 + 64u); CALL(0x001474E0u, 0x00286454u);
                c.budget -= 2;
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00286110u | kUnwind; return true; }
                c.budget -= 2;
                c.r[ra].d[0] = ld64((sp0 + 48u));
                c.f[20] = ld32((sp0));
                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                c.budget -= 5;
                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
            }
            li(c, a0, reg(c, s1) + 240u);
            c.budget -= 3;
            li(c, a1, sp0 + 432u); CALL(0x001474E0u, 0x00286468u);
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00286110u | kUnwind; return true; }
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 48u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 32u) & ~15u, c.r[s1]);
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 5;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 48u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 448u);  c.pc = to; return true; }
}

// ---- bloque 64 ---------------------------------------------------------------------------------------------------------

// FUN_00286490(a0): b = *(a0+8), e = *(b+96); si e == 0, devuelve 0. Con r1 = FUN_002B0C30(b) y r2 = FUN_002B0C30(e): si r1 == 0 o r2 == 0, devuelve 0. Con f = *(a0+4) (float):
// si f > 0 (la comparacion `f <= 0` es falsa): f' = f - *(a0+232); *(a0+4) = f'; si f' < 0, *(a0+4) = 0.0; devuelve 0. Si f <= 0: FUN_00322CE0(sp+176); guarda en sp+240 los 16 bytes de
// *(r2+80)+48 y en sp+256 los de *(r1+80)+48; copia 64 bytes de m = *(*(gp-28968)+124) a sp+176; escribe en la pila (valores finales: sp+144..159 = los 16 bytes de sp+240 salvo +148 = *(gp-30668); sp+160..175 = los 16 bytes de sp+256 salvo +164 = *(gp-30672); las otras
// stores previas a esas zonas quedan sobrescritas); llama FUN_003239D0(sp+96, sp+160, sp+176) y FUN_003239D0(sp+80, sp+144, sp+176); compara el float
// de sp+128 (copia de 16 bytes desde sp+96) con el de sp+112 (copia de 16 bytes desde sp+80; los u32 de sp+112 y sp+124 escritos antes quedan sobrescritos): si sp+128 < sp+112, u16(b+110) = 1, u16(e+110) = 2 y
// u16(a0+56) = 0; si no, u16(e+110) = 1, u16(b+110) = 2 y u16(a0+56) = 1. Si el u16(a0+56) anterior difiere del nuevo, *(a0+4) = 1.0. Devuelve 1. Evidencia: traduccion. Confianza: baja.
bool object_check_pair_and_update_state(Cpu &c, std::uint32_t depth) {
    enter(c, 304, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, s2, ld32(reg(c, a0) + 8u));
    li(c, s1, ld32(reg(c, s2) + 96u));
    c.budget -= 10;
    move(c, s3, a0);
    auto finish = [&]() -> bool {
        restore_ra(c, 64);
        restore(c, s3, 48);
        restore(c, s2, 32);
        restore(c, s1, 16);
        restore(c, s0, 0);
        c.budget -= 7;
        return leave(c, 304);
    };
    if (c.r[s1].d[0] == 0ull) {
        c.budget -= 2;
        li(c, v0, 0u);
        return finish();
    }
    c.budget -= 2;
    move(c, a0, s2);
    CALL(0x002B0C30u, 0x002864C0u);
    move(c, s0, v0);
    c.budget -= 3;
    move(c, a0, s1);
    CALL(0x002B0C30u, 0x002864CCu);
    c.budget -= 2;
    if (c.r[s0].d[0] == 0ull) {
        c.budget -= 2;
        li(c, v0, 0u);
        return finish();
    }
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        li(c, v0, 0u);
        return finish();
    }
    c.f[0] = ld32(reg(c, s3) + 4u);
    c.f[2] = 0u;
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[2]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.f[1] = ld32(reg(c, s3) + 232u);
        c.f[0] = ld32(reg(c, s3) + 4u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[2]));
        c.budget -= 6;
        st32(reg(c, s3) + 4u, c.f[0]);
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.budget -= 2;
            st32(reg(c, s3) + 4u, c.f[2]);
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x0028650Cu | kUnwind;
                return true;
            }
        }
        // 0x28650C
        c.budget -= 2;
        li(c, v0, 0u);
        return finish();
    }
    // 0x28652C
    li(c, v1, ld32(reg(c, v0) + 80u));
    li(c, a0, t + 176u);
    li(c, a1, ld32(reg(c, s0) + 80u));
    li(c, v0, ld32(reg(c, gp) - 28968u));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[a1]);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    li(c, s0, ld32(reg(c, v0) + 124u));
    st128((t + 256u) & ~15u, c.r[a1]);
    c.budget -= 10;
    st128((t + 240u) & ~15u, c.r[v1]);
    CALL(0x00322CE0u, 0x00286554u);
    ld128(reg(c, s0) & ~15u, c.r[t2]);
    li(c, a2, t + 176u);
    ld128((t + 256u) & ~15u, c.r[a3]);
    c.f[1] = ld32(reg(c, gp) - 30672u);
    ld128((t + 240u) & ~15u, c.r[v0]);
    c.f[0] = ld32(reg(c, gp) - 30668u);
    li(c, t0, 0x3F800000u);
    li(c, t1, t + 164u);
    li(c, v1, t + 148u);
    li(c, a0, t + 96u);
    li(c, a1, t + 160u);
    st128(reg(c, a2) & ~15u, c.r[t2]);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[t2]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[t2]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[t2]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[t2]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[t2]);
    st32(t + 160u, 0u);
    st32(t + 168u, 0u);
    st32(t + 172u, reg(c, t0));
    st128((t + 160u) & ~15u, c.r[a3]);
    st32(t + 156u, reg(c, t0));
    st32(reg(c, t1), c.f[1]);
    st32(t + 144u, 0u);
    st32(t + 152u, 0u);
    st128((t + 144u) & ~15u, c.r[v0]);
    st128((reg(c, a2) + 48u) & ~15u, c.r[t2]);
    c.budget -= 29;
    st32(reg(c, v1), c.f[0]);
    CALL(0x003239D0u, 0x002865C8u);
    ld128((t + 96u) & ~15u, c.r[v0]);
    li(c, a0, t + 80u);
    li(c, a1, t + 144u);
    li(c, a2, t + 176u);
    c.budget -= 6;
    st128((t + 128u) & ~15u, c.r[v0]);
    CALL(0x003239D0u, 0x002865E0u);
    li(c, v0, 0x3F800000u);
    st32(t + 112u, 0u);
    st32(t + 124u, reg(c, v0));
    c.f[1] = ld32(t + 128u);
    ld128((t + 80u) & ~15u, c.r[v0]);
    st32(t + 116u, 0u);
    st32(t + 120u, 0u);
    st128((t + 112u) & ~15u, c.r[v0]);
    c.f[0] = ld32(t + 112u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 12;
    c.r[a0].d[0] = ld16(reg(c, s3) + 56u);
    if ((c.fcr31 & kFpuCondition) != 0) {
        li(c, v0, 1u);
        li(c, v1, 2u);
        st16(reg(c, s2) + 110u, static_cast<std::uint16_t>(reg(c, v0)));
        st16(reg(c, s1) + 110u, static_cast<std::uint16_t>(reg(c, v1)));
        c.budget -= 6;
        st16(reg(c, s3) + 56u, static_cast<std::uint16_t>(0u));
    } else {
        li(c, v1, 1u);
        li(c, v0, 2u);
        st16(reg(c, s1) + 110u, static_cast<std::uint16_t>(reg(c, v1)));
        st16(reg(c, s2) + 110u, static_cast<std::uint16_t>(reg(c, v0)));
        st16(reg(c, s3) + 56u, static_cast<std::uint16_t>(reg(c, v1)));
        c.budget -= 5;
    }
    // 0x28663C
    c.r[v0].d[0] = ld16(reg(c, s3) + 56u);
    c.r[v1].d[0] = c.r[a0].d[0] & 65535ull;
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 0x3F800000u);
        c.budget -= 3;
        st32(reg(c, s3) + 4u, reg(c, v0));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x0028664Cu | kUnwind;
            return true;
        }
    }
    // 0x28664C
    c.budget -= 2;
    li(c, v0, 1u);
    return finish();
}

// FUN_002868F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146250, 1474E0, 1FD0B0, 285F60, 285FA0, 286490, 2873A0, 289BF0, 2B0C20, 2B0C30, 322740, 322CE0, 3239D0, 323B10, 323DD0, 323E30, 323F00, 352670, 352680, 3526C0, 3526F0. Evidencia: traduccion. Confianza: baja.
bool fight_camera_mode_04_pair_002868F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 928u); sp0 = reg(c, sp);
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
    st32((sp0 + 12u), c.f[23]);
    c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, a0, ld32((reg(c, a0) + 8u)));
    li(c, v1, ld32((reg(c, a0) + 96u)));
    c.budget -= 20;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        CALL(0x002B0C20u, 0x00286948u);
        li(c, v0, ld32((reg(c, s0) + 8u)));
        c.budget -= 3;
        li(c, a0, ld32((reg(c, v0) + 96u))); CALL(0x002B0C20u, 0x00286954u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.budget -= 3;
        st8((reg(c, s0) + 136u), static_cast<std::uint8_t>(0u)); CALL(0x00286490u, 0x00286960u);
        li(c, a0, ld32((reg(c, s0) + 8u)));
        c.r[s2].d[0] = 0ull + 0ull;
        c.budget -= 4;
        { const bool t = c.r[a0].d[0] == 0ull; c.r[s1].d[0] = 0ull + 0ull;
            if (!t) {
                c.budget -= 2;
                CALL(0x002B0C30u, 0x00286978u);
                c.r[s2].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                if (c.r[s2].d[0] != 0ull) {
                    li(c, a0, ld32((reg(c, s2) + 96u)));
                    c.budget -= 3;
                    if (c.r[a0].d[0] != 0ull) {
                        c.budget -= 2;
                        CALL(0x002B0C30u, 0x00286998u);
                        c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                        c.budget -= 1;
                    }
                }
            }
        }
        c.r[a3].sd[0] = sx(0x3F800000u);
        st32((sp0 + 896u), 0u);
        st32((sp0 + 900u), 0u);
        c.f[1] = ld32((reg(c, gp) - 30704u));
        st32((sp0 + 904u), 0u);
        c.f[0] = ld32((reg(c, gp) - 30700u));
        st32((sp0 + 908u), reg(c, a3));
        li(c, a1, sp0 + 836u);
        ld128((reg(c, s0) + 240u) & ~15u, c.r[v1]);
        li(c, v0, sp0 + 820u);
        st32((sp0 + 832u), 0u);
        li(c, a0, sp0 + 368u);
        st32((sp0 + 840u), 0u);
        st32((sp0 + 844u), reg(c, a3));
        st32((sp0 + 816u), 0u);
        st32((sp0 + 824u), 0u);
        st128((sp0 + 896u) & ~15u, c.r[v1]);
        st32((sp0 + 880u), 0u);
        st32((sp0 + 884u), 0u);
        st32((sp0 + 888u), 0u);
        st32((sp0 + 892u), reg(c, a3));
        ld128((reg(c, s0) + 256u) & ~15u, c.r[v1]);
        st32((sp0 + 828u), reg(c, a3));
        st128((sp0 + 880u) & ~15u, c.r[v1]);
        li(c, v1, ld32((reg(c, s2) + 80u)));
        st32((sp0 + 864u), 0u);
        st32((sp0 + 868u), 0u);
        st32((sp0 + 872u), 0u);
        st32((sp0 + 876u), reg(c, a3));
        ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
        st128((sp0 + 864u) & ~15u, c.r[v1]);
        li(c, a2, ld32((reg(c, s1) + 80u)));
        ld128((sp0 + 864u) & ~15u, c.r[v1]);
        st32((sp0 + 848u), 0u);
        st128((sp0 + 832u) & ~15u, c.r[v1]);
        st32((reg(c, a1)), c.f[1]);
        st32((sp0 + 852u), 0u);
        st32((sp0 + 856u), 0u);
        c.f[5] = ld32((sp0 + 832u));
        st32((sp0 + 860u), reg(c, a3));
        c.f[3] = ld32((sp0 + 836u));
        ld128((reg(c, a2) + 48u) & ~15u, c.r[v1]);
        c.f[1] = ld32((sp0 + 840u));
        st128((sp0 + 816u) & ~15u, c.r[v1]);
        st32((reg(c, v0)), c.f[0]);
        st32((sp0 + 380u), reg(c, a3));
        c.f[4] = ld32((sp0 + 816u));
        st128((sp0 + 848u) & ~15u, c.r[v1]);
        c.f[2] = ld32((sp0 + 820u));
        c.f[0] = ld32((sp0 + 824u));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 368u), c.f[4]);
        st32((sp0 + 372u), c.f[2]);
        c.budget -= 57;
        st32((sp0 + 376u), c.f[0]); CALL(0x00323E30u, 0x00286A80u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[a0].d[0] = c.r[s0].d[0] + 0ull;
        c.f[20] = c.f[0];
        st32((sp0 + 812u), reg(c, v0));
        li(c, a1, sp0 + 800u);
        st32((sp0 + 796u), reg(c, v0));
        li(c, a2, sp0 + 784u);
        li(c, a3, sp0 + 864u);
        li(c, t0, sp0 + 848u);
        st32((sp0 + 800u), 0u);
        st32((sp0 + 804u), 0u);
        st32((sp0 + 808u), 0u);
        st32((sp0 + 784u), 0u);
        st32((sp0 + 788u), 0u);
        c.budget -= 16;
        st32((sp0 + 792u), 0u); CALL(0x002873A0u, 0x00286AC0u);
        ld128((sp0 + 784u) & ~15u, c.r[v1]);
        c.r[v0].sd[0] = sx(0x40A00000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 7;
        { const bool t = !(c.fcr31 & kFpuCondition); st128((sp0 + 880u) & ~15u, c.r[v1]);
            if (t) {
                ld128((sp0 + 800u) & ~15u, c.r[v0]);
                c.budget -= 3;
                st128((sp0 + 896u) & ~15u, c.r[v0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00286ADCu | kUnwind; return true; }
            }
        }
        li(c, v0, ld32((reg(c, gp) - 28968u)));
        li(c, a0, sp0 + 528u);
        li(c, a1, ld32((reg(c, v0) + combate::camara)));
        c.budget -= 5;
        li(c, a2, reg(c, a1) + 320u); CALL(0x00322740u, 0x00286AF0u);
        c.budget -= 2;
        li(c, a0, sp0 + 720u); CALL(0x00322CE0u, 0x00286AF8u);
        li(c, v0, sp0 + 528u);
        li(c, a2, sp0 + 720u);
        ld128((reg(c, v0)) & ~15u, c.r[t0]);
        li(c, a0, sp0 + 512u);
        ld128((reg(c, v0) + 16u) & ~15u, c.r[a3]);
        li(c, a1, sp0 + 864u);
        ld128((reg(c, v0) + 32u) & ~15u, c.r[v1]);
        st128((reg(c, a2)) & ~15u, c.r[t0]);
        st128((reg(c, a2) + 16u) & ~15u, c.r[a3]);
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
        st128((reg(c, a2) + 32u) & ~15u, c.r[v1]);
        c.budget -= 13;
        st128((reg(c, a2) + 48u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00286B2Cu);
        ld128((sp0 + 512u) & ~15u, c.r[v0]);
        li(c, a0, sp0 + 496u);
        li(c, a1, sp0 + 848u);
        li(c, a2, sp0 + 720u);
        c.budget -= 6;
        st128((sp0 + 704u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x00286B44u);
        ld128((sp0 + 496u) & ~15u, c.r[v0]);
        c.budget -= 3;
        st128((sp0 + 688u) & ~15u, c.r[v0]); CALL(0x00352680u, 0x00286B50u);
        c.r[v0].sd[0] = sx(0x40000000u);
        c.f[1] = reg(c, v0);
        c.f[23] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 8;
        CALL(0x00352670u, 0x00286B70u);
        c.r[v0].sd[0] = sx(0x40000000u);
        c.r[s4].d[0] = 0ull + 0ull;
        c.f[1] = reg(c, v0);
        c.f[6] = ld32((sp0 + 716u));
        c.f[7] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
        c.r[v0].sd[0] = sx(0x45000000u);
        c.f[4] = ld32((sp0 + 708u));
        c.f[2] = ld32((sp0 + 700u));
        c.f[1] = ld32((sp0 + 692u));
        c.f[0] = ld32((sp0 + 688u));
        c.f[3] = ld32((sp0 + 704u));
        c.f[5] = fp::ee::div(c.fcr31, c.f[4], c.f[6]);
        c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
        c.f[4] = reg(c, v0);
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[2]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[4]);
        c.f[3] = fp::ee::div(c.fcr31, c.f[3], c.f[6]);
        c.f[21] = fp::ee::add(c.fcr31, c.f[7], c.f[2]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[4]);
        c.f[22] = fp::ee::add(c.fcr31, c.f[23], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[4]);
        c.f[20] = fp::ee::add(c.fcr31, c.f[7], c.f[1]);
        c.budget -= 25;
        c.f[23] = fp::ee::add(c.fcr31, c.f[23], c.f[0]); CALL(0x003526F0u, 0x00286BD4u);
        c.r[v0].sd[0] = sx(0x43480000u);
        c.f[3] = reg(c, v0);
        c.f[1] = 0u;
        c.f[2] = fp::ee::sub(c.fcr31, c.f[22], c.f[3]);
        fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[1]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            li(c, v0, reg(c, s4) + 1u);
            c.budget -= 3;
            c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00286C08u | kUnwind; return true; }
        } else {
            c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[22]);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, v0, reg(c, s4) + 1u);
                c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
                c.budget -= 2;
            }
        }
        c.r[v0].sd[0] = sx(0x43480000u);
        c.f[3] = reg(c, v0);
        c.f[1] = 0u;
        c.f[2] = fp::ee::sub(c.fcr31, c.f[23], c.f[3]);
        fpu_compare(c, fp::key(c.f[2]) <= fp::key(c.f[1]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) != 0) {
            li(c, v0, reg(c, s4) + 1u);
            c.budget -= 3;
            c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00286C3Cu | kUnwind; return true; }
        } else {
            c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[23]);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 4;
            if ((c.fcr31 & kFpuCondition) == 0) {
                li(c, v0, reg(c, s4) + 1u);
                c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
                c.budget -= 2;
            }
        }
        c.budget -= 2;
        c.r[s3].d[0] = 0ull + 0ull; CALL(0x003526C0u, 0x00286C44u);
        c.r[v0].sd[0] = sx(0x42C80000u);
        c.f[1] = reg(c, v0);
        c.f[0] = 0u;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[21], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 8;
        if (!(!(c.fcr31 & kFpuCondition))) {
            li(c, v0, reg(c, s3) + 1u);
            c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 2;
        }
        c.r[v0].sd[0] = sx(0x42C80000u);
        c.f[1] = reg(c, v0);
        c.f[0] = 0u;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[20], c.f[1]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 8;
        if (!(!(c.fcr31 & kFpuCondition))) {
            li(c, v0, reg(c, s3) + 1u);
            c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 2;
        }
        c.r[v1].d[0] = ld16((reg(c, s2) + 16818u));
        li(c, v0, 0u + 262u);
        c.budget -= 4;
        { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s5].d[0] = 0ull + 0ull;
            if (!t) {
                li(c, v0, 0u + 261u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 0u + 266u);
                    c.budget -= 3;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        li(c, v0, 0u + 265u);
                        c.budget -= 3;
                        if (c.r[v1].d[0] != c.r[v0].d[0]) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld16((reg(c, s1) + 16818u));  if (t) { goto L_00286CD8; } }
                        }
                    }
                }
            }
        }
        c.r[s5].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        c.r[v1].d[0] = ld16((reg(c, s1) + 16818u));
        c.budget -= 2;
L_00286CD8:;
        li(c, v0, 0u + 262u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            li(c, v0, 0u + 261u);
            c.budget -= 3;
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                li(c, v0, 0u + 266u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 0u + 265u);
                    c.budget -= 3;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; li(c, v1, ld32((reg(c, s2) + 80u)));  if (t) { goto L_00286D18; } }
                    }
                }
            }
        }
        c.r[s5].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
        li(c, v1, ld32((reg(c, s2) + 80u)));
        c.budget -= 2;
L_00286D18:;
        c.r[a3].sd[0] = sx(0x3F800000u);
        li(c, v0, ld32((reg(c, s1) + 80u)));
        li(c, s6, sp0 + 676u);
        st32((sp0 + 672u), 0u);
        li(c, s7, sp0 + 660u);
        st32((sp0 + 676u), 0u);
        li(c, s8, sp0 + 680u);
        st32((sp0 + 680u), 0u);
        li(c, a0, sp0 + 464u);
        st32((sp0 + 684u), reg(c, a3));
        li(c, a1, sp0 + 448u);
        ld128((reg(c, v1) + 48u) & ~15u, c.r[a2]);
        c.r[s2].d[0] = 0ull + 0ull;
        st32((sp0 + 656u), 0u);
        c.r[s1].d[0] = 0ull + 0ull;
        st32((sp0 + 660u), 0u);
        st32((sp0 + 664u), 0u);
        st32((sp0 + 668u), reg(c, a3));
        ld128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
        st128((sp0 + 672u) & ~15u, c.r[a2]);
        c.f[2] = ld32((reg(c, s6)));
        c.f[4] = ld32((sp0 + 672u));
        c.f[0] = ld32((reg(c, s8)));
        st128((sp0 + 656u) & ~15u, c.r[v1]);
        c.r[v0].sd[0] = sx(0x3F000000u);
        c.f[3] = ld32((reg(c, s7)));
        st32((sp0 + 460u), reg(c, a3));
        c.f[12] = reg(c, v0);
        c.f[5] = ld32((sp0 + 656u));
        li(c, v0, sp0 + 664u);
        c.f[1] = ld32((reg(c, v0)));
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        c.f[3] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 452u), c.f[2]);
        st32((sp0 + 448u), c.f[3]);
        c.budget -= 38;
        st32((sp0 + 456u), c.f[0]); CALL(0x00323B10u, 0x00286DB0u);
        c.f[6] = ld32((reg(c, s8)));
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.f[0] = ld32((reg(c, s0) + 40u));
        ld128((sp0 + 464u) & ~15u, c.r[v0]);
        c.f[1] = ld32((reg(c, s0) + 32u));
        st32((sp0 + 480u), 0u);
        c.f[2] = ld32((reg(c, s0) + 36u));
        st32((sp0 + 484u), 0u);
        c.f[3] = ld32((sp0 + 672u));
        st32((sp0 + 488u), 0u);
        st32((sp0 + 492u), reg(c, v1));
        c.f[4] = ld32((reg(c, s6)));
        st32((sp0 + 444u), reg(c, v1));
        li(c, a0, sp0 + 352u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[6], c.f[0]);
        st128((sp0 + 480u) & ~15u, c.r[v0]);
        st32((sp0 + 364u), reg(c, v1));
        st32((sp0 + 352u), 0u);
        st32((sp0 + 440u), c.f[0]);
        st32((sp0 + 356u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[1]);
        st32((sp0 + 360u), 0u);
        st32((sp0 + 432u), c.f[0]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[4], c.f[2]);
        c.f[5] = ld32((sp0 + 488u));
        c.f[2] = ld32((sp0 + 484u));
        c.f[1] = ld32((sp0 + 480u));
        st32((sp0 + 436u), c.f[0]);
        ld128((sp0 + 432u) & ~15u, c.r[v0]);
        c.f[20] = fp::ee::add(c.fcr31, c.f[6], c.f[5]);
        c.f[21] = fp::ee::add(c.fcr31, c.f[4], c.f[2]);
        st128((sp0 + 352u) & ~15u, c.r[v0]);
        c.budget -= 34;
        c.f[22] = fp::ee::add(c.fcr31, c.f[3], c.f[1]); CALL(0x00323F00u, 0x00286E38u);
        c.f[0] = ld32((reg(c, s8)));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[1] = ld32((reg(c, s6)));
        st32((sp0 + 652u), reg(c, v0));
        c.f[2] = ld32((sp0 + 672u));
        st32((sp0 + 428u), reg(c, v0));
        st32((sp0 + 348u), reg(c, v0));
        li(c, a0, sp0 + 336u);
        ld128((sp0 + 352u) & ~15u, c.r[v0]);
        st32((sp0 + 640u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
        st32((sp0 + 644u), 0u);
        st32((sp0 + 648u), 0u);
        st32((sp0 + 336u), 0u);
        st32((sp0 + 340u), 0u);
        st32((sp0 + 424u), c.f[0]);
        st128((sp0 + 640u) & ~15u, c.r[v0]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[21]);
        st32((sp0 + 344u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[22]);
        st32((sp0 + 420u), c.f[1]);
        st32((sp0 + 416u), c.f[0]);
        ld128((sp0 + 416u) & ~15u, c.r[v0]);
        c.budget -= 25;
        st128((sp0 + 336u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x00286E9Cu);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 624u), 0u);
        st32((sp0 + 636u), reg(c, v0));
        li(c, a0, sp0 + 640u);
        ld128((sp0 + 336u) & ~15u, c.r[v0]);
        li(c, a1, sp0 + 624u);
        st32((sp0 + 628u), 0u);
        st32((sp0 + 632u), 0u);
        c.budget -= 10;
        st128((sp0 + 624u) & ~15u, c.r[v0]); CALL(0x00323DD0u, 0x00286EC4u);
        c.r[v0].sd[0] = sx(0x3E800000u);
        c.f[1] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 6;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            li(c, s2, 0u + 1u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00286EF8u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0xBE800000u);
            c.f[1] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 6;
            if (!(!(c.fcr31 & kFpuCondition))) {
                li(c, s2, 0u - 1u);
                c.budget -= 1;
            }
        }
        li(c, v0, sp0 + 664u);
        c.r[v1].sd[0] = sx(0x3F800000u);
        c.f[5] = ld32((reg(c, s0) + 52u));
        st32((sp0 + 412u), reg(c, v1));
        c.f[0] = ld32((reg(c, v0)));
        li(c, a0, sp0 + 320u);
        c.f[2] = ld32((sp0 + 656u));
        c.f[3] = ld32((reg(c, s0) + 44u));
        c.f[4] = ld32((reg(c, s0) + 48u));
        c.f[1] = ld32((reg(c, s7)));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[5]);
        st32((sp0 + 332u), reg(c, v1));
        c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
        st32((sp0 + 320u), 0u);
        st32((sp0 + 324u), 0u);
        st32((sp0 + 328u), 0u);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[4]);
        st32((sp0 + 400u), c.f[2]);
        st32((sp0 + 404u), c.f[1]);
        st32((sp0 + 408u), c.f[0]);
        ld128((sp0 + 400u) & ~15u, c.r[v0]);
        c.budget -= 23;
        st128((sp0 + 320u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x00286F54u);
        c.f[1] = ld32((reg(c, s7)));
        c.r[v1].sd[0] = sx(0x3F800000u);
        li(c, v0, sp0 + 664u);
        st32((sp0 + 608u), 0u);
        c.f[0] = ld32((reg(c, v0)));
        st32((sp0 + 612u), 0u);
        c.f[2] = ld32((sp0 + 656u));
        st32((sp0 + 616u), 0u);
        st32((sp0 + 620u), reg(c, v1));
        li(c, a0, sp0 + 304u);
        st32((sp0 + 396u), reg(c, v1));
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[21]);
        st32((sp0 + 316u), reg(c, v1));
        st32((sp0 + 304u), 0u);
        ld128((sp0 + 320u) & ~15u, c.r[v0]);
        st32((sp0 + 308u), 0u);
        st32((sp0 + 388u), c.f[1]);
        st32((sp0 + 312u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
        st128((sp0 + 608u) & ~15u, c.r[v0]);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[22]);
        st32((sp0 + 392u), c.f[0]);
        st32((sp0 + 384u), c.f[1]);
        ld128((sp0 + 384u) & ~15u, c.r[v0]);
        c.budget -= 26;
        st128((sp0 + 304u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x00286FBCu);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 592u), 0u);
        st32((sp0 + 604u), reg(c, v0));
        li(c, a0, sp0 + 608u);
        ld128((sp0 + 304u) & ~15u, c.r[v0]);
        li(c, a1, sp0 + 592u);
        st32((sp0 + 596u), 0u);
        st32((sp0 + 600u), 0u);
        c.budget -= 10;
        st128((sp0 + 592u) & ~15u, c.r[v0]); CALL(0x00323DD0u, 0x00286FE4u);
        c.r[v0].sd[0] = sx(0x3E800000u);
        c.f[1] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 6;
        if (!(c.fcr31 & kFpuCondition)) {
            c.budget -= 2;
            li(c, s1, 0u + 1u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x00287018u | kUnwind; return true; }
        } else {
            c.r[v0].sd[0] = sx(0xBE800000u);
            c.f[1] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            c.budget -= 6;
            if (!(!(c.fcr31 & kFpuCondition))) {
                li(c, s1, 0u - 1u);
                c.budget -= 1;
            }
        }
        c.f[5] = ld32((sp0 + 672u));
        li(c, v0, sp0 + 664u);
        c.f[4] = ld32((reg(c, s6)));
        c.f[3] = ld32((reg(c, s8)));
        c.f[2] = ld32((sp0 + 656u));
        c.f[1] = ld32((reg(c, s7)));
        c.f[0] = ld32((reg(c, v0)));
        st32((reg(c, s0) + 32u), c.f[5]);
        st32((reg(c, s0) + 36u), c.f[4]);
        st32((reg(c, s0) + 40u), c.f[3]);
        st32((reg(c, s0) + 44u), c.f[2]);
        st32((reg(c, s0) + 48u), c.f[1]);
        c.budget -= 14;
        { const bool t = c.r[s5].d[0] != 0ull; st32((reg(c, s0) + 52u), c.f[0]);
            if (t) {
                st32((reg(c, s0) + 12u), 0u);
                c.r[v0].sd[0] = sx(0x3CA30000u);
                c.f[0] = ld32((reg(c, s0) + 232u));
                c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
                c.f[1] = reg(c, v0);
                li(c, a0, reg(c, gp) - 30696u);
                li(c, a1, reg(c, s0) + 24u);
                li(c, a2, sp0 + 924u);
                c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 11;
                st32((sp0 + 924u), c.f[0]); CALL(0x00289BF0u, 0x00287224u);
                st32((reg(c, s0) + 24u), c.f[0]);
                c.r[v0].sd[0] = sx(0x3CA30000u);
                c.f[0] = ld32((reg(c, s0) + 232u));
                c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
                c.f[1] = reg(c, v0);
                li(c, a0, reg(c, gp) - 30692u);
                li(c, a1, reg(c, s0) + 28u);
                li(c, a2, sp0 + 920u);
                c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 11;
                st32((sp0 + 920u), c.f[0]); CALL(0x00289BF0u, 0x00287250u);
                c.budget -= 2;
                st32((reg(c, s0) + 28u), c.f[0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x0028713Cu | kUnwind; return true; }
            } else {
                c.f[1] = ld32((reg(c, s0) + 12u));
                c.f[0] = 0u;
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                c.budget -= 6;
                if (!(c.fcr31 & kFpuCondition)) {
                    c.f[0] = ld32((reg(c, s0) + 232u));
                    c.r[v0].sd[0] = sx(0x3CF50000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 49807ull;
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    st32((reg(c, s0) + 12u), c.f[0]);
                    st32((reg(c, s0) + 24u), reg(c, v0));
                    c.budget -= 8;
                    st32((reg(c, s0) + 28u), reg(c, v0));
                    if (c.budget < 0 && preempt(c)) { c.pc = 0x0028713Cu | kUnwind; return true; }
                } else {
                    c.r[v0].d[0] = c.r[s4].d[0] & 65535ull;
                    c.r[v0].d[0] = c.r[v0].sd[0] < 1ll ? 1ull : 0ull;
                    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                    c.budget -= 5;
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[v0].d[0] = c.r[s2].d[0] << 48;
                        c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
                        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                        c.r[v0].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
                        c.budget -= 6;
                        if (c.r[v0].d[0] == 0ull) {
                            c.r[v0].d[0] = c.r[s1].d[0] << 48;
                            c.r[v0].d[0] = static_cast<std::uint64_t>(c.r[v0].sd[0] >> 48);
                            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                            c.r[v0].d[0] = c.r[v0].d[0] < static_cast<std::uint64_t>(1ll) ? 1ull : 0ull;
                            c.budget -= 4;
                        }
                    }
                    c.budget -= 2;
                    if (c.r[v0].d[0] == 0ull) {
                        c.r[v0].d[0] = 0ull < c.r[s3].d[0] ? 1ull : 0ull;
                        c.budget -= 1;
                    }
                    c.budget -= 2;
                    if (c.r[v0].d[0] != 0ull) {
                        c.f[0] = ld32((reg(c, s0) + 232u));
                        c.r[v0].sd[0] = sx(0x3BA30000u);
                        c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
                        li(c, a0, reg(c, gp) - 30688u);
                        c.f[1] = reg(c, v0);
                        li(c, a1, reg(c, s0) + 24u);
                        li(c, a2, sp0 + 916u);
                        c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                        c.budget -= 10;
                        st32((sp0 + 916u), c.f[0]); CALL(0x00289BF0u, 0x002870E0u);
                        st32((reg(c, s0) + 24u), c.f[0]);
                        c.r[v0].sd[0] = sx(0x3BA30000u);
                        c.f[0] = ld32((reg(c, s0) + 232u));
                        c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
                        c.f[1] = reg(c, v0);
                        li(c, a0, reg(c, gp) - 30684u);
                        li(c, a1, reg(c, s0) + 28u);
                        li(c, a2, sp0 + 912u);
                        c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                        c.budget -= 11;
                        st32((sp0 + 912u), c.f[0]); CALL(0x00289BF0u, 0x0028710Cu);
                        c.budget -= 2;
                        st32((reg(c, s0) + 28u), c.f[0]);
                    } else {
                        li(c, a0, reg(c, gp) - 30680u);
                        li(c, a1, reg(c, s0) + 24u);
                        c.budget -= 4;
                        li(c, a2, reg(c, s0) + 232u); CALL(0x00289BF0u, 0x00287124u);
                        st32((reg(c, s0) + 24u), c.f[0]);
                        li(c, a0, reg(c, gp) - 30676u);
                        li(c, a1, reg(c, s0) + 28u);
                        c.budget -= 5;
                        li(c, a2, reg(c, s0) + 232u); CALL(0x00289BF0u, 0x00287138u);
                        st32((reg(c, s0) + 28u), c.f[0]);
                        c.budget -= 1;
                    }
                }
            }
        }
        c.f[2] = ld32((reg(c, s0) + 24u));
        c.f[1] = ld32((reg(c, s0) + 232u));
        c.f[0] = 0u;
        c.f[20] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 8;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
            c.budget -= 6;
            if (!(!(c.fcr31 & kFpuCondition))) {
                li(c, a0, sp0 + 288u);
                li(c, a1, sp0 + 896u);
                c.budget -= 4;
                li(c, a2, reg(c, s0) + 240u); CALL(0x00285FA0u, 0x00287184u);
                c.f[12] = c.f[20];
                li(c, a0, sp0 + 256u);
                c.budget -= 4;
                li(c, a1, sp0 + 288u); CALL(0x00323B10u, 0x00287194u);
                li(c, a0, sp0 + 272u);
                c.budget -= 3;
                li(c, a1, sp0 + 256u); CALL(0x001FD0B0u, 0x002871A0u);
                li(c, a0, sp0 + 240u);
                li(c, a1, reg(c, s0) + 240u);
                c.budget -= 4;
                li(c, a2, sp0 + 272u); CALL(0x00285F60u, 0x002871B0u);
                li(c, a0, reg(c, s0) + 240u);
                c.budget -= 3;
                li(c, a1, sp0 + 240u); CALL(0x001474E0u, 0x002871BCu);
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.f[2] = ld32((reg(c, s0) + 28u));  if (t) { goto L_00287288; } }
            }
            li(c, a0, reg(c, s0) + 240u);
            c.budget -= 3;
            li(c, a1, sp0 + 896u); CALL(0x001474E0u, 0x00287284u);
        }
        c.f[2] = ld32((reg(c, s0) + 28u));
        c.budget -= 1;
L_00287288:;
        c.f[1] = ld32((reg(c, s0) + 232u));
        c.f[0] = 0u;
        c.f[20] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
            c.budget -= 6;
            if (!(!(c.fcr31 & kFpuCondition))) {
                li(c, a0, sp0 + 224u);
                li(c, a1, sp0 + 880u);
                c.budget -= 4;
                li(c, a2, reg(c, s0) + 256u); CALL(0x00285FA0u, 0x002872CCu);
                c.f[12] = c.f[20];
                li(c, a0, sp0 + 192u);
                c.budget -= 4;
                li(c, a1, sp0 + 224u); CALL(0x00323B10u, 0x002872DCu);
                li(c, a0, sp0 + 208u);
                c.budget -= 3;
                li(c, a1, sp0 + 192u); CALL(0x001FD0B0u, 0x002872E8u);
                li(c, a0, sp0 + 176u);
                li(c, a1, reg(c, s0) + 256u);
                c.budget -= 4;
                li(c, a2, sp0 + 208u); CALL(0x00285F60u, 0x002872F8u);
                li(c, a0, reg(c, s0) + 256u);
                c.budget -= 3;
                li(c, a1, sp0 + 176u); CALL(0x001474E0u, 0x00287304u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(0x42200000u);  if (t) { goto L_0028731C; } }
            }
            li(c, a0, reg(c, s0) + 256u);
            c.budget -= 3;
            li(c, a1, sp0 + 880u); CALL(0x001474E0u, 0x00287318u);
        }
        c.r[v0].sd[0] = sx(0x42200000u);
        c.budget -= 1;
L_0028731C:;
        li(c, a0, reg(c, s0) + 240u);
        c.f[12] = reg(c, v0);
        c.f[13] = 0u;
        c.budget -= 5;
        li(c, a1, reg(c, s0) + 256u); CALL(0x00146250u, 0x00287330u);
        c.r[v0].sd[0] = sx(0x42200000u);
        li(c, a0, reg(c, s0) + 240u);
        c.f[12] = reg(c, v0);
        c.f[13] = 0u;
        c.budget -= 6;
        li(c, a1, sp0 + 864u); CALL(0x00146250u, 0x00287348u);
        c.r[v0].sd[0] = sx(0x42200000u);
        li(c, a0, reg(c, s0) + 240u);
        c.f[12] = reg(c, v0);
        c.f[13] = 0u;
        c.budget -= 6;
        li(c, a1, sp0 + 848u); CALL(0x00146250u, 0x00287360u);
    }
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
    c.budget -= 16;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 928u);  c.pc = to; return true; }
}

// FUN_002873A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CF48, 137CA0, 137D00, 137DB0, 145C40, 14F060, 2B0C20, 2B0C30, 3239D0, 323A50, 323B10, 323C30, 323E30, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_002873A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 896u); sp0 = reg(c, sp);
    st64((sp0 + 160u), c.r[ra].d[0]);
    st128((sp0 + 144u) & ~15u, c.r[s8]);
    st128((sp0 + 128u) & ~15u, c.r[s7]);
    c.r[s8].d[0] = c.r[t0].d[0] + 0ull;
    st128((sp0 + 112u) & ~15u, c.r[s6]);
    c.r[s7].d[0] = c.r[a3].d[0] + 0ull;
    st128((sp0 + 96u) & ~15u, c.r[s5]);
    c.r[s6].d[0] = c.r[a2].d[0] + 0ull;
    st128((sp0 + 80u) & ~15u, c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, s0, ld32((reg(c, a0) + 8u)));
    c.budget -= 22;
    { const bool t = c.r[s0].d[0] == 0ull; c.r[s3].d[0] = c.r[s0].d[0] + 0ull;
        if (!t) {
            li(c, s2, ld32((reg(c, s0) + 96u)));
            c.budget -= 3;
            if (c.r[s2].d[0] != 0ull) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002B0C20u, 0x0028740Cu);
                c.r[s1].d[0] = ld16((reg(c, v0) + 60u));
                c.budget -= 3;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002B0C20u, 0x00287418u);
                c.r[v0].d[0] = ld16((reg(c, v0) + 60u));
                c.budget -= 3;
                if (c.r[v0].d[0] == 0ull) {
                    c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
                    li(c, v0, 0u + 1u);
                    c.budget -= 4;
                    if (c.r[v1].d[0] == c.r[v0].d[0]) {
                        c.r[s3].d[0] = c.r[s2].d[0] + 0ull;
                        c.r[s2].d[0] = c.r[s0].d[0] + 0ull;
                        c.budget -= 2;
                    }
                }
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s3].d[0] + 0ull; CALL(0x002B0C30u, 0x00287444u);
                c.r[s1].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x002B0C30u, 0x00287450u);
                c.budget -= 2;
                { const bool t = c.r[s1].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                    if (!t) {
                        c.budget -= 2;
                        if (c.r[s0].d[0] != 0ull) {
                            c.r[v0].sd[0] = sx(0xC0E00000u);
                            c.r[a2].sd[0] = sx(0x3F800000u);
                            c.f[1] = reg(c, v0);
                            st32((sp0 + 880u), 0u);
                            st32((sp0 + 884u), 0u);
                            li(c, a1, sp0 + 852u);
                            st32((sp0 + 888u), 0u);
                            li(c, v1, sp0 + 836u);
                            st32((sp0 + 892u), reg(c, a2));
                            st32((sp0 + 864u), 0u);
                            st32((sp0 + 868u), 0u);
                            st32((sp0 + 872u), 0u);
                            st32((sp0 + 876u), reg(c, a2));
                            li(c, v0, ld32((reg(c, s1) + 80u)));
                            st32((sp0 + 848u), 0u);
                            st32((reg(c, a1)), 0u);
                            st32((sp0 + 856u), 0u);
                            st32((sp0 + 860u), reg(c, a2));
                            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
                            st128((sp0 + 848u) & ~15u, c.r[v0]);
                            li(c, v0, ld32((reg(c, s0) + 80u)));
                            c.f[0] = ld32((reg(c, a1)));
                            st32((sp0 + 844u), reg(c, a2));
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                            st32((sp0 + 832u), 0u);
                            st32((reg(c, v1)), 0u);
                            st32((sp0 + 840u), 0u);
                            ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
                            st32((reg(c, a1)), c.f[0]);
                            st128((sp0 + 832u) & ~15u, c.r[v0]);
                            c.f[0] = ld32((reg(c, v1)));
                            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                            st32((reg(c, v1)), c.f[0]);
                            c.r[a1].d[0] = ld16((reg(c, s1) + 1056u));
                            c.budget -= 36;
                            li(c, a0, reg(c, s1) + 192u); CALL(0x0014F060u, 0x002874F0u);
                            c.r[v1].sd[0] = sx(0x3F800000u);
                            st32((sp0 + 816u), 0u);
                            st32((sp0 + 828u), reg(c, v1));
                            st32((sp0 + 820u), 0u);
                            st32((sp0 + 824u), 0u);
                            ld128((reg(c, v0) + 112u) & ~15u, c.r[v0]);
                            st128((sp0 + 816u) & ~15u, c.r[v0]);
                            c.r[a1].d[0] = ld16((reg(c, s0) + 1056u));
                            c.budget -= 10;
                            li(c, a0, reg(c, s0) + 192u); CALL(0x0014F060u, 0x00287518u);
                            c.r[v1].sd[0] = sx(0x3F800000u);
                            st32((sp0 + 800u), 0u);
                            c.f[1] = ld32((sp0 + 852u));
                            st32((sp0 + 812u), reg(c, v1));
                            c.f[0] = ld32((sp0 + 820u));
                            st32((sp0 + 804u), 0u);
                            st32((sp0 + 808u), 0u);
                            ld128((reg(c, v0) + 112u) & ~15u, c.r[v0]);
                            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                            c.budget -= 11;
                            { const bool t = !(c.fcr31 & kFpuCondition); st128((sp0 + 800u) & ~15u, c.r[v0]);
                                if (!t) {
                                    c.budget -= 2;
                                    li(c, v0, sp0 + 848u);
                                } else {
                                    li(c, v0, sp0 + 816u);
                                    c.budget -= 1;
                                }
                            }
                            c.f[1] = ld32((sp0 + 836u));
                            ld128((reg(c, v0)) & ~15u, c.r[v0]);
                            c.f[0] = ld32((sp0 + 804u));
                            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                            c.budget -= 6;
                            { const bool t = !(c.fcr31 & kFpuCondition); st128((sp0 + 880u) & ~15u, c.r[v0]);
                                if (!t) {
                                    c.budget -= 2;
                                    li(c, v0, sp0 + 832u);
                                } else {
                                    li(c, v0, sp0 + 800u);
                                    c.budget -= 1;
                                }
                            }
                            ld128((reg(c, v0)) & ~15u, c.r[v0]);
                            c.f[1] = 0u;
                            st128((sp0 + 864u) & ~15u, c.r[v0]);
                            c.f[0] = ld32((reg(c, s4) + 96u));
                            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
                            c.budget -= 7;
                            if ((c.fcr31 & kFpuCondition) != 0) {
                                c.f[0] = ld32((reg(c, s4) + 100u));
                                fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
                                c.budget -= 4;
                                { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00287590u | kUnwind; return true; } goto L_00287590; } }
                                c.f[0] = ld32((reg(c, s4) + 104u));
                                fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
                                c.budget -= 4;
                                { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00287590u | kUnwind; return true; } goto L_00287590; } }
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00287594u | kUnwind; return true; } goto L_00287594; } }
                            }
L_00287590:;
                            c.r[v0].d[0] = 0ull + 0ull;
                            c.budget -= 1;
L_00287594:;
                            c.budget -= 2;
                            if (c.r[v0].d[0] != 0ull) {
                                ld128((sp0 + 880u) & ~15u, c.r[v0]);
                                c.budget -= 3;
                                st128((reg(c, s4) + 96u) & ~15u, c.r[v0]);
                                if (c.budget < 0 && preempt(c)) { c.pc = 0x0028759Cu | kUnwind; return true; }
                            }
                            c.f[0] = ld32((reg(c, s4) + 112u));
                            c.f[1] = 0u;
                            fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
                            c.budget -= 6;
                            if ((c.fcr31 & kFpuCondition) != 0) {
                                c.f[0] = ld32((reg(c, s4) + 116u));
                                fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
                                c.budget -= 4;
                                { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002875B4u | kUnwind; return true; } goto L_002875B4; } }
                                c.f[0] = ld32((reg(c, s4) + 120u));
                                fpu_compare(c, fp::key(c.f[0]) == fp::key(c.f[1]));
                                c.budget -= 4;
                                { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002875B4u | kUnwind; return true; } goto L_002875B4; } }
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull; c.r[v0].d[0] = 0ull + static_cast<std::uint64_t>(1ll);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002875B8u | kUnwind; return true; } goto L_002875B8; } }
                            }
L_002875B4:;
                            c.r[v0].d[0] = 0ull + 0ull;
                            c.budget -= 1;
L_002875B8:;
                            c.budget -= 2;
                            if (c.r[v0].d[0] != 0ull) {
                                ld128((sp0 + 864u) & ~15u, c.r[v0]);
                                c.budget -= 3;
                                st128((reg(c, s4) + 112u) & ~15u, c.r[v0]);
                                if (c.budget < 0 && preempt(c)) { c.pc = 0x002875C0u | kUnwind; return true; }
                            }
                            c.r[v0].sd[0] = sx(0x40190000u);
                            li(c, a0, reg(c, s4) + 96u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
                            c.f[12] = reg(c, v0);
                            c.budget -= 6;
                            li(c, a1, sp0 + 880u); CALL(0x00145C40u, 0x002875D8u);
                            c.r[v0].sd[0] = sx(0x40190000u);
                            li(c, a0, reg(c, s4) + 112u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;
                            c.f[12] = reg(c, v0);
                            c.budget -= 6;
                            li(c, a1, sp0 + 864u); CALL(0x00145C40u, 0x002875F0u);
                            ld128((reg(c, s4) + 96u) & ~15u, c.r[v0]);
                            st128((sp0 + 880u) & ~15u, c.r[v0]);
                            li(c, v0, sp0 + 884u);
                            ld128((reg(c, s4) + 112u) & ~15u, c.r[v1]);
                            c.f[1] = ld32((reg(c, v0)));
                            st128((sp0 + 864u) & ~15u, c.r[v1]);
                            li(c, v0, sp0 + 868u);
                            c.f[0] = ld32((reg(c, v0)));
                            fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                            c.budget -= 11;
                            if ((c.fcr31 & kFpuCondition) == 0) {
                                c.budget -= 2;
                                c.f[20] = c.f[1];
                            } else {
                                c.f[20] = c.f[0];
                                c.budget -= 1;
                            }
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                            li(c, s1, sp0 + 872u);
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            li(c, s0, sp0 + 888u);
                            st32((sp0 + 796u), reg(c, v0));
                            li(c, a0, sp0 + 688u);
                            c.r[v0].sd[0] = sx(0x40000000u);
                            li(c, a1, sp0 + 784u);
                            st32((sp0 + 788u), c.f[0]);
                            c.f[3] = ld32((sp0 + 864u));
                            c.f[2] = ld32((sp0 + 880u));
                            c.f[1] = ld32((reg(c, s1)));
                            c.f[0] = ld32((reg(c, s0)));
                            c.f[12] = reg(c, v0);
                            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                            st32((sp0 + 784u), c.f[2]);
                            c.budget -= 19;
                            st32((sp0 + 792u), c.f[0]); CALL(0x00323A50u, 0x00287674u);
                            ld128((sp0 + 688u) & ~15u, c.r[v1]);
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            li(c, s4, sp0 + 772u);
                            st32((sp0 + 704u), 0u);
                            st32((sp0 + 708u), 0u);
                            c.f[1] = ld32((reg(c, s0)));
                            st32((sp0 + 712u), 0u);
                            c.f[3] = ld32((sp0 + 880u));
                            st32((sp0 + 716u), reg(c, v0));
                            li(c, a0, sp0 + 672u);
                            st32((sp0 + 780u), reg(c, v0));
                            li(c, a1, sp0 + 784u);
                            st128((sp0 + 704u) & ~15u, c.r[v1]);
                            c.r[v0].sd[0] = sx(0x3FA60000u);
                            c.f[2] = ld32((sp0 + 704u));
                            c.r[v0].d[0] = c.r[v0].d[0] | 26214ull;
                            c.f[0] = ld32((sp0 + 712u));
                            c.f[12] = reg(c, v0);
                            st32((reg(c, s4)), c.f[20]);
                            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32((sp0 + 768u), c.f[2]);
                            c.budget -= 24;
                            st32((sp0 + 776u), c.f[0]); CALL(0x00323B10u, 0x002876D4u);
                            c.f[2] = ld32((reg(c, s1)));
                            c.r[v1].sd[0] = sx(0x3F800000u);
                            c.f[1] = ld32((reg(c, s0)));
                            st32((sp0 + 764u), reg(c, v1));
                            st32((sp0 + 748u), reg(c, v1));
                            c.f[0] = ld32((reg(c, gp) - 30744u));
                            li(c, v0, sp0 + 740u);
                            ld128((sp0 + 672u) & ~15u, c.r[v1]);
                            c.f[3] = ld32((sp0 + 864u));
                            st32((sp0 + 752u), 0u);
                            c.f[4] = ld32((reg(c, gp) - 30748u));
                            li(c, a0, sp0 + 736u);
                            li(c, s1, sp0 + 760u);
                            c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                            st32((reg(c, s1)), 0u);
                            li(c, s0, sp0 + 756u);
                            st128((sp0 + 752u) & ~15u, c.r[v1]);
                            c.f[2] = ld32((sp0 + 880u));
                            st32((reg(c, v0)), c.f[0]);
                            st32((sp0 + 744u), c.f[1]);
                            st32((reg(c, s0)), c.f[4]);
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                            c.budget -= 24;
                            st32((sp0 + 736u), c.f[0]); CALL(0x00323E30u, 0x00287734u);
                            li(c, v0, sp0 + 868u);
                            c.f[2] = ld32((reg(c, v0)));
                            c.r[v0].sd[0] = sx(0x00470000u);
                            c.f[20] = ld32((reg(c, v0)));
                            c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[20]);
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            c.f[3] = reg(c, v0);
                            li(c, v0, sp0 + 884u);
                            c.f[1] = ld32((reg(c, v0)));
                            c.f[22] = fp::ee::sub(c.fcr31, c.f[3], c.f[0]);
                            c.budget -= 13;
                            c.f[12] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]); CALL(0x0011CF48u, 0x00287768u);
                            c.f[21] = fp::ee::div(c.fcr31, c.f[0], c.f[20]);
                            c.f[0] = ld32((reg(c, gp) - 30740u));
                            fpu_compare(c, fp::key(c.f[21]) < fp::key(c.f[0]));
                            c.budget -= 7;
                            { const bool t = (c.fcr31 & kFpuCondition) != 0; c.f[1] = ld32((reg(c, gp) - 30740u));
                                if (t) {
                                    c.budget -= 2;
                                    c.f[21] = c.f[1];
                                    if (c.budget < 0 && preempt(c)) { c.pc = 0x00287794u | kUnwind; return true; }
                                } else {
                                    c.f[0] = ld32((reg(c, gp) - 30736u));
                                    fpu_compare(c, fp::key(c.f[21]) <= fp::key(c.f[0]));
                                    c.budget -= 4;
                                    { const bool t = !(c.fcr31 & kFpuCondition); c.f[1] = ld32((reg(c, gp) - 30736u));
                                        if (t) {
                                            c.budget -= 2;
                                            c.f[21] = c.f[1];
                                            if (c.budget < 0 && preempt(c)) { c.pc = 0x00287794u | kUnwind; return true; }
                                        }
                                    }
                                }
                            }
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            st32((sp0 + 320u), 0u);
                            st32((sp0 + 332u), reg(c, v0));
                            li(c, a0, sp0 + 320u);
                            ld128((sp0 + 752u) & ~15u, c.r[v0]);
                            st32((sp0 + 324u), 0u);
                            st32((sp0 + 328u), 0u);
                            c.budget -= 9;
                            st128((sp0 + 320u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x002877B8u);
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            st32((sp0 + 624u), 0u);
                            st32((sp0 + 636u), reg(c, v0));
                            li(c, a0, sp0 + 640u);
                            c.r[v0].sd[0] = sx(0x00470000u);
                            st32((sp0 + 628u), 0u);
                            c.f[20] = ld32((reg(c, v0)));
                            st32((sp0 + 632u), 0u);
                            li(c, a1, sp0 + 624u);
                            c.r[v0].sd[0] = sx(0x40600000u);
                            c.f[0] = reg(c, v0);
                            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
                            ld128((sp0 + 320u) & ~15u, c.r[v0]);
                            c.f[12] = fp::ee::mul(c.fcr31, c.f[21], c.f[0]);
                            c.budget -= 17;
                            st128((sp0 + 624u) & ~15u, c.r[v0]); CALL(0x00323B10u, 0x002877FCu);
                            c.f[12] = c.f[22];
                            li(c, a0, sp0 + 656u);
                            c.budget -= 4;
                            li(c, a1, sp0 + 640u); CALL(0x00323B10u, 0x0028780Cu);
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            ld128((sp0 + 656u) & ~15u, c.r[v1]);
                            st32((sp0 + 732u), reg(c, v0));
                            c.f[2] = ld32((reg(c, gp) - 30732u));
                            c.r[v0].sd[0] = sx(0x3FA60000u);
                            st32((sp0 + 720u), 0u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 26214ull;
                            st32((sp0 + 728u), 0u);
                            c.f[0] = reg(c, v0);
                            li(c, a1, sp0 + 724u);
                            c.f[1] = ld32((reg(c, s1)));
                            li(c, a0, sp0 + 752u);
                            c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
                            st128((sp0 + 720u) & ~15u, c.r[v1]);
                            c.f[0] = ld32((sp0 + 728u));
                            st32((reg(c, a1)), c.f[2]);
                            c.f[3] = ld32((reg(c, s0)));
                            c.f[5] = ld32((sp0 + 752u));
                            c.f[4] = ld32((sp0 + 720u));
                            c.f[2] = ld32((sp0 + 724u));
                            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                            st32((reg(c, s1)), c.f[0]);
                            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                            c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                            st32((sp0 + 752u), c.f[4]);
                            c.budget -= 27;
                            st32((reg(c, s0)), c.f[0]); CALL(0x00323E30u, 0x00287878u);
                            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
                            c.budget -= 3;
                            if (!(c.fcr31 & kFpuCondition)) {
                                c.r[v0].sd[0] = sx(0x3F800000u);
                                st32((sp0 + 304u), 0u);
                                st32((sp0 + 316u), reg(c, v0));
                                li(c, a0, sp0 + 304u);
                                ld128((sp0 + 752u) & ~15u, c.r[v0]);
                                st32((sp0 + 308u), 0u);
                                st32((sp0 + 312u), 0u);
                                c.budget -= 9;
                                st128((sp0 + 304u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x00287A3Cu);
                                c.r[v0].sd[0] = sx(0x3F800000u);
                                st32((sp0 + 576u), 0u);
                                st32((sp0 + 588u), reg(c, v0));
                                c.f[12] = c.f[20];
                                ld128((sp0 + 304u) & ~15u, c.r[v0]);
                                li(c, a0, sp0 + 592u);
                                st32((sp0 + 580u), 0u);
                                li(c, a1, sp0 + 576u);
                                st32((sp0 + 584u), 0u);
                                c.budget -= 11;
                                st128((sp0 + 576u) & ~15u, c.r[v0]); CALL(0x00323B10u, 0x00287A68u);
                                ld128((sp0 + 592u) & ~15u, c.r[v0]);
                                c.budget -= 3;
                                st128((sp0 + 752u) & ~15u, c.r[v0]);
                                if (c.budget < 0 && preempt(c)) { c.pc = 0x00287884u | kUnwind; return true; }
                            }
                            c.r[v0].d[0] = ld16((reg(c, s3) + 108u));
                            c.r[v1].d[0] = ld16((reg(c, gp) - 30728u));
                            c.budget -= 4;
                            { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_00287A74; } }
                            c.r[v0].d[0] = ld16((reg(c, s2) + 108u));
                            c.r[v1].d[0] = ld16((reg(c, gp) - 30724u));
                            c.budget -= 4;
                            { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_00287A74; } }
                            c.budget -= 2;
                            li(c, a0, sp0 + 240u); CALL(0x00137DB0u, 0x002878ACu);
                            li(c, a0, sp0 + 240u);
                            c.budget -= 3;
                            li(c, a1, reg(c, gp) - 30720u); CALL(0x00137D00u, 0x002878B8u);
                            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                            c.budget -= 3;
                            li(c, a0, sp0 + 464u); CALL(0x00137CA0u, 0x002878C4u);
                            li(c, a0, sp0 + 528u);
                            li(c, a1, sp0 + 752u);
                            c.budget -= 4;
                            li(c, a2, sp0 + 464u); CALL(0x003239D0u, 0x002878D4u);
                            li(c, a0, sp0 + 544u);
                            li(c, a1, sp0 + 528u);
                            c.budget -= 4;
                            li(c, a2, sp0 + 768u); CALL(0x00323C30u, 0x002878E4u);
                            ld128((sp0 + 544u) & ~15u, c.r[v0]);
                            st128((sp0 + 752u) & ~15u, c.r[v0]);
                            c.budget -= 2;
L_002878EC:;
                            c.f[5] = ld32((reg(c, s0)));
                            c.r[v0].sd[0] = sx(0xC0400000u);
                            c.f[0] = reg(c, v0);
                            li(c, a0, sp0 + 336u);
                            c.f[1] = ld32((sp0 + 760u));
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            c.f[4] = ld32((sp0 + 752u));
                            st32((sp0 + 348u), reg(c, v0));
                            c.f[3] = ld32((sp0 + 768u));
                            c.f[5] = fp::ee::add(c.fcr31, c.f[5], c.f[0]);
                            c.f[0] = ld32((sp0 + 776u));
                            c.f[3] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                            st32((reg(c, s0)), c.f[5]);
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                            st32((sp0 + 344u), c.f[0]);
                            c.f[2] = ld32((sp0 + 772u));
                            c.f[0] = ld32((sp0 + 756u));
                            st32((sp0 + 336u), c.f[3]);
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
                            c.budget -= 21;
                            st32((sp0 + 340u), c.f[0]); CALL(0x00323E30u, 0x00287940u);
                            c.r[v1].sd[0] = sx(0x42200000u);
                            c.f[1] = reg(c, v1);
                            c.f[4] = 0u;
                            c.f[5] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                            fpu_compare(c, fp::key(c.f[5]) <= fp::key(c.f[4]));
                            c.budget -= 7;
                            if (!(c.fcr31 & kFpuCondition)) {
                                c.f[2] = ld32((reg(c, s0)));
                                c.r[a0].sd[0] = sx(0x3E990000u);
                                c.r[a0].d[0] = c.r[a0].d[0] | 39322ull;
                                c.r[v1].sd[0] = sx(0x3E4C0000u);
                                c.f[0] = ld32((reg(c, s4)));
                                c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
                                c.f[3] = reg(c, a0);
                                c.f[1] = reg(c, v1);
                                c.facc = fp::ee::add(c.fcr31, c.f[4], c.f[2]);
                                c.f[2] = fp::ee::msub(c.fcr31, c.facc, c.f[3], c.f[5]);
                                c.facc = fp::ee::add(c.fcr31, c.f[4], c.f[0]);
                                c.f[0] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[5]);
                                st32((reg(c, s0)), c.f[2]);
                                c.budget -= 15;
                                st32((reg(c, s4)), c.f[0]);
                                if (c.budget < 0 && preempt(c)) { c.pc = 0x0028795Cu | kUnwind; return true; }
                            }
                            ld128((sp0 + 752u) & ~15u, c.r[v1]);
                            st128((reg(c, s5)) & ~15u, c.r[v1]);
                            ld128((sp0 + 768u) & ~15u, c.r[v1]);
                            st128((reg(c, s6)) & ~15u, c.r[v1]);
                            c.f[0] = ld32((reg(c, gp) - 30712u));
                            st32((reg(c, s5) + 12u), c.f[0]);
                            c.f[0] = ld32((reg(c, gp) - 30708u));
                            c.budget -= 9;
                            { const bool t = c.r[s7].d[0] == 0ull; st32((reg(c, s6) + 12u), c.f[0]);
                                if (!t) {
                                    ld128((sp0 + 880u) & ~15u, c.r[v1]);
                                    st128((reg(c, s7)) & ~15u, c.r[v1]);
                                    c.budget -= 2;
                                }
                            }
                            c.budget -= 2;
                            if (c.r[s8].d[0] == 0ull) {
                                c.r[ra].d[0] = ld64((sp0 + 160u));
                                c.budget -= 1;
                                c.f[22] = ld32((sp0 + 8u));
                                ld128((sp0 + 144u) & ~15u, c.r[s8]);
                                c.f[21] = ld32((sp0 + 4u));
                                ld128((sp0 + 128u) & ~15u, c.r[s7]);
                                c.f[20] = ld32((sp0));
                                ld128((sp0 + 112u) & ~15u, c.r[s6]);
                                ld128((sp0 + 96u) & ~15u, c.r[s5]);
                                ld128((sp0 + 80u) & ~15u, c.r[s4]);
                                ld128((sp0 + 64u) & ~15u, c.r[s3]);
                                ld128((sp0 + 48u) & ~15u, c.r[s2]);
                                ld128((sp0 + 32u) & ~15u, c.r[s1]);
                                ld128((sp0 + 16u) & ~15u, c.r[s0]);
                                c.budget -= 14;
                                { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 896u);  c.pc = to; return true; }
                            }
                            ld128((sp0 + 864u) & ~15u, c.r[v1]);
                            st128((reg(c, s8)) & ~15u, c.r[v1]);
                            c.budget -= 4;
                            c.r[ra].d[0] = ld64((sp0 + 160u));
                            c.f[22] = ld32((sp0 + 8u));
                            ld128((sp0 + 144u) & ~15u, c.r[s8]);
                            c.f[21] = ld32((sp0 + 4u));
                            ld128((sp0 + 128u) & ~15u, c.r[s7]);
                            c.f[20] = ld32((sp0));
                            ld128((sp0 + 112u) & ~15u, c.r[s6]);
                            ld128((sp0 + 96u) & ~15u, c.r[s5]);
                            ld128((sp0 + 80u) & ~15u, c.r[s4]);
                            ld128((sp0 + 64u) & ~15u, c.r[s3]);
                            ld128((sp0 + 48u) & ~15u, c.r[s2]);
                            ld128((sp0 + 32u) & ~15u, c.r[s1]);
                            ld128((sp0 + 16u) & ~15u, c.r[s0]);
                            c.budget -= 14;
                            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 896u);  c.pc = to; return true; }
L_00287A74:;
                            c.budget -= 2;
                            li(c, a0, sp0 + 176u); CALL(0x00137DB0u, 0x00287A7Cu);
                            li(c, a0, sp0 + 176u);
                            c.budget -= 3;
                            li(c, a1, reg(c, gp) - 30716u); CALL(0x00137D00u, 0x00287A88u);
                            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
                            c.budget -= 3;
                            li(c, a0, sp0 + 352u); CALL(0x00137CA0u, 0x00287A94u);
                            li(c, a0, sp0 + 416u);
                            li(c, a1, sp0 + 752u);
                            c.budget -= 4;
                            li(c, a2, sp0 + 352u); CALL(0x003239D0u, 0x00287AA4u);
                            li(c, a0, sp0 + 432u);
                            li(c, a1, sp0 + 416u);
                            c.budget -= 4;
                            li(c, a2, sp0 + 768u); CALL(0x00323C30u, 0x00287AB4u);
                            ld128((sp0 + 432u) & ~15u, c.r[v0]);
                            c.budget -= 3;
                            { const bool t = 0ull == 0ull; st128((sp0 + 752u) & ~15u, c.r[v0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002878ECu | kUnwind; return true; } goto L_002878EC; } }
                        }
                    }
                }
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 160u));
    c.budget -= 1;
    c.f[22] = ld32((sp0 + 8u));
    ld128((sp0 + 144u) & ~15u, c.r[s8]);
    c.f[21] = ld32((sp0 + 4u));
    ld128((sp0 + 128u) & ~15u, c.r[s7]);
    c.f[20] = ld32((sp0));
    ld128((sp0 + 112u) & ~15u, c.r[s6]);
    ld128((sp0 + 96u) & ~15u, c.r[s5]);
    ld128((sp0 + 80u) & ~15u, c.r[s4]);
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 14;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 896u);  c.pc = to; return true; }
}

// FUN_00287B50: con x = u16(a0+228) (valor original). Bloque A (solo si x != 4): pone 0 en +100, +104 y el byte +96 de *(gp-28968), 1.0 en
// +84; u16(a0+228) = 4, u16(a0+64) = 0xFFFF; con g = *(gp-28968), v = *(*(g+132)) y r = *(v+256), llama *(*(r+16)+28)(r, 1); pone u8(a0+288) = 0,
// u8(a0+136) = 1, *a0 = 0, *(a0+4) = 0 y *(a0+12) = 0x42700000. Bloque B (solo si *(a1+96) != *(a0+8)): *(a0+8) = a1, *(a0+12) = 0x42700000,
// u16(a0+16) = 0xFFFF, u16(a0+56) = 0xFFFF, *(a0+20..52) con 0/1.0 y las Vec4 (0, 0, 0, 1.0) en a0+96 y a0+112. Bloque C (dentro de B, solo si x == 0):
// u16 1 en a1+108 y a1+110, u16 2 en *(a1+96)+108 y +110 y, si *(a0+8) != 0, llama FUN_002873A0(a0, sp+80, sp+64, 0, 0) y copia sus dos
// Vec4 de salida a a0+240 y a0+256. Evidencia: traduccion. Confianza: baja.
bool fight_camera_follow_pair_00287B50(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    li(c, a2, 4u);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a1);
    c.r[v1].d[0] = ld16(reg(c, a0) + camara_pelea::modo);
    c.r[s0].d[0] = c.r[v1].d[0] ^ 0ull;
    c.budget -= 12;
    c.r[s0].d[0] = c.r[s0].d[0] < 1ull ? 1ull : 0ull;
    if (c.r[v1].d[0] != c.r[a2].d[0]) {
        li(c, a0, ld32(reg(c, gp) - 28968u));
        li(c, v1, 0x3F800000u);
        li(c, v0, 65535u);
        st32(reg(c, a0) + 104u, 0u);
        st32(reg(c, a0) + 100u, 0u);
        st8(reg(c, a0) + 96u, 0u);
        st32(reg(c, a0) + 84u, reg(c, v1));
        st16(reg(c, s2) + camara_pelea::modo, static_cast<std::uint16_t>(reg(c, a2)));
        st16(reg(c, s2) + camara_pelea::animacion, static_cast<std::uint16_t>(reg(c, v0)));
        li(c, v0, ld32(reg(c, gp) - 28968u));
        li(c, v0, ld32(reg(c, v0) + 132u));
        li(c, v0, ld32(reg(c, v0)));
        li(c, a0, ld32(reg(c, v0) + 256u));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 17;
        li(c, a1, 1u);
        if (!jalv(c, 0x00287CB8u, depth)) return true;
        st8(reg(c, s2) + 288u, 0u);
        li(c, v1, 1u);
        st8(reg(c, s2) + 136u, static_cast<std::uint8_t>(reg(c, v1)));
        st32(reg(c, s2), 0u);
        li(c, v1, 0x42700000u);
        st32(reg(c, s2) + 4u, 0u);
        c.budget -= 8;
        st32(reg(c, s2) + 12u, reg(c, v1));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00287B80u | kUnwind;
            return true;
        }
    }
    // 0x287B80
    li(c, a0, ld32(reg(c, s1) + 96u));
    li(c, v1, ld32(reg(c, s2) + camara_pelea::luchador));
    c.budget -= 4;
    bool skip_ra_reload = false;
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        li(c, a3, 0x3F800000u);
        st32(t + 96u, 0u);
        st32(t + 100u, 0u);
        li(c, a1, 0u - 1u);
        st32(t + 104u, 0u);
        li(c, a0, 0x42700000u);
        st32(t + 108u, reg(c, a3));
        c.f[1] = 0u;
        ld128((t + 96u) & ~15u, c.r[a2]);
        c.f[0] = reg(c, a3);
        st32(reg(c, s2) + camara_pelea::luchador, reg(c, s1));
        c.r[v1].d[0] = 65535ull;
        st128((reg(c, s2) + 112u) & ~15u, c.r[a2]);
        st128((reg(c, s2) + 96u) & ~15u, c.r[a2]);
        st16(reg(c, s2) + 16u, static_cast<std::uint16_t>(reg(c, a1)));
        st32(reg(c, s2) + 20u, 0u);
        st32(reg(c, s2) + 24u, reg(c, a3));
        st32(reg(c, s2) + 28u, reg(c, a3));
        st32(reg(c, s2) + 32u, 0u);
        st32(reg(c, s2) + 36u, 0u);
        st32(reg(c, s2) + 40u, 0u);
        st32(reg(c, s2) + 44u, 0u);
        st32(reg(c, s2) + 48u, 0u);
        st32(reg(c, s2) + 52u, 0u);
        st32(reg(c, s2) + 12u, reg(c, a0));
        c.budget -= 27;
        st16(reg(c, s2) + 56u, static_cast<std::uint16_t>(reg(c, v1)));
        if (c.r[s0].d[0] != 0ull) {
            li(c, v1, 1u);
            li(c, a0, 2u);
            st16(reg(c, s1) + 108u, static_cast<std::uint16_t>(reg(c, v1)));
            st16(reg(c, s1) + 110u, static_cast<std::uint16_t>(reg(c, v1)));
            li(c, v1, ld32(reg(c, s1) + 96u));
            st16(reg(c, v1) + 108u, static_cast<std::uint16_t>(reg(c, a0)));
            st16(reg(c, v1) + 110u, static_cast<std::uint16_t>(reg(c, a0)));
            li(c, v1, ld32(reg(c, s2) + camara_pelea::luchador));
            c.budget -= 10;
            if (c.r[v1].d[0] != 0ull) {
                st32(t + 80u, c.f[1]);
                move(c, a0, s2);
                st32(t + 84u, c.f[1]);
                li(c, a1, t + 80u);
                st32(t + 88u, c.f[1]);
                li(c, a2, t + 64u);
                st32(t + 92u, c.f[0]);
                li(c, a3, 0u);
                st32(t + 76u, c.f[0]);
                li(c, t0, 0u);
                st32(t + 64u, c.f[1]);
                st32(t + 68u, c.f[1]);
                c.budget -= 14;
                st32(t + 72u, c.f[1]);
                CALL(0x002873A0u, 0x00287C5Cu);
                ld128((t + 80u) & ~15u, c.r[v1]);
                st128((reg(c, s2) + camara_pelea::ojo) & ~15u, c.r[v1]);
                ld128((t + 64u) & ~15u, c.r[v1]);
                st128((reg(c, s2) + camara_pelea::objetivo) & ~15u, c.r[v1]);
                c.budget -= 6;
                skip_ra_reload = true;
            }
        }
    }
    restore_ra(c, 48);
    if (!skip_ra_reload) c.budget -= 1;
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 128);
}

// FUN_00287CF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 288000. Evidencia: traduccion. Confianza: baja.
bool vec_func_00287CF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 16u), c.r[ra].d[0]);
    st128((sp0) & ~15u, c.r[s0]);
    li(c, v1, ld32((reg(c, a0) + camara_pelea::luchador)));
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            li(c, a1, sp0 + 48u);
            li(c, a2, sp0 + 32u);
            st32((sp0 + 60u), reg(c, v0));
            st32((sp0 + 44u), reg(c, v0));
            st32((sp0 + 48u), 0u);
            st32((sp0 + 52u), 0u);
            st32((sp0 + 56u), 0u);
            st32((sp0 + 32u), 0u);
            st32((sp0 + 36u), 0u);
            c.budget -= 12;
            st32((sp0 + 40u), 0u); CALL(0x00288000u, 0x00287D38u);
            ld128((sp0 + 48u) & ~15u, c.r[v1]);
            st128((reg(c, s0) + camara_pelea::ojo) & ~15u, c.r[v1]);
            ld128((sp0 + 32u) & ~15u, c.r[v1]);
            st128((reg(c, s0) + camara_pelea::objetivo) & ~15u, c.r[v1]);
            c.budget -= 4;
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 16u));
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_00288000: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146250, 322CE0, 3239D0, 323C30, 323E30; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool vec_func_00288000(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 464u); sp0 = reg(c, sp);
    st64((sp0 + 80u), c.r[ra].d[0]);
    st128((sp0 + 64u) & ~15u, c.r[s3]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0] + 0ull;
    st32((sp0), c.f[20]);
    li(c, a1, ld32((reg(c, a0) + camara_pelea::luchador)));
    li(c, t9, ld32((reg(c, a1) + luchador::tabla_virtual)));
    li(c, s0, ld32((reg(c, a1) + luchador::puntero_nodo)));
    li(c, t9, ld32((reg(c, t9) + 60u)));
    c.budget -= 16;
    li(c, a0, sp0 + 400u); VCALL(0x00288040u);
    c.r[v0].sd[0] = sx(0xC2700000u);
    li(c, a0, sp0 + 320u);
    st32((sp0 + 392u), reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 384u), 0u);
    st32((sp0 + 396u), reg(c, v0));
    c.budget -= 8;
    st32((sp0 + 388u), 0u); CALL(0x00322CE0u, 0x00288060u);
    ld128((reg(c, s0)) & ~15u, c.r[a3]);
    li(c, a2, sp0 + 320u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 272u), 0u);
    st32((sp0 + 276u), 0u);
    li(c, a0, sp0 + 224u);
    st32((sp0 + 280u), 0u);
    li(c, a1, sp0 + 384u);
    st32((sp0 + 284u), reg(c, v1));
    ld128((sp0 + 272u) & ~15u, c.r[v0]);
    st128((reg(c, a2)) & ~15u, c.r[a3]);
    ld128((reg(c, s0) + 16u) & ~15u, c.r[a3]);
    st128((reg(c, a2) + 16u) & ~15u, c.r[a3]);
    ld128((reg(c, s0) + 32u) & ~15u, c.r[a3]);
    st128((reg(c, a2) + 32u) & ~15u, c.r[a3]);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[a3]);
    st128((reg(c, a2) + 48u) & ~15u, c.r[a3]);
    st128((sp0 + 368u) & ~15u, c.r[v0]);
    st32((sp0 + 220u), reg(c, v1));
    st32((sp0 + 208u), 0u);
    st32((sp0 + 212u), 0u);
    st32((sp0 + 216u), 0u);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
    c.budget -= 25;
    st128((sp0 + 208u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002880C4u);
    li(c, a0, sp0 + 240u);
    li(c, a1, sp0 + 224u);
    c.budget -= 4;
    li(c, a2, sp0 + 208u); CALL(0x00323C30u, 0x002880D4u);
    c.r[v0].sd[0] = sx(0xC1B00000u);
    c.r[a2].sd[0] = sx(0x3F800000u);
    c.f[9] = reg(c, v0);
    ld128((sp0 + 240u) & ~15u, c.r[a1]);
    li(c, v1, sp0 + 448u);
    st32((sp0 + 192u), 0u);
    c.r[v0].sd[0] = sx(0xC0000000u);
    st32((sp0 + 196u), 0u);
    c.f[4] = reg(c, v0);
    st32((sp0 + 200u), 0u);
    st32((sp0 + 204u), reg(c, a2));
    c.f[12] = 0u;
    c.r[v0].sd[0] = sx(0x3DCC0000u);
    st32((sp0 + 316u), reg(c, a2));
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    st128((sp0 + 384u) & ~15u, c.r[a1]);
    c.f[7] = reg(c, v0);
    st32((sp0 + 300u), reg(c, a2));
    c.f[0] = ld32((sp0 + 384u));
    st32((sp0 + 160u), 0u);
    ld128((reg(c, v1)) & ~15u, c.r[v0]);
    c.f[10] = ld32((sp0 + 388u));
    c.f[8] = ld32((sp0 + 392u));
    st32((sp0 + 164u), 0u);
    st32((sp0 + 168u), 0u);
    li(c, a0, sp0 + 112u);
    st32((sp0 + 172u), reg(c, a2));
    st32((sp0 + 188u), reg(c, a2));
    c.f[11] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
    st32((sp0 + 144u), 0u);
    st128((sp0 + 192u) & ~15u, c.r[v0]);
    st128((sp0 + 160u) & ~15u, c.r[v0]);
    st32((sp0 + 148u), 0u);
    c.f[5] = ld32((sp0 + 196u));
    st32((sp0 + 152u), 0u);
    c.f[3] = ld32((sp0 + 200u));
    st32((sp0 + 156u), reg(c, a2));
    c.f[9] = fp::ee::add(c.fcr31, c.f[10], c.f[9]);
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    st32((sp0 + 292u), c.f[4]);
    c.f[4] = fp::ee::add(c.fcr31, c.f[8], c.f[12]);
    c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[12]);
    c.f[6] = ld32((sp0 + 192u));
    st32((sp0 + 312u), c.f[4]);
    st32((sp0 + 304u), c.f[11]);
    st32((sp0 + 308u), c.f[9]);
    st32((sp0 + 296u), c.f[3]);
    c.f[2] = ld32((sp0 + 160u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[6], c.f[12]);
    st32((sp0 + 288u), c.f[4]);
    c.f[3] = ld32((reg(c, s3) + 96u));
    c.f[6] = ld32((reg(c, s3) + camara_pelea::dt));
    c.f[1] = ld32((sp0 + 164u));
    c.f[4] = ld32((reg(c, s3) + 100u));
    c.f[0] = ld32((sp0 + 168u));
    c.f[5] = ld32((reg(c, s3) + 104u));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
    c.f[6] = fp::ee::mul(c.fcr31, c.f[7], c.f[6]);
    c.facc = fp::ee::add(c.fcr31, c.f[12], c.f[3]);
    c.f[2] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[2]);
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[4]);
    c.facc = fp::ee::add(c.fcr31, c.f[12], c.f[4]);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[1]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[5]);
    c.facc = fp::ee::add(c.fcr31, c.f[12], c.f[5]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[0]);
    st32((sp0 + 176u), c.f[2]);
    st32((sp0 + 180u), c.f[1]);
    st32((sp0 + 184u), c.f[0]);
    ld128((sp0 + 176u) & ~15u, c.r[v0]);
    st128((reg(c, s3) + 96u) & ~15u, c.r[v0]);
    ld128((reg(c, v1)) & ~15u, c.r[v0]);
    c.f[5] = ld32((reg(c, s3) + 104u));
    c.f[3] = ld32((reg(c, s3) + 100u));
    c.f[1] = ld32((reg(c, s3) + 96u));
    st128((sp0 + 144u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 152u));
    c.f[2] = ld32((sp0 + 148u));
    st32((sp0 + 124u), reg(c, a2));
    c.f[0] = ld32((sp0 + 144u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 120u), c.f[4]);
    st32((sp0 + 116u), c.f[2]);
    c.budget -= 87;
    st32((sp0 + 112u), c.f[0]); CALL(0x00323E30u, 0x00288230u);
    c.f[20] = c.f[0];
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[4] = ld32((sp0 + 296u));
    li(c, a0, sp0 + 96u);
    c.f[5] = ld32((reg(c, s3) + camara_pelea::objetivo + 8u));
    c.f[2] = ld32((sp0 + 292u));
    c.f[3] = ld32((reg(c, s3) + camara_pelea::objetivo + 4u));
    c.f[1] = ld32((reg(c, s3) + camara_pelea::objetivo));
    c.f[0] = ld32((sp0 + 288u));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[5]);
    st32((sp0 + 108u), reg(c, v0));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    st32((sp0 + 104u), c.f[4]);
    st32((sp0 + 100u), c.f[2]);
    c.budget -= 17;
    st32((sp0 + 96u), c.f[0]); CALL(0x00323E30u, 0x00288274u);
    c.r[v0].sd[0] = sx(0x3F330000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 13107ull;
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[1]));
    c.budget -= 7;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00288374; } }
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 6;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00288374; } }
    c.f[2] = ld32((reg(c, s3) + 88u));
    c.r[v0].sd[0] = sx(0x3DCC0000u);
    c.f[0] = 0u;
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
    c.f[1] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
    c.f[0] = c.f[2] ^ fp::kSign;
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[0]);
    st32((reg(c, s3) + 88u), c.f[0]);
    c.budget -= 10;
L_002882D0:;
    c.f[1] = ld32((reg(c, s3) + 88u));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 6;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.budget -= 2;
        st32((reg(c, s3) + 88u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x002882E8u | kUnwind; return true; }
    }
    c.f[1] = ld32((reg(c, s3) + 88u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 7;
    if (!(c.fcr31 & kFpuCondition)) {
        c.budget -= 2;
        st32((reg(c, s3) + 88u), c.f[0]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x00288304u | kUnwind; return true; }
    }
    c.r[v0].sd[0] = sx(0x41980000u);
    li(c, a0, sp0 + 304u);
    c.f[12] = reg(c, v0);
    li(c, a1, sp0 + 288u);
    c.budget -= 6;
    c.f[13] = c.f[12]; CALL(0x00146250u, 0x0028831Cu);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 128u), 0u);
    st32((sp0 + 140u), reg(c, v0));
    li(c, a0, sp0 + 304u);
    c.r[v0].sd[0] = sx(0x41980000u);
    st32((sp0 + 132u), 0u);
    c.f[12] = reg(c, v0);
    st32((sp0 + 136u), 0u);
    li(c, a1, sp0 + 128u);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v0]);
    c.f[13] = c.f[12];
    c.budget -= 13;
    st128((sp0 + 128u) & ~15u, c.r[v0]); CALL(0x00146250u, 0x00288350u);
    ld128((sp0 + 304u) & ~15u, c.r[v1]);
    st128((reg(c, s2)) & ~15u, c.r[v1]);
    ld128((sp0 + 288u) & ~15u, c.r[v1]);
    st128((reg(c, s1)) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, gp) - 30756u));
    st32((reg(c, s2) + 12u), c.f[0]);
    c.f[0] = ld32((reg(c, gp) - 30752u));
    c.budget -= 9;
    st32((reg(c, s1) + 12u), c.f[0]);
    c.r[ra].d[0] = ld64((sp0 + 80u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 64u) & ~15u, c.r[s3]);
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 8;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 464u);  c.pc = to; return true; }
L_00288374:;
    c.f[3] = ld32((reg(c, s3) + 88u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[0] = 0u;
    c.f[2] = reg(c, v0);
    c.r[v0].sd[0] = sx(0x3CA30000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[3]);
    c.f[1] = reg(c, v0);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[0]);
    c.budget -= 13;
    { const bool t = 0ull == 0ull; st32((reg(c, s3) + 88u), c.f[0]);  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x002882D0u | kUnwind; return true; } goto L_002882D0; } }
}

// FUN_002883E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2B0C20; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_follow_single_002883E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    c.r[s0].d[0] = c.r[a1].d[0] + 0ull;
    c.budget -= 8;
    c.r[a0].d[0] = c.r[s0].d[0] + 0ull; CALL(0x002B0C20u, 0x00288400u);
    c.r[v1].d[0] = ld16((reg(c, v0) + 60u));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[v1].d[0] = ld16((reg(c, s1) + camara_pelea::modo));
        li(c, a2, 0u + 3u);
        c.budget -= 4;
        if (c.r[v1].d[0] != c.r[a2].d[0]) {
            li(c, a0, ld32((reg(c, gp) - 28968u)));
            c.r[v1].sd[0] = sx(0x3F800000u);
            c.r[v0].d[0] = 0ull | 65535ull;
            st32((reg(c, a0) + 104u), 0u);
            st32((reg(c, a0) + 100u), 0u);
            st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
            st32((reg(c, a0) + 84u), reg(c, v1));
            st16((reg(c, s1) + camara_pelea::modo), static_cast<std::uint16_t>(reg(c, a2)));
            st16((reg(c, s1) + camara_pelea::animacion), static_cast<std::uint16_t>(reg(c, v0)));
            li(c, v0, ld32((reg(c, gp) - 28968u)));
            li(c, v0, ld32((reg(c, v0) + 132u)));
            li(c, v0, ld32((reg(c, v0))));
            li(c, a0, ld32((reg(c, v0) + 256u)));
            li(c, t9, ld32((reg(c, a0) + 16u)));
            li(c, t9, ld32((reg(c, t9) + 28u)));
            c.budget -= 17;
            li(c, a1, 0u + 1u); VCALL(0x00288468u);
            st8((reg(c, s1) + 288u), static_cast<std::uint8_t>(0u));
            li(c, v1, 0u + 1u);
            st8((reg(c, s1) + 136u), static_cast<std::uint8_t>(reg(c, v1)));
            st32((reg(c, s1)), 0u);
            st32((reg(c, s1) + 4u), 0u);
            li(c, v1, ld32((reg(c, s0) + 80u)));
            ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
            st128((reg(c, s1) + 96u) & ~15u, c.r[v1]);
            c.budget -= 10;
            st32((reg(c, s1) + 88u), 0u);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x0028841Cu | kUnwind; return true; }
        }
        c.budget -= 2;
        st32((reg(c, s1) + camara_pelea::luchador), reg(c, s0));
    }
    c.r[ra].d[0] = ld64((sp0 + 32u));
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 64u);  c.pc = to; return true; }
}

// FUN_002884B0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1474E0, 1FD0B0, 285F60, 285FA0, 2886C0, 323B10; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_mode_02_002884B0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    st64((sp0 + 32u), c.r[ra].d[0]);
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    st32((sp0), c.f[20]);
    li(c, v0, ld32((reg(c, a0) + 8u)));
    c.budget -= 7;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0] + 0ull;
        if (!t) {
            c.r[v1].sd[0] = sx(0x3F800000u);
            st32((sp0 + 192u), 0u);
            st32((sp0 + 196u), 0u);
            li(c, a1, sp0 + 192u);
            st32((sp0 + 200u), 0u);
            li(c, a2, sp0 + 176u);
            st32((sp0 + 204u), reg(c, v1));
            ld128((reg(c, s0) + 240u) & ~15u, c.r[v0]);
            st128((sp0 + 192u) & ~15u, c.r[v0]);
            st32((sp0 + 188u), reg(c, v1));
            st32((sp0 + 176u), 0u);
            st32((sp0 + 180u), 0u);
            st32((sp0 + 184u), 0u);
            ld128((reg(c, s0) + 256u) & ~15u, c.r[v0]);
            c.budget -= 16;
            st128((sp0 + 176u) & ~15u, c.r[v0]); CALL(0x002886C0u, 0x0028850Cu);
            c.f[1] = ld32((reg(c, s0) + 232u));
            c.r[v1].sd[0] = sx(0x3D8F0000u);
            c.r[v1].d[0] = c.r[v1].d[0] | 23593ull;
            c.f[2] = reg(c, v1);
            c.f[0] = 0u;
            c.f[20] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
            fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
            c.budget -= 10;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00288608; } }
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.f[0] = reg(c, v0);
            fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
            c.budget -= 6;
            { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_002885FC; } }
            li(c, a0, sp0 + 160u);
            li(c, a1, sp0 + 192u);
            c.budget -= 4;
            li(c, a2, reg(c, s0) + 240u); CALL(0x00285FA0u, 0x0028855Cu);
            c.f[12] = c.f[20];
            li(c, a0, sp0 + 128u);
            c.budget -= 4;
            li(c, a1, sp0 + 160u); CALL(0x00323B10u, 0x0028856Cu);
            li(c, a0, sp0 + 144u);
            c.budget -= 3;
            li(c, a1, sp0 + 128u); CALL(0x001FD0B0u, 0x00288578u);
            li(c, a0, sp0 + 112u);
            li(c, a1, reg(c, s0) + 240u);
            c.budget -= 4;
            li(c, a2, sp0 + 144u); CALL(0x00285F60u, 0x00288588u);
            li(c, a0, reg(c, s0) + 240u);
            c.budget -= 3;
            li(c, a1, sp0 + 112u); CALL(0x001474E0u, 0x00288594u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.f[1] = ld32((reg(c, s0) + 232u));  if (t) { goto L_0028860C; } }
        }
    }
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    c.r[v1].sd[0] = sx(0x3F800000u);
    c.r[v0].d[0] = 0ull | 65535ull;
    st32((reg(c, a0) + 104u), 0u);
    st32((reg(c, a0) + 100u), 0u);
    st8((reg(c, a0) + 96u), static_cast<std::uint8_t>(0u));
    st32((reg(c, a0) + 84u), reg(c, v1));
    st16((reg(c, s0) + 228u), static_cast<std::uint16_t>(0u));
    st16((reg(c, s0) + 64u), static_cast<std::uint16_t>(reg(c, v0)));
    li(c, v0, ld32((reg(c, gp) - 28968u)));
    li(c, v0, ld32((reg(c, v0) + 132u)));
    li(c, v0, ld32((reg(c, v0))));
    li(c, a0, ld32((reg(c, v0) + 256u)));
    li(c, t9, ld32((reg(c, a0) + 16u)));
    li(c, t9, ld32((reg(c, t9) + 28u)));
    c.budget -= 17;
    li(c, a1, 0u + 1u); VCALL(0x002885E0u);
    st8((reg(c, s0) + 288u), static_cast<std::uint8_t>(0u));
    li(c, v1, 0u + 1u);
    st8((reg(c, s0) + 136u), static_cast<std::uint8_t>(reg(c, v1)));
    st32((reg(c, s0)), 0u);
    st32((reg(c, s0) + 4u), 0u);
    c.budget -= 7;
    st32((reg(c, s0) + 8u), 0u);
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
L_002885FC:;
    li(c, a0, reg(c, s0) + 240u);
    c.budget -= 3;
    li(c, a1, sp0 + 192u); CALL(0x001474E0u, 0x00288608u);
L_00288608:;
    c.f[1] = ld32((reg(c, s0) + 232u));
    c.budget -= 1;
L_0028860C:;
    c.r[v1].sd[0] = sx(0x3D8F0000u);
    c.r[v1].d[0] = c.r[v1].d[0] | 23593ull;
    c.f[2] = reg(c, v1);
    c.f[0] = 0u;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
    fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
    c.budget -= 9;
    if ((c.fcr31 & kFpuCondition) == 0) {
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[20]) < fp::key(c.f[0]));
        c.budget -= 6;
        if (!(!(c.fcr31 & kFpuCondition))) {
            li(c, a0, sp0 + 96u);
            li(c, a1, sp0 + 176u);
            c.budget -= 4;
            li(c, a2, reg(c, s0) + 256u); CALL(0x00285FA0u, 0x00288658u);
            c.f[12] = c.f[20];
            li(c, a0, sp0 + 64u);
            c.budget -= 4;
            li(c, a1, sp0 + 96u); CALL(0x00323B10u, 0x00288668u);
            li(c, a0, sp0 + 80u);
            c.budget -= 3;
            li(c, a1, sp0 + 64u); CALL(0x001FD0B0u, 0x00288674u);
            li(c, a0, sp0 + 48u);
            li(c, a1, reg(c, s0) + 256u);
            c.budget -= 4;
            li(c, a2, sp0 + 80u); CALL(0x00285F60u, 0x00288684u);
            li(c, a0, reg(c, s0) + 256u);
            c.budget -= 3;
            li(c, a1, sp0 + 48u); CALL(0x001474E0u, 0x00288690u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64((sp0 + 32u));
            c.f[20] = ld32((sp0));
            ld128((sp0 + 16u) & ~15u, c.r[s0]);
            c.budget -= 4;
            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
        }
        li(c, a0, reg(c, s0) + 256u);
        c.budget -= 3;
        li(c, a1, sp0 + 176u); CALL(0x001474E0u, 0x002886A4u);
    }
    c.r[ra].d[0] = ld64((sp0 + 32u));
    c.budget -= 1;
    c.f[20] = ld32((sp0));
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 4;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
}

// FUN_002886C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1479B0, 2B0C30, 323B10, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_002886C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s3]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    li(c, a0, ld32((reg(c, a0) + 8u)));
    c.budget -= 11;
    c.r[s1].d[0] = c.r[a2].d[0] + 0ull; CALL(0x002B0C30u, 0x002886ECu);
    li(c, s0, ld32((reg(c, v0) + 17004u)));
    c.budget -= 3;
    if (c.r[s0].d[0] != 0ull) {
        c.f[12] = 0u;
        li(c, a0, sp0 + 208u);
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        li(c, a2, 0u - 1u);
        c.budget -= 6;
        st8((reg(c, s3) + 136u), static_cast<std::uint8_t>(0u)); CALL(0x001479B0u, 0x00288710u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
        c.f[12] = reg(c, v0);
        li(c, a0, sp0 + 192u);
        c.budget -= 6;
        li(c, a2, 0u - 1u); CALL(0x001479B0u, 0x00288728u);
        li(c, v1, ld32((reg(c, s3) + 8u)));
        c.r[v0].sd[0] = sx(0x3F800000u);
        c.f[5] = ld32((sp0 + 208u));
        st32((sp0 + 108u), reg(c, v0));
        c.f[4] = ld32((sp0 + 192u));
        li(c, a0, sp0 + 80u);
        c.f[3] = ld32((sp0 + 212u));
        c.f[2] = ld32((sp0 + 196u));
        c.f[1] = ld32((sp0 + 216u));
        li(c, s0, ld32((reg(c, v1) + 80u)));
        c.f[0] = ld32((sp0 + 200u));
        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
        st32((sp0 + 92u), reg(c, v0));
        st32((sp0 + 80u), 0u);
        st32((sp0 + 84u), 0u);
        st32((sp0 + 88u), 0u);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
        st32((sp0 + 96u), c.f[4]);
        st32((sp0 + 100u), c.f[2]);
        st32((sp0 + 104u), c.f[0]);
        ld128((sp0 + 96u) & ~15u, c.r[v0]);
        c.budget -= 24;
        st128((sp0 + 80u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x00288788u);
        c.r[v0].sd[0] = sx(0x3F800000u);
        st32((sp0 + 112u), 0u);
        st32((sp0 + 124u), reg(c, v0));
        li(c, a0, sp0 + 128u);
        c.r[v0].sd[0] = sx(0x42200000u);
        st32((sp0 + 116u), 0u);
        c.f[12] = reg(c, v0);
        st32((sp0 + 120u), 0u);
        li(c, a1, sp0 + 112u);
        ld128((sp0 + 80u) & ~15u, c.r[v0]);
        c.budget -= 12;
        st128((sp0 + 112u) & ~15u, c.r[v0]); CALL(0x00323B10u, 0x002887B8u);
        c.r[v1].sd[0] = sx(0x41F00000u);
        c.r[a0].sd[0] = sx(0x3F800000u);
        c.f[2] = reg(c, v1);
        st32((sp0 + 156u), reg(c, a0));
        c.f[10] = reg(c, a0);
        st32((sp0 + 172u), reg(c, a0));
        c.r[v1].sd[0] = sx(0x41200000u);
        st32((sp0 + 188u), reg(c, a0));
        c.f[0] = reg(c, v1);
        ld128((sp0 + 128u) & ~15u, c.r[a0]);
        st32((sp0 + 144u), 0u);
        c.r[v1].sd[0] = sx(0x42700000u);
        st32((sp0 + 148u), 0u);
        c.f[3] = reg(c, v1);
        st32((sp0 + 152u), 0u);
        st32((sp0 + 160u), 0u);
        c.r[v1].sd[0] = sx(0x41A00000u);
        st32((sp0 + 164u), 0u);
        c.f[1] = reg(c, v1);
        st128((sp0 + 144u) & ~15u, c.r[a0]);
        st32((sp0 + 168u), 0u);
        c.f[8] = ld32((sp0 + 144u));
        ld128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
        c.f[6] = ld32((sp0 + 148u));
        c.f[4] = ld32((sp0 + 152u));
        st128((sp0 + 160u) & ~15u, c.r[v1]);
        c.f[9] = ld32((sp0 + 160u));
        c.f[7] = ld32((sp0 + 164u));
        c.f[5] = ld32((sp0 + 168u));
        c.f[8] = fp::ee::add(c.fcr31, c.f[9], c.f[8]);
        c.f[6] = fp::ee::add(c.fcr31, c.f[7], c.f[6]);
        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
        st32((sp0 + 176u), c.f[8]);
        st32((sp0 + 180u), c.f[6]);
        st32((sp0 + 184u), c.f[4]);
        ld128((sp0 + 176u) & ~15u, c.r[v1]);
        st128((reg(c, s2)) & ~15u, c.r[v1]);
        ld128((sp0 + 192u) & ~15u, c.r[v1]);
        st128((reg(c, s1)) & ~15u, c.r[v1]);
        c.f[4] = ld32((reg(c, s0) + 52u));
        st32((reg(c, s1) + 4u), c.f[4]);
        c.f[4] = ld32((reg(c, s2) + 4u));
        c.f[2] = fp::ee::sub(c.fcr31, c.f[4], c.f[2]);
        st32((reg(c, s2) + 4u), c.f[2]);
        c.f[2] = ld32((reg(c, s1) + 4u));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[2], c.f[0]);
        st32((reg(c, s1) + 4u), c.f[0]);
        c.f[2] = ld32((reg(c, s3) + 68u));
        c.f[0] = ld32((reg(c, s2) + 4u));
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
        c.f[2] = fp::ee::sub(c.fcr31, c.f[10], c.f[2]);
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        st32((reg(c, s2) + 4u), c.f[0]);
        c.f[0] = ld32((reg(c, s1) + 4u));
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        st32((reg(c, s1) + 4u), c.f[0]);
        li(c, v1, ld32((reg(c, gp) - 28968u)));
        c.f[0] = ld32((reg(c, s3) + 68u));
        c.f[1] = ld32((reg(c, v1) + combate::dt));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[3]));
        c.budget -= 64;
        { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s3) + 68u), c.f[0]);
            if (!t) {
                st32((reg(c, s3) + 68u), c.f[3]);
                c.budget -= 1;
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    ld128((sp0 + 48u) & ~15u, c.r[s3]);
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 224u);  c.pc = to; return true; }
}

// FUN_002888E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1479B0, 323B10, 323F00. Evidencia: traduccion. Confianza: baja.
bool vec_func_002888E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    st64((sp0 + 48u), c.r[ra].d[0]);
    c.f[12] = 0u;
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0] + 0ull;
    c.r[s0].d[0] = c.r[a2].d[0] + 0ull;
    li(c, a0, sp0 + 192u);
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    c.budget -= 13;
    li(c, a2, 0u - 1u); CALL(0x001479B0u, 0x00288914u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.r[a1].d[0] = c.r[s0].d[0] + 0ull;
    c.f[12] = reg(c, v0);
    li(c, a0, sp0 + 176u);
    c.budget -= 6;
    li(c, a2, 0u - 1u); CALL(0x001479B0u, 0x0028892Cu);
    c.f[1] = ld32((sp0 + 192u));
    li(c, s0, ld32((reg(c, s2) + luchador::puntero_nodo)));
    c.f[0] = ld32((sp0 + 176u));
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[3] = ld32((sp0 + 196u));
    st32((sp0 + 92u), reg(c, v0));
    c.f[2] = ld32((sp0 + 180u));
    li(c, a0, sp0 + 64u);
    st32((sp0 + 76u), reg(c, v0));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 64u), 0u);
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    c.f[1] = ld32((sp0 + 200u));
    c.f[0] = ld32((sp0 + 184u));
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 80u), c.f[4]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 84u), c.f[2]);
    st32((sp0 + 88u), c.f[0]);
    ld128((sp0 + 80u) & ~15u, c.r[v0]);
    c.budget -= 23;
    st128((sp0 + 64u) & ~15u, c.r[v0]); CALL(0x00323F00u, 0x00288988u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st32((sp0 + 96u), 0u);
    st32((sp0 + 108u), reg(c, v0));
    li(c, a0, sp0 + 112u);
    c.r[v0].sd[0] = sx(0x42200000u);
    st32((sp0 + 100u), 0u);
    c.f[12] = reg(c, v0);
    st32((sp0 + 104u), 0u);
    li(c, a1, sp0 + 96u);
    ld128((sp0 + 64u) & ~15u, c.r[v0]);
    c.budget -= 12;
    st128((sp0 + 96u) & ~15u, c.r[v0]); CALL(0x00323B10u, 0x002889B8u);
    c.r[v1].sd[0] = sx(0x41F00000u);
    c.r[a0].sd[0] = sx(0x3F800000u);
    c.f[1] = reg(c, v1);
    st32((sp0 + 140u), reg(c, a0));
    st32((sp0 + 156u), reg(c, a0));
    c.r[v1].sd[0] = sx(0x41200000u);
    st32((sp0 + 172u), reg(c, a0));
    c.f[0] = reg(c, v1);
    ld128((sp0 + 112u) & ~15u, c.r[a0]);
    st32((sp0 + 128u), 0u);
    ld128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    st32((sp0 + 132u), 0u);
    st32((sp0 + 136u), 0u);
    st32((sp0 + 144u), 0u);
    st128((sp0 + 128u) & ~15u, c.r[a0]);
    st32((sp0 + 148u), 0u);
    c.f[6] = ld32((sp0 + 128u));
    st32((sp0 + 152u), 0u);
    c.f[4] = ld32((sp0 + 132u));
    st128((sp0 + 144u) & ~15u, c.r[v1]);
    c.f[2] = ld32((sp0 + 136u));
    c.f[7] = ld32((sp0 + 144u));
    c.f[5] = ld32((sp0 + 148u));
    c.f[3] = ld32((sp0 + 152u));
    c.f[6] = fp::ee::add(c.fcr31, c.f[7], c.f[6]);
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    st32((sp0 + 160u), c.f[6]);
    st32((sp0 + 164u), c.f[4]);
    st32((sp0 + 168u), c.f[2]);
    ld128((sp0 + 160u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + camara_pelea::ojo) & ~15u, c.r[v1]);
    ld128((sp0 + 176u) & ~15u, c.r[v1]);
    st128((reg(c, s1) + camara_pelea::objetivo) & ~15u, c.r[v1]);
    c.f[2] = ld32((reg(c, s0) + 52u));
    st32((reg(c, s1) + camara_pelea::objetivo + 4u), c.f[2]);
    c.f[2] = ld32((reg(c, s1) + camara_pelea::ojo + 4u));
    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
    st32((reg(c, s1) + camara_pelea::ojo + 4u), c.f[1]);
    c.f[1] = ld32((reg(c, s1) + camara_pelea::objetivo + 4u));
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32((reg(c, s1) + camara_pelea::objetivo + 4u), c.f[0]);
    c.r[ra].d[0] = ld64((sp0 + 48u));
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 48;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 208u);  c.pc = to; return true; }
}

// ---- bloque 16 ---------------------------------------------------------------------------------------------------------

// FUN_00288C00: copia dos Vec4 de a0+240 y a0+256 a la pila; si el float de +232 es 0 salta directo al final; si no, si el
// float de +128 es <= 0.1f (0x3DCCCCCD) lo pone a 0, y si no avanza +128 y dos floats de la pila con una cuenta de FPU
// (cvt_s_w, mul, add, msub) usando el bit 0 del resultado de FUN_001363C0 (+36) como signo, y despues vuelve a +128.
// Al final copia los dos Vec4 al objeto *(*(gp-28968)+124) + 800/816, pone +832 = 0 y llama a FUN_001597F0(obj + 784).
// Evidencia: traduccion. Confianza: baja.
bool fight_camera_commit_00288C00(Cpu &c, std::uint32_t depth) {
    enter(c, 96, 48);
    c.f[2] = 0u;
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, s1, t + 84u);
    c.f[0] = ld32(reg(c, a0) + camara_pelea::dt);
    ld128((reg(c, s2) + camara_pelea::ojo) & ~15u, c.r[v1]);
    ld128((reg(c, s2) + camara_pelea::objetivo) & ~15u, c.r[v0]);
    li(c, s0, t + 68u);
    fpu_compare(c, fp::key(c.f[2]) == fp::key(c.f[0]));
    st128((t + 80u) & ~15u, c.r[v1]);
    c.budget -= 16;
    const bool zero = (c.fcr31 & kFpuCondition) != 0;
    st128((t + 64u) & ~15u, c.r[v0]);
    if (!zero) {
        c.f[1] = ld32(reg(c, s2) + camara_pelea::temblor);
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x3DCC0000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;
        c.f[0] = reg(c, v0);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 8;
        if ((c.fcr31 & kFpuCondition) != 0) {
            st32(reg(c, s2) + camara_pelea::temblor, c.f[2]);
            c.budget -= 1;
        } else {
            c.budget -= 2;
            CALL(0x001363C0u, 0x00288C98u);
            li(c, a0, ld32(reg(c, v0) + 36u));
            li(c, v1, 1u);
            c.f[5] = ld32(reg(c, s2) + camara_pelea::temblor);
            c.f[2] = ld32(reg(c, s0));
            c.f[0] = ld32(reg(c, s2) + camara_pelea::temblor_caida);
            c.f[3] = ld32(reg(c, s1));
            c.f[1] = ld32(reg(c, s2) + camara_pelea::dt);
            li(c, v0, 0u - 1u);
            c.r[a0].d[0] = c.r[a0].d[0] & 1ull;
            if (c.r[a0].d[0] == 0) c.r[v1].d[0] = c.r[v0].d[0];
            c.f[4] = reg(c, v1);
            c.f[4] = fp::cvt_s_w(c.f[4]);
            c.f[4] = fp::ee::mul(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[4]);
            st32(reg(c, s0), c.f[2]);
            c.f[2] = fp::ee::mul(c.fcr31, c.f[5], c.f[0]);
            c.f[0] = 0u;
            c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[5]);
            c.f[1] = fp::ee::msub(c.fcr31, c.facc, c.f[1], c.f[2]);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            st32(reg(c, s1), c.f[3]);
            c.budget -= 25;
            const bool nonneg = !(c.fcr31 & kFpuCondition);
            st32(reg(c, s2) + camara_pelea::temblor, c.f[1]);
            if (!nonneg) {
                c.budget -= 2;
                st32(reg(c, s2) + camara_pelea::temblor, c.f[0]);
            }
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x00288C64u | kUnwind;
                return true;
            }
        }
    }
    li(c, a0, ld32(reg(c, gp) - 28968u));
    ld128((t + 80u) & ~15u, c.r[v1]);
    ld128((t + 64u) & ~15u, c.r[v0]);
    li(c, a1, ld32(reg(c, a0) + combate::camara));
    st128((reg(c, a1) + camara::controlador + controlador_camara::ojo) & ~15u, c.r[v1]);
    li(c, a0, reg(c, a1) + camara::controlador);
    st128((reg(c, a1) + camara::controlador + controlador_camara::objetivo) & ~15u, c.r[v0]);
    c.budget -= 9;
    st32(reg(c, a1) + camara::controlador + controlador_camara::giro, 0u);
    CALL(0x001597F0u, 0x00288C88u);
    c.budget -= 2;
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 96);
}

// FUN_00288D40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 2AD070, 2AD810. Evidencia: traduccion. Confianza: baja.
bool fight_camera_avoid_stage_00288D40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 144u); sp0 = reg(c, sp);
    c.r[v1].d[0] = 0ull + 0ull;
    st64((sp0 + 48u), c.r[ra].d[0]);
    st128((sp0 + 32u) & ~15u, c.r[s2]);
    st128((sp0 + 16u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0) & ~15u, c.r[s0]);
    st8((reg(c, a0) + 144u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 145u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 146u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 147u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 148u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 149u), static_cast<std::uint8_t>(0u));
    st8((reg(c, a0) + 150u), static_cast<std::uint8_t>(0u));
    c.budget -= 14;
    { bool again;
    do {
        c.r[a1].d[0] = c.r[v1].d[0] & 65535ull;
        li(c, a0, reg(c, v1) + 1u);
        li(c, a1, reg(c, s2) + reg(c, a1));
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        st8((reg(c, a1) + 151u), static_cast<std::uint8_t>(0u));
        li(c, a0, reg(c, s2) + reg(c, a0));
        st8((reg(c, a0) + 151u), static_cast<std::uint8_t>(0u));
        li(c, a0, reg(c, v1) + 2u);
        c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
        li(c, a0, reg(c, v1) + 3u);
        li(c, a1, reg(c, s2) + reg(c, a1));
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        st8((reg(c, a1) + 151u), static_cast<std::uint8_t>(0u));
        li(c, a0, reg(c, s2) + reg(c, a0));
        st8((reg(c, a0) + 151u), static_cast<std::uint8_t>(0u));
        li(c, a0, reg(c, v1) + 4u);
        c.r[a1].d[0] = c.r[a0].d[0] & 65535ull;
        li(c, a0, reg(c, v1) + 5u);
        li(c, a1, reg(c, s2) + reg(c, a1));
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        st8((reg(c, a1) + 151u), static_cast<std::uint8_t>(0u));
        li(c, a0, reg(c, s2) + reg(c, a0));
        st8((reg(c, a0) + 151u), static_cast<std::uint8_t>(0u));
        li(c, a0, reg(c, v1) + 6u);
        c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
        li(c, v1, reg(c, v1) + 7u);
        li(c, a0, reg(c, s2) + reg(c, a0));
        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
        st8((reg(c, a0) + 151u), static_cast<std::uint8_t>(0u));
        c.r[a0].d[0] = c.r[v1].sd[0] < 14ll ? 1ull : 0ull;
        c.budget -= 32;
        again = c.r[a0].d[0] != 0ull;
        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00288D78u | kUnwind; return true; } }
    } while (again); }
    li(c, v1, 0u + 255u);
    c.r[a1].sd[0] = sx(0x3F800000u);
    st8((reg(c, s2) + 165u), static_cast<std::uint8_t>(reg(c, v1)));
    c.f[1] = 0u;
    st32((sp0 + 64u), 0u);
    c.f[0] = reg(c, a1);
    st8((reg(c, s2) + 166u), static_cast<std::uint8_t>(reg(c, v1)));
    st32((sp0 + 68u), 0u);
    st32((sp0 + 72u), 0u);
    st32((sp0 + 76u), reg(c, a1));
    ld128((sp0 + 64u) & ~15u, c.r[v1]);
    st128((reg(c, s2) + 176u) & ~15u, c.r[v1]);
    st16((reg(c, s2) + 192u), static_cast<std::uint16_t>(0u));
    c.r[v1].d[0] = ld8((reg(c, s2) + 136u));
    c.budget -= 16;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, sp0 + 112u);
        li(c, a0, sp0 + 144u);
        li(c, a2, reg(c, v1) + 16u);
        c.r[at].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
        st32((reg(c, v1) + 12u), c.f[0]);
        st32((reg(c, v1)), c.f[1]);
        st32((reg(c, v1) + 4u), c.f[1]);
        c.budget -= 9;
        { const bool t = c.r[at].d[0] == 0ull; st32((reg(c, v1) + 8u), c.f[1]);
            if (!t) {
                c.r[at].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                c.budget -= 3;
                if (c.r[at].d[0] != 0ull) {
                    { bool again;
                    do {
                        st32((reg(c, a2)), 0u);
                        st32((reg(c, a2) + 4u), 0u);
                        st32((reg(c, a2) + 8u), 0u);
                        st32((reg(c, a2) + 12u), reg(c, a1));
                        li(c, a2, reg(c, a2) + 16u);
                        c.r[v1].d[0] = c.r[a2].d[0] < c.r[a0].d[0] ? 1ull : 0ull;
                        c.budget -= 8;
                        again = c.r[v1].d[0] != 0ull;
                        if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00288E68u | kUnwind; return true; } }
                    } while (again); }
                }
            }
        }
        ld128((reg(c, s2) + camara_pelea::ojo_anterior) & ~15u, c.r[a0]);
        li(c, v1, ld32((reg(c, gp) - 28968u)));
        li(c, s0, sp0 + 128u);
        st128((sp0 + 112u) & ~15u, c.r[a0]);
        ld128((reg(c, s2) + camara_pelea::ojo) & ~15u, c.r[a0]);
        st128((reg(c, s0)) & ~15u, c.r[a0]);
        li(c, s1, ld32((reg(c, v1) + combate::escenario)));
        c.budget -= 9;
        if (c.r[s1].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            st32((sp0 + 108u), reg(c, v0));
            li(c, a1, reg(c, s2) + 144u);
            c.r[v0].sd[0] = sx(0x40A00000u);
            li(c, a2, 0u + 1u);
            c.f[12] = reg(c, v0);
            li(c, a3, sp0 + 112u);
            li(c, t0, sp0 + 96u);
            st32((sp0 + 96u), 0u);
            c.r[v0].sd[0] = sx(0x40000000u);
            st32((sp0 + 100u), 0u);
            c.f[13] = reg(c, v0);
            c.budget -= 15;
            st32((sp0 + 104u), 0u); CALL(0x002AD070u, 0x00288EE8u);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                ld128((sp0 + 96u) & ~15u, c.r[v0]);
                c.budget -= 3;
                st128((sp0 + 128u) & ~15u, c.r[v0]);
                if (c.budget < 0 && preempt(c)) { c.pc = 0x00288EF0u | kUnwind; return true; }
            }
            c.r[v0].sd[0] = sx(0x3F800000u);
            c.r[a0].d[0] = c.r[s1].d[0] + 0ull;
            st32((sp0 + 92u), reg(c, v0));
            li(c, a1, sp0 + 128u);
            c.r[v0].sd[0] = sx(0x41200000u);
            li(c, a2, sp0 + 80u);
            c.f[12] = reg(c, v0);
            st32((sp0 + 80u), 0u);
            st32((sp0 + 84u), 0u);
            c.budget -= 11;
            st32((sp0 + 88u), 0u); CALL(0x002AD810u, 0x00288F1Cu);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.f[1] = ld32((sp0 + 84u));
                c.r[v1].sd[0] = sx(0x40A00000u);
                c.f[0] = reg(c, v1);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                st32((reg(c, s0) + 4u), c.f[0]);
                c.budget -= 6;
            }
        }
        ld128((sp0 + 128u) & ~15u, c.r[v1]);
        st128((reg(c, s2) + camara_pelea::ojo) & ~15u, c.r[v1]);
        c.budget -= 4;
        c.r[ra].d[0] = ld64((sp0 + 48u));
    } else {
        c.r[ra].d[0] = ld64((sp0 + 48u));
        c.budget -= 1;
    }
    ld128((sp0 + 32u) & ~15u, c.r[s2]);
    ld128((sp0 + 16u) & ~15u, c.r[s1]);
    ld128((sp0) & ~15u, c.r[s0]);
    c.budget -= 5;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 144u);  c.pc = to; return true; }
}

// FUN_00288F70: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1B8EE0, 283660, 28A510, 2AEE60, 322CE0, 3239D0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_fade_blockers_00288F70(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 384u); sp0 = reg(c, sp);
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
    st32((sp0 + 12u), c.f[23]);
    st32((sp0 + 8u), c.f[22]);
    st32((sp0 + 4u), c.f[21]);
    st32((sp0), c.f[20]);
    li(c, a0, ld32((reg(c, gp) - 28968u)));
    li(c, v1, ld32((reg(c, a0) + combate::escenario)));
    c.budget -= 19;
    { const bool t = c.r[v1].d[0] == 0ull; st32((sp0 + 176u), reg(c, v1));
        if (!t) {
            li(c, s4, ld32((reg(c, a0) + combate::camara)));
            c.budget -= 3;
            li(c, a0, sp0 + 320u); CALL(0x00322CE0u, 0x00288FC8u);
            ld128((reg(c, s4)) & ~15u, c.r[v1]);
            c.r[v0].sd[0] = sx(0x7F7F0000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 65535ull;
            li(c, a0, sp0 + 320u);
            c.f[20] = reg(c, v0);
            c.r[s7].d[0] = 0ull + 0ull;
            li(c, s3, sp0 + 308u);
            li(c, s2, sp0 + 312u);
            li(c, s1, sp0 + 316u);
            li(c, s5, sp0 + 292u);
            li(c, s0, sp0 + 296u);
            li(c, s6, sp0 + 300u);
            st128((reg(c, a0)) & ~15u, c.r[v1]);
            ld128((reg(c, s4) + 16u) & ~15u, c.r[v0]);
            st128((reg(c, a0) + 16u) & ~15u, c.r[v0]);
            ld128((reg(c, s4) + 32u) & ~15u, c.r[v0]);
            st128((reg(c, a0) + 32u) & ~15u, c.r[v0]);
            ld128((reg(c, s4) + 48u) & ~15u, c.r[v0]);
            st128((reg(c, a0) + 48u) & ~15u, c.r[v0]);
            c.budget -= 19;
            { bool again;
            do {
                c.r[v1].d[0] = c.r[s7].d[0] & 65535ull;
                c.r[s4].d[0] = 0ull + 0ull;
                li(c, v0, reg(c, v1) << 5);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, s8, reg(c, v0) << 2);
                c.budget -= 5;
                { bool again;
                do {
                    li(c, v0, ld32((reg(c, gp) - 28968u)));
                    c.r[a1].d[0] = c.r[s4].d[0] + 0ull;
                    li(c, v0, reg(c, v0) + reg(c, s8));
                    c.budget -= 5;
                    li(c, a0, reg(c, v0) + 276u); CALL(0x0028A510u, 0x0028903Cu);
                    c.budget -= 2;
                    if (c.r[v0].d[0] != 0ull) {
                        c.r[a0].d[0] = ld16((reg(c, v0) + luchador::id_personaje));
                        c.r[v1].d[0] = c.r[a0].sd[0] < 29ll ? 1ull : 0ull;
                        c.budget -= 4;
                        if (c.r[v1].d[0] != 0ull) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull; c.r[v1].d[0] = 0ull + 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00289070u | kUnwind; return true; } goto L_00289070; } }
                        }
                        c.r[at].d[0] = c.r[a0].sd[0] < 38ll ? 1ull : 0ull;
                        c.budget -= 3;
                        if (c.r[at].d[0] != 0ull) {
                            c.budget -= 2;
                            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(1ll);
                        } else {
                            c.r[v1].d[0] = 0ull + static_cast<std::uint64_t>(2ll);
                            c.budget -= 2;
                        }
L_00289070:;
                        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
                        c.budget -= 3;
                        if (c.r[v1].d[0] == 0ull) {
                            li(c, v1, ld32((reg(c, v0) + 80u)));
                            li(c, a0, sp0 + 240u);
                            li(c, a1, sp0 + 304u);
                            li(c, a2, sp0 + 320u);
                            c.r[v0].sd[0] = sx(0x3F800000u);
                            st32((sp0 + 304u), 0u);
                            st32((reg(c, s1)), reg(c, v0));
                            st32((reg(c, s3)), 0u);
                            st32((reg(c, s2)), 0u);
                            ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
                            c.budget -= 12;
                            st128((sp0 + 304u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002890ACu);
                            c.r[v1].sd[0] = sx(0x3F800000u);
                            st32((sp0 + 288u), 0u);
                            st32((reg(c, s6)), reg(c, v1));
                            ld128((sp0 + 240u) & ~15u, c.r[v1]);
                            st32((reg(c, s5)), 0u);
                            st32((reg(c, s0)), 0u);
                            st128((sp0 + 288u) & ~15u, c.r[v1]);
                            c.f[0] = ld32((reg(c, s0)));
                            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[20]));
                            c.budget -= 11;
                            if (!(!(c.fcr31 & kFpuCondition))) {
                                c.f[20] = c.f[0];
                                c.budget -= 2;
                            }
                        }
                    }
                    li(c, v1, reg(c, s4) + 1u);
                    c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
                    c.r[v1].d[0] = c.r[s4].sd[0] < 16ll ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v1].d[0] != 0ull;
                    if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00289028u | kUnwind; return true; } }
                } while (again); }
                li(c, v1, reg(c, s7) + 1u);
                c.r[s7].d[0] = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[s7].sd[0] < 2ll ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00289014u | kUnwind; return true; } }
            } while (again); }
            li(c, v1, ld32((sp0 + 176u)));
            c.r[v1].d[0] = ld16((reg(c, v1) + 308u));
            c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull + 0ull;
                if (!t) {
                    c.r[v1].sd[0] = sx(0x00470000u);
                    c.r[v0].sd[0] = sx(0x00470000u);
                    c.f[22] = ld32((reg(c, v1) + 144u));
                    li(c, s5, sp0 + 276u);
                    c.f[21] = ld32((reg(c, v0) + 152u));
                    li(c, s6, sp0 + 280u);
                    li(c, s7, sp0 + 284u);
                    li(c, s8, sp0 + 260u);
                    li(c, s1, sp0 + 264u);
                    c.budget -= 9;
L_00289140:;
                    li(c, v0, ld32((sp0 + 176u)));
                    c.r[s0].d[0] = c.r[s4].d[0] & 65535ull;
                    li(c, v1, reg(c, s0) << 2);
                    li(c, a0, ld32((sp0 + 176u)));
                    li(c, v0, ld32((reg(c, v0) + 316u)));
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    li(c, s2, ld32((reg(c, v0))));
                    c.budget -= 9;
                    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002AEE60u, 0x00289164u);
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00283660u, 0x0028916Cu);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002891B0; } }
                    li(c, v0, ld32((reg(c, gp) - 28968u)));
                    li(c, a1, ld32((reg(c, v0) + 116u)));
                    c.budget -= 4;
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001B8EE0u, 0x00289184u);
                    li(c, v1, ld32((sp0 + 176u)));
                    c.budget -= 1;
L_00289188:;
                    li(c, a0, reg(c, s4) + 1u);
                    c.r[s4].d[0] = c.r[a0].d[0] & 65535ull;
                    c.r[v1].d[0] = ld16((reg(c, v1) + 308u));
                    c.r[v1].d[0] = c.r[s4].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00289140u | kUnwind; return true; } goto L_00289140; } }
                    c.budget -= 2;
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
                    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 384u);  c.pc = to; return true; }
L_002891B0:;
                    li(c, t9, ld32((reg(c, s2) + 276u)));
                    li(c, a0, sp0 + 224u);
                    li(c, t9, ld32((reg(c, t9) + 68u)));
                    c.budget -= 5;
                    c.r[a1].d[0] = c.r[s2].d[0] + 0ull; VCALL(0x002891C4u);
                    li(c, v0, sp0 + 224u);
                    st32((sp0 + 272u), 0u);
                    c.f[23] = ld32((reg(c, v0) + 12u));
                    st32((reg(c, s5)), 0u);
                    st32((reg(c, s6)), 0u);
                    li(c, a0, sp0 + 208u);
                    li(c, a1, sp0 + 272u);
                    li(c, a2, sp0 + 320u);
                    c.r[v0].sd[0] = sx(0x3F800000u);
                    st32((reg(c, s7)), reg(c, v0));
                    ld128((reg(c, s2) + 400u) & ~15u, c.r[v0]);
                    c.budget -= 13;
                    st128((sp0 + 272u) & ~15u, c.r[v0]); CALL(0x003239D0u, 0x002891F8u);
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    li(c, v0, sp0 + 268u);
                    st32((reg(c, v0)), reg(c, v1));
                    ld128((sp0 + 208u) & ~15u, c.r[v1]);
                    st32((sp0 + 256u), 0u);
                    st32((reg(c, s8)), 0u);
                    st32((reg(c, s1)), 0u);
                    st128((sp0 + 256u) & ~15u, c.r[v1]);
                    c.f[0] = ld32((reg(c, s1)));
                    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[20]));
                    c.budget -= 12;
                    { const bool t = (c.fcr31 & kFpuCondition) != 0; li(c, v0, 0u + 1u);
                        if (!t) {
                            c.r[v0].d[0] = 0ull + 0ull;
                            c.budget -= 1;
                        }
                    }
                    li(c, a0, ld32((sp0 + 176u)));
                    c.r[s3].d[0] = c.r[v0].d[0] & 255ull;
                    c.budget -= 4;
                    c.r[a1].d[0] = c.r[s4].d[0] + 0ull; CALL(0x002AEE60u, 0x0028923Cu);
                    c.r[v1].d[0] = ld16((reg(c, v0)));
                    li(c, v0, 0u + 2u);
                    c.budget -= 4;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        li(c, v0, 0u + 3u);
                        c.budget -= 3;
                        if (c.r[v1].d[0] != c.r[v0].d[0]) {
                            c.budget -= 2;
                            { const bool t = 0ull == 0ull;  if (t) { goto L_00289264; } }
                        }
                    }
                    c.r[s3].d[0] = 0ull + 0ull;
                    c.budget -= 1;
L_00289264:;
                    c.budget -= 2;
                    if (c.r[s3].d[0] != 0ull) {
                        c.budget -= 2;
                        c.f[2] = c.f[22];
                    } else {
                        c.r[v0].sd[0] = sx(0x3F800000u);
                        c.f[2] = reg(c, v0);
                        c.budget -= 2;
                    }
                    c.r[v0].sd[0] = sx(0x40000000u);
                    c.f[0] = reg(c, v0);
                    c.f[1] = ld32((reg(c, s1)));
                    c.f[0] = fp::ee::div(c.fcr31, c.f[20], c.f[0]);
                    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                    c.budget -= 9;
                    if (!(!(c.fcr31 & kFpuCondition))) {
                        c.f[2] = 0u;
                        c.budget -= 1;
                    }
                    c.f[2] = fp::ee::sub(c.fcr31, c.f[2], c.f[23]);
                    c.r[v0].sd[0] = sx(0x3F660000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 26214ull;
                    c.f[1] = 0u;
                    c.f[0] = reg(c, v0);
                    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[23]);
                    c.f[23] = fp::ee::madd(c.fcr31, c.facc, c.f[21], c.f[2]);
                    fpu_compare(c, fp::key(c.f[23]) <= fp::key(c.f[0]));
                    c.budget -= 11;
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        li(c, v0, reg(c, s0) << 3);
                        c.r[a0].sd[0] = sx(0x3F800000u);
                        li(c, v1, reg(c, v0) - reg(c, s0));
                        li(c, v0, ld32((sp0 + 176u)));
                        li(c, v1, reg(c, v1) << 4);
                        c.f[23] = reg(c, a0);
                        li(c, v0, ld32((reg(c, v0) + 312u)));
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.r[v0].d[0] = ld16((reg(c, v0) + 98u));
                        c.r[v0].d[0] = c.r[v0].d[0] & 16ull;
                        c.budget -= 12;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, v0, ld32((reg(c, gp) - 28968u)));
                            li(c, a1, ld32((reg(c, v0) + 116u)));
                            c.budget -= 4;
                            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001B8EE0u, 0x00289310u);
                        }
                        li(c, t9, ld32((reg(c, s2) + 276u)));
                        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                        li(c, t9, ld32((reg(c, t9) + 60u)));
                        c.budget -= 5;
                        li(c, a1, 0u + 1u); VCALL(0x00289324u);
                        c.budget -= 2;
                        li(c, v0, sp0 + 204u);
                    } else {
                        li(c, v0, ld32((sp0 + 176u)));
                        li(c, v1, reg(c, s0) << 3);
                        li(c, v1, reg(c, v1) - reg(c, s0));
                        li(c, v1, reg(c, v1) << 4);
                        li(c, v0, ld32((reg(c, v0) + 312u)));
                        li(c, v0, reg(c, v0) + reg(c, v1));
                        c.r[v0].d[0] = ld16((reg(c, v0) + 98u));
                        c.r[v0].d[0] = c.r[v0].d[0] & 16ull;
                        c.budget -= 10;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, v0, ld32((reg(c, gp) - 28968u)));
                            li(c, a1, ld32((reg(c, v0) + 120u)));
                            c.budget -= 4;
                            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x001B8EE0u, 0x00289364u);
                        }
                        li(c, t9, ld32((reg(c, s2) + 276u)));
                        c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                        li(c, t9, ld32((reg(c, t9) + 56u)));
                        c.budget -= 5;
                        li(c, a1, 0u + 1u); VCALL(0x00289378u);
                        li(c, v0, sp0 + 204u);
                        c.budget -= 1;
                    }
                    c.r[v1].sd[0] = sx(0x3F800000u);
                    st32((reg(c, v0)), c.f[23]);
                    st32((sp0 + 192u), reg(c, v1));
                    li(c, v0, sp0 + 196u);
                    c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                    st32((reg(c, v0)), reg(c, v1));
                    li(c, v0, sp0 + 200u);
                    st32((reg(c, v0)), reg(c, v1));
                    li(c, t9, ld32((reg(c, s2) + 276u)));
                    li(c, t9, ld32((reg(c, t9) + 64u)));
                    c.budget -= 12;
                    li(c, a1, sp0 + 192u); VCALL(0x002893ACu);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, v1, ld32((sp0 + 176u)));  if (t) { if (c.budget < 0 && preempt(c)) { c.pc = 0x00289188u | kUnwind; return true; } goto L_00289188; } }
                }
            }
        }
    }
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
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 384u);  c.pc = to; return true; }
}

// FUN_00289400: segun x = u16(a0+228): si *(a0+8) == 0 no llama nada (salvo x fuera de 2..4: tampoco). Con *(a0+8) != 0: x == 4 -> llama
// FUN_002873A0(a0, sp+48, sp+32, 0, 0) con una Vec4 (0, 0, 0, 1.0) en sp+48 y otra en sp+32 armadas en la pila; x == 3 -> FUN_00288000(a0, sp+80,
// sp+64) con Vec4 armadas igual; x == 2 -> FUN_002886C0(a0, sp+112, sp+96) con las Vec4 de a0+240 y a0+256 como entrada. En esos tres casos copia
// las dos Vec4 de salida a a0+240 y a0+256. Evidencia: traduccion. Confianza: baja.
bool object_dispatch_by_state_value(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 16);
    li(c, v1, 4u);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    c.r[a1].d[0] = ld16(reg(c, a0) + 228u);
    c.budget -= 7;
    move(c, s0, a0);
    bool ret_only = false;
    if (c.r[a1].d[0] == c.r[v1].d[0]) {
        li(c, v1, ld32(reg(c, s0) + 8u));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v0, 0x3F800000u);
            li(c, a1, t + 48u);
            li(c, a2, t + 32u);
            st32(t + 60u, reg(c, v0));
            li(c, a3, 0u);
            st32(t + 44u, reg(c, v0));
            li(c, t0, 0u);
            st32(t + 48u, 0u);
            st32(t + 52u, 0u);
            st32(t + 56u, 0u);
            st32(t + 32u, 0u);
            st32(t + 36u, 0u);
            c.budget -= 14;
            st32(t + 40u, 0u);
            CALL(0x002873A0u, 0x00289530u);
            ld128((t + 48u) & ~15u, c.r[v1]);
            st128((reg(c, s0) + 240u) & ~15u, c.r[v1]);
            ld128((t + 32u) & ~15u, c.r[v1]);
            st128((reg(c, s0) + 256u) & ~15u, c.r[v1]);
            c.budget -= 4;
        }
    } else {
        li(c, v1, 3u);
        c.budget -= 3;
        if (c.r[a1].d[0] == c.r[v1].d[0]) {
            li(c, v1, ld32(reg(c, s0) + 8u));
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                li(c, v0, 0x3F800000u);
                li(c, a1, t + 80u);
                li(c, a2, t + 64u);
                st32(t + 92u, reg(c, v0));
                st32(t + 76u, reg(c, v0));
                st32(t + 80u, 0u);
                st32(t + 84u, 0u);
                st32(t + 88u, 0u);
                st32(t + 64u, 0u);
                st32(t + 68u, 0u);
                c.budget -= 12;
                st32(t + 72u, 0u);
                CALL(0x00288000u, 0x002894D8u);
                ld128((t + 80u) & ~15u, c.r[v1]);
                st128((reg(c, s0) + 240u) & ~15u, c.r[v1]);
                ld128((t + 64u) & ~15u, c.r[v1]);
                c.budget -= 5;
                st128((reg(c, s0) + 256u) & ~15u, c.r[v1]);
            }
        } else {
            li(c, v1, 2u);
            c.budget -= 3;
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                li(c, v1, ld32(reg(c, s0) + 8u));
                c.budget -= 3;
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v1, 0x3F800000u);
                    st32(t + 112u, 0u);
                    st32(t + 116u, 0u);
                    li(c, a1, t + 112u);
                    st32(t + 120u, 0u);
                    li(c, a2, t + 96u);
                    st32(t + 124u, reg(c, v1));
                    ld128((reg(c, s0) + 240u) & ~15u, c.r[v0]);
                    st128((t + 112u) & ~15u, c.r[v0]);
                    st32(t + 108u, reg(c, v1));
                    st32(t + 96u, 0u);
                    st32(t + 100u, 0u);
                    st32(t + 104u, 0u);
                    ld128((reg(c, s0) + 256u) & ~15u, c.r[v0]);
                    c.budget -= 16;
                    st128((t + 96u) & ~15u, c.r[v0]);
                    CALL(0x002886C0u, 0x00289488u);
                    ld128((t + 112u) & ~15u, c.r[v1]);
                    st128((reg(c, s0) + 240u) & ~15u, c.r[v1]);
                    ld128((t + 96u) & ~15u, c.r[v1]);
                    c.budget -= 5;
                    st128((reg(c, s0) + 256u) & ~15u, c.r[v1]);
                }
            } else {
                c.budget -= 2;
                ret_only = true;
            }
        }
    }
    restore_ra(c, 16);
    if (!ret_only) c.budget -= 1;
    restore(c, s0, 0);
    c.budget -= 3;
    return leave(c, 128);
}

// FUN_002896C0: guarda f12 en +232 de a0; si el float global en 0x510000 + 5900 es 0 termina. Si no: con el byte +288 puesto, avanza
// el float de +0 en +232 (y, si el byte +488 de *(*(gp-28968)+1160) esta puesto, fija +128 = 0.3f y +132 = 0.1f); con el byte
// en 0 llama FUN_00289550, (si byte +136) FUN_00146250(+240, +256) con f12 = 35.0f, FUN_00288D40, FUN_00286680, copia el Vec4
// +240 a +272, llama fight_camera_commit_00288C00 (0x288C00) y FUN_00288F70 y vuelve a la rama del byte +488. Evidencia:
// traduccion. Confianza: baja.
bool fight_camera_update_002896C0(Cpu &c, std::uint32_t depth) {
    enter(c, 32, 16);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x00510000u);
    c.f[1] = 0u;
    save(c, s0, 0);
    st32(reg(c, a0) + camara_pelea::dt, c.f[12]);
    c.f[0] = ld32(reg(c, v1) + 5900u);
    fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
    c.budget -= 10;
    const bool zero = (c.fcr31 & kFpuCondition) != 0;
    move(c, s0, a0);
    if (!zero) {
        c.r[v1].d[0] = ld8(reg(c, s0) + 288u);
        c.budget -= 3;
        bool tail = true;
        if (c.r[v1].d[0] == 0ull) {
            tail = false;
        } else {
            li(c, v1, ld32(reg(c, gp) - 28968u));
            c.budget -= 1;
        }
        if (!tail) {
            c.budget -= 2;
            CALL(0x00289550u, 0x00289744u);
            c.r[v0].d[0] = ld8(reg(c, s0) + 136u);
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = static_cast<std::int32_t>(0x420C0000u);
                li(c, a0, reg(c, s0) + camara_pelea::ojo);
                c.f[12] = reg(c, v0);
                c.f[13] = 0u;
                c.budget -= 6;
                li(c, a1, reg(c, s0) + camara_pelea::objetivo);
                CALL(0x00146250u, 0x00289768u);
            }
            c.budget -= 2;
            move(c, a0, s0);
            CALL(0x00288D40u, 0x00289770u);
            c.budget -= 2;
            move(c, a0, s0);
            CALL(0x00286680u, 0x00289778u);
            ld128((reg(c, s0) + camara_pelea::ojo) & ~15u, c.r[v0]);
            move(c, a0, s0);
            c.budget -= 4;
            st128((reg(c, s0) + camara_pelea::ojo_anterior) & ~15u, c.r[v0]);
            CALL(0x00288C00u, 0x00289788u);
            c.budget -= 2;
            move(c, a0, s0);
            CALL(0x00288F70u, 0x00289790u);
            c.budget -= 2;
            li(c, v1, ld32(reg(c, gp) - 28968u));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x002896F8u | kUnwind;
                return true;
            }
        }
        li(c, v1, ld32(reg(c, v1) + 1160u));
        c.budget -= 3;
        bool set_defaults = c.r[v1].d[0] != 0ull;
        if (set_defaults) {
            c.r[v1].d[0] = ld8(reg(c, v1) + 488u);
            c.budget -= 3;
            set_defaults = c.r[v1].d[0] != 0ull;
        }
        if (set_defaults) {
            c.r[a0].sd[0] = static_cast<std::int32_t>(0x3E990000u);
            c.r[v1].sd[0] = static_cast<std::int32_t>(0x3DCC0000u);
            c.r[a0].d[0] = c.r[a0].d[0] | 39322ull;
            c.r[v1].d[0] = c.r[v1].d[0] | 52429ull;
            st32(reg(c, s0) + camara_pelea::temblor, reg(c, a0));
            st32(reg(c, s0) + camara_pelea::temblor_caida, reg(c, v1));
            c.budget -= 6;
        }
        c.f[1] = ld32(reg(c, s0) + camara_pelea::dt);
        c.f[0] = ld32(reg(c, s0));
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 5;
        st32(reg(c, s0), c.f[0]);
    }
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 32);
}

// ---- bloque 7 ----------------------------------------------------------------------------------------------------------

// FUN_002897B0: copia los Vec4 +240 y +256 de a0 al objeto global (gp - 28968)->+124 en +800 y +816, pone +832 en 0 y llama
// a FUN_001597F0(objeto + 784). Evidencia: traduccion. Confianza: baja.
bool fight_camera_commit_still_002897B0(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 16u);
    st64(reg(c, sp), c.r[ra].d[0]);
    li(c, v1, ld32(reg(c, gp) - 28968u));
    ld128((reg(c, a0) + camara_pelea::ojo) & ~15u, c.r[v0]);
    li(c, v1, ld32(reg(c, v1) + combate::camara));
    st128((reg(c, v1) + camara::controlador + controlador_camara::ojo) & ~15u, c.r[v0]);
    ld128((reg(c, a0) + camara_pelea::objetivo) & ~15u, c.r[v0]);
    st128((reg(c, v1) + camara::controlador + controlador_camara::objetivo) & ~15u, c.r[v0]);
    li(c, a0, reg(c, v1) + camara::controlador);
    c.budget -= 11;
    st32(reg(c, v1) + camara::controlador + controlador_camara::giro, 0u);
    CALL(0x001597F0u, 0x002897DCu);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 16);
}

// FUN_00289870: reinicia el objeto a0: +0 = 0, +240 y +272 = (0, 0, 0, 1), +256 = (0, 0, 0, 1), campos sueltos en 0, y llama a un
// metodo virtual con a1 = 1 sobre un objeto de la cadena del global (gp - 28968). Evidencia: traduccion. Confianza: baja.
bool object_reset_state_and_notify(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 16);
    const std::uint32_t t = reg(c, sp);
    li(c, a3, 0x3F800000u);
    st32(t + 48u, 0u);
    c.r[v1].d[0] = 0ull | 65535ull;
    st32(t + 52u, 0u);
    st32(t + 56u, 0u);
    st32(t + 60u, reg(c, a3));
    save(c, s0, 0);
    st32(t + 32u, 0u);
    move(c, s0, a0);
    st32(t + 36u, 0u);
    st32(t + 40u, 0u);
    st32(t + 44u, reg(c, a3));
    ld128((t + 48u) & ~15u, c.r[a2]);
    st32(reg(c, a0), 0u);
    ld128((t + 32u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 240u) & ~15u, c.r[a2]);
    st128((reg(c, s0) + 256u) & ~15u, c.r[v0]);
    ld128((reg(c, s0) + 240u) & ~15u, c.r[v0]);
    st128((reg(c, s0) + 272u) & ~15u, c.r[v0]);
    st32(reg(c, a0) + 128u, 0u);
    st32(reg(c, a0) + 132u, 0u);
    st16(reg(c, a0) + 64u, static_cast<std::uint16_t>(reg(c, v1)));
    li(c, v0, ld32(reg(c, gp) - 28968u));
    st32(reg(c, v0) + 104u, 0u);
    st32(reg(c, v0) + 100u, 0u);
    st8(reg(c, v0) + 96u, 0);
    st32(reg(c, v0) + 84u, reg(c, a3));
    st16(reg(c, a0) + 228u, 0);
    st16(reg(c, a0) + 64u, static_cast<std::uint16_t>(reg(c, v1)));
    li(c, v0, ld32(reg(c, gp) - 28968u));
    li(c, v0, ld32(reg(c, v0) + 132u));
    li(c, v0, ld32(reg(c, v0)));
    li(c, a0, ld32(reg(c, v0) + 256u));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 28u));
    c.budget -= 39;
    li(c, a1, 1u);
    if (!jalv(c, 0x0028990Cu, depth)) return true;
    st8(reg(c, s0) + 288u, 0);
    li(c, v1, 1u);
    st8(reg(c, s0) + 136u, static_cast<std::uint8_t>(reg(c, v1)));
    st32(reg(c, s0), 0u);
    st32(reg(c, s0) + 4u, 0u);
    st32(reg(c, s0) + 8u, 0u);
    st8(reg(c, s0) + 136u, static_cast<std::uint8_t>(reg(c, v1)));
    st32(reg(c, s0) + 224u, 0u);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 12;
    return leave(c, 64);
}

// FUN_0031A3D0: deja la Mat4 del objeto a0 en identidad, pone en +48 el Vec4 formado por los floats +128..+140 con el signo
// cambiado... y compone: M = M x (matriz de FUN_00322810(sp+48, sp+32)). Evidencia: traduccion de 0x31A3D0. Confianza: baja.
bool camera_build_view_0031A3D0(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 128u);
    st64(reg(c, sp) + 16u, c.r[ra].d[0]);
    save(c, s0, 0);
    c.budget -= 5;
    move(c, s0, a0);
    CALL(0x00322CE0u, 0x0031A3E4u);
    const std::uint32_t o = reg(c, s0), t = reg(c, sp);
    c.f[0] = ld32(o + 128u);
    li(c, a0, t + 48u);
    c.f[1] = ld32(o + 140u);
    c.f[5] = ld32(o + 136u);
    c.f[4] = ld32(o + 132u);
    c.f[2] = ld32(o + 152u);
    c.f[3] = ld32(o + 156u);
    c.f[0] = c.f[0] ^ fp::kSign;
    st32(t + 124u, c.f[1]);
    c.f[5] = c.f[5] ^ fp::kSign;
    c.f[4] = c.f[4] ^ fp::kSign;
    st32(t + 112u, c.f[0]);
    c.f[1] = ld32(o + 148u);
    c.f[0] = ld32(o + 144u);
    st32(t + 120u, c.f[5]);
    st32(t + 116u, c.f[4]);
    ld128((t + 112u) & ~15u, c.r[v0]);
    c.f[2] = c.f[2] ^ fp::kSign;
    st32(t + 44u, c.f[3]);
    c.f[1] = c.f[1] ^ fp::kSign;
    c.f[0] = c.f[0] ^ fp::kSign;
    st32(t + 40u, c.f[2]);
    st32(t + 36u, c.f[1]);
    st32(t + 32u, c.f[0]);
    c.budget -= 26;
    st128((o + 48u) & ~15u, c.r[v0]);
    CALL(0x00322CE0u, 0x0031A44Cu);
    li(c, a0, t + 48u);
    c.budget -= 3;
    li(c, a1, t + 32u);
    CALL(0x00322810u, 0x0031A458u);
    move(c, a0, s0);
    c.budget -= 3;
    move(c, a1, v0);
    CALL(0x003226E0u, 0x0031A464u);
    restore_ra(c, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 128);
}

// FUN_0031A480: arma en a0 (cuatro Vec4) una matriz a partir de f12..f16 (seis floats) con productos y cocientes; deja
// una identidad en la pila antes. Conserva f20..f23. Evidencia: traduccion (mul/div/sub/add de la FPU del EE con fcr31).
// Confianza: media en la cuenta, baja en el significado (parece una matriz de proyeccion, es hipotesis).
bool mat4_from_six_floats(Cpu &c, std::uint32_t depth) {
    enter(c, 112, 32);
    save(c, s0, 16);
    st32(reg(c, sp) + 12u, c.f[23]);
    move(c, s0, a0);
    st32(reg(c, sp) + 8u, c.f[22]);
    li(c, a0, reg(c, sp) + 48u);
    st32(reg(c, sp) + 4u, c.f[21]);
    c.f[21] = c.f[15];
    c.f[0] = fp::ee::mul(c.fcr31, c.f[21], c.f[13]);
    c.f[23] = fp::ee::div(c.fcr31, c.f[0], c.f[12]);
    st32(reg(c, sp), c.f[20]);
    c.f[20] = c.f[16];
    c.f[0] = fp::ee::mul(c.fcr31, c.f[21], c.f[14]);
    c.f[22] = fp::ee::div(c.fcr31, c.f[0], c.f[12]);
    c.budget -= 20;
    CALL(0x00322CE0u, 0x0031A4D0u);
    const std::uint32_t t = reg(c, sp);
    c.r[t0].sd[0] = static_cast<std::int32_t>(0x40000000u);
    c.r[a0].sd[0] = static_cast<std::int32_t>(0xC0000000u);
    c.f[3] = reg(c, t0);
    li(c, a1, t + 96u);
    c.f[1] = fp::ee::add(c.fcr31, c.f[22], c.f[22]);
    li(c, a3, t + 64u);
    li(c, a2, t + 80u);
    li(c, v1, 0x3F800000u);
    st32(reg(c, a2) + 12u, reg(c, v1));
    st32(reg(c, a1) + 12u, 0u);
    c.f[3] = fp::ee::mul(c.fcr31, c.f[3], c.f[21]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[3], c.f[1]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[23], c.f[23]);
    c.f[2] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
    st32(t + 48u, c.f[2]);
    st32(reg(c, a3) + 4u, c.f[1]);
    ld128((t + 48u) & ~15u, c.r[v1]);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[20], c.f[21]);
    c.f[0] = reg(c, a0);
    st128(reg(c, s0) & ~15u, c.r[v1]);
    ld128(reg(c, a3) & ~15u, c.r[v1]);
    c.f[3] = fp::ee::sub(c.fcr31, c.f[20], c.f[21]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
    st128((reg(c, s0) + 16u) & ~15u, c.r[v1]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[20], c.f[21]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[3]);
    st32(reg(c, a2) + 8u, c.f[1]);
    st32(reg(c, a1) + 8u, c.f[0]);
    ld128(reg(c, a2) & ~15u, c.r[a0]);
    ld128(reg(c, a1) & ~15u, c.r[v1]);
    st128((reg(c, s0) + 32u) & ~15u, c.r[a0]);
    st128((reg(c, s0) + 48u) & ~15u, c.r[v1]);
    restore_ra(c, 32);
    restore(c, s0, 16);
    c.f[23] = ld32(t + 12u);
    c.f[22] = ld32(t + 8u);
    c.f[21] = ld32(t + 4u);
    c.f[20] = ld32(t);
    c.budget -= 41;
    return leave(c, 112);
}

// FUN_003C0A30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11D2A0, 137CA0, 137D00, 137DB0, 145500, 145530, 145610, 146250, 19EE40, 287B40, 288BA0, 289400, 289550, 2897F0, 2B0C30, 2B3D40, 2B4220, 322CE0, 3239D0, 323A50, 3C1150; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool fight_camera_mode_09_closeup_003C0A30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return static_cast<std::int64_t>(static_cast<std::int32_t>(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1312u); sp0 = reg(c, sp);
    st64((sp0 + 64u), c.r[ra].d[0]);
    st128((sp0 + 48u) & ~15u, c.r[s2]);
    st128((sp0 + 32u) & ~15u, c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0] + 0ull;
    st128((sp0 + 16u) & ~15u, c.r[s0]);
    c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
    st32((sp0), c.f[20]);
    st8((reg(c, a0) + 136u), static_cast<std::uint8_t>(0u));
    li(c, a2, ld32((reg(c, s2) + 8u)));
    c.budget -= 12;
    li(c, a0, sp0 + 1056u); CALL(0x003C1150u, 0x003C0A60u);
    li(c, v1, sp0 + 1056u);
    c.r[v0].d[0] = ld8((reg(c, s2) + 32u));
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull; st128((sp0 + 1280u) & ~15u, c.r[v1]);
        if (!t) {
            li(c, a2, ld32((reg(c, s2) + 8u)));
            li(c, s0, ld32((reg(c, a2) + 96u)));
            c.budget -= 4;
            if (c.r[s0].d[0] != 0ull) {
                li(c, a0, sp0 + 992u);
                c.budget -= 3;
                c.r[a1].d[0] = c.r[s2].d[0] + 0ull; CALL(0x003C1150u, 0x003C0A90u);
                li(c, v0, sp0 + 992u);
                c.r[a2].d[0] = c.r[s0].d[0] + 0ull;
                ld128((reg(c, v0) + 48u) & ~15u, c.r[v0]);
                li(c, a0, sp0 + 928u);
                c.r[a1].d[0] = c.r[s2].d[0] + 0ull;
                c.budget -= 7;
                st128((sp0 + 1264u) & ~15u, c.r[v0]); CALL(0x003C1150u, 0x003C0AACu);
                li(c, v0, sp0 + 928u);
                li(c, s1, sp0 + 1268u);
                ld128((reg(c, v0) + 48u) & ~15u, c.r[v1]);
                li(c, s0, sp0 + 1272u);
                st32((sp0 + 1248u), 0u);
                c.f[2] = ld32((reg(c, s1)));
                st32((sp0 + 1252u), 0u);
                c.f[0] = ld32((reg(c, s0)));
                st32((sp0 + 1256u), 0u);
                c.f[4] = ld32((sp0 + 1264u));
                li(c, a0, sp0 + 880u);
                li(c, a1, sp0 + 864u);
                c.r[v0].sd[0] = sx(0x3F800000u);
                st32((sp0 + 1260u), reg(c, v0));
                st128((sp0 + 1248u) & ~15u, c.r[v1]);
                c.f[5] = ld32((sp0 + 1248u));
                st32((sp0 + 876u), reg(c, v0));
                c.f[3] = ld32((sp0 + 1252u));
                c.r[v0].sd[0] = sx(0x40000000u);
                c.f[1] = ld32((sp0 + 1256u));
                c.f[12] = reg(c, v0);
                c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                st32((sp0 + 864u), c.f[4]);
                st32((sp0 + 868u), c.f[2]);
                c.budget -= 28;
                st32((sp0 + 872u), c.f[0]); CALL(0x00323A50u, 0x003C0B1Cu);
                c.r[v0].sd[0] = sx(0x3F800000u);
                st32((sp0 + 896u), 0u);
                st32((sp0 + 908u), reg(c, v0));
                c.f[3] = ld32((reg(c, s1)));
                st32((sp0 + 924u), reg(c, v0));
                c.f[1] = ld32((reg(c, s0)));
                ld128((sp0 + 880u) & ~15u, c.r[v0]);
                c.f[5] = ld32((sp0 + 1264u));
                st32((sp0 + 900u), 0u);
                st32((sp0 + 904u), 0u);
                st128((sp0 + 896u) & ~15u, c.r[v0]);
                c.f[4] = ld32((sp0 + 896u));
                c.f[2] = ld32((sp0 + 900u));
                c.f[0] = ld32((sp0 + 904u));
                c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                st32((sp0 + 912u), c.f[4]);
                st32((sp0 + 916u), c.f[2]);
                st32((sp0 + 920u), c.f[0]);
                ld128((sp0 + 912u) & ~15u, c.r[v0]);
                st128((sp0 + 1280u) & ~15u, c.r[v0]);
                c.budget -= 22;
            }
        }
    }
    li(c, s1, sp0 + 1236u);
    li(c, s0, sp0 + 1240u);
    c.r[v1].sd[0] = sx(0x3F800000u);
    st32((sp0 + 1232u), 0u);
    st32((reg(c, s1)), 0u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((reg(c, s0)), 0u);
    c.f[3] = reg(c, v0);
    st32((sp0 + 1244u), reg(c, v1));
    c.f[1] = ld32((sp0 + 1284u));
    c.f[4] = ld32((reg(c, s2) + 28u));
    li(c, a0, reg(c, s2) + 72u);
    c.f[2] = ld32((sp0 + 1280u));
    c.f[0] = ld32((sp0 + 1288u));
    c.f[5] = 0u;
    c.f[3] = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
    st32((sp0 + 1228u), reg(c, v1));
    c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[3]);
    st32((sp0 + 1220u), c.f[1]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[5]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[5]);
    st32((sp0 + 1216u), c.f[1]);
    st32((sp0 + 1224u), c.f[0]);
    li(c, t9, ld32((reg(c, s2) + 76u)));
    c.f[1] = ld32((reg(c, s2) + 44u));
    c.f[0] = ld32((reg(c, s2) + 232u));
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 30;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x003C0BECu);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x003C105Cu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003C0C28u | kUnwind; return true; }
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
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x003C1084u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003C0C28u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s2) + 76u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s2) + 72u); VCALL(0x003C0C38u);
    li(c, t9, ld32((reg(c, s2) + 84u)));
    c.f[1] = ld32((reg(c, s2) + 48u));
    c.f[0] = ld32((reg(c, s2) + 232u));
    li(c, a0, reg(c, s2) + 80u);
    li(c, t9, ld32((reg(c, t9) + 8u)));
    c.budget -= 7;
    c.f[20] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); VCALL(0x003C0C54u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
    c.f[12] = fp::ee::add(c.fcr31, c.f[20], c.f[0]);
    c.f[1] = reg(c, v0);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(c.f[1]));
    c.budget -= 8;
    if (!(c.fcr31 & kFpuCondition)) {
        c.r[v0].sd[0] = sx(0x40C90000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[13] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[12]); CALL(0x0011D2A0u, 0x003C10ACu);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
        c.f[1] = reg(c, v0);
        c.budget -= 5;
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        if (c.budget < 0 && preempt(c)) { c.pc = 0x003C0C90u | kUnwind; return true; }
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
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], c.f[1]); CALL(0x0011D2A0u, 0x003C10D4u);
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[1] = reg(c, v0);
            c.budget -= 5;
            c.f[12] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003C0C90u | kUnwind; return true; }
        }
    }
    li(c, t9, ld32((reg(c, s2) + 84u)));
    li(c, t9, ld32((reg(c, t9) + 12u)));
    c.budget -= 4;
    li(c, a0, reg(c, s2) + 80u); VCALL(0x003C0CA0u);
    c.f[0] = ld32((reg(c, s2) + 20u));
    c.f[2] = ld32((reg(c, s2) + 52u));
    c.f[1] = ld32((reg(c, s2) + 232u));
    c.f[3] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
    st32((reg(c, s2) + 20u), c.f[0]);
    c.f[0] = ld32((reg(c, s2) + 24u));
    c.f[2] = ld32((reg(c, s2) + 56u));
    c.f[1] = ld32((reg(c, s2) + 232u));
    c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[1]);
    st32((reg(c, s2) + 24u), c.f[0]);
    c.f[0] = ld32((reg(c, s2) + 72u));
    c.r[v1].d[0] = ld16((reg(c, gp) - 29224u));
    st32((sp0 + 1308u), c.f[0]);
    li(c, v0, ld32((reg(c, s2) + 16u)));
    c.r[v0].d[0] = ld16((reg(c, v0) + 108u));
    c.budget -= 21;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.f[20] = ld32((reg(c, s2) + 80u));
        if (t) {
            c.f[1] = ld32((sp0 + 1308u));
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[0] = reg(c, v0);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            c.budget -= 8;
            st32((sp0 + 1308u), c.f[0]);
            if (c.budget < 0 && preempt(c)) { c.pc = 0x003C0CF4u | kUnwind; return true; }
        }
    }
    c.r[a2].sd[0] = sx(0x3F800000u);
    c.r[v0].sd[0] = sx(0xBF800000u);
    st32((sp0 + 788u), reg(c, v0));
    c.f[0] = ld32((reg(c, gp) - 29216u));
    st32((sp0 + 784u), 0u);
    li(c, v1, sp0 + 356u);
    st32((sp0 + 792u), 0u);
    c.f[1] = ld32((reg(c, gp) - 29216u));
    st32((sp0 + 796u), reg(c, a2));
    li(c, v0, sp0 + 340u);
    li(c, a1, ld32((reg(c, s2) + 16u)));
    li(c, a0, sp0 + 368u);
    st32((sp0 + 352u), 0u);
    st32((sp0 + 360u), 0u);
    st32((sp0 + 364u), reg(c, a2));
    st32((sp0 + 336u), 0u);
    st32((sp0 + 344u), 0u);
    li(c, a1, ld32((reg(c, a1) + 96u)));
    st32((sp0 + 348u), reg(c, a2));
    li(c, a1, ld32((reg(c, a1) + 80u)));
    ld128((reg(c, a1) + 48u) & ~15u, c.r[a1]);
    st128((sp0 + 352u) & ~15u, c.r[a1]);
    st32((reg(c, v1)), c.f[0]);
    st32((sp0 + 816u), 0u);
    ld128((sp0 + 352u) & ~15u, c.r[v1]);
    st32((sp0 + 820u), 0u);
    st32((sp0 + 824u), 0u);
    st32((sp0 + 828u), reg(c, a2));
    st128((sp0 + 816u) & ~15u, c.r[v1]);
    li(c, v1, ld32((reg(c, s2) + 16u)));
    li(c, v1, ld32((reg(c, v1) + 80u)));
    ld128((reg(c, v1) + 48u) & ~15u, c.r[v1]);
    st128((sp0 + 336u) & ~15u, c.r[v1]);
    st32((reg(c, v0)), c.f[1]);
    st32((sp0 + 860u), reg(c, a2));
    ld128((sp0 + 336u) & ~15u, c.r[v0]);
    st32((sp0 + 848u), 0u);
    st32((sp0 + 852u), 0u);
    st32((sp0 + 856u), 0u);
    c.budget -= 41;
    st128((sp0 + 848u) & ~15u, c.r[v0]); CALL(0x00322CE0u, 0x003C0D98u);
    li(c, a0, sp0 + 368u);
    li(c, a1, sp0 + 848u);
    li(c, a2, sp0 + 816u);
    c.budget -= 5;
    li(c, a3, sp0 + 784u); CALL(0x00145610u, 0x003C0DACu);
    c.budget -= 2;
    li(c, a0, sp0 + 1152u); CALL(0x00322CE0u, 0x003C0DB4u);
    li(c, v1, sp0 + 368u);
    c.r[v0].sd[0] = sx(0xC1880000u);
    ld128((reg(c, v1)) & ~15u, c.r[t0]);
    li(c, t1, sp0 + 1152u);
    ld128((reg(c, v1) + 16u) & ~15u, c.r[a3]);
    c.f[1] = reg(c, v0);
    ld128((reg(c, v1) + 32u) & ~15u, c.r[a2]);
    li(c, a0, sp0 + 208u);
    ld128((reg(c, v1) + 48u) & ~15u, c.r[a1]);
    c.r[v0].sd[0] = sx(0x3F800000u);
    st128((reg(c, t1)) & ~15u, c.r[t0]);
    st128((reg(c, t1) + 16u) & ~15u, c.r[a3]);
    st128((reg(c, t1) + 32u) & ~15u, c.r[a2]);
    ld128((sp0 + 1216u) & ~15u, c.r[v1]);
    st128((reg(c, t1) + 48u) & ~15u, c.r[a1]);
    st128((sp0 + 1232u) & ~15u, c.r[v1]);
    c.f[0] = ld32((reg(c, s2) + 20u));
    c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 1148u), reg(c, v0));
    st32((sp0 + 1136u), 0u);
    st32((sp0 + 1140u), 0u);
    c.budget -= 23;
    st32((sp0 + 1144u), c.f[0]); CALL(0x00137DB0u, 0x003C0E10u);
    li(c, a0, sp0 + 208u);
    c.budget -= 3;
    li(c, a1, sp0 + 1308u); CALL(0x00137D00u, 0x003C0E1Cu);
    c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
    c.budget -= 3;
    li(c, a0, sp0 + 608u); CALL(0x00137CA0u, 0x003C0E28u);
    li(c, a0, sp0 + 272u);
    c.budget -= 3;
    li(c, a1, sp0 + 1152u); CALL(0x00137CA0u, 0x003C0E34u);
    c.budget -= 2;
    li(c, a0, sp0 + 272u); CALL(0x00145530u, 0x003C0E3Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x003C0E44u);
    li(c, a0, sp0 + 672u);
    c.budget -= 3;
    li(c, a1, sp0 + 272u); CALL(0x00137CA0u, 0x003C0E50u);
    li(c, a0, sp0 + 736u);
    li(c, a1, sp0 + 1136u);
    c.budget -= 4;
    li(c, a2, sp0 + 672u); CALL(0x003239D0u, 0x003C0E60u);
    li(c, a0, sp0 + 752u);
    li(c, a1, sp0 + 736u);
    c.budget -= 4;
    li(c, a2, sp0 + 608u); CALL(0x003239D0u, 0x003C0E70u);
    c.r[v0].sd[0] = sx(0x3F800000u);
    c.f[6] = reg(c, v0);
    c.f[7] = 0u;
    ld128((sp0 + 752u) & ~15u, c.r[v0]);
    c.f[5] = ld32((sp0 + 1232u));
    c.f[3] = ld32((reg(c, s1)));
    c.f[1] = ld32((reg(c, s0)));
    fpu_compare(c, fp::key(c.f[7]) == fp::key(c.f[20]));
    st128((sp0 + 1136u) & ~15u, c.r[v0]);
    c.f[4] = ld32((sp0 + 1136u));
    c.f[2] = ld32((sp0 + 1140u));
    c.f[0] = ld32((sp0 + 1144u));
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32((sp0 + 1232u), c.f[4]);
    st32((reg(c, s1)), c.f[2]);
    c.budget -= 19;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32((reg(c, s0)), c.f[0]);
        if (!t) {
            c.f[1] = ld32((reg(c, s2) + 20u));
            c.r[v1].sd[0] = sx(0x41880000u);
            c.r[v0].sd[0] = sx(0x40490000u);
            li(c, a0, sp0 + 80u);
            c.f[2] = reg(c, v1);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;
            c.f[0] = reg(c, v0);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
            st32((sp0 + 1132u), c.f[6]);
            st32((sp0 + 1304u), c.f[0]);
            st32((sp0 + 1120u), c.f[7]);
            st32((sp0 + 1128u), c.f[7]);
            c.budget -= 16;
            st32((sp0 + 1124u), c.f[1]); CALL(0x00137DB0u, 0x003C0EFCu);
            li(c, a0, sp0 + 80u);
            c.budget -= 3;
            li(c, a1, sp0 + 1304u); CALL(0x0019EE40u, 0x003C0F08u);
            c.r[a1].d[0] = c.r[v0].d[0] + 0ull;
            c.budget -= 3;
            li(c, a0, sp0 + 432u); CALL(0x00137CA0u, 0x003C0F14u);
            li(c, a0, sp0 + 144u);
            c.budget -= 3;
            li(c, a1, sp0 + 1152u); CALL(0x00137CA0u, 0x003C0F20u);
            c.budget -= 2;
            li(c, a0, sp0 + 144u); CALL(0x00145530u, 0x003C0F28u);
            c.budget -= 2;
            c.r[a0].d[0] = c.r[v0].d[0] + 0ull; CALL(0x00145500u, 0x003C0F30u);
            li(c, a0, sp0 + 496u);
            c.budget -= 3;
            li(c, a1, sp0 + 144u); CALL(0x00137CA0u, 0x003C0F3Cu);
            li(c, a0, sp0 + 560u);
            li(c, a1, sp0 + 1120u);
            c.budget -= 4;
            li(c, a2, sp0 + 496u); CALL(0x003239D0u, 0x003C0F4Cu);
            li(c, a0, sp0 + 576u);
            li(c, a1, sp0 + 560u);
            c.budget -= 4;
            li(c, a2, sp0 + 432u); CALL(0x003239D0u, 0x003C0F5Cu);
            ld128((sp0 + 576u) & ~15u, c.r[v0]);
            c.f[3] = ld32((reg(c, s1)));
            c.f[5] = ld32((sp0 + 1232u));
            c.f[1] = ld32((reg(c, s0)));
            st128((sp0 + 1120u) & ~15u, c.r[v0]);
            c.f[4] = ld32((sp0 + 1120u));
            c.f[2] = ld32((sp0 + 1124u));
            c.f[0] = ld32((sp0 + 1128u));
            c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
            c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
            c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
            st32((sp0 + 1232u), c.f[4]);
            st32((reg(c, s0)), c.f[0]);
            st32((reg(c, s1)), c.f[2]);
            c.budget -= 14;
        }
    }
    c.f[1] = ld32((reg(c, s2) + 24u));
    c.f[0] = ld32((reg(c, s1)));
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.budget -= 5;
    st32((reg(c, s1)), c.f[0]); CALL(0x00287B40u, 0x003C0FA8u);
    c.f[13] = 0u;
    li(c, a0, sp0 + 1232u);
    c.f[12] = c.f[0];
    c.budget -= 5;
    li(c, a1, sp0 + 1216u); CALL(0x00146250u, 0x003C0FBCu);
    ld128((sp0 + 1232u) & ~15u, c.r[v1]);
    c.f[0] = 0u;
    st128((reg(c, s2) + 240u) & ~15u, c.r[v1]);
    ld128((sp0 + 1216u) & ~15u, c.r[v1]);
    st128((reg(c, s2) + 256u) & ~15u, c.r[v1]);
    c.f[2] = ld32((reg(c, s2) + 232u));
    c.f[1] = ld32((reg(c, s2) + 36u));
    c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[2]);
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    c.budget -= 11;
    { const bool t = !(c.fcr31 & kFpuCondition); st32((reg(c, s2) + 36u), c.f[1]);
        if (!t) {
            li(c, v0, ld32((reg(c, s2) + 8u)));
            li(c, a0, ld32((reg(c, v0) + 96u)));
            c.budget -= 4;
            if (c.r[a0].d[0] != 0ull) {
                c.budget -= 2;
                CALL(0x002B0C30u, 0x003C1000u);
                c.r[s0].d[0] = c.r[v0].d[0] + 0ull;
                c.budget -= 3;
                if (c.r[s0].d[0] != 0ull) {
                    c.budget -= 2;
                    li(c, a0, reg(c, s0) + 16224u); CALL(0x002B3D40u, 0x003C1014u);
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    c.budget -= 3;
                    if (c.r[v0].d[0] == 0ull) {
                        c.budget -= 2;
                        li(c, a0, reg(c, s0) + 16224u); CALL(0x002B4220u, 0x003C1028u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, s0, ld32((reg(c, s2) + 8u)));
                            c.r[a0].d[0] = c.r[s2].d[0] + 0ull;
                            c.budget -= 4;
                            li(c, a1, 0u + 1u); CALL(0x002897F0u, 0x003C1040u);
                            c.budget -= 2;
                            st32((reg(c, s2) + 8u), reg(c, s0));
                            c.r[ra].d[0] = ld64((sp0 + 64u));
                            c.f[20] = ld32((sp0));
                            ld128((sp0 + 48u) & ~15u, c.r[s2]);
                            ld128((sp0 + 32u) & ~15u, c.r[s1]);
                            ld128((sp0 + 16u) & ~15u, c.r[s0]);
                            c.budget -= 7;
                            { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1312u);  c.pc = to; return true; }
                        }
                    }
                }
            }
            li(c, a1, ld32((reg(c, s2) + 16u)));
            c.r[s0].d[0] = ld8((reg(c, s2) + 40u));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00288BA0u, 0x003C1118u);
            c.budget -= 2;
            if (c.r[s0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00289400u, 0x003C1128u);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[s2].d[0] + 0ull; CALL(0x00289550u, 0x003C1130u);
            }
        }
    }
    c.r[ra].d[0] = ld64((sp0 + 64u));
    c.f[20] = ld32((sp0));
    ld128((sp0 + 48u) & ~15u, c.r[s2]);
    ld128((sp0 + 32u) & ~15u, c.r[s1]);
    ld128((sp0 + 16u) & ~15u, c.r[s0]);
    c.budget -= 7;
    { const std::uint32_t to = reg(c, ra); li(c, sp, reg(c, sp) + 1312u);  c.pc = to; return true; }
}

// FUN_003C1150: llama FUN_00322CE0(sp+192) y, segun *(a1+12) (0, 1 o 2), llena sp+192 con 64 bytes: 0 -> desde *(a2+80); 1 -> la
// funcion indirecta *(*(a2+12)+60)(sp+128, a2); 2 -> *(*(a2+12)+64)(sp+64, a2); otro valor: no llena. Despues llama
// FUN_00322CE0(a0) y copia a la direccion a0 los 64 bytes de sp+192. Evidencia: traduccion. Confianza: baja.
bool object_fill_and_copy_64_bytes_by_kind(Cpu &c, std::uint32_t depth) {
    enter(c, 256, 48);
    save(c, s2, 32);
    move(c, s2, a1);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a2);
    move(c, s0, a0);
    c.budget -= 10;
    li(c, a0, t + 192u);
    CALL(0x00322CE0u, 0x003C1178u);
    li(c, v1, ld32(reg(c, s2) + 12u));
    li(c, v0, 2u);
    c.budget -= 4;
    auto copy_rows_from = [&](std::uint32_t src) {
        ld128(src & ~15u, c.r[a1]);
        ld128((src + 16u) & ~15u, c.r[a0]);
        ld128((src + 32u) & ~15u, c.r[v1]);
        ld128((src + 48u) & ~15u, c.r[v0]);
        st128((t + 192u) & ~15u, c.r[a1]);
        st128((t + 208u) & ~15u, c.r[a0]);
        st128((t + 224u) & ~15u, c.r[v1]);
        st128((t + 240u) & ~15u, c.r[v0]);
    };
    bool join = true;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, t9, ld32(reg(c, s1) + 12u));
        li(c, a0, t + 64u);
        li(c, t9, ld32(reg(c, t9) + 64u));
        c.budget -= 5;
        move(c, a1, s1);
        if (!jalv(c, 0x003C1218u, depth)) return true;
        copy_rows_from(t + 64u);
        c.budget -= 8;
    } else {
        li(c, v0, 1u);
        c.budget -= 3;
        if (c.r[v1].d[0] == c.r[v0].d[0]) {
            li(c, t9, ld32(reg(c, s1) + 12u));
            li(c, a0, t + 128u);
            li(c, t9, ld32(reg(c, t9) + 60u));
            c.budget -= 5;
            move(c, a1, s1);
            if (!jalv(c, 0x003C11E0u, depth)) return true;
            copy_rows_from(t + 128u);
            c.budget -= 9;
        } else {
            c.budget -= 2;
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, ld32(reg(c, s1) + 80u));
                ld128(reg(c, v1) & ~15u, c.r[v0]);
                st128((t + 192u) & ~15u, c.r[v0]);
                ld128((reg(c, v1) + 16u) & ~15u, c.r[v0]);
                st128((t + 208u) & ~15u, c.r[v0]);
                ld128((reg(c, v1) + 32u) & ~15u, c.r[v0]);
                st128((t + 224u) & ~15u, c.r[v0]);
                ld128((reg(c, v1) + 48u) & ~15u, c.r[v0]);
                c.budget -= 10;
                st128((t + 240u) & ~15u, c.r[v0]);
            } else {
                c.budget -= 2;
                move(c, a0, s0);
                join = false;
            }
        }
    }
    if (join) {
        move(c, a0, s0);
        c.budget -= 1;
    }
    c.budget -= 2;
    CALL(0x00322CE0u, 0x003C1244u);
    li(c, a0, t + 192u);
    for (std::uint32_t i = 0; i < 4; ++i) {
        ld128((reg(c, a0) + 16u * i) & ~15u, c.r[v1]);
        st128((reg(c, s0) + 16u * i) & ~15u, c.r[v1]);
    }
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 15;
    return leave(c, 256);
}
