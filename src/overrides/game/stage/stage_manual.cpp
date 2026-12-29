// Modulo stage: funciones a mano. Lo incluye overrides_manual.cpp; rango de direcciones y evidencia en config/modules.csv.

// FUN_0015CF20: guarda el Vec4 *v (a1) en +672, +1264 y +1856 del objeto (a0): tres entradas separadas 592 bytes.
// Evidencia: traduccion de 0x15CF20. Confianza: baja (el tamano de entrada sale solo de la diferencia de offsets).
bool object_store_vec4_in_three_entries(Cpu &c, std::uint32_t) {
    ld128(align16(reg(c, a1)), c.r[v1]);
    st128(align16(reg(c, a0) + 672u), c.r[v1]);
    st128(align16(reg(c, a0) + 1264u), c.r[v1]);
    c.budget -= 5;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, a0) + 1856u), c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_0015D340: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool call_virtual_64_with_vector_copy_0015D340(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 32u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st64(sp0, c.r[ra].d[0]);
    st32(sp0 + 28u, reg(c, v0));
    ld128(align16(reg(c, a1)), c.r[v0]);
    st32(sp0 + 16u, 0u);
    st32(sp0 + 20u, 0u);
    st32(sp0 + 24u, 0u);
    st128(align16(sp0 + 16u), c.r[v0]);
    li(c, t9, ld32(reg(c, a0) + modelo_de_escenario::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 64u));
    c.budget -= 13;
    li(c, a1, sp0 + 16u); VCALL(0x0015D374u);
    c.r[ra].d[0] = ld64(sp0);
    c.budget -= 3;
    RETURN_FRAME(32);
}

// FUN_0015F150: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 13EF40, 14E880, 151450, 15D200, 160E10, 166320, 168A60, 2B7680, 3189D0, 319160; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_construct_scenery_models_0015F150(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    li(c, v0, 1u);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    c.r[s8].d[0] = c.r[a3].d[0];
    st128(align16(sp0 + 96u), c.r[s6]);
    c.r[s7].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = 0ull;
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st8(reg(c, a0) + 251u, u8(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, a1) + 274u);
    st16(reg(c, a0) + base_cargador_escenario::numero_escenario, u16(reg(c, v0)));
    c.f[0] = ld32(reg(c, a1) + 256u);
    st32(reg(c, a0) + 256u, c.f[0]);
    c.f[0] = ld32(reg(c, a1) + 260u);
    st32(reg(c, a0) + 260u, c.f[0]);
    c.f[0] = ld32(reg(c, a1) + 264u);
    st32(reg(c, a0) + 264u, c.f[0]);
    c.r[v0].d[0] = ld16(reg(c, a1) + 268u);
    st16(reg(c, a0) + base_cargador_escenario::ancho_rejilla, u16(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, a1) + 270u);
    st16(reg(c, a0) + base_cargador_escenario::alto_rejilla, u16(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, a1) + 244u);
    st16(reg(c, a0) + base_cargador_escenario::indice_columna, u16(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, a1) + 246u);
    st16(reg(c, a0) + base_cargador_escenario::indice_fila, u16(reg(c, v0)));
    st32(reg(c, a0) + 228u, 0u);
    st32(reg(c, a0) + 224u, 0u);
    li(c, v0, ld32(reg(c, a1) + 300u));
    st32(reg(c, a0) + base_cargador_escenario::fila_archivos, reg(c, v0));
    c.r[v0].d[0] = ld16(reg(c, a1) + 344u);
    st16(reg(c, a0) + 344u, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, a1) + 348u));
    st32(reg(c, a0) + 348u, reg(c, v0));
    c.r[v0].d[0] = ld16(reg(c, a1) + 352u);
    st16(reg(c, a0) + 352u, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, a1) + 356u));
    st32(reg(c, a0) + 356u, reg(c, v0));
    c.r[v0].d[0] = ld8(reg(c, a1) + 376u);
    st8(reg(c, a0) + 376u, u8(reg(c, v0)));
    c.r[v0].d[0] = ld8(reg(c, a1) + 377u);
    st8(reg(c, a0) + 377u, u8(reg(c, v0)));
    st32(reg(c, a0) + base_cargador_escenario::objeto_arranque_diferido, 0u);
    c.r[v0].d[0] = ld16(reg(c, a1) + 272u);
    st16(reg(c, a0) + 272u, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, a1) + 288u));
    st32(reg(c, a0) + 288u, reg(c, v0));
    li(c, v0, ld32(reg(c, a1) + 292u));
    st32(reg(c, a0) + 292u, reg(c, v0));
    li(c, v0, ld32(reg(c, a1) + 296u));
    st32(reg(c, a0) + 296u, reg(c, v0));
    li(c, v0, ld32(reg(c, a1) + 388u));
    st32(reg(c, a0) + 388u, reg(c, v0));
    li(c, v0, ld32(reg(c, a1) + 304u));
    st32(reg(c, a0) + 304u, reg(c, v0));
    li(c, v0, ld32(reg(c, a1) + 276u));
    st32(reg(c, a0) + 276u, reg(c, v0));
    c.r[v1].d[0] = ld16(reg(c, a0) + base_cargador_escenario::ancho_rejilla);
    c.r[v0].d[0] = ld16(reg(c, a0) + base_cargador_escenario::alto_rejilla);
    mmi::mult(c, 0, reg(c, v1), reg(c, v0));
    c.r[s0].d[0] = c.lo.d[0];
    li(c, v0, reg(c, s0) << 3);
    li(c, v1, reg(c, v0) - reg(c, s0));
    li(c, v0, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) - reg(c, v1));
    li(c, v0, reg(c, v0) << 4);
    c.budget -= 75;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0015F27Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00160000u);
            c.r[a2].sd[0] = sx(0x00160000u);
            c.r[t0].d[0] = c.r[s0].d[0];
            li(c, s3, 1u);
            c.r[a0].d[0] = c.r[s4].d[0];
            li(c, a1, reg(c, a1) - 1296u);
            li(c, a2, reg(c, a2) - 1520u);
            c.budget -= 9;
            li(c, a3, 336u); CALL(fn::construct_new_array_001022A0, 0x0015F4E4u);
            c.budget -= 2;
            c.r[s4].d[0] = c.r[v0].d[0];
            YIELD_AT(0x0015F284u);
        }
    }
    st32(reg(c, s2) + base_cargador_escenario::celdas_rejilla, reg(c, s4));
    c.r[v0].d[0] = ld16(reg(c, s2) + base_cargador_escenario::alto_rejilla);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;
        if (!t) {
            { bool again;
            do {
                c.r[v1].d[0] = ld16(reg(c, s2) + base_cargador_escenario::ancho_rejilla);
                c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 4;
                { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull;
                    if (!t) {
                        c.r[s0].d[0] = c.r[s4].d[0] & 65535ull;
                        c.budget -= 2;
                        { bool again;
                        do {
                            c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
                            c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
                            mmi::mult(c, 0, reg(c, s0), reg(c, v1));
                            c.r[a0].d[0] = c.lo.d[0];
                            li(c, v1, ld32(reg(c, s2) + 276u));
                            li(c, a1, reg(c, v0) + reg(c, a0));
                            li(c, a0, reg(c, a1) << 2);
                            li(c, v1, reg(c, v1) + reg(c, a0));
                            c.r[v1].d[0] = ld16(reg(c, v1));
                            c.budget -= 10;
                            if (c.r[v1].d[0] != 0ull) {
                                li(c, v1, reg(c, a1) << 3);
                                li(c, a0, ld32(reg(c, s2) + base_cargador_escenario::celdas_rejilla));
                                li(c, a2, reg(c, v1) - reg(c, a1));
                                c.r[v1].d[0] = ld16(reg(c, s1) + 268u);
                                li(c, a1, reg(c, a2) << 2);
                                li(c, a1, reg(c, a1) - reg(c, a2));
                                li(c, a1, reg(c, a1) << 4);
                                li(c, a0, reg(c, a0) + reg(c, a1));
                                mmi::mult(c, 0, reg(c, s0), reg(c, v1));
                                c.r[a1].d[0] = c.lo.d[0];
                                li(c, a2, ld32(reg(c, s2) + 304u));
                                li(c, a1, reg(c, v0) + reg(c, a1));
                                li(c, v1, ld32(reg(c, s1) + 280u));
                                li(c, v0, reg(c, a1) << 3);
                                li(c, a1, reg(c, v0) - reg(c, a1));
                                li(c, v0, reg(c, a1) << 2);
                                li(c, v0, reg(c, v0) - reg(c, a1));
                                li(c, v0, reg(c, v0) << 4);
                                c.budget -= 19;
                                li(c, a1, reg(c, v1) + reg(c, v0)); CALL(fn::stage_create_three_models_set_matrix_00168A60, 0x0015F324u);
                                c.budget -= 2;
                                { const bool t = 0ull == 0ull;  if (t) { goto L_0015F380; } }
                            }
                            li(c, v1, reg(c, a1) << 3);
                            li(c, a2, reg(c, v1) - reg(c, a1));
                            li(c, a0, ld32(reg(c, s2) + base_cargador_escenario::celdas_rejilla));
                            c.r[v1].d[0] = ld16(reg(c, s1) + 268u);
                            li(c, a1, reg(c, a2) << 2);
                            li(c, a1, reg(c, a1) - reg(c, a2));
                            li(c, a1, reg(c, a1) << 4);
                            li(c, a0, reg(c, a0) + reg(c, a1));
                            mmi::mult(c, 0, reg(c, s0), reg(c, v1));
                            c.r[a1].d[0] = c.lo.d[0];
                            c.r[a2].d[0] = 0ull;
                            li(c, a1, reg(c, v0) + reg(c, a1));
                            li(c, v1, ld32(reg(c, s1) + 280u));
                            li(c, v0, reg(c, a1) << 3);
                            li(c, a1, reg(c, v0) - reg(c, a1));
                            li(c, v0, reg(c, a1) << 2);
                            li(c, v0, reg(c, v0) - reg(c, a1));
                            li(c, v0, reg(c, v0) << 4);
                            c.budget -= 19;
                            li(c, a1, reg(c, v1) + reg(c, v0)); CALL(fn::stage_create_three_models_set_matrix_00168A60, 0x0015F37Cu);
                            c.budget -= 1;
L_0015F380:;
                            c.r[v1].d[0] = ld16(reg(c, s2) + base_cargador_escenario::ancho_rejilla);
                            li(c, s3, reg(c, s3) + 1u);
                            c.r[v0].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            again = c.r[v0].d[0] != 0ull;
                            if (again) { YIELD_AT(0x0015F2B0u); }
                        } while (again); }
                        c.budget -= 1;
                    }
                }
                c.r[v0].d[0] = ld16(reg(c, s2) + base_cargador_escenario::alto_rejilla);
                li(c, s4, reg(c, s4) + 1u);
                c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x0015F298u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v0, ld32(reg(c, s1) + 316u));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld16(reg(c, s1) + 308u);
        st16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_1, u16(reg(c, v0)));
        li(c, v0, ld32(reg(c, s1) + 312u));
        st32(reg(c, s2) + base_cargador_escenario::registros_grupo_1, reg(c, v0));
        c.r[v0].d[0] = ld16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_1);
        c.budget -= 7;
        li(c, a0, reg(c, v0) << 2); CALL(fn::operator_new_array_00100480, 0x0015F508u);
        st32(reg(c, s2) + base_cargador_escenario::objetos_grupo_1, reg(c, v0));
        c.r[v0].d[0] = ld16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_1);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = 0ull;  if (t) { YIELD_AT(0x0015F3D0u); goto L_0015F3D0; } }
        c.r[s4].d[0] = 0ull;
        c.r[s3].d[0] = 0ull;
        c.budget -= 2;
        { bool again;
        do {
            c.budget -= 2;
            li(c, a0, 2272u); CALL(fn::operator_new_00100590, 0x0015F52Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s5].d[0] = c.r[v0].d[0];
                if (t) {
                    li(c, a0, reg(c, s5) + 2236u);
                    li(c, s6, 1u);
                    c.budget -= 4;
                    st32(reg(c, s5) + 256u, reg(c, a0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0015F5D4u);
                    c.r[a0].d[0] = c.r[s5].d[0];
                    c.budget -= 3;
                    c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x0015F5E0u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s5) + modelo_base::nodo_raiz); CALL(fn::construct_002B7680, 0x0015F5E8u);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    c.r[a2].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 2832u);
                    c.r[v1].sd[0] = sx(0x004C0000u);
                    st32(reg(c, s5) + modelo_base::tabla_virtual, reg(c, v0));
                    li(c, a2, reg(c, a2) - 2708u);
                    li(c, a1, ld32(reg(c, s5) + modelo_base::tarea_asociada));
                    li(c, v1, reg(c, v1) - 2760u);
                    li(c, v0, reg(c, s5) + modelo_base::objeto_base_virtual);
                    li(c, a0, reg(c, s5) + modelo_base::miembro_incrustado_primero);
                    st32(reg(c, a1) + 16u, reg(c, a2));
                    st32(reg(c, s5) + modelo_base::tabla_virtual_nodo, reg(c, v1));
                    li(c, v1, ld32(reg(c, s5) + modelo_base::tarea_asociada));
                    li(c, v0, reg(c, v0) - reg(c, v1));
                    c.budget -= 16;
                    st32(reg(c, v1) + 20u, reg(c, v0)); CALL(fn::construct_0015D200, 0x0015F628u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s5) + modelo_base::grupo_sprites_segundo); CALL(fn::construct_0015D200, 0x0015F630u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s5) + modelo_base::grupo_sprites_tercero); CALL(fn::construct_0015D200, 0x0015F638u);
                    st32(reg(c, s5) + modelo_base::conjunto_movimientos, 0u);
                    c.budget -= 3;
                    { const bool t = 0ull == 0ull; st32(reg(c, s5) + modelo_base::escena_vinculada, 0u);  if (t) { YIELD_AT(0x0015F538u); goto L_0015F538; } }
                }
            }
            c.budget -= 1;
L_0015F538:;
            li(c, v0, ld32(reg(c, s2) + base_cargador_escenario::objetos_grupo_1));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st32(reg(c, v0), reg(c, s5));
            li(c, v1, ld32(reg(c, s2) + base_cargador_escenario::objetos_grupo_1));
            li(c, v0, ld32(reg(c, s1) + 316u));
            li(c, v1, reg(c, v1) + reg(c, s4));
            li(c, a0, ld32(reg(c, v1)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            li(c, t9, ld32(reg(c, a0) + 276u));
            li(c, t9, ld32(reg(c, t9) + 120u));
            c.budget -= 12;
            li(c, a1, ld32(reg(c, v0))); VCALL(0x0015F568u);
            li(c, v1, ld32(reg(c, s2) + base_cargador_escenario::registros_grupo_1));
            li(c, v0, ld32(reg(c, s2) + base_cargador_escenario::objetos_grupo_1));
            li(c, a1, reg(c, v1) + reg(c, s3));
            li(c, v1, reg(c, v0) + reg(c, s4));
            li(c, v1, ld32(reg(c, v1)));
            ld128(align16(reg(c, a1)), c.r[v0]);
            li(c, a0, reg(c, v1) + 288u);
            st128(align16(reg(c, v1) + 288u), c.r[v0]);
            ld128(align16(reg(c, a1) + 16u), c.r[v0]);
            st128(align16(reg(c, v1) + 304u), c.r[v0]);
            ld128(align16(reg(c, a1) + 32u), c.r[v0]);
            st128(align16(reg(c, v1) + 320u), c.r[v0]);
            ld128(align16(reg(c, a1) + 48u), c.r[v0]);
            c.budget -= 15;
            st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0015F5A4u);
            c.r[v0].d[0] = ld16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_1);
            li(c, s0, reg(c, s0) + 1u);
            li(c, s4, reg(c, s4) + 4u);
            c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 6;
            again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 112u);
            if (again) { YIELD_AT(0x0015F524u); }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, v0, ld32(reg(c, s1) + 328u));  if (t) { YIELD_AT(0x0015F3D4u); goto L_0015F3D4; } }
    }
    c.r[v0].d[0] = ld16(reg(c, s1) + 308u);
    st16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_1, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, s1) + 312u));
    st32(reg(c, s2) + base_cargador_escenario::registros_grupo_1, reg(c, v0));
    st32(reg(c, s2) + base_cargador_escenario::objetos_grupo_1, 0u);
    c.budget -= 5;
L_0015F3D0:;
    li(c, v0, ld32(reg(c, s1) + 328u));
    c.budget -= 1;
L_0015F3D4:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld16(reg(c, s1) + 320u);
        st16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_2, u16(reg(c, v0)));
        li(c, v0, ld32(reg(c, s1) + 324u));
        st32(reg(c, s2) + base_cargador_escenario::registros_grupo_2, reg(c, v0));
        c.r[v0].d[0] = ld16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_2);
        c.budget -= 7;
        li(c, a0, reg(c, v0) << 2); CALL(fn::operator_new_array_00100480, 0x0015F664u);
        st32(reg(c, s2) + base_cargador_escenario::objetos_grupo_2, reg(c, v0));
        c.r[v0].d[0] = ld16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_2);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = 0ull;  if (t) { YIELD_AT(0x0015F3F0u); goto L_0015F3F0; } }
        c.r[s4].d[0] = 0ull;
        c.r[s3].d[0] = 0ull;
        c.budget -= 2;
        { bool again;
        do {
            c.budget -= 2;
            li(c, a0, 2272u); CALL(fn::operator_new_00100590, 0x0015F688u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; c.r[s5].d[0] = c.r[v0].d[0];
                if (t) {
                    li(c, a0, reg(c, s5) + 2236u);
                    li(c, s6, 1u);
                    c.budget -= 4;
                    st32(reg(c, s5) + 256u, reg(c, a0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0015F72Cu);
                    c.r[a0].d[0] = c.r[s5].d[0];
                    c.budget -= 3;
                    c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x0015F738u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s5) + modelo_base::nodo_raiz); CALL(fn::construct_002B7680, 0x0015F740u);
                    c.r[v0].sd[0] = sx(0x004C0000u);
                    c.r[a2].sd[0] = sx(0x004C0000u);
                    li(c, v0, reg(c, v0) - 2832u);
                    c.r[v1].sd[0] = sx(0x004C0000u);
                    st32(reg(c, s5) + modelo_base::tabla_virtual, reg(c, v0));
                    li(c, a2, reg(c, a2) - 2708u);
                    li(c, a1, ld32(reg(c, s5) + modelo_base::tarea_asociada));
                    li(c, v1, reg(c, v1) - 2760u);
                    li(c, v0, reg(c, s5) + modelo_base::objeto_base_virtual);
                    li(c, a0, reg(c, s5) + modelo_base::miembro_incrustado_primero);
                    st32(reg(c, a1) + 16u, reg(c, a2));
                    st32(reg(c, s5) + modelo_base::tabla_virtual_nodo, reg(c, v1));
                    li(c, v1, ld32(reg(c, s5) + modelo_base::tarea_asociada));
                    li(c, v0, reg(c, v0) - reg(c, v1));
                    c.budget -= 16;
                    st32(reg(c, v1) + 20u, reg(c, v0)); CALL(fn::construct_0015D200, 0x0015F780u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s5) + modelo_base::grupo_sprites_segundo); CALL(fn::construct_0015D200, 0x0015F788u);
                    c.budget -= 2;
                    li(c, a0, reg(c, s5) + modelo_base::grupo_sprites_tercero); CALL(fn::construct_0015D200, 0x0015F790u);
                    st32(reg(c, s5) + modelo_base::conjunto_movimientos, 0u);
                    c.budget -= 3;
                    { const bool t = 0ull == 0ull; st32(reg(c, s5) + modelo_base::escena_vinculada, 0u);  if (t) { YIELD_AT(0x0015F690u); goto L_0015F690; } }
                }
            }
L_0015F690:;
            li(c, v0, ld32(reg(c, s2) + base_cargador_escenario::objetos_grupo_2));
            li(c, v0, reg(c, v0) + reg(c, s4));
            st32(reg(c, v0), reg(c, s5));
            li(c, v1, ld32(reg(c, s2) + base_cargador_escenario::objetos_grupo_2));
            li(c, v0, ld32(reg(c, s1) + 328u));
            li(c, v1, reg(c, v1) + reg(c, s4));
            li(c, a0, ld32(reg(c, v1)));
            li(c, v0, reg(c, v0) + reg(c, s4));
            li(c, t9, ld32(reg(c, a0) + 276u));
            li(c, t9, ld32(reg(c, t9) + 120u));
            c.budget -= 12;
            li(c, a1, ld32(reg(c, v0))); VCALL(0x0015F6C0u);
            li(c, v1, ld32(reg(c, s2) + base_cargador_escenario::registros_grupo_2));
            li(c, v0, ld32(reg(c, s2) + base_cargador_escenario::objetos_grupo_2));
            li(c, a1, reg(c, v1) + reg(c, s3));
            li(c, v1, reg(c, v0) + reg(c, s4));
            li(c, v1, ld32(reg(c, v1)));
            ld128(align16(reg(c, a1)), c.r[v0]);
            li(c, a0, reg(c, v1) + 288u);
            st128(align16(reg(c, v1) + 288u), c.r[v0]);
            ld128(align16(reg(c, a1) + 16u), c.r[v0]);
            st128(align16(reg(c, v1) + 304u), c.r[v0]);
            ld128(align16(reg(c, a1) + 32u), c.r[v0]);
            st128(align16(reg(c, v1) + 320u), c.r[v0]);
            ld128(align16(reg(c, a1) + 48u), c.r[v0]);
            c.budget -= 15;
            st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0015F6FCu);
            c.r[v0].d[0] = ld16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_2);
            li(c, s0, reg(c, s0) + 1u);
            li(c, s4, reg(c, s4) + 4u);
            c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 6;
            again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 112u);
            if (again) { YIELD_AT(0x0015F680u); }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s1) + 332u);  if (t) { YIELD_AT(0x0015F3F4u); goto L_0015F3F4; } }
    }
    c.r[v0].d[0] = ld16(reg(c, s1) + 320u);
    st16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_2, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, s1) + 324u));
    st32(reg(c, s2) + base_cargador_escenario::registros_grupo_2, reg(c, v0));
    st32(reg(c, s2) + base_cargador_escenario::objetos_grupo_2, 0u);
    c.budget -= 5;
L_0015F3F0:;
    c.r[v0].d[0] = ld16(reg(c, s1) + 332u);
    c.budget -= 1;
L_0015F3F4:;
    c.r[a0].d[0] = c.r[s2].d[0];
    st16(reg(c, s2) + base_cargador_escenario::cantidad_grupo_matrices, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, s1) + 336u));
    c.budget -= 5;
    st32(reg(c, s2) + base_cargador_escenario::registros_grupo_matrices, reg(c, v0)); CALL(fn::stage_create_matrix_group_object_models_00160E10, 0x0015F408u);
    li(c, v0, ld32(reg(c, s1) + 360u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0015F7A0; } }
    c.budget -= 2;
    { const bool t = c.r[s7].d[0] == 0ull;  if (t) { goto L_0015F7A0; } }
    c.budget -= 2;
    li(c, a0, 768u); CALL(fn::operator_new_00100590, 0x0015F424u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.r[a0].d[0] = c.r[s0].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::model_instance_construct_with_members_0014E880, 0x0015F438u);
        }
    }
    st32(reg(c, s2) + base_cargador_escenario::modelo_hijo_1, reg(c, s0));
    li(c, a0, ld32(reg(c, s2) + base_cargador_escenario::modelo_hijo_1));
    li(c, t9, ld32(reg(c, a0) + instancia_modelo_color::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 6;
    li(c, a1, ld32(reg(c, s1) + 360u)); VCALL(0x0015F450u);
L_0015F450:;
    li(c, v0, ld32(reg(c, s1) + 364u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0015F828; } }
    c.budget -= 2;
    { const bool t = c.r[s8].d[0] == 0ull;  if (t) { goto L_0015F828; } }
    c.budget -= 2;
    li(c, a0, 2272u); CALL(fn::operator_new_00100590, 0x0015F46Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a0, reg(c, s3) + 2236u);
            li(c, s0, 1u);
            c.budget -= 4;
            st32(reg(c, s3) + 256u, reg(c, a0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0015F7B8u);
            c.r[a0].d[0] = c.r[s3].d[0];
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x0015F7C4u);
            c.budget -= 2;
            li(c, a0, reg(c, s3) + modelo_base::nodo_raiz); CALL(fn::construct_002B7680, 0x0015F7CCu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[a2].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 2832u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            st32(reg(c, s3) + modelo_base::tabla_virtual, reg(c, v0));
            li(c, a2, reg(c, a2) - 2708u);
            li(c, a1, ld32(reg(c, s3) + modelo_base::tarea_asociada));
            li(c, v1, reg(c, v1) - 2760u);
            li(c, v0, reg(c, s3) + modelo_base::objeto_base_virtual);
            li(c, a0, reg(c, s3) + modelo_base::miembro_incrustado_primero);
            st32(reg(c, a1) + 16u, reg(c, a2));
            st32(reg(c, s3) + modelo_base::tabla_virtual_nodo, reg(c, v1));
            li(c, v1, ld32(reg(c, s3) + modelo_base::tarea_asociada));
            li(c, v0, reg(c, v0) - reg(c, v1));
            c.budget -= 16;
            st32(reg(c, v1) + 20u, reg(c, v0)); CALL(fn::construct_0015D200, 0x0015F80Cu);
            c.budget -= 2;
            li(c, a0, reg(c, s3) + modelo_base::grupo_sprites_segundo); CALL(fn::construct_0015D200, 0x0015F814u);
            c.budget -= 2;
            li(c, a0, reg(c, s3) + modelo_base::grupo_sprites_tercero); CALL(fn::construct_0015D200, 0x0015F81Cu);
            st32(reg(c, s3) + modelo_base::conjunto_movimientos, 0u);
            c.budget -= 3;
            st32(reg(c, s3) + modelo_base::escena_vinculada, 0u);
            YIELD_AT(0x0015F474u);
        }
    }
    st32(reg(c, s2) + base_cargador_escenario::modelo_hijo_2, reg(c, s3));
    li(c, a0, ld32(reg(c, s2) + base_cargador_escenario::modelo_hijo_2));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 120u));
    c.budget -= 6;
    li(c, a1, ld32(reg(c, s1) + 364u)); VCALL(0x0015F48Cu);
L_0015F48C:;
    li(c, v0, ld32(reg(c, s1) + 368u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0015F830; } }
    st32(reg(c, s2) + base_cargador_escenario::modelo_hijo_3, 0u);
    li(c, v0, ld32(reg(c, s1) + 372u));
    c.budget -= 2;
L_0015F4A0:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_0015F930; } }
    st32(reg(c, s2) + base_cargador_escenario::modelo_hijo_4, 0u);
    c.r[a1].d[0] = ld16(reg(c, s2) + base_cargador_escenario::numero_escenario);
    c.budget -= 2;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::stage_create_scenery_00166320, 0x0015F4B8u);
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
    RETURN_FRAME(160);
L_0015F7A0:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s2) + base_cargador_escenario::modelo_hijo_1, 0u);  if (t) { YIELD_AT(0x0015F450u); goto L_0015F450; } }
L_0015F828:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s2) + base_cargador_escenario::modelo_hijo_2, 0u);  if (t) { YIELD_AT(0x0015F48Cu); goto L_0015F48C; } }
L_0015F830:;
    c.budget -= 2;
    li(c, a0, 768u); CALL(fn::operator_new_00100590, 0x0015F838u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a0, reg(c, s3) + 24u);
            li(c, v1, reg(c, s3) + 48u);
            st32(reg(c, s3) + 304u, reg(c, a0));
            li(c, v0, reg(c, s3) + 336u);
            st32(reg(c, s3), reg(c, v1));
            li(c, s0, 1u);
            c.budget -= 8;
            st32(reg(c, s3) + 4u, reg(c, v0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0015F888u);
            li(c, a0, reg(c, s3) + 48u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x0015F894u);
            li(c, a0, reg(c, s3) + 336u);
            c.budget -= 3;
            c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::construct_00319160, 0x0015F8A0u);
            c.r[a0].d[0] = c.r[s3].d[0];
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_instance_construct_with_members_0014E880, 0x0015F8ACu);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[t1].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 21008u);
            c.r[t0].sd[0] = sx(0x004C0000u);
            st32(reg(c, s3) + instancia_modelo_color::tabla_virtual, reg(c, v0));
            c.r[a3].sd[0] = sx(0x004C0000u);
            li(c, a2, ld32(reg(c, s3)));
            li(c, t1, reg(c, t1) - 20912u);
            li(c, t0, reg(c, t0) - 20948u);
            li(c, a3, reg(c, a3) - 20840u);
            li(c, a1, reg(c, s3) + 24u);
            li(c, a0, reg(c, s3) + instancia_modelo_color::modelo);
            li(c, v1, reg(c, s3) + instancia_modelo_color::nodo_raiz_modelo);
            c.r[v0].d[0] = c.r[s0].d[0];
            st32(reg(c, a2) + 276u, reg(c, t1));
            li(c, a2, ld32(reg(c, s3)));
            li(c, a2, ld32(reg(c, a2) + 256u));
            st32(reg(c, a2) + 16u, reg(c, t0));
            li(c, a2, ld32(reg(c, s3) + instancia_modelo_color::puntero_base_virtual));
            st32(reg(c, a2) + 144u, reg(c, a3));
            li(c, a2, ld32(reg(c, s3)));
            li(c, a2, ld32(reg(c, a2) + 256u));
            li(c, a1, reg(c, a1) - reg(c, a2));
            st32(reg(c, a2) + 20u, reg(c, a1));
            li(c, a1, ld32(reg(c, s3)));
            li(c, a0, reg(c, a0) - reg(c, a1));
            st32(reg(c, a1) + 280u, reg(c, a0));
            li(c, a0, ld32(reg(c, s3) + instancia_modelo_color::puntero_base_virtual));
            li(c, v1, reg(c, v1) - reg(c, a0));
            st32(reg(c, a0) + 416u, reg(c, v1));
            st32(reg(c, s3) + instancia_modelo_color::lista_modelos, 0u);
            c.budget -= 33;
            st8(reg(c, s3) + 20u, u8(reg(c, v0)));
            YIELD_AT(0x0015F840u);
        }
    }
    st32(reg(c, s2) + base_cargador_escenario::modelo_hijo_3, reg(c, s3));
    li(c, v0, ld32(reg(c, s2) + base_cargador_escenario::modelo_hijo_3));
    st8(reg(c, v0) + 20u, u8(0u));
    li(c, a0, ld32(reg(c, s2) + base_cargador_escenario::modelo_hijo_3));
    li(c, t9, ld32(reg(c, a0) + 12u));
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 8;
    li(c, a1, ld32(reg(c, s1) + 368u)); VCALL(0x0015F860u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, v0, ld32(reg(c, s1) + 372u));  if (t) { YIELD_AT(0x0015F4A0u); goto L_0015F4A0; } }
L_0015F930:;
    c.budget -= 2;
    li(c, a0, 2272u); CALL(fn::operator_new_00100590, 0x0015F938u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (!t) {
            li(c, a0, reg(c, s3) + 2236u);
            li(c, s0, 1u);
            c.budget -= 4;
            st32(reg(c, s3) + 256u, reg(c, a0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0015F950u);
            c.r[a0].d[0] = c.r[s3].d[0];
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x0015F95Cu);
            c.budget -= 2;
            li(c, a0, reg(c, s3) + modelo_base::nodo_raiz); CALL(fn::construct_002B7680, 0x0015F964u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[a2].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 2832u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            st32(reg(c, s3) + modelo_base::tabla_virtual, reg(c, v0));
            li(c, a2, reg(c, a2) - 2708u);
            li(c, a1, ld32(reg(c, s3) + modelo_base::tarea_asociada));
            li(c, v1, reg(c, v1) - 2760u);
            li(c, v0, reg(c, s3) + modelo_base::objeto_base_virtual);
            li(c, a0, reg(c, s3) + modelo_base::miembro_incrustado_primero);
            st32(reg(c, a1) + 16u, reg(c, a2));
            st32(reg(c, s3) + modelo_base::tabla_virtual_nodo, reg(c, v1));
            li(c, v1, ld32(reg(c, s3) + modelo_base::tarea_asociada));
            li(c, v0, reg(c, v0) - reg(c, v1));
            c.budget -= 16;
            st32(reg(c, v1) + 20u, reg(c, v0)); CALL(fn::construct_0015D200, 0x0015F9A4u);
            c.budget -= 2;
            li(c, a0, reg(c, s3) + modelo_base::grupo_sprites_segundo); CALL(fn::construct_0015D200, 0x0015F9ACu);
            c.budget -= 2;
            li(c, a0, reg(c, s3) + modelo_base::grupo_sprites_tercero); CALL(fn::construct_0015D200, 0x0015F9B4u);
            st32(reg(c, s3) + modelo_base::conjunto_movimientos, 0u);
            st32(reg(c, s3) + modelo_base::escena_vinculada, 0u);
            c.budget -= 2;
        }
    }
    st32(reg(c, s2) + base_cargador_escenario::modelo_hijo_4, reg(c, s3));
    li(c, a0, ld32(reg(c, s2) + base_cargador_escenario::modelo_hijo_4));
    li(c, t9, ld32(reg(c, a0) + modelo_base::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 120u));
    c.budget -= 6;
    li(c, a1, ld32(reg(c, s1) + 372u)); VCALL(0x0015F9D4u);
    c.budget -= 2;
    c.r[a1].d[0] = ld16(reg(c, s2) + base_cargador_escenario::numero_escenario);
    YIELD_AT(0x0015F4B0u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::stage_create_scenery_00166320, 0x0015F4B8u);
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
    RETURN_FRAME(160);
}

// FUN_0015FC40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 15D8B0; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool setup_next_loaded_grid_cell_0015FC40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[a1].d[0] = ld8(reg(c, a0) + 377u);
    c.r[v1].d[0] = ld16(reg(c, a0) + tarea_carga_escenario_base::indice_fila);
    c.r[v0].d[0] = ld16(reg(c, a0) + tarea_carga_escenario_base::columnas_tabla);
    c.r[a1].d[0] = 0ull < c.r[a1].d[0] ? 1ull : 0ull;
    c.r[a2].d[0] = c.r[a1].d[0] ^ 1ull;
    mmi::mult(c, 0, reg(c, v1), reg(c, v0));
    c.r[a1].d[0] = c.lo.d[0];
    c.r[v1].d[0] = ld16(reg(c, a0) + tarea_carga_escenario_base::indice_columna);
    li(c, v0, ld32(reg(c, a0) + tarea_carga_escenario_base::celdas_rejilla));
    li(c, a1, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, a1) << 3);
    li(c, a1, reg(c, v1) - reg(c, a1));
    li(c, v1, reg(c, a1) << 2);
    li(c, v1, reg(c, v1) - reg(c, a1));
    li(c, v1, reg(c, v1) << 4);
    li(c, v0, reg(c, v0) + reg(c, v1));
    st8(reg(c, v0) + 324u, u8(reg(c, a2)));
    c.r[v1].d[0] = ld16(reg(c, a0) + tarea_carga_escenario_base::indice_fila);
    c.r[v0].d[0] = ld16(reg(c, a0) + tarea_carga_escenario_base::columnas_tabla);
    mmi::mult(c, 1, reg(c, v1), reg(c, v0));
    c.r[a1].d[0] = c.lo.d[1];
    c.r[v1].d[0] = ld16(reg(c, a0) + tarea_carga_escenario_base::indice_columna);
    li(c, v0, ld32(reg(c, a0) + tarea_carga_escenario_base::rejilla_indices));
    li(c, a0, reg(c, v1) + reg(c, a1));
    li(c, v1, reg(c, a0) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.r[a3].d[0] = ld16(reg(c, v0));
    c.budget -= 34;
    { const bool t = c.r[a3].d[0] == 0ull; c.r[a2].d[0] = ld16(reg(c, v0) + 2u);
        if (t) {
            li(c, v0, ld32(reg(c, s3) + tarea_carga_escenario_base::celdas_rejilla));
            li(c, v1, reg(c, a0) << 3);
            li(c, a0, reg(c, v1) - reg(c, a0));
            c.r[a1].d[0] = 0ull;
            li(c, v1, reg(c, a0) << 2);
            c.r[a2].d[0] = 0ull;
            li(c, v1, reg(c, v1) - reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, a0, reg(c, v0) + reg(c, v1));
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 196u));
            c.budget -= 13;
            c.r[a3].d[0] = 0ull; VCALL(0x0015FEF0u);
            c.budget -= 2;
            c.r[v1].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_fila);
            YIELD_AT(0x0015FCF8u);
        } else {
            li(c, v0, ld32(reg(c, s3) + tarea_carga_escenario_base::celdas_rejilla));
            li(c, v1, reg(c, a0) << 3);
            li(c, a0, reg(c, v1) - reg(c, a0));
            li(c, v1, reg(c, a0) << 2);
            li(c, v1, reg(c, v1) - reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, a0, reg(c, v0) + reg(c, v1));
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 196u));
            c.budget -= 11;
            li(c, a1, ld32(reg(c, s3) + tarea_carga_escenario_base::archivo_en_espera)); VCALL(0x0015FCF4u);
            c.r[v1].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_fila);
            c.budget -= 1;
        }
    }
    c.r[v0].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::columnas_tabla);
    c.r[a3].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::cantidad_texturas);
    mmi::mult(c, 0, reg(c, v1), reg(c, v0));
    c.r[a2].d[0] = c.lo.d[0];
    c.r[a1].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_columna);
    li(c, a0, ld32(reg(c, s3) + tarea_carga_escenario_base::celdas_rejilla));
    li(c, v1, ld32(reg(c, s3) + tarea_carga_escenario_base::lista_texturas));
    li(c, v0, 3u);
    li(c, a2, reg(c, a1) + reg(c, a2));
    li(c, a1, reg(c, a2) << 3);
    li(c, a2, reg(c, a1) - reg(c, a2));
    li(c, a1, reg(c, a2) << 2);
    li(c, a1, reg(c, a1) - reg(c, a2));
    li(c, a1, reg(c, a1) << 4);
    li(c, s2, reg(c, a0) + reg(c, a1));
    st32(reg(c, s2) + 288u, reg(c, v1));
    st16(reg(c, s2) + 292u, u16(reg(c, a3)));
    c.r[v1].d[0] = ld16(reg(c, s2) + 276u);
    c.budget -= 19;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        c.r[v0].d[0] = ld16(reg(c, s2) + 292u);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
            if (!t) {
                c.r[s0].d[0] = 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    li(c, v0, ld32(reg(c, s2) + 288u));
                    c.r[a2].d[0] = c.r[s1].d[0] & 65535ull;
                    li(c, v0, reg(c, v0) + reg(c, s0));
                    li(c, a1, ld32(reg(c, v0)));
                    c.budget -= 6;
                    c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::call_members_method32_0015D8B0, 0x0015FD70u);
                    c.r[v0].d[0] = ld16(reg(c, s2) + 292u);
                    li(c, s1, reg(c, s1) + 1u);
                    c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                    if (again) { YIELD_AT(0x0015FD58u); }
                } while (again); }
                c.budget -= 1;
            }
        }
    }
    c.r[v0].sd[0] = sx(f32(0.5f));
    c.f[4] = ld32(reg(c, s3) + tarea_carga_escenario_base::tamano_celda);
    c.f[0] = reg(c, v0);
    c.r[v0].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_fila);
    c.budget -= 6;
    { const bool t = c.r[v0].sd[0] < 0; c.f[3] = fp::ee::mul(c.fcr31, c.f[0], c.f[4]);
        if (!t) {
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
    }
    c.f[1] = ld32(reg(c, s3) + tarea_carga_escenario_base::origen_rejilla_z);
    c.r[v0].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_columna);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[4]);
    c.budget -= 8;
    { const bool t = c.r[v0].sd[0] < 0; c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
        if (!t) {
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
    }
    st32(sp0 + 88u, c.f[1]);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[1] = ld32(reg(c, s3) + tarea_carga_escenario_base::origen_rejilla_x);
    st32(sp0 + 92u, reg(c, v0));
    c.f[0] = 0u;
    c.r[v1].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_fila);
    c.r[v0].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::columnas_tabla);
    st32(sp0 + 84u, 0u);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    st32(sp0 + 80u, c.f[0]);
    ld128(align16(sp0 + 80u), c.r[a1]);
    mmi::mult(c, 0, reg(c, v1), reg(c, v0));
    c.r[a0].d[0] = c.lo.d[0];
    c.r[v1].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_columna);
    li(c, v0, ld32(reg(c, s3) + tarea_carga_escenario_base::celdas_rejilla));
    li(c, a0, reg(c, v1) + reg(c, a0));
    li(c, v1, reg(c, a0) << 3);
    li(c, a0, reg(c, v1) - reg(c, a0));
    li(c, v1, reg(c, a0) << 2);
    li(c, v1, reg(c, v1) - reg(c, a0));
    li(c, v1, reg(c, v1) << 4);
    li(c, v0, reg(c, v0) + reg(c, v1));
    st128(align16(reg(c, v0) + 304u), c.r[a1]);
    c.r[v0].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_columna);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s3) + tarea_carga_escenario_base::indice_columna, u16(reg(c, v0)));
    c.r[v1].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_columna);
    c.r[v0].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::columnas_tabla);
    c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 32;
    if (c.r[v0].d[0] == 0ull) {
        st16(reg(c, s3) + tarea_carga_escenario_base::indice_columna, u16(0u));
        c.r[v0].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_fila);
        li(c, v0, reg(c, v0) + 1u);
        st16(reg(c, s3) + tarea_carga_escenario_base::indice_fila, u16(reg(c, v0)));
        c.r[v1].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::indice_fila);
        c.r[v0].d[0] = ld16(reg(c, s3) + tarea_carga_escenario_base::filas_tabla);
        c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 9;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, v0, 1u);
            c.r[ra].d[0] = ld64(sp0 + 64u);
            ld128(align16(sp0 + 48u), c.r[s3]);
            ld128(align16(sp0 + 32u), c.r[s2]);
            ld128(align16(sp0 + 16u), c.r[s1]);
            ld128(align16(sp0), c.r[s0]);
            c.budget -= 7;
            RETURN_FRAME(96);
        }
    }
    c.r[v0].d[0] = 0ull;
    c.budget -= 1;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(96);
}

// FUN_0015FF50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 21FD40, 3225F0, 322CE0, 3239D0, 323DD0, 323E30, 323F00; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool update_grid_cell_visibility_from_camera_0015FF50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 752u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(0x3FB50000u);
    st64(sp0 + 160u, c.r[ra].d[0]);
    c.r[v1].d[0] = c.r[v0].d[0] | 1267ull;  // = 1.4142135f
    st128(align16(sp0 + 144u), c.r[s8]);
    c.r[v0].sd[0] = sx(f32(1.5f));
    st128(align16(sp0 + 128u), c.r[s7]);
    c.f[3] = reg(c, v1);
    st128(align16(sp0 + 112u), c.r[s6]);
    c.f[2] = reg(c, v0);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0 + 12u, c.f[23]);
    c.r[s0].d[0] = c.r[a2].d[0];
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.f[4] = ld32(reg(c, a0) + 256u);
    c.f[1] = ld32(reg(c, gp) - 32552u);
    c.f[0] = ld32(reg(c, gp) - 32548u);
    c.f[3] = fp::ee::mul(c.fcr31, c.f[3], c.f[4]);
    li(c, a0, sp0 + 560u);
    c.f[20] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
    st32(reg(c, a1) + 4u, c.f[1]);
    c.budget -= 32;
    st32(reg(c, a2) + 4u, c.f[0]); CALL(fn::mat4_set_identity_00322CE0, 0x0015FFD0u);
    ld128(align16(reg(c, s3) + grupo_escenario::matriz_fila_0), c.r[v0]);
    li(c, a0, sp0 + 560u);
    st128(align16(reg(c, a0)), c.r[v0]);
    ld128(align16(reg(c, s3) + grupo_escenario::matriz_fila_1), c.r[v0]);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    ld128(align16(reg(c, s3) + grupo_escenario::matriz_fila_2), c.r[v0]);
    st128(align16(reg(c, a0) + 32u), c.r[v0]);
    ld128(align16(reg(c, s3) + grupo_escenario::matriz_fila_3), c.r[v0]);
    c.budget -= 10;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::mat4_invert_rigid_003225F0, 0x0015FFF8u);
    c.budget -= 2;
    li(c, a0, sp0 + 688u); CALL(fn::mat4_set_identity_00322CE0, 0x00160000u);
    li(c, v0, sp0 + 560u);
    c.budget -= 1;
    li(c, a2, sp0 + 688u);
    ld128(align16(reg(c, v0)), c.r[t0]);
    li(c, a0, sp0 + 336u);
    c.budget -= 3;
    ld128(align16(reg(c, v0) + 16u), c.r[a3]);
    c.budget -= 1;
    c.r[a1].d[0] = c.r[s2].d[0];
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    c.budget -= 2;
    st128(align16(reg(c, a2)), c.r[t0]);
    c.budget -= 1;
    st128(align16(reg(c, a2) + 16u), c.r[a3]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a2) + 32u), c.r[v1]);
    c.budget -= 5;
    st128(align16(reg(c, a2) + 48u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x00160034u);
    ld128(align16(sp0 + 336u), c.r[v0]);
    li(c, a0, sp0 + 320u);
    c.budget -= 2;
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 688u);
    c.budget -= 4;
    st128(align16(reg(c, s2)), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x0016004Cu);
    ld128(align16(sp0 + 320u), c.r[v1]);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[4] = ld32(reg(c, s2) + 8u);
    st32(sp0 + 684u, reg(c, v0));
    c.f[2] = ld32(reg(c, s2) + 4u);
    li(c, a0, sp0 + 672u);
    c.f[0] = ld32(reg(c, s2));
    st128(align16(reg(c, s0)), c.r[v1]);
    c.f[5] = ld32(reg(c, s0) + 8u);
    c.f[3] = ld32(reg(c, s0) + 4u);
    c.f[1] = ld32(reg(c, s0));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 680u, c.f[4]);
    st32(sp0 + 676u, c.f[2]);
    c.budget -= 18;
    st32(sp0 + 672u, c.f[0]); CALL(fn::vec3_normalize_00323F00, 0x00160094u);
    li(c, v0, sp0 + 648u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(reg(c, v0), 0u);
    li(c, a0, sp0 + 240u);
    li(c, v0, sp0 + 652u);
    st32(sp0 + 668u, reg(c, v1));
    st32(reg(c, v0), reg(c, v1));
    st32(sp0 + 640u, 0u);
    st32(sp0 + 644u, 0u);
    st32(sp0 + 656u, 0u);
    st32(sp0 + 660u, 0u);
    c.budget -= 13;
    st32(sp0 + 664u, 0u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x001600C8u);
    li(c, a0, sp0 + 240u);
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 32544u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x001600D4u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 464u); CALL(fn::mat4_copy_00137CA0, 0x001600E0u);
    li(c, a0, sp0 + 528u);
    li(c, a1, sp0 + 672u);
    c.budget -= 4;
    li(c, a2, sp0 + 464u); CALL(fn::vec4_transform_mat4_003239D0, 0x001600F0u);
    ld128(align16(sp0 + 528u), c.r[v0]);
    li(c, a0, sp0 + 640u);
    c.r[a1].d[0] = c.r[s2].d[0];
    c.budget -= 5;
    st128(align16(sp0 + 640u), c.r[v0]); CALL(fn::vec3_dot_00323DD0, 0x00160104u);
    c.f[0] = c.f[0] ^ fp::kSign;
    li(c, v0, sp0 + 652u);
    li(c, a0, sp0 + 176u);
    c.budget -= 5;
    st32(reg(c, v0), c.f[0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00160118u);
    li(c, a0, sp0 + 176u);
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 32540u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x00160124u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 368u); CALL(fn::mat4_copy_00137CA0, 0x00160130u);
    li(c, a0, sp0 + 432u);
    li(c, a1, sp0 + 672u);
    c.budget -= 4;
    li(c, a2, sp0 + 368u); CALL(fn::vec4_transform_mat4_003239D0, 0x00160140u);
    ld128(align16(sp0 + 432u), c.r[v0]);
    li(c, s7, sp0 + 656u);
    c.r[a0].d[0] = c.r[s7].d[0];
    c.r[a1].d[0] = c.r[s2].d[0];
    c.budget -= 6;
    st128(align16(reg(c, s7)), c.r[v0]); CALL(fn::vec3_dot_00323DD0, 0x00160158u);
    c.f[0] = c.f[0] ^ fp::kSign;
    li(c, s8, sp0 + 668u);
    st32(reg(c, s8), c.f[0]);
    c.r[s6].d[0] = 0ull;
    c.f[3] = ld32(reg(c, s3) + grupo_escenario::matriz_fila_3 + 12u);
    c.r[v1].d[0] = ld16(reg(c, s3) + 270u);
    c.f[2] = ld32(reg(c, s3) + grupo_escenario::matriz_fila_2 + 12u);
    c.f[1] = ld32(reg(c, s3) + grupo_escenario::matriz_fila_1 + 12u);
    c.f[0] = ld32(reg(c, s3) + grupo_escenario::matriz_fila_0 + 12u);
    st32(sp0 + 364u, c.f[3]);
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    st32(sp0 + 360u, c.f[2]);
    st32(sp0 + 356u, c.f[1]);
    st32(sp0 + 352u, c.f[0]);
    ld128(align16(sp0 + 352u), c.r[a0]);
    c.budget -= 17;
    { const bool t = c.r[at].d[0] == 0ull; st128(align16(sp0 + 624u), c.r[a0]);  if (t) { goto L_001602C8; } }
    c.r[v1].sd[0] = sx(f32(10.0f));
    c.f[0] = reg(c, v1);
    c.f[21] = c.f[20] ^ fp::kSign;
    c.f[20] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
    c.budget -= 4;
L_001601AC:;
    c.r[a1].d[0] = ld16(reg(c, s3) + grupo_escenario::cantidad_columnas);
    c.r[at].d[0] = 0ll < c.r[a1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;  if (t) { goto L_001602B0; } }
    c.r[s0].d[0] = c.r[s6].d[0] & 65535ull;
    c.budget -= 1;
L_001601C0:;
    li(c, v0, sp0 + 632u);
    c.f[3] = reg(c, s6);
    c.f[1] = ld32(reg(c, s3) + 264u);
    c.f[7] = ld32(reg(c, s3) + 256u);
    c.f[3] = fp::cvt_s_w(c.f[3]);
    c.f[5] = 0u;
    c.f[4] = ld32(reg(c, v0));
    c.facc = fp::ee::add(c.fcr31, c.f[5], c.f[1]);
    c.f[6] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[7]);
    c.f[3] = reg(c, s1);
    c.f[1] = ld32(reg(c, s3) + 260u);
    c.f[3] = fp::cvt_s_w(c.f[3]);
    li(c, v0, sp0 + 648u);
    c.facc = fp::ee::add(c.fcr31, c.f[5], c.f[1]);
    c.f[0] = ld32(sp0 + 624u);
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[7]);
    c.f[2] = ld32(sp0 + 640u);
    c.f[22] = fp::ee::add(c.fcr31, c.f[4], c.f[6]);
    c.f[23] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[1] = ld32(reg(c, v0));
    li(c, v0, sp0 + 652u);
    c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[22]);
    c.f[0] = ld32(reg(c, v0));
    c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[23]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[21]));
    c.budget -= 28;
    if ((c.fcr31 & kFpuCondition) != 0) {
        c.r[a0].d[0] = c.r[s1].d[0] & 65535ull;
        mmi::mult(c, 0, reg(c, s0), reg(c, a1));
        c.r[v1].d[0] = c.lo.d[0];
        li(c, v0, ld32(reg(c, s3) + grupo_escenario::arreglo_elementos));
        li(c, a0, reg(c, a0) + reg(c, v1));
        li(c, v1, reg(c, a0) << 3);
        li(c, a0, reg(c, v1) - reg(c, a0));
        li(c, v1, reg(c, a0) << 2);
        li(c, v1, reg(c, v1) - reg(c, a0));
        li(c, v1, reg(c, v1) << 4);
        li(c, a0, reg(c, v0) + reg(c, v1));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 14;
        li(c, a1, 1u); VCALL(0x001604D8u);
        c.budget -= 2;
        YIELD_AT(0x00160298u);
    } else {
        li(c, v0, sp0 + 664u);
        c.f[1] = ld32(reg(c, v0));
        c.f[2] = ld32(reg(c, s7));
        c.f[0] = ld32(reg(c, s8));
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[22]);
        c.facc = fp::ee::add(c.fcr31, c.f[5], c.f[1]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[23]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[21]));
        c.budget -= 11;
        if (!(c.fcr31 & kFpuCondition)) {
            c.r[s4].d[0] = c.r[s1].d[0] & 65535ull;
            mmi::mult(c, 0, reg(c, s0), reg(c, a1));
            c.r[v1].d[0] = c.lo.d[0];
            li(c, t9, ld32(reg(c, s3) + grupo_escenario::tabla_virtual));
            li(c, v0, ld32(reg(c, s3) + grupo_escenario::arreglo_elementos));
            c.r[a0].d[0] = c.r[s3].d[0];
            li(c, a1, reg(c, s4) + reg(c, v1));
            li(c, v1, reg(c, a1) << 3);
            li(c, a1, reg(c, v1) - reg(c, a1));
            li(c, t9, ld32(reg(c, t9) + 144u));
            li(c, v1, reg(c, a1) << 2);
            li(c, v1, reg(c, v1) - reg(c, a1));
            li(c, v1, reg(c, v1) << 4);
            c.budget -= 14;
            li(c, s5, reg(c, v0) + reg(c, v1)); VCALL(0x00160308u);
            li(c, t9, ld32(reg(c, s5) + 16u));
            c.r[a1].d[0] = c.r[v0].d[0];
            li(c, t9, ld32(reg(c, t9) + 28u));
            c.budget -= 5;
            c.r[a0].d[0] = c.r[s5].d[0]; VCALL(0x0016031Cu);
            c.f[2] = ld32(reg(c, s2) + 4u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[3] = ld32(reg(c, s2) + 8u);
            li(c, v0, sp0 + 316u);
            c.f[0] = ld32(reg(c, s2));
            st32(reg(c, v0), reg(c, v1));
            c.f[1] = 0u;
            li(c, v0, sp0 + 308u);
            li(c, a0, sp0 + 304u);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[23]);
            st32(reg(c, v0), c.f[1]);
            c.f[3] = fp::ee::sub(c.fcr31, c.f[3], c.f[22]);
            li(c, v0, sp0 + 312u);
            st32(sp0 + 304u, c.f[0]);
            c.budget -= 17;
            st32(reg(c, v0), c.f[3]); CALL(fn::vec3_length_00323E30, 0x00160360u);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[20]));
            c.budget -= 3;
            { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { goto L_00160408; } }
            c.r[v0].d[0] = ld16(reg(c, s3) + grupo_escenario::cantidad_columnas);
            mmi::mult(c, 0, reg(c, s0), reg(c, v0));
            c.r[v1].d[0] = c.lo.d[0];
            li(c, a0, reg(c, s4) + reg(c, v1));
            li(c, v0, ld32(reg(c, s3) + grupo_escenario::arreglo_elementos));
            li(c, v1, reg(c, a0) << 3);
            li(c, a0, reg(c, v1) - reg(c, a0));
            li(c, v1, reg(c, a0) << 2);
            li(c, v1, reg(c, v1) - reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, a0, reg(c, v0) + reg(c, v1));
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 88u));
            c.budget -= 14;
            c.r[a1].d[0] = 0ull | 32768ull; VCALL(0x001603A4u);
            c.r[v1].d[0] = ld16(reg(c, s3) + grupo_escenario::cantidad_columnas);
            mmi::mult(c, 0, reg(c, s0), reg(c, v1));
            c.r[a0].d[0] = c.lo.d[0];
            li(c, a1, reg(c, s4) + reg(c, a0));
            li(c, v1, ld32(reg(c, s3) + grupo_escenario::arreglo_elementos));
            li(c, a0, reg(c, a1) << 3);
            li(c, a1, reg(c, a0) - reg(c, a1));
            li(c, a0, reg(c, a1) << 2);
            li(c, a0, reg(c, a0) - reg(c, a1));
            li(c, a0, reg(c, a0) << 4);
            li(c, s4, reg(c, v1) + reg(c, a0));
            li(c, v1, ld32(reg(c, s4) + 320u));
            c.budget -= 13;
            { const bool t = c.r[v1].d[0] == 0ull;  if (t) { YIELD_AT(0x00160298u); goto L_00160298; } }
            c.r[s5].d[0] = 0ull;
            c.budget -= 2;
            { bool again;
            do {
                li(c, a0, ld32(reg(c, s4) + 320u));
                c.r[a1].d[0] = 0ull | 32768ull;
                c.budget -= 4;
                c.r[a2].d[0] = c.r[s5].d[0]; CALL(fn::call_indexed_0021FD40, 0x001603F0u);
                li(c, s5, reg(c, s5) + 1u);
                c.r[v1].d[0] = c.r[s5].sd[0] < 2ll ? 1ull : 0ull;
                c.budget -= 4;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x001603E0u); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x00160298u);
        } else {
            c.r[a0].d[0] = c.r[s1].d[0] & 65535ull;
            mmi::mult(c, 0, reg(c, s0), reg(c, a1));
            c.r[v1].d[0] = c.lo.d[0];
            li(c, v0, ld32(reg(c, s3) + grupo_escenario::arreglo_elementos));
            li(c, a0, reg(c, a0) + reg(c, v1));
            li(c, v1, reg(c, a0) << 3);
            li(c, a0, reg(c, v1) - reg(c, a0));
            li(c, v1, reg(c, a0) << 2);
            li(c, v1, reg(c, v1) - reg(c, a0));
            li(c, v1, reg(c, v1) << 4);
            li(c, a0, reg(c, v0) + reg(c, v1));
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 28u));
            c.budget -= 14;
            li(c, a1, 1u); VCALL(0x00160294u);
            c.budget -= 1;
        }
    }
L_00160298:;
    c.r[a1].d[0] = ld16(reg(c, s3) + grupo_escenario::cantidad_columnas);
    li(c, s1, reg(c, s1) + 1u);
    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { YIELD_AT(0x001601C0u); goto L_001601C0; } }
    c.budget -= 1;
L_001602B0:;
    c.r[v1].d[0] = ld16(reg(c, s3) + 270u);
    li(c, s6, reg(c, s6) + 1u);
    c.r[v1].d[0] = c.r[s6].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { YIELD_AT(0x001601ACu); goto L_001601AC; } }
    c.budget -= 1;
L_001602C8:;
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
    RETURN_FRAME(752);
L_00160408:;
    c.r[v0].d[0] = ld16(reg(c, s3) + grupo_escenario::cantidad_columnas);
    mmi::mult(c, 0, reg(c, s0), reg(c, v0));
    c.r[v1].d[0] = c.lo.d[0];
    li(c, a0, reg(c, s4) + reg(c, v1));
    li(c, v0, ld32(reg(c, s3) + grupo_escenario::arreglo_elementos));
    li(c, v1, reg(c, a0) << 3);
    li(c, a0, reg(c, v1) - reg(c, a0));
    li(c, v1, reg(c, a0) << 2);
    li(c, v1, reg(c, v1) - reg(c, a0));
    li(c, v1, reg(c, v1) << 4);
    li(c, a0, reg(c, v0) + reg(c, v1));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 88u));
    c.budget -= 14;
    c.r[a1].d[0] = 0ull | 32770ull; VCALL(0x00160440u);
    c.r[v1].d[0] = ld16(reg(c, s3) + grupo_escenario::cantidad_columnas);
    mmi::mult(c, 0, reg(c, s0), reg(c, v1));
    c.r[a0].d[0] = c.lo.d[0];
    li(c, a1, reg(c, s4) + reg(c, a0));
    li(c, v1, ld32(reg(c, s3) + grupo_escenario::arreglo_elementos));
    li(c, a0, reg(c, a1) << 3);
    li(c, a1, reg(c, a0) - reg(c, a1));
    li(c, a0, reg(c, a1) << 2);
    li(c, a0, reg(c, a0) - reg(c, a1));
    li(c, a0, reg(c, a0) << 4);
    li(c, s4, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32(reg(c, s4) + 320u));
    c.budget -= 13;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { YIELD_AT(0x00160298u); goto L_00160298; } }
    c.r[s5].d[0] = 0ull;
    c.budget -= 1;
    { bool again;
    do {
        li(c, a0, ld32(reg(c, s4) + 320u));
        c.r[a1].d[0] = 0ull | 32770ull;
        c.budget -= 4;
        c.r[a2].d[0] = c.r[s5].d[0]; CALL(fn::call_indexed_0021FD40, 0x00160488u);
        li(c, s5, reg(c, s5) + 1u);
        c.r[v1].d[0] = c.r[s5].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v1].d[0] != 0ull;
        if (again) { YIELD_AT(0x00160478u); }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00160298u); goto L_00160298; } }
}

// ---- bloque 83 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_001607D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1272F8, 127558, 127840, 137CA0, 137DB0, 160E00, 322CE0; 9 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool spawn_objects_from_named_matrix_records_001607D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 464u); sp0 = reg(c, sp);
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
    li(c, v1, ld32(reg(c, a0) + cargador_escenario::grupos_de_objetos));
    st32(sp0 + 172u, reg(c, a1));
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] == 0ull; st32(sp0 + 168u, reg(c, a2));
        if (t) {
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
            RETURN_FRAME(464);
        }
    }
    c.r[v1].d[0] = ld16(reg(c, s5) + cargador_escenario::cantidad_grupo_matrices);
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s6].d[0] = 0ull;
        if (t) {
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
            RETURN_FRAME(464);
        }
    }
    c.r[s2].d[0] = 0ull;
    c.r[s7].d[0] = 0ull;
    c.budget -= 2;
    { bool again;
    do {
        li(c, a0, ld32(reg(c, s5) + cargador_escenario::registros_grupo_matrices));
        li(c, v0, 47u);
        c.r[v1].d[0] = ld16(reg(c, s5) + cargador_escenario::numero_escenario);
        c.r[s4].d[0] = 0ull;
        li(c, a0, reg(c, a0) + reg(c, s2));
        c.r[s1].d[0] = ld16(reg(c, a0) + 98u);
        c.budget -= 8;
        { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; li(c, s0, reg(c, a0) + 64u);  if (t) { goto L_00160C38; } }
        li(c, v0, 36u);
        c.budget -= 3;
        { const bool t = c.r[v1].d[0] == c.r[v0].d[0];  if (t) { goto L_00160C38; } }
        c.r[a1].sd[0] = sx(0x00460000u);
        li(c, a0, reg(c, s0) + 3u);
        li(c, a1, reg(c, a1) + 17280u);
        c.budget -= 5;
        li(c, a2, 4u); CALL(fn::string_compare_n_characters_00127840, 0x00160868u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].sd[0] = sx(0x00460000u);
            c.r[a0].d[0] = c.r[s0].d[0];
            li(c, a1, reg(c, a1) + 17280u);
            c.budget -= 5;
            li(c, a2, 4u); CALL(fn::string_compare_n_characters_00127840, 0x00160C9Cu);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x00160870u); goto L_00160870; } }
            c.budget -= 2;
            { const bool t = 0ull == 0ull; li(c, s0, 388u);  if (t) { YIELD_AT(0x00160890u); goto L_00160890; } }
        }
L_00160870:;
        c.r[v1].d[0] = c.r[s1].d[0] & 65535ull;
        c.r[v1].d[0] = c.r[v1].d[0] & 1ull;
        c.budget -= 4;
        if (c.r[v1].d[0] != 0ull) {
            c.budget -= 2;
            li(c, s0, 384u);
        } else {
            li(c, s0, 383u);
            c.budget -= 2;
        }
L_00160890:;
        li(c, v1, 388u);
        c.budget -= 3;
        if (c.r[s0].d[0] != c.r[v1].d[0]) {
            li(c, v0, ld32(reg(c, s5) + cargador_escenario::registros_grupo_matrices));
            li(c, v0, reg(c, v0) + reg(c, s2));
            c.r[v0].d[0] = ld16(reg(c, v0) + 98u);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.budget -= 6;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                { const bool t = c.r[s5].d[0] == 0ull; c.r[a2].d[0] = c.r[s5].d[0];
                    if (!t) {
                        li(c, a2, reg(c, s5) + cargador_escenario::nodo_raiz);
                        c.budget -= 1;
                    }
                }
                li(c, a0, ld32(reg(c, s5) + cargador_escenario::grupos_de_objetos));
                li(c, a3, ld32(sp0 + 168u));
                c.r[a1].d[0] = c.r[s0].d[0] & 65535ull;
                li(c, t9, ld32(reg(c, a0) + 56u));
                li(c, t9, ld32(reg(c, t9) + 128u));
                c.budget -= 7;
                c.r[t0].d[0] = 0ull; VCALL(0x001608DCu);
                c.budget -= 2;
                { const bool t = 0ull == 0ull; c.r[s4].d[0] = c.r[v0].d[0];  if (t) { goto L_00160918; } }
            }
            c.budget -= 2;
            { const bool t = c.r[s5].d[0] == 0ull; c.r[a2].d[0] = c.r[s5].d[0];
                if (!t) {
                    li(c, a2, reg(c, s5) + cargador_escenario::nodo_raiz);
                    c.budget -= 2;
                }
            }
            li(c, a0, ld32(reg(c, s5) + cargador_escenario::grupos_de_objetos));
            li(c, a3, ld32(sp0 + 172u));
            c.r[a1].d[0] = c.r[s0].d[0] & 65535ull;
            li(c, t9, ld32(reg(c, a0) + 56u));
            li(c, t9, ld32(reg(c, t9) + 128u));
            c.budget -= 7;
            c.r[t0].d[0] = 0ull; VCALL(0x00160914u);
            c.r[s4].d[0] = c.r[v0].d[0];
            c.budget -= 1;
        }
L_00160918:;
        c.budget -= 2;
        { const bool t = c.r[s4].d[0] == 0ull;  if (t) { goto L_00160D68; } }
        li(c, v1, ld32(reg(c, s5) + cargador_escenario::registros_grupo_matrices));
        li(c, t9, ld32(reg(c, s4) + 144u));
        li(c, v0, ld32(reg(c, s5) + 292u));
        li(c, v1, reg(c, v1) + reg(c, s2));
        c.r[v1].d[0] = ld16(reg(c, v1) + 96u);
        li(c, t9, ld32(reg(c, t9) + 60u));
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a1, ld32(reg(c, v0)));
        c.budget -= 11;
        c.r[a0].d[0] = c.r[s4].d[0]; VCALL(0x0016094Cu);
        li(c, v0, reg(c, s0) - 383u);
        c.r[at].d[0] = c.r[v0].d[0] < u64(3ll) ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00160D50; } }
        li(c, v0, ld32(reg(c, s5) + cargador_escenario::registros_grupo_matrices));
        c.r[v1].d[0] = ld16(reg(c, s5) + cargador_escenario::numero_escenario);
        li(c, v0, reg(c, v0) + reg(c, s2));
        li(c, s8, reg(c, v0) + 64u);
        c.r[v0].d[0] = c.r[v1].sd[0] < 48ll ? 1ull : 0ull;
        c.budget -= 7;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x003E0000u);
            li(c, v1, reg(c, v1) << 2);
            li(c, v0, reg(c, v0) - 880u);
            li(c, v0, reg(c, v0) + reg(c, v1));
            c.r[s3].d[0] = 0ull;
            li(c, s0, ld32(reg(c, v0)));
            c.budget -= 8;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::libc_strlen_00127558, 0x00160CD0u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x00160978u); goto L_00160978; } }
            c.r[s1].d[0] = c.r[s0].d[0];
            c.budget -= 2;
            { bool again;
            do {
                c.r[a0].d[0] = c.r[s1].d[0];
                c.budget -= 3;
                c.r[a1].d[0] = c.r[s8].d[0]; CALL(fn::string_compare_null_terminated_001272F8, 0x00160CECu);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, v0, reg(c, s3) << 2);
                    li(c, v0, reg(c, v0) + reg(c, s3));
                    li(c, v0, reg(c, v0) << 1);
                    li(c, v0, reg(c, v0) + reg(c, s3));
                    li(c, v0, reg(c, v0) << 2);
                    c.budget -= 7;
                    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s0) + reg(c, v0));  if (t) { YIELD_AT(0x00160980u); goto L_00160980; } }
                }
                li(c, s1, reg(c, s1) + 44u);
                c.r[a0].d[0] = c.r[s1].d[0];
                c.budget -= 4;
                li(c, s3, reg(c, s3) + 1u); CALL(fn::libc_strlen_00127558, 0x00160D20u);
                c.budget -= 2;
                again = c.r[v0].d[0] != 0ull;
                if (again) { YIELD_AT(0x00160CE0u); }
            } while (again); }
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00160978u); goto L_00160978; } }
        }
L_00160978:;
        c.r[s1].d[0] = 0ull;
        c.budget -= 2;
L_00160980:;
        c.budget -= 2;
        if (c.r[s1].d[0] == 0ull) {
            li(c, t9, ld32(reg(c, s4) + 144u));
            li(c, v0, ld32(reg(c, s5) + cargador_escenario::registros_grupo_matrices));
            c.r[a0].d[0] = c.r[s4].d[0];
            li(c, t9, ld32(reg(c, t9) + 100u));
            c.budget -= 6;
            li(c, a1, reg(c, v0) + reg(c, s2)); VCALL(0x00160D48u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_00160D68; } }
        }
        li(c, v0, sp0 + 280u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        st32(reg(c, v0), 0u);
        c.f[0] = ld32(reg(c, s1) + 40u);
        li(c, v0, sp0 + 284u);
        li(c, a0, sp0 + 288u);
        st32(reg(c, v0), reg(c, v1));
        li(c, v1, ld32(reg(c, s5) + cargador_escenario::registros_grupo_matrices));
        li(c, v0, sp0 + 276u);
        st32(sp0 + 272u, 0u);
        st32(reg(c, v0), c.f[0]);
        c.budget -= 13;
        li(c, s0, reg(c, v1) + reg(c, s2)); CALL(fn::mat4_set_identity_00322CE0, 0x001609BCu);
        li(c, v0, sp0 + 356u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        st32(reg(c, v0), 0u);
        li(c, a1, sp0 + 288u);
        li(c, v0, sp0 + 360u);
        st32(sp0 + 352u, 0u);
        st32(reg(c, v0), 0u);
        c.f[4] = ld32(sp0 + 272u);
        li(c, v0, sp0 + 276u);
        li(c, a0, sp0 + 176u);
        c.f[2] = ld32(reg(c, v0));
        li(c, v0, sp0 + 364u);
        st32(reg(c, v0), reg(c, v1));
        li(c, v0, sp0 + 280u);
        c.f[0] = ld32(reg(c, v0));
        ld128(align16(reg(c, s0)), c.r[v0]);
        st128(align16(reg(c, a1)), c.r[v0]);
        ld128(align16(reg(c, s0) + 16u), c.r[v0]);
        st128(align16(reg(c, a1) + 16u), c.r[v0]);
        ld128(align16(reg(c, s0) + 32u), c.r[v0]);
        st128(align16(reg(c, a1) + 32u), c.r[v0]);
        ld128(align16(reg(c, s0) + 48u), c.r[v0]);
        st128(align16(reg(c, a1) + 48u), c.r[v0]);
        li(c, v0, sp0 + 380u);
        st32(reg(c, v0), reg(c, v1));
        li(c, v0, sp0 + 336u);
        ld128(align16(reg(c, v0)), c.r[v0]);
        st128(align16(sp0 + 352u), c.r[v0]);
        li(c, v0, sp0 + 356u);
        c.f[3] = ld32(reg(c, v0));
        c.f[5] = ld32(sp0 + 352u);
        li(c, v0, sp0 + 360u);
        c.f[1] = ld32(reg(c, v0));
        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        li(c, v0, sp0 + 372u);
        st32(reg(c, v0), c.f[2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        li(c, v0, sp0 + 376u);
        st32(sp0 + 368u, c.f[4]);
        c.budget -= 42;
        st32(reg(c, v0), c.f[0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00160A64u);
        li(c, a0, sp0 + 176u);
        c.budget -= 3;
        li(c, a1, sp0 + 368u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00160A70u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 384u); CALL(fn::mat4_copy_00137CA0, 0x00160A7Cu);
        li(c, t9, ld32(reg(c, s4) + 144u));
        c.r[a0].d[0] = c.r[s4].d[0];
        li(c, t9, ld32(reg(c, t9) + 100u));
        c.budget -= 5;
        li(c, a1, sp0 + 384u); VCALL(0x00160A90u);
        li(c, v1, ld32(reg(c, s5) + cargador_escenario::registros_grupo_matrices));
        li(c, v0, ld32(reg(c, s5) + 292u));
        c.r[a1].d[0] = ld16(reg(c, s1) + 32u);
        li(c, v1, reg(c, v1) + reg(c, s2));
        c.r[v1].d[0] = ld16(reg(c, v1) + 96u);
        li(c, v1, reg(c, v1) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, a0, ld32(reg(c, v0)));
        c.r[v0].d[0] = ld16(reg(c, a0) + 52u);
        c.budget -= 11;
        { const bool t = c.r[v0].sd[0] < 0; c.f[1] = ld32(reg(c, s1) + 36u);
            if (!t) {
                c.f[0] = reg(c, v0);
                c.budget -= 3;
                c.f[8] = fp::cvt_s_w(c.f[0]);
            } else {
                li(c, v1, reg(c, v0) >> 1);
                c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
                c.f[0] = reg(c, v1);
                c.f[8] = fp::cvt_s_w(c.f[0]);
                c.f[8] = fp::ee::add(c.fcr31, c.f[8], c.f[8]);
                c.budget -= 7;
            }
        }
        c.r[v0].d[0] = ld16(reg(c, a0) + 54u);
        c.budget -= 3;
        if (c.r[v0].sd[0] >= 0) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[7] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[7] = fp::cvt_s_w(c.f[0]);
            c.f[7] = fp::ee::add(c.fcr31, c.f[7], c.f[7]);
            c.budget -= 7;
        }
        li(c, v0, reg(c, a1) << 5);
        c.f[0] = reg(c, v0);
        c.f[0] = fp::cvt_s_w(c.f[0]);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[7]));
        c.budget -= 7;
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.r[a1].d[0] = 0ull;
            c.budget -= 1;
        }
        c.r[v0].sd[0] = sx(f32(0.5f));
        c.f[0] = reg(c, a1);
        c.r[a3].sd[0] = sx(f32(31.5f));
        c.f[6] = reg(c, v0);
        c.r[t0].sd[0] = sx(f32(1.0f));
        c.f[4] = fp::cvt_s_w(c.f[0]);
        c.r[v1].sd[0] = sx(f32(-31.5f));
        c.r[v0].sd[0] = sx(f32(32.0f));
        c.r[a0].d[0] = c.r[s4].d[0];
        li(c, a1, 5u);
        c.f[5] = reg(c, v0);
        c.f[2] = reg(c, a3);
        c.r[v0].sd[0] = sx(f32(32.5f));
        c.f[0] = reg(c, v0);
        st32(sp0 + 460u, c.f[1]);
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[8]);
        li(c, v0, sp0 + 264u);
        st32(sp0 + 240u, c.f[0]);
        c.f[0] = fp::ee::div(c.fcr31, c.f[6], c.f[8]);
        st32(sp0 + 256u, c.f[0]);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[8]);
        c.f[0] = 0u;
        c.f[1] = reg(c, v1);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[6]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[4]);
        st32(reg(c, v0), c.f[2]);
        li(c, v0, sp0 + 248u);
        st32(reg(c, v0), c.f[2]);
        c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[7]);
        li(c, v0, sp0 + 268u);
        st32(reg(c, v0), c.f[1]);
        li(c, v0, sp0 + 252u);
        st32(reg(c, v0), c.f[1]);
        c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[7]);
        li(c, v0, sp0 + 260u);
        c.f[3] = reg(c, t0);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[3], c.f[0]);
        st32(reg(c, v0), c.f[0]);
        li(c, v0, sp0 + 244u);
        st32(reg(c, v0), c.f[0]);
        li(c, t9, ld32(reg(c, s4) + 144u));
        li(c, t9, ld32(reg(c, t9) + 88u));
        c.budget -= 47;
        li(c, a2, sp0 + 460u); VCALL(0x00160BF4u);
        li(c, t9, ld32(reg(c, s4) + 144u));
        c.r[a0].d[0] = c.r[s4].d[0];
        li(c, a1, 1000u);
        li(c, t9, ld32(reg(c, t9) + 88u));
        c.budget -= 6;
        li(c, a2, sp0 + 256u); VCALL(0x00160C0Cu);
        li(c, t9, ld32(reg(c, s4) + 144u));
        c.r[a0].d[0] = c.r[s4].d[0];
        li(c, a1, 1001u);
        li(c, t9, ld32(reg(c, t9) + 88u));
        c.budget -= 6;
        li(c, a2, sp0 + 240u); VCALL(0x00160C24u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { goto L_00160D68; } }
L_00160C38:;
        c.r[a1].sd[0] = sx(0x00460000u);
        c.r[a0].d[0] = c.r[s0].d[0];
        li(c, a1, reg(c, a1) + 17280u);
        c.budget -= 5;
        li(c, a2, 4u); CALL(fn::string_compare_n_characters_00127840, 0x00160C4Cu);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[a1].sd[0] = sx(0x00460000u);
            li(c, a0, reg(c, s0) + 3u);
            li(c, a1, reg(c, a1) + 17280u);
            c.budget -= 5;
            li(c, a2, 4u); CALL(fn::string_compare_n_characters_00127840, 0x00160C74u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x00160C58u); goto L_00160C58; } }
            c.budget -= 2;
            { const bool t = 0ull == 0ull; li(c, s0, 388u);  if (t) { YIELD_AT(0x00160890u); goto L_00160890; } }
        }
        c.budget -= 1;
L_00160C58:;
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, s0, 385u);  if (t) { YIELD_AT(0x00160890u); goto L_00160890; } }
L_00160D50:;
        li(c, t9, ld32(reg(c, s4) + 144u));
        li(c, v0, ld32(reg(c, s5) + cargador_escenario::registros_grupo_matrices));
        c.r[a0].d[0] = c.r[s4].d[0];
        li(c, t9, ld32(reg(c, t9) + 100u));
        c.budget -= 6;
        li(c, a1, reg(c, v0) + reg(c, s2)); VCALL(0x00160D68u);
L_00160D68:;
        li(c, v1, ld32(reg(c, s5) + cargador_escenario::objetos_grupo_matrices));
        li(c, s6, reg(c, s6) + 1u);
        li(c, s2, reg(c, s2) + 112u);
        li(c, v1, reg(c, v1) + reg(c, s7));
        st32(reg(c, v1), reg(c, s4));
        c.r[v1].d[0] = ld16(reg(c, s5) + cargador_escenario::cantidad_grupo_matrices);
        c.r[v1].d[0] = c.r[s6].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 9;
        again = c.r[v1].d[0] != 0ull; li(c, s7, reg(c, s7) + 4u);
        if (again) { YIELD_AT(0x00160828u); }
    } while (again); }
    c.budget -= 1;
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
    RETURN_FRAME(464);
}

// a0 = nodo de escena, a1 = matriz 4x4. Copia los 64 bytes de a1 al inicio del nodo (sus cuatro filas) y despues marca como sucios el nodo y sus
// descendientes con node_tree_mark_dirty_bit_recursive_003189D0.
bool object_set_mat4_then_call_00160DC0(Cpu &c, std::uint32_t depth) {
    li(c, sp, reg(c, sp) - 16u);
    ld128(align16(reg(c, a1)), c.r[a3]);
    ld128(align16(reg(c, a1) + 16u), c.r[a2]);
    ld128(align16(reg(c, a1) + 32u), c.r[v1]);
    ld128(align16(reg(c, a1) + 48u), c.r[v0]);
    st64(reg(c, sp), c.r[ra].d[0]);
    st128(align16(reg(c, a0)), c.r[a3]);
    st128(align16(reg(c, a0) + nodo_escena::matriz_fila_2), c.r[a2]);
    st128(align16(reg(c, a0) + nodo_escena::matriz_fila_3), c.r[v1]);
    c.budget -= 11;
    st128(align16(reg(c, a0) + nodo_escena::matriz_fila_4), c.r[v0]);
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00160DECu);
    restore_ra(c, 0);
    c.budget -= 3;
    return leave(c, 16);
}

// FUN_00160E00: *(a0 + 48) = *a1 y devuelve a0.
bool set_vec4_48_return_object_00160E00(Cpu &c, std::uint32_t) {
    ld128(align16(reg(c, a1)), c.r[v1]);
    move(c, v0, a0);
    c.budget -= 4;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, a0) + 48u), c.r[v1]);
    c.pc = back;
    return true;
}

// FUN_00162F20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100400, 100590, 13D0A0, 13EF40, 151450, 15D200, 2B7680, 3189D0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool load_next_second_group_model_00162F20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, a2, ld32(reg(c, a0) + tarea_carga_escenario_base::lector_archivo));
    c.r[s0].d[0] = c.r[a0].d[0];
    c.r[v0].d[0] = ld16(reg(c, a0) + 248u);
    li(c, v1, ld32(reg(c, a2) + 20u));
    li(c, a1, reg(c, v0) << 2);
    li(c, a0, 2272u);
    li(c, v0, ld32(reg(c, a2) + 24u));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    c.budget -= 17;
    li(c, s3, reg(c, v0) + reg(c, v1)); CALL(fn::operator_new_00100590, 0x00162F64u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a0, reg(c, s2) + 2236u);
            li(c, s1, 1u);
            c.budget -= 4;
            st32(reg(c, s2) + 256u, reg(c, a0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x001630CCu);
            c.r[a0].d[0] = c.r[s2].d[0];
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x001630D8u);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + modelo_base::nodo_raiz); CALL(fn::construct_002B7680, 0x001630E0u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[a2].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 2832u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            st32(reg(c, s2) + modelo_base::tabla_virtual, reg(c, v0));
            li(c, a2, reg(c, a2) - 2708u);
            li(c, a1, ld32(reg(c, s2) + modelo_base::tarea_asociada));
            li(c, v1, reg(c, v1) - 2760u);
            li(c, v0, reg(c, s2) + modelo_base::objeto_base_virtual);
            li(c, a0, reg(c, s2) + modelo_base::miembro_incrustado_primero);
            st32(reg(c, a1) + 16u, reg(c, a2));
            st32(reg(c, s2) + modelo_base::tabla_virtual_nodo, reg(c, v1));
            li(c, v1, ld32(reg(c, s2) + modelo_base::tarea_asociada));
            li(c, v0, reg(c, v0) - reg(c, v1));
            c.budget -= 16;
            st32(reg(c, v1) + 20u, reg(c, v0)); CALL(fn::construct_0015D200, 0x00163120u);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + modelo_base::grupo_sprites_segundo); CALL(fn::construct_0015D200, 0x00163128u);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + modelo_base::grupo_sprites_tercero); CALL(fn::construct_0015D200, 0x00163130u);
            st32(reg(c, s2) + modelo_base::conjunto_movimientos, 0u);
            c.budget -= 3;
            st32(reg(c, s2) + modelo_base::escena_vinculada, 0u);
            YIELD_AT(0x00162F6Cu);
        }
    }
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    c.r[a0].d[0] = c.r[s3].d[0];
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_segundo));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 7;
    st32(reg(c, v0), reg(c, s2)); CALL(fn::lazy_start_0013D0A0, 0x00162F88u);
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, a2, 1u);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_segundo));
    c.r[a1].d[0] = c.r[s3].d[0];
    c.r[a3].d[0] = 0ull;
    c.r[t0].d[0] = 0ull;
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 100u));
    c.budget -= 13;
    c.r[t1].d[0] = c.r[a2].d[0]; VCALL(0x00162FBCu);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::lista_texturas));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::cantidad_texturas);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
            if (!t) {
                c.r[s1].d[0] = 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    c.r[a0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
                    li(c, v1, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_segundo));
                    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::lista_texturas));
                    li(c, a0, reg(c, a0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, a0, ld32(reg(c, v1)));
                    li(c, v0, reg(c, v0) + reg(c, s1));
                    li(c, a1, ld32(reg(c, v0)));
                    li(c, t9, ld32(reg(c, a0) + 276u));
                    li(c, t9, ld32(reg(c, t9) + 32u));
                    c.budget -= 12;
                    c.r[a2].d[0] = c.r[s2].d[0] & 65535ull; VCALL(0x0016300Cu);
                    c.r[v0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::cantidad_texturas);
                    li(c, s2, reg(c, s2) + 1u);
                    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
                    if (again) { YIELD_AT(0x00162FDCu); }
                } while (again); }
            }
        }
    }
    c.r[a2].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_segundo));
    li(c, a0, ld32(reg(c, s0) + tarea_carga_escenario_base::registros_grupo_segundo));
    li(c, a1, reg(c, a2) << 3);
    li(c, v1, reg(c, a2) << 2);
    li(c, a1, reg(c, a1) - reg(c, a2));
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v1, reg(c, a1) << 4);
    li(c, a1, reg(c, a0) + reg(c, v1));
    li(c, v1, ld32(reg(c, v0)));
    ld128(align16(reg(c, a1)), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    ld128(align16(reg(c, a1) + 16u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(reg(c, a1) + 32u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(reg(c, a1) + 48u), c.r[v0]);
    c.budget -= 20;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00163070u);
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_segundo));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 52u));
    c.budget -= 9;
    c.r[a1].d[0] = 0ull | 32768ull; VCALL(0x00163094u);
    c.r[v0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0) + tarea_carga_escenario_base::paso_carga, u16(reg(c, v0)));
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    c.r[v0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::cantidad_grupo_segundo);
    c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    if (c.r[at].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
    } else {
        st16(reg(c, s0) + tarea_carga_escenario_base::paso_carga, u16(0u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, s0) + tarea_carga_escenario_base::bufer_archivo)); CALL(fn::operator_delete_00100400, 0x00163148u);
        st32(reg(c, s0) + tarea_carga_escenario_base::bufer_archivo, 0u);
        li(c, a0, ld32(reg(c, s0) + tarea_carga_escenario_base::lector_archivo));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 4;
            li(c, a1, 1u); VCALL(0x00163168u);
        }
        st32(reg(c, s0) + tarea_carga_escenario_base::lector_archivo, 0u);
        li(c, v0, 1u);
        c.budget -= 2;
    }
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(80);
}

// FUN_00163CA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100400, 100590, 13D0A0, 13EF40, 151450, 15D200, 2B7680, 3189D0; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool load_next_first_group_model_00163CA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, a2, ld32(reg(c, a0) + tarea_carga_escenario_base::lector_archivo));
    c.r[s0].d[0] = c.r[a0].d[0];
    c.r[v0].d[0] = ld16(reg(c, a0) + 248u);
    li(c, v1, ld32(reg(c, a2) + 20u));
    li(c, a1, reg(c, v0) << 2);
    li(c, a0, 2272u);
    li(c, v0, ld32(reg(c, a2) + 24u));
    li(c, v1, reg(c, v1) + reg(c, a1));
    li(c, v1, ld32(reg(c, v1)));
    c.budget -= 17;
    li(c, s3, reg(c, v0) + reg(c, v1)); CALL(fn::operator_new_00100590, 0x00163CE4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            li(c, a0, reg(c, s2) + 2236u);
            li(c, s1, 1u);
            c.budget -= 4;
            st32(reg(c, s2) + 256u, reg(c, a0)); CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00163E94u);
            c.r[a0].d[0] = c.r[s2].d[0];
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::model_base_construct_with_fields_00151450, 0x00163EA0u);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + modelo_base::nodo_raiz); CALL(fn::construct_002B7680, 0x00163EA8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            c.r[a2].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 2832u);
            c.r[v1].sd[0] = sx(0x004C0000u);
            st32(reg(c, s2) + modelo_base::tabla_virtual, reg(c, v0));
            li(c, a2, reg(c, a2) - 2708u);
            li(c, a1, ld32(reg(c, s2) + modelo_base::tarea_asociada));
            li(c, v1, reg(c, v1) - 2760u);
            li(c, v0, reg(c, s2) + modelo_base::objeto_base_virtual);
            li(c, a0, reg(c, s2) + modelo_base::miembro_incrustado_primero);
            st32(reg(c, a1) + 16u, reg(c, a2));
            st32(reg(c, s2) + modelo_base::tabla_virtual_nodo, reg(c, v1));
            li(c, v1, ld32(reg(c, s2) + modelo_base::tarea_asociada));
            li(c, v0, reg(c, v0) - reg(c, v1));
            c.budget -= 16;
            st32(reg(c, v1) + 20u, reg(c, v0)); CALL(fn::construct_0015D200, 0x00163EE8u);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + modelo_base::grupo_sprites_segundo); CALL(fn::construct_0015D200, 0x00163EF0u);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + modelo_base::grupo_sprites_tercero); CALL(fn::construct_0015D200, 0x00163EF8u);
            st32(reg(c, s2) + modelo_base::conjunto_movimientos, 0u);
            c.budget -= 3;
            st32(reg(c, s2) + modelo_base::escena_vinculada, 0u);
            YIELD_AT(0x00163CECu);
        }
    }
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    c.r[a0].d[0] = c.r[s3].d[0];
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_primero));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    c.budget -= 7;
    st32(reg(c, v0), reg(c, s2)); CALL(fn::lazy_start_0013D0A0, 0x00163D08u);
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, a2, 1u);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_primero));
    c.r[a1].d[0] = c.r[s3].d[0];
    li(c, a3, 4u);
    c.r[t0].d[0] = 0ull;
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 100u));
    c.budget -= 13;
    c.r[t1].d[0] = c.r[a2].d[0]; VCALL(0x00163D3Cu);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::lista_texturas));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::cantidad_texturas);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
            if (!t) {
                c.r[s1].d[0] = 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    c.r[a0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
                    li(c, v1, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_primero));
                    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::lista_texturas));
                    li(c, a0, reg(c, a0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, a0, ld32(reg(c, v1)));
                    li(c, v0, reg(c, v0) + reg(c, s1));
                    li(c, a1, ld32(reg(c, v0)));
                    li(c, t9, ld32(reg(c, a0) + 276u));
                    li(c, t9, ld32(reg(c, t9) + 32u));
                    c.budget -= 12;
                    c.r[a2].d[0] = c.r[s2].d[0] & 65535ull; VCALL(0x00163D8Cu);
                    c.r[v0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::cantidad_texturas);
                    li(c, s2, reg(c, s2) + 1u);
                    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
                    if (again) { YIELD_AT(0x00163D5Cu); }
                } while (again); }
            }
        }
    }
    c.r[a2].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_primero));
    li(c, a0, ld32(reg(c, s0) + tarea_carga_escenario_base::registros_grupo_primero));
    li(c, a1, reg(c, a2) << 3);
    li(c, v1, reg(c, a2) << 2);
    li(c, a1, reg(c, a1) - reg(c, a2));
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, v1, reg(c, a1) << 4);
    li(c, a1, reg(c, a0) + reg(c, v1));
    li(c, v1, ld32(reg(c, v0)));
    ld128(align16(reg(c, a1)), c.r[v0]);
    li(c, a0, reg(c, v1) + 288u);
    st128(align16(reg(c, v1) + 288u), c.r[v0]);
    ld128(align16(reg(c, a1) + 16u), c.r[v0]);
    st128(align16(reg(c, v1) + 304u), c.r[v0]);
    ld128(align16(reg(c, a1) + 32u), c.r[v0]);
    st128(align16(reg(c, v1) + 320u), c.r[v0]);
    ld128(align16(reg(c, a1) + 48u), c.r[v0]);
    c.budget -= 20;
    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00163DF0u);
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_primero));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 48u));
    c.budget -= 9;
    li(c, a1, 128u); VCALL(0x00163E14u);
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_primero));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 9;
    li(c, a1, 64u); VCALL(0x00163E38u);
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, v0, ld32(reg(c, s0) + tarea_carga_escenario_base::objetos_grupo_primero));
    li(c, v1, reg(c, v1) << 2);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a0, ld32(reg(c, v0)));
    li(c, t9, ld32(reg(c, a0) + 276u));
    li(c, t9, ld32(reg(c, t9) + 52u));
    c.budget -= 9;
    c.r[a1].d[0] = 0ull | 32768ull; VCALL(0x00163E5Cu);
    c.r[v0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s0) + tarea_carga_escenario_base::paso_carga, u16(reg(c, v0)));
    c.r[v1].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::paso_carga);
    c.r[v0].d[0] = ld16(reg(c, s0) + tarea_carga_escenario_base::cantidad_grupo_primero);
    c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    if (c.r[at].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
    } else {
        st16(reg(c, s0) + tarea_carga_escenario_base::paso_carga, u16(0u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, s0) + tarea_carga_escenario_base::bufer_archivo)); CALL(fn::operator_delete_00100400, 0x00163F10u);
        st32(reg(c, s0) + tarea_carga_escenario_base::bufer_archivo, 0u);
        li(c, a0, ld32(reg(c, s0) + tarea_carga_escenario_base::lector_archivo));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 4;
            li(c, a1, 1u); VCALL(0x00163F30u);
        }
        st32(reg(c, s0) + tarea_carga_escenario_base::lector_archivo, 0u);
        li(c, v0, 1u);
        c.budget -= 2;
    }
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(80);
}

// FUN_00167130: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100400, 100480, 1022A0, 148420, 148430, 166320; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_allocate_arrays_create_scenery_00167130(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 176u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, a0, ld32(reg(c, a0) + tarea_carga_escenario_base::lector_archivo));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 17;
    VCALL(0x00167174u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
    } else {
        li(c, a0, ld32(reg(c, s4) + tarea_carga_escenario_base::lector_archivo));
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 28u));
        c.budget -= 5;
        VCALL(0x00167198u);
        st8(reg(c, s4) + tarea_carga_escenario_base::esperar_otro_cuadro, u8(0u));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, s4) + tarea_carga_escenario_base::bufer_archivo)); CALL(fn::lazy_start_00148430, 0x001671A4u);
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s4) + tarea_carga_escenario_base::bufer_archivo)); CALL(fn::get_word_at_8_00148420, 0x001671ACu);
        c.f[0] = ld32(reg(c, v0));
        c.r[s5].d[0] = c.r[v0].d[0];
        st32(reg(c, s4) + tarea_carga_escenario_base::tamano_celda, c.f[0]);
        c.f[0] = ld32(reg(c, v0) + 4u);
        st32(reg(c, s4) + tarea_carga_escenario_base::origen_rejilla_x, c.f[0]);
        c.f[0] = ld32(reg(c, v0) + 8u);
        st32(reg(c, s4) + tarea_carga_escenario_base::origen_rejilla_z, c.f[0]);
        c.r[v1].d[0] = ld16(reg(c, v0) + 12u);
        st16(reg(c, s4) + tarea_carga_escenario_base::columnas_tabla, u16(reg(c, v1)));
        c.r[v1].d[0] = ld16(reg(c, v0) + 14u);
        st16(reg(c, s4) + tarea_carga_escenario_base::filas_tabla, u16(reg(c, v1)));
        c.r[v1].d[0] = ld16(reg(c, v0) + 16u);
        st16(reg(c, s4) + tarea_carga_escenario_base::cantidad_texturas, u16(reg(c, v1)));
        c.r[v1].d[0] = ld16(reg(c, v0) + 18u);
        st16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_primero, u16(reg(c, v1)));
        c.r[v1].d[0] = ld16(reg(c, v0) + 20u);
        st16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_segundo, u16(reg(c, v1)));
        c.r[v1].d[0] = ld16(reg(c, v0) + 22u);
        st16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_tercero, u16(reg(c, v1)));
        c.r[v1].d[0] = ld16(reg(c, v0) + 24u);
        st16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_cuarto, u16(reg(c, v1)));
        c.r[v0].d[0] = ld16(reg(c, v0) + 26u);
        st16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_quinto, u16(reg(c, v0)));
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_primero);
        c.budget -= 26;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00167350; } }
L_00167214:;
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_segundo);
        c.budget -= 1;
L_00167218:;
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00167440; } }
L_00167220:;
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_tercero);
        c.budget -= 1;
L_00167224:;
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00167530; } }
L_0016722C:;
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_cuarto);
        c.budget -= 1;
L_00167230:;
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_00167620; } }
L_00167238:;
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_quinto);
        c.budget -= 1;
L_0016723C:;
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
            c.r[s0].d[0] = 0ull;
            li(c, v0, reg(c, s2) << 5);
            c.budget -= 5;
            li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00167258u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull; st32(sp0 + 172u, reg(c, v0));
                if (t) {
                    c.r[a1].sd[0] = sx(0x00160000u);
                    c.r[t0].d[0] = c.r[s2].d[0];
                    li(c, s0, 1u);
                    c.r[a0].d[0] = c.r[v0].d[0];
                    li(c, a1, reg(c, a1) + 30672u);
                    c.r[a2].d[0] = 0ull;
                    c.budget -= 8;
                    li(c, a3, 32u); CALL(fn::construct_new_array_001022A0, 0x001676F0u);
                    c.budget -= 2;
                    st32(sp0 + 172u, reg(c, v0));
                    YIELD_AT(0x00167260u);
                }
            }
            li(c, v0, ld32(sp0 + 172u));
            st32(reg(c, s4) + tarea_carga_escenario_base::arreglo_grupo_quinto, reg(c, v0));
            c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_quinto);
            li(c, a0, ld32(reg(c, s5) + 44u));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 7;
            { const bool t = c.r[at].d[0] == 0ull; c.r[a2].d[0] = 0ull;
                if (!t) {
                    c.r[a1].d[0] = 0ull;
                    c.budget -= 1;
                    { bool again;
                    do {
                        li(c, v1, ld32(reg(c, s4) + tarea_carga_escenario_base::arreglo_grupo_quinto));
                        li(c, a2, reg(c, a2) + 1u);
                        ld128(align16(reg(c, a0)), c.r[v0]);
                        li(c, v1, reg(c, v1) + reg(c, a1));
                        st128(align16(reg(c, v1)), c.r[v0]);
                        li(c, a1, reg(c, a1) + 32u);
                        li(c, v0, ld32(reg(c, a0) + 16u));
                        st32(reg(c, v1) + 16u, reg(c, v0));
                        li(c, v0, ld32(reg(c, a0) + 20u));
                        st32(reg(c, v1) + 20u, reg(c, v0));
                        li(c, v0, ld32(reg(c, a0) + 24u));
                        st32(reg(c, v1) + 24u, reg(c, v0));
                        li(c, v0, ld32(reg(c, a0) + 28u));
                        st32(reg(c, v1) + 28u, reg(c, v0));
                        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_quinto);
                        c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 18;
                        again = c.r[v0].d[0] != 0ull; li(c, a0, reg(c, a0) + 32u);
                        if (again) { YIELD_AT(0x00167280u); }
                    } while (again); }
                }
            }
        }
        c.r[v1].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::columnas_tabla);
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::filas_tabla);
        c.r[s0].d[0] = 0ull;
        mmi::mult(c, 0, reg(c, v1), reg(c, v0));
        c.r[s2].d[0] = c.lo.d[0];
        li(c, v0, reg(c, s2) << 2);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x001672E4u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
            if (t) {
                c.r[a1].sd[0] = sx(0x00160000u);
                c.r[t0].d[0] = c.r[s2].d[0];
                li(c, s0, 1u);
                c.r[a0].d[0] = c.r[s1].d[0];
                li(c, a1, reg(c, a1) + 30640u);
                c.r[a2].d[0] = 0ull;
                c.budget -= 8;
                li(c, a3, 4u); CALL(fn::construct_new_array_001022A0, 0x00167718u);
                c.budget -= 2;
                c.r[s1].d[0] = c.r[v0].d[0];
                YIELD_AT(0x001672ECu);
            }
        }
        st32(reg(c, s4) + tarea_carga_escenario_base::rejilla_indices, reg(c, s1));
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::filas_tabla);
        li(c, t0, ld32(reg(c, s5) + 48u));
        li(c, a3, ld32(reg(c, s4) + tarea_carga_escenario_base::rejilla_indices));
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 7;
        { const bool t = c.r[at].d[0] == 0ull; c.r[a2].d[0] = 0ull;  if (t) { goto L_00167738; } }
L_00167308:;
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::columnas_tabla);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[a1].d[0] = 0ull;  if (t) { goto L_00167720; } }
        { bool again;
        do {
            c.r[v1].d[0] = c.r[t0].d[0];
            c.r[v0].d[0] = ld16(reg(c, v1));
            c.r[a0].d[0] = c.r[a3].d[0];
            li(c, a1, reg(c, a1) + 1u);
            li(c, t0, reg(c, t0) + 4u);
            st16(reg(c, a0), u16(reg(c, v0)));
            c.r[v0].d[0] = ld16(reg(c, v1) + 2u);
            st16(reg(c, a0) + 2u, u16(reg(c, v0)));
            c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::columnas_tabla);
            c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 12;
            again = c.r[v0].d[0] != 0ull; li(c, a3, reg(c, a3) + 4u);
            if (again) { YIELD_AT(0x00167318u); }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::filas_tabla);  if (t) { goto L_00167724; } }
L_00167350:;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        li(c, v0, reg(c, s0) << 3);
        c.r[s6].d[0] = 0ull;
        li(c, v0, reg(c, v0) - reg(c, s0));
        li(c, v0, reg(c, v0) << 4);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0016736Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
            if (t) {
                c.r[a1].sd[0] = sx(0x00160000u);
                c.r[t0].d[0] = c.r[s0].d[0];
                li(c, s6, 1u);
                c.r[a0].d[0] = c.r[s3].d[0];
                li(c, a1, reg(c, a1) + 30976u);
                c.r[a2].d[0] = 0ull;
                c.budget -= 8;
                li(c, a3, 112u); CALL(fn::construct_new_array_001022A0, 0x00167438u);
                c.budget -= 2;
                c.r[s3].d[0] = c.r[v0].d[0];
                YIELD_AT(0x00167374u);
            }
        }
        st32(reg(c, s4) + tarea_carga_escenario_base::registros_grupo_primero, reg(c, s3));
        c.r[v1].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_primero);
        li(c, v0, ld32(reg(c, s5) + 28u));
        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 6;
        { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = 0ull;  if (t) { YIELD_AT(0x00167214u); goto L_00167214; } }
        c.r[v1].d[0] = 0ull;
        li(c, a2, 16u);
        c.budget -= 2;
        { bool again;
        do {
            li(c, t1, ld32(reg(c, s4) + tarea_carga_escenario_base::registros_grupo_primero));
            li(c, t2, reg(c, v0) + 64u);
            ld128(align16(reg(c, v0)), c.r[t4]);
            c.r[t0].d[0] = c.r[a2].d[0];
            ld128(align16(reg(c, v0) + 16u), c.r[t3]);
            ld128(align16(reg(c, v0) + 32u), c.r[a3]);
            ld128(align16(reg(c, v0) + 48u), c.r[a1]);
            li(c, t5, reg(c, t1) + reg(c, v1));
            li(c, t1, reg(c, t5) + 64u);
            st128(align16(reg(c, t5)), c.r[t4]);
            st128(align16(reg(c, t5) + 16u), c.r[t3]);
            st128(align16(reg(c, t5) + 32u), c.r[a3]);
            st128(align16(reg(c, t5) + 48u), c.r[a1]);
            c.budget -= 13;
            { bool again;
            do {
                c.r[a3].sd[0] = i8(ld8(reg(c, t2)));
                li(c, t0, reg(c, t0) - 1u);
                c.r[a1].sd[0] = i8(ld8(reg(c, t2) + 1u));
                st8(reg(c, t1), u8(reg(c, a3)));
                li(c, t2, reg(c, t2) + 2u);
                st8(reg(c, t1) + 1u, u8(reg(c, a1)));
                c.budget -= 8;
                again = c.r[t0].sd[0] > 0; li(c, t1, reg(c, t1) + 2u);
                if (again) { YIELD_AT(0x001673C8u); }
            } while (again); }
            c.r[a1].d[0] = ld16(reg(c, v0) + 96u);
            li(c, a0, reg(c, a0) + 1u);
            li(c, v1, reg(c, v1) + 112u);
            st16(reg(c, t5) + 96u, u16(reg(c, a1)));
            c.r[a1].d[0] = ld16(reg(c, v0) + 98u);
            st16(reg(c, t5) + 98u, u16(reg(c, a1)));
            c.r[a1].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_primero);
            c.r[a1].d[0] = c.r[a0].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
            c.budget -= 10;
            again = c.r[a1].d[0] != 0ull; li(c, v0, reg(c, v0) + 112u);
            if (again) { YIELD_AT(0x00167394u); }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_segundo);  if (t) { YIELD_AT(0x00167218u); goto L_00167218; } }
L_00167440:;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[s3].d[0] = 0ull;
        li(c, v0, reg(c, s0) << 3);
        li(c, v0, reg(c, v0) - reg(c, s0));
        li(c, v0, reg(c, v0) << 4);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0016745Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
            if (t) {
                c.r[a1].sd[0] = sx(0x00160000u);
                c.r[t0].d[0] = c.r[s0].d[0];
                li(c, s3, 1u);
                c.r[a0].d[0] = c.r[s2].d[0];
                li(c, a1, reg(c, a1) + 30976u);
                c.r[a2].d[0] = 0ull;
                c.budget -= 8;
                li(c, a3, 112u); CALL(fn::construct_new_array_001022A0, 0x00167528u);
                c.budget -= 2;
                c.r[s2].d[0] = c.r[v0].d[0];
                YIELD_AT(0x00167464u);
            }
        }
        st32(reg(c, s4) + tarea_carga_escenario_base::registros_grupo_segundo, reg(c, s2));
        c.r[v1].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_segundo);
        li(c, v0, ld32(reg(c, s5) + 32u));
        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 6;
        { const bool t = c.r[at].d[0] == 0ull; c.r[a0].d[0] = 0ull;  if (t) { YIELD_AT(0x00167220u); goto L_00167220; } }
        c.r[v1].d[0] = 0ull;
        li(c, a2, 16u);
        c.budget -= 2;
        { bool again;
        do {
            li(c, t1, ld32(reg(c, s4) + tarea_carga_escenario_base::registros_grupo_segundo));
            li(c, t2, reg(c, v0) + 64u);
            ld128(align16(reg(c, v0)), c.r[t4]);
            c.r[t0].d[0] = c.r[a2].d[0];
            ld128(align16(reg(c, v0) + 16u), c.r[t3]);
            ld128(align16(reg(c, v0) + 32u), c.r[a3]);
            ld128(align16(reg(c, v0) + 48u), c.r[a1]);
            li(c, t5, reg(c, t1) + reg(c, v1));
            li(c, t1, reg(c, t5) + 64u);
            st128(align16(reg(c, t5)), c.r[t4]);
            st128(align16(reg(c, t5) + 16u), c.r[t3]);
            st128(align16(reg(c, t5) + 32u), c.r[a3]);
            st128(align16(reg(c, t5) + 48u), c.r[a1]);
            c.budget -= 13;
            { bool again;
            do {
                c.r[a3].sd[0] = i8(ld8(reg(c, t2)));
                li(c, t0, reg(c, t0) - 1u);
                c.r[a1].sd[0] = i8(ld8(reg(c, t2) + 1u));
                st8(reg(c, t1), u8(reg(c, a3)));
                li(c, t2, reg(c, t2) + 2u);
                st8(reg(c, t1) + 1u, u8(reg(c, a1)));
                c.budget -= 8;
                again = c.r[t0].sd[0] > 0; li(c, t1, reg(c, t1) + 2u);
                if (again) { YIELD_AT(0x001674B8u); }
            } while (again); }
            c.r[a1].d[0] = ld16(reg(c, v0) + 96u);
            li(c, a0, reg(c, a0) + 1u);
            li(c, v1, reg(c, v1) + 112u);
            st16(reg(c, t5) + 96u, u16(reg(c, a1)));
            c.r[a1].d[0] = ld16(reg(c, v0) + 98u);
            st16(reg(c, t5) + 98u, u16(reg(c, a1)));
            c.r[a1].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_segundo);
            c.r[a1].d[0] = c.r[a0].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
            c.budget -= 10;
            again = c.r[a1].d[0] != 0ull; li(c, v0, reg(c, v0) + 112u);
            if (again) { YIELD_AT(0x00167484u); }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_tercero);  if (t) { YIELD_AT(0x00167224u); goto L_00167224; } }
L_00167530:;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[s2].d[0] = 0ull;
        li(c, v0, reg(c, s0) << 3);
        li(c, v0, reg(c, v0) - reg(c, s0));
        li(c, v0, reg(c, v0) << 4);
        c.budget -= 7;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x0016754Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s7].d[0] = c.r[v0].d[0];
            if (t) {
                c.r[a1].sd[0] = sx(0x00160000u);
                c.r[t0].d[0] = c.r[s0].d[0];
                li(c, s2, 1u);
                c.r[a0].d[0] = c.r[s7].d[0];
                li(c, a1, reg(c, a1) + 30832u);
                c.r[a2].d[0] = 0ull;
                c.budget -= 8;
                li(c, a3, 112u); CALL(fn::construct_new_array_001022A0, 0x00167618u);
                c.budget -= 2;
                c.r[s7].d[0] = c.r[v0].d[0];
                YIELD_AT(0x00167554u);
            }
        }
        st32(reg(c, s4) + tarea_carga_escenario_base::arreglo_grupo_tercero, reg(c, s7));
        c.r[v1].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_tercero);
        li(c, t4, ld32(reg(c, s5) + 36u));
        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 6;
        { const bool t = c.r[at].d[0] == 0ull; c.r[v0].d[0] = 0ull;  if (t) { YIELD_AT(0x0016722Cu); goto L_0016722C; } }
        c.r[t5].d[0] = 0ull;
        li(c, a0, 16u);
        c.budget -= 2;
        { bool again;
        do {
            li(c, a3, ld32(reg(c, s4) + tarea_carga_escenario_base::arreglo_grupo_tercero));
            li(c, t0, reg(c, t4) + 64u);
            ld128(align16(reg(c, t4)), c.r[t2]);
            c.r[a2].d[0] = c.r[a0].d[0];
            ld128(align16(reg(c, t4) + 16u), c.r[t1]);
            ld128(align16(reg(c, t4) + 32u), c.r[a1]);
            ld128(align16(reg(c, t4) + 48u), c.r[v1]);
            li(c, t3, reg(c, a3) + reg(c, t5));
            li(c, a3, reg(c, t3) + 64u);
            st128(align16(reg(c, t3)), c.r[t2]);
            st128(align16(reg(c, t3) + 16u), c.r[t1]);
            st128(align16(reg(c, t3) + 32u), c.r[a1]);
            st128(align16(reg(c, t3) + 48u), c.r[v1]);
            c.budget -= 13;
            { bool again;
            do {
                c.r[a1].sd[0] = i8(ld8(reg(c, t0)));
                li(c, a2, reg(c, a2) - 1u);
                c.r[v1].sd[0] = i8(ld8(reg(c, t0) + 1u));
                st8(reg(c, a3), u8(reg(c, a1)));
                li(c, t0, reg(c, t0) + 2u);
                st8(reg(c, a3) + 1u, u8(reg(c, v1)));
                c.budget -= 8;
                again = c.r[a2].sd[0] > 0; li(c, a3, reg(c, a3) + 2u);
                if (again) { YIELD_AT(0x001675A8u); }
            } while (again); }
            c.r[v1].d[0] = ld16(reg(c, t4) + 96u);
            li(c, v0, reg(c, v0) + 1u);
            li(c, t5, reg(c, t5) + 112u);
            st16(reg(c, t3) + 96u, u16(reg(c, v1)));
            c.r[v1].d[0] = ld16(reg(c, t4) + 98u);
            st16(reg(c, t3) + 98u, u16(reg(c, v1)));
            c.r[v1].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_tercero);
            c.r[v1].d[0] = c.r[v0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 10;
            again = c.r[v1].d[0] != 0ull; li(c, t4, reg(c, t4) + 112u);
            if (again) { YIELD_AT(0x00167574u); }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_cuarto);  if (t) { YIELD_AT(0x00167230u); goto L_00167230; } }
L_00167620:;
        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
        c.r[s2].d[0] = 0ull;
        li(c, v0, reg(c, s0) << 5);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00167634u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s8].d[0] = c.r[v0].d[0];
            if (t) {
                c.r[a1].sd[0] = sx(0x00160000u);
                c.r[t0].d[0] = c.r[s0].d[0];
                li(c, s2, 1u);
                c.r[a0].d[0] = c.r[s8].d[0];
                li(c, a1, reg(c, a1) + 30752u);
                c.r[a2].d[0] = 0ull;
                c.budget -= 8;
                li(c, a3, 32u); CALL(fn::construct_new_array_001022A0, 0x001676C8u);
                c.budget -= 2;
                c.r[s8].d[0] = c.r[v0].d[0];
                YIELD_AT(0x0016763Cu);
            }
        }
        st32(reg(c, s4) + tarea_carga_escenario_base::arreglo_grupo_cuarto, reg(c, s8));
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_cuarto);
        li(c, a0, ld32(reg(c, s5) + 40u));
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 6;
        { const bool t = c.r[at].d[0] == 0ull; c.r[a2].d[0] = 0ull;  if (t) { YIELD_AT(0x00167238u); goto L_00167238; } }
        c.r[a1].d[0] = 0ull;
        c.budget -= 1;
        { bool again;
        do {
            li(c, v1, ld32(reg(c, s4) + tarea_carga_escenario_base::arreglo_grupo_cuarto));
            li(c, a2, reg(c, a2) + 1u);
            ld128(align16(reg(c, a0)), c.r[v0]);
            li(c, v1, reg(c, v1) + reg(c, a1));
            st128(align16(reg(c, v1)), c.r[v0]);
            li(c, a1, reg(c, a1) + 32u);
            c.f[0] = ld32(reg(c, a0) + 16u);
            st32(reg(c, v1) + 16u, c.f[0]);
            li(c, v0, ld32(reg(c, a0) + 20u));
            st32(reg(c, v1) + 20u, reg(c, v0));
            li(c, v0, ld32(reg(c, a0) + 24u));
            st32(reg(c, v1) + 24u, reg(c, v0));
            li(c, v0, ld32(reg(c, a0) + 28u));
            st32(reg(c, v1) + 28u, reg(c, v0));
            c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_cuarto);
            c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 18;
            again = c.r[v0].d[0] != 0ull; li(c, a0, reg(c, a0) + 32u);
            if (again) { YIELD_AT(0x00167658u); }
        } while (again); }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::cantidad_grupo_quinto);  if (t) { YIELD_AT(0x0016723Cu); goto L_0016723C; } }
L_00167720:;
        c.r[v0].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::filas_tabla);
        c.budget -= 1;
L_00167724:;
        li(c, a2, reg(c, a2) + 1u);
        c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { YIELD_AT(0x00167308u); goto L_00167308; } }
        c.budget -= 1;
L_00167738:;
        c.r[a1].d[0] = ld16(reg(c, s4) + tarea_carga_escenario_base::numero_escenario);
        c.budget -= 3;
        c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::stage_create_scenery_00166320, 0x00167744u);
        c.budget -= 2;
        li(c, a0, ld32(reg(c, s4) + tarea_carga_escenario_base::bufer_archivo)); CALL(fn::operator_delete_00100400, 0x0016774Cu);
        st32(reg(c, s4) + tarea_carga_escenario_base::bufer_archivo, 0u);
        li(c, a0, ld32(reg(c, s4) + tarea_carga_escenario_base::lector_archivo));
        c.budget -= 4;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, a0) + 16u));
            li(c, t9, ld32(reg(c, t9) + 8u));
            c.budget -= 4;
            li(c, a1, 1u); VCALL(0x0016776Cu);
        }
        st32(reg(c, s4) + tarea_carga_escenario_base::lector_archivo, 0u);
        li(c, v0, 1u);
        c.budget -= 2;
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
    RETURN_FRAME(176);
}

// FUN_00168A60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137DB0, 15D000, 160E00, 3189D0. Evidencia: traduccion. Confianza: baja.
bool stage_create_three_models_set_matrix_00168A60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64(sp0 + 16u, c.r[ra].d[0]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0) + 268u, 0u);
    c.r[s0].d[0] = c.r[a0].d[0];
    st16(reg(c, a0) + 272u, u16(0u));
    st16(reg(c, a0) + 274u, u16(0u));
    st32(reg(c, a0) + 280u, reg(c, a2));
    c.r[v0].d[0] = ld16(reg(c, a1) + 276u);
    st16(reg(c, a0) + 276u, u16(reg(c, v0)));
    c.r[v0].d[0] = ld16(reg(c, a1) + 284u);
    st16(reg(c, a0) + 284u, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, a1) + 288u));
    st32(reg(c, a0) + 288u, reg(c, v0));
    c.r[v0].d[0] = ld16(reg(c, a1) + 292u);
    st16(reg(c, a0) + 292u, u16(reg(c, v0)));
    ld128(align16(reg(c, a1) + 304u), c.r[v0]);
    c.budget -= 19;
    st128(align16(reg(c, s0) + escenario_con_modelos::posicion), c.r[v0]); CALL(fn::stage_create_three_child_models_0015D000, 0x00168AACu);
    c.budget -= 2;
    li(c, a0, sp0 + 32u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00168AB4u);
    li(c, a0, sp0 + 32u);
    c.budget -= 3;
    li(c, a1, reg(c, s0) + escenario_con_modelos::posicion); CALL(fn::set_vec4_48_return_object_00160E00, 0x00168AC0u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 96u); CALL(fn::mat4_copy_00137CA0, 0x00168ACCu);
    ld128(align16(sp0 + 96u), c.r[v0]);
    li(c, a0, reg(c, s0) + escenario_con_modelos::matriz);
    st128(align16(reg(c, s0) + escenario_con_modelos::matriz), c.r[v0]);
    ld128(align16(sp0 + 112u), c.r[v0]);
    st128(align16(reg(c, s0) + escenario_con_modelos::matriz + 16u), c.r[v0]);
    ld128(align16(sp0 + 128u), c.r[v0]);
    st128(align16(reg(c, s0) + escenario_con_modelos::matriz + 32u), c.r[v0]);
    ld128(align16(sp0 + 144u), c.r[v0]);
    c.budget -= 10;
    st128(align16(reg(c, s0) + escenario_con_modelos::matriz + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00168AF4u);
    st8(reg(c, s0) + 324u, u8(0u));
    st32(reg(c, s0) + 320u, 0u);
    c.r[ra].d[0] = ld64(sp0 + 16u);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(160);
}

// FUN_00168B10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100400, 100590, 136940, 137CA0, 137DB0, 13EF40, 148530, 148540, 153E60, 1549B0, 154C20, 15D460, 15D8B0, 15D930, 15DBF0, 160E00, 220080, 3189D0, 319160, 327B90, 327F40; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_reload_models_request_file_00168B10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    li(c, a1, paso_recarga::libera_modelos);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[a2].d[0] = ld16(reg(c, a0) + recargador_modelos::paso_principal);
    c.budget -= 10;
    { const bool t = c.r[a2].d[0] == c.r[a1].d[0]; c.r[s2].d[0] = c.r[a0].d[0];
        if (!t) {
            li(c, v1, paso_recarga::espera_archivo);
            c.budget -= 3;
            if (c.r[a2].d[0] != c.r[v1].d[0]) {
                li(c, v1, paso_recarga::pide_archivo);
                c.budget -= 3;
                if (c.r[a2].d[0] != c.r[v1].d[0]) {
                    st16(reg(c, s2) + recargador_modelos::paso_pedido, u16(0u));
                    li(c, a0, reg(c, s2) + recargador_modelos::cargador_archivos);
                    c.budget -= 4;
                    st16(reg(c, s2) + recargador_modelos::paso_principal, u16(0u)); CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x00168B60u);
                    c.budget -= 2;
                } else {
                    c.r[v1].d[0] = ld16(reg(c, s2) + recargador_modelos::paso_pedido);
                    c.budget -= 3;
                    { const bool t = c.r[v1].d[0] != c.r[a1].d[0];  if (t) { goto L_00168D04; } }
                    st16(reg(c, s2) + recargador_modelos::paso_principal, u16(reg(c, v1)));
                    c.budget -= 3;
                    st16(reg(c, s2) + recargador_modelos::paso_pedido, u16(0u));
                }
            } else {
                li(c, a0, ld32(reg(c, s2) + recargador_modelos::peticion_archivo));
                li(c, t9, ld32(reg(c, a0) + 16u));
                li(c, t9, ld32(reg(c, t9) + 24u));
                c.budget -= 5;
                VCALL(0x00168B94u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[ra].d[0] = ld64(sp0 + 64u);
                    c.budget -= 1;
                    ld128(align16(sp0 + 48u), c.r[s3]);
                    ld128(align16(sp0 + 32u), c.r[s2]);
                    ld128(align16(sp0 + 16u), c.r[s1]);
                    ld128(align16(sp0), c.r[s0]);
                    c.budget -= 6;
                    RETURN_FRAME(224);
                }
                c.r[v1].d[0] = ld16(reg(c, s2) + recargador_modelos::paso_pedido);
                li(c, v0, paso_recarga::libera_modelos);
                c.budget -= 4;
                if (c.r[v1].d[0] == c.r[v0].d[0]) {
                    st16(reg(c, s2) + recargador_modelos::paso_pedido, u16(0u));
                    c.r[v0].d[0] = ld16(reg(c, s2) + recargador_modelos::paso_pedido);
                    st16(reg(c, s2) + recargador_modelos::paso_principal, u16(reg(c, v0)));
                    c.budget -= 5;
                    li(c, a0, ld32(reg(c, s2) + recargador_modelos::bufer_archivo)); CALL(fn::operator_delete_00100400, 0x00168DBCu);
                    c.budget -= 2;
                    st32(reg(c, s2) + recargador_modelos::bufer_archivo, 0u);
                    YIELD_AT(0x00168CFCu);
                    c.budget -= 2;
                    c.r[ra].d[0] = ld64(sp0 + 64u);
                    ld128(align16(sp0 + 48u), c.r[s3]);
                    ld128(align16(sp0 + 32u), c.r[s2]);
                    ld128(align16(sp0 + 16u), c.r[s1]);
                    ld128(align16(sp0), c.r[s0]);
                    c.budget -= 6;
                    RETURN_FRAME(224);
                }
                c.budget -= 2;
                li(c, a0, ld32(reg(c, s2) + recargador_modelos::bufer_archivo)); CALL(fn::lazy_start_00148540, 0x00168BB4u);
                c.budget -= 2;
                li(c, a0, ld32(reg(c, s2) + recargador_modelos::bufer_archivo)); CALL(fn::get_word_at_8_00148530, 0x00168BBCu);
                li(c, a2, 1u);
                li(c, a1, reg(c, v0) + 8u);
                c.r[a0].d[0] = c.r[s2].d[0];
                c.r[a3].d[0] = 0ull;
                c.budget -= 6;
                c.r[t0].d[0] = c.r[a2].d[0]; CALL(fn::stage_create_three_models_with_args_0015DBF0, 0x00168BD4u);
                c.budget -= 2;
                li(c, a0, ld32(reg(c, s2) + recargador_modelos::bufer_archivo)); CALL(fn::operator_delete_00100400, 0x00168BDCu);
                st32(reg(c, s2) + recargador_modelos::bufer_archivo, 0u);
                li(c, v0, ld32(reg(c, s2) + recargador_modelos::lista_objetos));
                c.budget -= 4;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].d[0] = ld16(reg(c, s2) + recargador_modelos::cantidad_objetos);
                    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 4;
                    { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
                        if (!t) {
                            c.r[s0].d[0] = 0ull;
                            c.budget -= 1;
                            { bool again;
                            do {
                                li(c, v0, ld32(reg(c, s2) + recargador_modelos::lista_objetos));
                                c.r[a2].d[0] = c.r[s1].d[0] & 65535ull;
                                li(c, v0, reg(c, v0) + reg(c, s0));
                                li(c, a1, ld32(reg(c, v0)));
                                c.budget -= 6;
                                c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::call_members_method32_0015D8B0, 0x00168C18u);
                                c.r[v0].d[0] = ld16(reg(c, s2) + recargador_modelos::cantidad_objetos);
                                li(c, s1, reg(c, s1) + 1u);
                                c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                                c.budget -= 5;
                                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                                if (again) { YIELD_AT(0x00168C00u); }
                            } while (again); }
                            c.budget -= 1;
                        }
                    }
                }
                c.budget -= 2;
                li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00168C38u);
                li(c, a0, sp0 + 80u);
                c.budget -= 3;
                li(c, a1, reg(c, s2) + 304u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00168C44u);
                c.r[a1].d[0] = c.r[v0].d[0];
                c.budget -= 3;
                li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x00168C50u);
                ld128(align16(sp0 + 144u), c.r[v0]);
                li(c, a0, reg(c, s2) + recargador_modelos::matriz);
                st128(align16(reg(c, s2) + recargador_modelos::matriz), c.r[v0]);
                ld128(align16(sp0 + 160u), c.r[v0]);
                st128(align16(reg(c, s2) + recargador_modelos::matriz_fila_1), c.r[v0]);
                ld128(align16(sp0 + 176u), c.r[v0]);
                st128(align16(reg(c, s2) + recargador_modelos::matriz_fila_2), c.r[v0]);
                ld128(align16(sp0 + 192u), c.r[v0]);
                c.budget -= 10;
                st128(align16(reg(c, s2) + recargador_modelos::posicion), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00168C78u);
                c.r[v0].d[0] = ld8(reg(c, s2) + 324u);
                c.budget -= 3;
                if (c.r[v0].d[0] != 0ull) {
                    c.budget -= 2;
                    li(c, a0, 624u); CALL(fn::operator_new_00100590, 0x00168C8Cu);
                    c.budget -= 2;
                    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                        if (t) {
                            c.budget -= 2;
                            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00168DCCu);
                            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado);
                            c.budget -= 3;
                            li(c, a1, 1u); CALL(fn::construct_00319160, 0x00168DD8u);
                            c.r[v1].sd[0] = sx(0x004C0000u);
                            c.r[v0].sd[0] = sx(0x004C0000u);
                            li(c, v1, reg(c, v1) + 13616u);
                            li(c, s3, reg(c, s0) + objeto_base_desmontable::objeto_mezcla_alfa);
                            li(c, v0, reg(c, v0) + 13652u);
                            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
                            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
                            c.r[a0].d[0] = c.r[s3].d[0];
                            st32(reg(c, s0) + objeto_base_desmontable::cantidad_partes, 0u);
                            c.budget -= 11;
                            st32(reg(c, s0) + objeto_base_desmontable::partes, 0u); CALL(fn::object_init_constants_00327B90, 0x00168E04u);
                            c.r[v0].sd[0] = sx(0x004C0000u);
                            li(c, s1, reg(c, s0) + objeto_base_desmontable::paquete_prueba_pixel);
                            li(c, v0, reg(c, v0) - 22512u);
                            c.r[a0].d[0] = c.r[s1].d[0];
                            c.budget -= 6;
                            st32(reg(c, s3) + paquete_grafico_constantes_a::tabla_virtual, reg(c, v0)); CALL(fn::object_init_constants_00327F40, 0x00168E1Cu);
                            c.r[v0].sd[0] = sx(0x004C0000u);
                            li(c, v0, reg(c, v0) - 22544u);
                            st32(reg(c, s1) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
                            st32(reg(c, s0) + 608u, 0u);
                            c.budget -= 6;
                            st32(reg(c, s0) + 612u, 0u);
                            YIELD_AT(0x00168C94u);
                        }
                    }
                    st32(reg(c, s2) + recargador_modelos::modelo, reg(c, s0));
                    li(c, a2, 2u);
                    li(c, a0, ld32(reg(c, s2) + recargador_modelos::modelo));
                    li(c, a1, ld32(reg(c, s2) + 192u));
                    c.budget -= 6;
                    li(c, a3, 1u); CALL(fn::merged_model_init_parts_and_gs_state_00220080, 0x00168CACu);
                }
                st16(reg(c, s2) + recargador_modelos::paso_principal, u16(0u));
                li(c, v0, 3u);
                st16(reg(c, s2) + recargador_modelos::estado_carga, u16(reg(c, v0)));
                c.budget -= 5;
                li(c, a0, reg(c, s2) + recargador_modelos::cargador_archivos); CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x00168CC0u);
                c.budget -= 2;
            }
        } else {
            c.budget -= 2;
            CALL(fn::stage_check_three_children_ready_0015D460, 0x00168CD0u);
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                c.r[ra].d[0] = ld64(sp0 + 64u);
                c.budget -= 1;
                ld128(align16(sp0 + 48u), c.r[s3]);
                ld128(align16(sp0 + 32u), c.r[s2]);
                ld128(align16(sp0 + 16u), c.r[s1]);
                ld128(align16(sp0), c.r[s0]);
                c.budget -= 6;
                RETURN_FRAME(224);
            }
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::call_members_method8_0015D930, 0x00168CE0u);
            li(c, a0, paso_recarga::pide_archivo);
            st16(reg(c, s2) + recargador_modelos::estado_carga, u16(reg(c, a0)));
            c.r[v1].d[0] = ld16(reg(c, s2) + recargador_modelos::paso_pedido);
            c.budget -= 5;
            if (c.r[v1].d[0] != c.r[a0].d[0]) {
                li(c, a0, reg(c, s2) + recargador_modelos::cargador_archivos);
                c.budget -= 3;
                st16(reg(c, s2) + recargador_modelos::paso_principal, u16(0u)); CALL(fn::call_136980_if_set_then_136cf0_00136940, 0x00168E40u);
                c.budget -= 2;
                YIELD_AT(0x00168CFCu);
            } else {
                st16(reg(c, s2) + recargador_modelos::paso_principal, u16(reg(c, v1)));
                st16(reg(c, s2) + recargador_modelos::paso_pedido, u16(0u));
                c.budget -= 2;
            }
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
L_00168D04:;
    li(c, s3, ld32(reg(c, s2) + recargador_modelos::peticion_archivo));
    c.r[s0].d[0] = ld16(reg(c, s2) + 284u);
    li(c, t9, ld32(reg(c, s3) + 16u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 6;
    c.r[a0].d[0] = c.r[s3].d[0]; VCALL(0x00168D1Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[s1].d[0] = c.r[s0].d[0] & 65535ull;
        c.r[a0].d[0] = c.r[s3].d[0];
        li(c, a1, sp0 + 220u);
        c.budget -= 5;
        st32(sp0 + 220u, reg(c, s1)); CALL(fn::file_get_entry_size_from_offsets_00153E60, 0x00168D58u);
        c.budget -= 2;
        c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::memory_alloc_from_global_heap_00100270, 0x00168D60u);
        li(c, a1, ld32(reg(c, s3) + 40u));
        c.r[s0].d[0] = c.r[v0].d[0];
        c.budget -= 4;
        c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::file_request_by_id_00154C20, 0x00168D70u);
        c.r[a0].d[0] = c.r[s3].d[0];
        li(c, a1, sp0 + 216u);
        c.budget -= 4;
        st32(sp0 + 216u, reg(c, s1)); CALL(fn::file_get_entry_size_from_offsets_00153E60, 0x00168D80u);
        li(c, v1, ld32(reg(c, s3) + 20u));
        li(c, a2, reg(c, s1) << 2);
        c.r[a3].d[0] = c.r[v0].d[0];
        c.r[a0].d[0] = c.r[s3].d[0];
        li(c, v0, reg(c, v1) + reg(c, a2));
        li(c, a2, ld32(reg(c, v0)));
        c.budget -= 8;
        c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::file_request_read_001549B0, 0x00168DA0u);
        c.budget -= 2;
        st32(reg(c, s2) + recargador_modelos::bufer_archivo, reg(c, s0));
        YIELD_AT(0x00168D2Cu);
    } else {
        c.r[s0].d[0] = 0ull;
        st32(reg(c, s2) + recargador_modelos::bufer_archivo, reg(c, s0));
        c.budget -= 2;
    }
    li(c, v1, ld32(reg(c, s2) + recargador_modelos::bufer_archivo));
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.r[ra].d[0] = ld64(sp0 + 64u);
        c.budget -= 1;
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 6;
        RETURN_FRAME(224);
    }
    li(c, v1, 2u);
    c.budget -= 3;
    st16(reg(c, s2) + recargador_modelos::paso_principal, u16(reg(c, v1)));
    YIELD_AT(0x00168CFCu);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_00169300: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 148530, 15D8B0, 15DBF0, 160E00, 220080, 3189D0, 319160, 327B90, 327F40. Evidencia: traduccion. Confianza: baja.
bool stage_rebuild_three_models_00169300(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[a0].d[0] = c.r[a1].d[0];
    c.budget -= 9;
    st128(align16(sp0), c.r[s0]); CALL(fn::get_word_at_8_00148530, 0x00169324u);
    li(c, a2, 1u);
    li(c, a1, reg(c, v0) + 8u);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.r[a3].d[0] = 0ull;
    c.budget -= 6;
    c.r[t0].d[0] = c.r[a2].d[0]; CALL(fn::stage_create_three_models_with_args_0015DBF0, 0x0016933Cu);
    li(c, v0, ld32(reg(c, s2) + grupo_tres_modelos::lista_entradas));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld16(reg(c, s2) + grupo_tres_modelos::cantidad_entradas);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
            if (!t) {
                c.r[s0].d[0] = 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    li(c, v0, ld32(reg(c, s2) + grupo_tres_modelos::lista_entradas));
                    c.r[a2].d[0] = c.r[s1].d[0] & 65535ull;
                    li(c, v0, reg(c, v0) + reg(c, s0));
                    li(c, a1, ld32(reg(c, v0)));
                    c.budget -= 6;
                    c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::call_members_method32_0015D8B0, 0x00169374u);
                    c.r[v0].d[0] = ld16(reg(c, s2) + grupo_tres_modelos::cantidad_entradas);
                    li(c, s1, reg(c, s1) + 1u);
                    c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
                    if (again) { YIELD_AT(0x0016935Cu); }
                } while (again); }
            }
        }
    }
    c.budget -= 2;
    li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00169390u);
    li(c, a0, sp0 + 80u);
    c.budget -= 3;
    li(c, a1, reg(c, s2) + grupo_tres_modelos::posicion); CALL(fn::set_vec4_48_return_object_00160E00, 0x0016939Cu);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x001693A8u);
    ld128(align16(sp0 + 144u), c.r[v0]);
    li(c, a0, reg(c, s2) + grupo_tres_modelos::matriz);
    st128(align16(reg(c, s2) + grupo_tres_modelos::matriz), c.r[v0]);
    ld128(align16(sp0 + 160u), c.r[v0]);
    st128(align16(reg(c, s2) + grupo_tres_modelos::matriz_fila_2), c.r[v0]);
    ld128(align16(sp0 + 176u), c.r[v0]);
    st128(align16(reg(c, s2) + grupo_tres_modelos::matriz_fila_3), c.r[v0]);
    ld128(align16(sp0 + 192u), c.r[v0]);
    c.budget -= 10;
    st128(align16(reg(c, s2) + grupo_tres_modelos::matriz_fila_4), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001693D0u);
    c.r[v1].d[0] = ld8(reg(c, s2) + grupo_tres_modelos::bandera_crear_fusionado);
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        li(c, v1, 3u);
        c.budget -= 1;
        c.budget -= 2;
        st16(reg(c, s2) + grupo_tres_modelos::estado, u16(reg(c, v1)));
        c.r[ra].d[0] = ld64(sp0 + 64u);
        ld128(align16(sp0 + 48u), c.r[s3]);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 7;
        RETURN_FRAME(208);
    }
    c.budget -= 2;
    li(c, a0, 624u); CALL(fn::operator_new_00100590, 0x001693F0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00169400u);
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado);
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::construct_00319160, 0x0016940Cu);
            c.r[v1].sd[0] = sx(0x004C0000u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v1, reg(c, v1) + 13616u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::objeto_mezcla_alfa);
            li(c, v0, reg(c, v0) + 13652u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + objeto_base_desmontable::cantidad_partes, 0u);
            c.budget -= 11;
            st32(reg(c, s0) + objeto_base_desmontable::partes, 0u); CALL(fn::object_init_constants_00327B90, 0x00169438u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, s1, reg(c, s0) + objeto_base_desmontable::paquete_prueba_pixel);
            li(c, v0, reg(c, v0) - 22512u);
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 6;
            st32(reg(c, s3) + paquete_grafico_constantes_a::tabla_virtual, reg(c, v0)); CALL(fn::object_init_constants_00327F40, 0x00169450u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s1) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 608u, 0u);
            st32(reg(c, s0) + 612u, 0u);
            c.budget -= 5;
        }
    }
    st32(reg(c, s2) + grupo_tres_modelos::modelo_fusionado, reg(c, s0));
    li(c, a2, 2u);
    li(c, a0, ld32(reg(c, s2) + grupo_tres_modelos::modelo_fusionado));
    li(c, a1, ld32(reg(c, s2) + grupo_tres_modelos::recurso_modelo));
    c.budget -= 6;
    li(c, a3, 1u); CALL(fn::merged_model_init_parts_and_gs_state_00220080, 0x0016947Cu);
    c.budget -= 2;
    li(c, v1, 3u);
    YIELD_AT(0x001693E0u);
    c.budget -= 2;
    st16(reg(c, s2) + grupo_tres_modelos::estado, u16(reg(c, v1)));
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(208);
}

// FUN_00169670: arma una identidad en la pila, copia las primeras tres filas a a0 y la cuarta fila es *a1; llama a
// node_tree_mark_dirty_bit_recursive_003189D0(a0). Confianza: baja.
bool object_set_mat4_rows_from_identity_and_vec4(Cpu &c, std::uint32_t depth) {
    enter(c, 112, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    move(c, s1, a0);
    move(c, s0, a1);
    c.budget -= 8;
    li(c, a0, reg(c, sp) + 48u);
    CALL(fn::mat4_set_identity_00322CE0, 0x00169690u);
    const std::uint32_t t = reg(c, sp);
    ld128(align16(reg(c, s0)), c.r[v1]);
    move(c, a0, s1);
    ld128(align16(t + 48u), c.r[v0]);
    st128(align16(t + 96u), c.r[v1]);
    st128(align16(reg(c, s1)), c.r[v0]);
    ld128(align16(t + 64u), c.r[v0]);
    st128(align16(reg(c, s1) + 16u), c.r[v0]);
    ld128(align16(t + 80u), c.r[v0]);
    st128(align16(reg(c, s1) + 32u), c.r[v0]);
    ld128(align16(t + 96u), c.r[v0]);
    c.budget -= 12;
    st128(align16(reg(c, s1) + 48u), c.r[v0]);
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001696C0u);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 112);
}

// FUN_001AFFD0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 13EE30, 1588C0, 158BA0, 1B7A40, 1B7E60, 1B83D0, 1D88C0, 1F1DE0, 1F22E0, 1F37F0, 1F4140; 5 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool start_scene_camera_cast_and_effects_001AFFD0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    c.r[s8].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.budget -= 12;
    st128(align16(sp0), c.r[s0]);
    c.budget -= 1;
    li(c, t9, ld32(reg(c, a0) + camara_de_escena::tabla_virtual));
    c.budget -= 1;
    li(c, t9, ld32(reg(c, t9) + 64u));
    c.budget -= 3;
    c.r[s0].d[0] = c.r[a2].d[0]; VCALL(0x001B0014u);
    li(c, v0, 1u);
    c.budget -= 1;
    c.budget -= 2;
    { const bool t = c.r[s8].d[0] == 0ull; st8(reg(c, s5) + camara_de_escena::bandera_al_arrancar, u8(reg(c, v0)));
        if (t) {
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001B00F4u);
            c.budget -= 2;
            li(c, v0, ld32(reg(c, v0) + 12u));
            YIELD_AT(0x001B0024u);
        } else {
            c.r[v0].d[0] = c.r[s8].d[0];
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[s0].d[0] == 0ull; st32(reg(c, s5) + camara_de_escena::argumento_por_defecto, reg(c, v0));
        if (t) {
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001B0104u);
            c.budget -= 2;
            li(c, s0, ld32(reg(c, v0) + juego::camara_principal));
            YIELD_AT(0x001B002Cu);
        } else {
            st32(reg(c, s5) + camara_de_escena::camara_vista, reg(c, s0));
            li(c, a1, ld32(reg(c, s5) + camara_de_escena::animacion_inicial));
            c.budget -= 4;
            li(c, a0, ld32(reg(c, s5) + camara_de_escena::rig_camara)); CALL(fn::camera_rig_set_animation_00158BA0, 0x001B003Cu);
            li(c, a0, ld32(reg(c, s5) + camara_de_escena::rig_camara));
            c.budget -= 1;
            c.budget -= 2;
            li(c, a1, reg(c, s5) + camara_de_escena::paso_tiempo); CALL(fn::camera_rig_advance_animation_001588C0, 0x001B0048u);
            goto L_001B0048;
        }
    }
    st32(reg(c, s5) + camara_de_escena::camara_vista, reg(c, s0));
    li(c, a1, ld32(reg(c, s5) + camara_de_escena::animacion_inicial));
    c.budget -= 4;
    li(c, a0, ld32(reg(c, s5) + camara_de_escena::rig_camara)); CALL(fn::camera_rig_set_animation_00158BA0, 0x001B003Cu);
    li(c, a0, ld32(reg(c, s5) + camara_de_escena::rig_camara));
    c.budget -= 1;
    c.budget -= 2;
    li(c, a1, reg(c, s5) + camara_de_escena::paso_tiempo); CALL(fn::camera_rig_advance_animation_001588C0, 0x001B0048u);
L_001B0048:;
    li(c, s1, ld32(reg(c, s5) + 88u));
    c.budget -= 3;
    if (c.r[s1].d[0] != 0ull) {
        li(c, s0, ld32(reg(c, s5) + camara_de_escena::camara_vista));
        c.budget -= 3;
        if (c.r[s0].d[0] != 0ull) {
            li(c, s0, reg(c, s0) + 672u);
            c.budget -= 1;
        }
        li(c, v0, ld32(reg(c, s1)));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull;
            YIELD_AT(0x001B0080u);
        } else {
            c.budget -= 2;
            li(c, a0, ld32(reg(c, v0) + 12u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001B0078u);
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.r[v0].d[0] = c.r[v0].d[0] < u64(1ll) ? 1ull : 0ull;
            c.budget -= 2;
        }
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, ld32(reg(c, s1)));
            li(c, t9, ld32(reg(c, a0) + 8u));
            li(c, t9, ld32(reg(c, t9) + 112u));
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s0].d[0]; VCALL(0x001B009Cu);
        }
    }
    c.r[v0].d[0] = ld16(reg(c, s5) + camara_de_escena::cantidad_tipo_1);
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = 0ull;
        if (t) {
            c.r[s0].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + camara_de_escena::entradas_tipo_1));
                li(c, a1, reg(c, s5) + camara_de_escena::paso_tiempo);
                c.budget -= 4;
                li(c, a0, reg(c, v0) + reg(c, s0)); CALL(fn::object_dispatch_on_kind_and_copy_001D88C0, 0x001B0128u);
                c.r[v0].d[0] = ld16(reg(c, s5) + camara_de_escena::cantidad_tipo_1);
                li(c, s1, reg(c, s1) + 1u);
                c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 28u);
                if (again) { YIELD_AT(0x001B0118u); }
            } while (again); }
            c.budget -= 2;
            c.r[v0].d[0] = ld16(reg(c, s5) + camara_de_escena::cantidad_tipo_2);
            YIELD_AT(0x001B00B0u);
        } else {
            c.r[v0].d[0] = ld16(reg(c, s5) + camara_de_escena::cantidad_tipo_2);
            c.budget -= 1;
        }
    }
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + camara_de_escena::entradas_tipo_2));
                li(c, a1, reg(c, s5) + camara_de_escena::paso_tiempo);
                c.budget -= 4;
                li(c, a0, reg(c, v0) + reg(c, s1)); CALL(fn::object_dispatch_on_kind_and_copy_001D88C0, 0x001B00D0u);
                c.r[v0].d[0] = ld16(reg(c, s5) + camara_de_escena::cantidad_tipo_2);
                li(c, s0, reg(c, s0) + 1u);
                c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 28u);
                if (again) { YIELD_AT(0x001B00C0u); }
            } while (again); }
            c.budget -= 2;
            li(c, t9, ld32(reg(c, s5) + camara_de_escena::tabla_virtual));
        } else {
            li(c, t9, ld32(reg(c, s5) + camara_de_escena::tabla_virtual));
            c.budget -= 1;
        }
    }
    li(c, a1, ld32(reg(c, s5) + camara_de_escena::argumento_por_defecto));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s5].d[0]; VCALL(0x001B0158u);
    li(c, a0, ld32(reg(c, s5) + camara_de_escena::elenco));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a1].d[0] = c.r[s5].d[0]; CALL(fn::scene_cast_create_nodes_from_file_entries_001B83D0, 0x001B016Cu);
        c.r[v0].d[0] = ld16(reg(c, s5) + camara_de_escena::cantidad_tipo_1);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
            if (!t) {
                c.r[s7].d[0] = 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    li(c, v0, ld32(reg(c, s5) + camara_de_escena::entradas_tipo_1));
                    li(c, s1, ld32(reg(c, s5) + camara_de_escena::elenco));
                    li(c, v0, reg(c, v0) + reg(c, s7));
                    li(c, s4, ld32(reg(c, v0) + 16u));
                    li(c, v0, ld32(reg(c, s1) + 64u));
                    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 8;
                    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull;
                        if (!t) {
                            c.r[s6].d[0] = 0ull;
                            c.budget -= 2;
                            { bool again;
                            do {
                                li(c, v0, ld32(reg(c, s1)));
                                li(c, v0, reg(c, v0) + reg(c, s6));
                                c.r[s0].d[0] = ld16(reg(c, v0));
                                li(c, v0, ld32(reg(c, v0) + 12u));
                                c.budget -= 6;
                                if (c.r[v0].d[0] != 0ull) {
                                    li(c, v1, ld32(reg(c, s4) + 16u));
                                    li(c, v0, 2u);
                                    c.budget -= 4;
                                    if (c.r[v1].d[0] == c.r[v0].d[0]) {
                                        li(c, v0, reg(c, s0) << 2);
                                        li(c, v0, reg(c, s1) + reg(c, v0));
                                        li(c, a0, ld32(reg(c, v0) + 4u));
                                        li(c, t9, ld32(reg(c, a0) + 276u));
                                        li(c, t9, ld32(reg(c, t9) + 172u));
                                        c.budget -= 7;
                                        li(c, a1, 1u); VCALL(0x001B01ECu);
                                        c.budget -= 1;
                                    }
                                    li(c, v0, reg(c, s0) << 2);
                                    li(c, v0, reg(c, s1) + reg(c, v0));
                                    li(c, a0, ld32(reg(c, v0) + 4u));
                                    li(c, t9, ld32(reg(c, a0) + 276u));
                                    li(c, t9, ld32(reg(c, t9) + 164u));
                                    c.budget -= 7;
                                    c.r[a1].d[0] = c.r[s4].d[0]; VCALL(0x001B020Cu);
                                    c.budget -= 1;
                                }
                                li(c, v0, ld32(reg(c, s1) + 64u));
                                li(c, s3, reg(c, s3) + 1u);
                                c.r[v0].d[0] = c.r[s3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                                c.budget -= 5;
                                again = c.r[v0].d[0] != 0ull; li(c, s6, reg(c, s6) + 32u);
                                if (again) { YIELD_AT(0x001B01A8u); }
                            } while (again); }
                            c.budget -= 1;
                        }
                    }
                    c.r[v0].d[0] = ld16(reg(c, s5) + camara_de_escena::cantidad_tipo_1);
                    li(c, s2, reg(c, s2) + 1u);
                    c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    again = c.r[v0].d[0] != 0ull; li(c, s7, reg(c, s7) + 28u);
                    if (again) { YIELD_AT(0x001B0180u); }
                } while (again); }
                c.budget -= 1;
            }
        }
        li(c, a0, ld32(reg(c, s5) + camara_de_escena::elenco));
        c.budget -= 3;
        c.r[a1].d[0] = c.r[s8].d[0]; CALL(fn::init_scene_cast_actors_001B7A40, 0x001B024Cu);
        li(c, a0, ld32(reg(c, s5) + camara_de_escena::elenco));
        li(c, a1, reg(c, s5) + camara_de_escena::paso_tiempo);
        c.budget -= 4;
        c.r[a2].d[0] = 0ull; CALL(fn::scene_cast_update_animation_entries_001B7E60, 0x001B025Cu);
    }
    c.r[v1].d[0] = ld8(reg(c, s5) + camara_de_escena::bandera_efecto);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, s5) + camara_de_escena::efecto));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v0, ld32(reg(c, s5) + camara_de_escena::rig_camara));
            li(c, v0, ld32(reg(c, v0) + 64u));
            c.f[0] = ld32(reg(c, v0) + 4u);
            st32(reg(c, v1) + 216u, 0u);
            st32(reg(c, v1) + 220u, c.f[0]);
            li(c, v0, ld32(reg(c, s5) + camara_de_escena::efecto));
            li(c, a0, ld32(reg(c, v0) + 148u));
            c.budget -= 9;
            { const bool t = c.r[a0].d[0] == 0ull; li(c, a1, ld32(reg(c, s5) + camara_de_escena::camara_vista));
                if (!t) {
                    c.budget -= 2;
                    CALL(fn::draw_map_001F37F0, 0x001B02A0u);
                }
            }
            li(c, a1, ld32(reg(c, s5) + camara_de_escena::argumento_efecto));
            li(c, a0, ld32(reg(c, s5) + camara_de_escena::efecto));
            c.budget -= 4;
            c.r[a2].d[0] = c.r[a1].d[0]; CALL(fn::effect_set_add_to_scene_001F4140, 0x001B02B0u);
            li(c, a0, ld32(reg(c, s5) + camara_de_escena::efecto));
            c.r[a2].d[0] = c.r[s8].d[0];
            c.budget -= 4;
            li(c, a1, reg(c, s5) + camara_de_escena::paso_tiempo); CALL(fn::effect_advance_time_and_update_nodes_001F22E0, 0x001B02C0u);
            li(c, a1, ld32(reg(c, s5) + camara_de_escena::rig_camara));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                ld128(align16(reg(c, a1) + 16u), c.r[v1]);
                c.r[a0].sd[0] = sx(f32(1.0f));
                ld128(align16(reg(c, a1) + 32u), c.r[v0]);
                li(c, a2, sp0 + 160u);
                st32(sp0 + 160u, 0u);
                st32(sp0 + 164u, 0u);
                st32(sp0 + 168u, 0u);
                st32(sp0 + 172u, reg(c, a0));
                st32(sp0 + 188u, reg(c, a0));
                st32(sp0 + 176u, 0u);
                st32(sp0 + 180u, 0u);
                st32(sp0 + 184u, 0u);
                st128(align16(sp0 + 160u), c.r[v0]);
                st128(align16(sp0 + 176u), c.r[v1]);
                li(c, a0, ld32(reg(c, s5) + camara_de_escena::efecto));
                c.budget -= 17;
                li(c, a1, sp0 + 176u); CALL(fn::effect_cull_child_stage_for_view_001F1DE0, 0x001B0310u);
            }
        }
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
    RETURN_FRAME(224);
}

// ---- bloque 90 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_001B0DF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 14F130, 1521C0, 1588C0, 1AF5B0, 1B3A10, 1B5000, 1B5FD0, 1B64E0, 1B65B0, 1B6680, 1B7E60, 1CF790, 1CFAE0, 1CFBA0, 1D8740, 1D88C0, 1F1DE0, 1F22E0, 318610, 323B10; 35 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool update_scene_camera_actors_and_effects_001B0DF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
L_001B0DF0:;
    li(c, sp, reg(c, sp) - 592u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(sp0 + 588u, c.f[12]);
    c.r[v0].d[0] = ld8(reg(c, a0) + 188u);
    c.budget -= 16;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = 0ull;
        if (t) {
            st8(reg(c, s4) + 188u, u8(0u));
            c.r[v0].sd[0] = sx(0x00510000u);
            st32(reg(c, v0) + 5808u, 0u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.r[v0].sd[0] = sx(0x00510000u);
            st32(sp0 + 588u, 0u);
            st32(reg(c, v0) + 5812u, reg(c, v1));
            c.r[v0].sd[0] = sx(0x00510000u);
            st32(reg(c, v0) + 5816u, 0u);
            c.r[v0].sd[0] = sx(0x00510000u);
            st32(reg(c, v0) + 5820u, 0u);
            c.r[v0].sd[0] = sx(0x00510000u);
            st32(reg(c, v0) + 5832u, 0u);
            c.r[v0].sd[0] = sx(0x00510000u);
            st32(reg(c, v0) + 5828u, 0u);
            c.r[v0].sd[0] = sx(0x00510000u);
            st8(reg(c, v0) + 5824u, u8(0u));
            c.r[v0].sd[0] = sx(0x00510000u);
            li(c, v0, reg(c, v0) + 5880u);
            st32(reg(c, v0) + 20u, reg(c, v1));
            st32(reg(c, v0) + 16u, 0u);
            st32(reg(c, v0) + 24u, 0u);
            st32(reg(c, v0) + 28u, 0u);
            st32(reg(c, v0) + 40u, 0u);
            st32(reg(c, v0) + 36u, 0u);
            c.budget -= 27;
            st8(reg(c, v0) + 32u, u8(0u));
            YIELD_AT(0x001B0E30u);
        }
    }
L_001B0E30:;
    c.r[a0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
    li(c, a1, sp0 + 588u); CALL(fn::scene_advance_timer_fire_key_events_001B3A10, 0x001B0E3Cu);
L_001B0E3C:;
    st32(sp0 + 588u, c.f[0]);
    li(c, a0, ld32(reg(c, s4) + escena_combate::controlador_camara_80));
    c.budget -= 4;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B0EE0; } }
    c.budget -= 2;
    li(c, a1, sp0 + 588u); CALL(fn::camera_rig_advance_animation_001588C0, 0x001B0E54u);
L_001B0E54:;
    st32(sp0 + 588u, c.f[0]);
    li(c, v1, ld32(reg(c, s4) + escena_combate::controlador_camara_80));
    li(c, v0, ld32(reg(c, v1) + controlador_camara::animacion));
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1650; } }
    c.f[0] = ld32(reg(c, v0) + 4u);
    c.f[1] = ld32(reg(c, v1) + controlador_camara::tiempo);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 5;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001B1650; } }
    c.r[v0].d[0] = 0ull;
    c.budget -= 1;
L_001B0E80:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, s3, reg(c, s3) + 1u);
        c.budget -= 1;
    }
    li(c, v0, ld32(reg(c, s4) + escena_combate::efecto_escenario));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, s4) + escena_combate::controlador_camara_80));
        c.r[a0].sd[0] = sx(f32(1.0f));
        ld128(align16(reg(c, v1) + 16u), c.r[v1]);
        li(c, a1, sp0 + 352u);
        ld128(align16(reg(c, v0) + controlador_camara::objetivo), c.r[v0]);
        st32(sp0 + 336u, 0u);
        st32(sp0 + 340u, 0u);
        st32(sp0 + 344u, 0u);
        st32(sp0 + 348u, reg(c, a0));
        st32(sp0 + 364u, reg(c, a0));
        st32(sp0 + 352u, 0u);
        st32(sp0 + 356u, 0u);
        st32(sp0 + 360u, 0u);
        st128(align16(sp0 + 336u), c.r[v0]);
        st128(align16(sp0 + 352u), c.r[v1]);
        li(c, a0, ld32(reg(c, s4) + escena_combate::efecto_escenario));
        c.budget -= 18;
        li(c, a2, sp0 + 336u); CALL(fn::effect_cull_child_stage_for_view_001F1DE0, 0x001B0EE0u);
    }
L_001B0EE0:;
    c.r[v0].d[0] = ld16(reg(c, s4) + escena_combate::cantidad_entradas_tipo_1);
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = 0ull;  if (t) { goto L_001B1658; } }
    c.r[v0].d[0] = ld16(reg(c, s4) + 132u);
    c.budget -= 1;
L_001B0EF4:;
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = 0ull;  if (t) { goto L_001B1688; } }
    c.r[v0].d[0] = ld16(reg(c, s4) + 134u);
    c.budget -= 1;
L_001B0F04:;
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = 0ull;  if (t) { goto L_001B105C; } }
    c.r[s6].d[0] = 0ull;
    li(c, s8, sp0 + 532u);
    c.budget -= 2;
L_001B0F18:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_modelos));
    c.f[12] = ld32(sp0 + 588u);
    li(c, s1, reg(c, v0) + reg(c, s6));
    li(c, a0, ld32(reg(c, s1) + 20u));
    c.budget -= 6;
    c.r[a1].d[0] = 0ull; CALL(fn::model_instance_update_motion_matrices_0014F130, 0x001B0F30u);
L_001B0F30:;
    li(c, a0, ld32(reg(c, s1) + 8u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_001B16B8; } }
    c.budget -= 2;
    li(c, a1, sp0 + 588u); CALL(fn::motion_advance_time_with_end_check_001CFBA0, 0x001B0F44u);
L_001B0F44:;
    li(c, a1, ld32(reg(c, s1) + 20u));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s1) + 8u)); CALL(fn::apply_channel_001CF790, 0x001B0F50u);
L_001B0F50:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_001B16B8; } }
L_001B0F58:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_modelos));
    li(c, v0, reg(c, v0) + reg(c, s6));
    li(c, a0, ld32(reg(c, v0) + 8u));
    c.budget -= 5;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B0F7C; } }
    c.budget -= 2;
    CALL(fn::fade_done_001CFAE0, 0x001B0F74u);
L_001B0F74:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_001B0F84; } }
L_001B0F7C:;
    li(c, v0, 1u);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 2;
L_001B0F84:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1048; } }
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_modelos));
    li(c, v1, reg(c, v0) + reg(c, s6));
    c.r[v0].d[0] = ld16(reg(c, v1) + 12u);
    c.r[v0].d[0] = c.r[v0].d[0] & 16ull;
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1048; } }
    li(c, v0, ld32(reg(c, s4) + 112u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1048; } }
    li(c, v0, ld32(reg(c, v1) + 20u));
    c.r[s5].d[0] = 0ull;
    c.r[a0].d[0] = ld16(reg(c, v1) + 26u);
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = c.r[s4].d[0];
    li(c, v0, ld32(reg(c, v0) + 868u));
    li(c, v1, reg(c, a0) << 4);
    li(c, v1, reg(c, v1) + reg(c, a0));
    li(c, v1, reg(c, v1) << 4);
    li(c, s7, reg(c, v0) + reg(c, v1));
    c.budget -= 10;
L_001B0FD8:;
    c.r[at].d[0] = c.r[s2].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B16C8; } }
    c.budget -= 2;
    { const bool t = c.r[s5].d[0] != 0ull;  if (t) { goto L_001B16C8; } }
    li(c, a0, ld32(reg(c, s1) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B1038; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32304u); VCALL(0x001B1008u);
L_001B1008:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1038; } }
    li(c, a0, ld32(reg(c, s1) + 112u));
    c.r[a2].d[0] = c.r[s7].d[0];
    c.r[a1].d[0] = ld16(reg(c, gp) - 32304u);
    li(c, a3, ld32(reg(c, s4) + 56u));
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B1030u);
L_001B1030:;
    c.r[s5].d[0] = c.r[v0].d[0];
    c.budget -= 2;
L_001B1038:;
    li(c, s1, reg(c, s1) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s2, reg(c, s2) + 1u);  if (t) { YIELD_AT(0x001B0FD8u); goto L_001B0FD8; } }
L_001B1048:;
    c.r[v0].d[0] = ld16(reg(c, s4) + 134u);
    li(c, s0, reg(c, s0) + 1u);
    c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s6, reg(c, s6) + 28u);  if (t) { YIELD_AT(0x001B0F18u); goto L_001B0F18; } }
L_001B105C:;
    c.r[v0].d[0] = ld16(reg(c, s4) + 136u);
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = 0ull;  if (t) { goto L_001B17F4; } }
    c.r[v0].d[0] = ld16(reg(c, s4) + 140u);
    c.budget -= 1;
L_001B1070:;
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = 0ull;  if (t) { goto L_001B1834; } }
    c.r[v0].d[0] = ld16(reg(c, s4) + 138u);
    c.budget -= 1;
L_001B1080:;
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = 0ull;  if (t) { goto L_001B1874; } }
    li(c, a0, ld32(reg(c, s4) + escena_combate::reparto_activo));
    c.budget -= 1;
L_001B1090:;
    c.budget -= 2;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B10AC; } }
    li(c, a2, ld32(reg(c, s4) + 56u));
    c.budget -= 3;
    li(c, a1, sp0 + 588u); CALL(fn::scene_cast_update_animation_entries_001B7E60, 0x001B10A4u);
L_001B10A4:;
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    li(c, s3, reg(c, s3) + reg(c, v0));
    c.budget -= 2;
L_001B10AC:;
    c.r[v0].d[0] = ld8(reg(c, s4) + 189u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, ld32(reg(c, s4) + escena_combate::efecto_escenario));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            if (c.r[s3].d[0] != 0ull) {
                li(c, a2, ld32(reg(c, s4) + 56u));
                c.budget -= 3;
                li(c, a1, sp0 + 588u); CALL(fn::effect_advance_time_and_update_nodes_001F22E0, 0x001B10D8u);
            }
        }
    }
L_001B10D8:;
    c.r[v0].d[0] = ld16(reg(c, s4) + escena_combate::cantidad_animaciones);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s7].d[0] = 0ull;  if (t) { goto L_001B15C4; } }
    c.r[s6].d[0] = 0ull;
    li(c, s8, sp0 + 480u);
    c.budget -= 2;
L_001B10F0:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
    li(c, s0, reg(c, v0) + reg(c, s6));
    li(c, a0, ld32(reg(c, s0) + 8u));
    c.budget -= 5;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a1, sp0 + 588u); CALL(fn::motion_advance_time_with_end_check_001CFBA0, 0x001B110Cu);
    }
L_001B110C:;
    for (;;) {
        li(c, a0, ld32(reg(c, s0) + 20u));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.f[12] = ld32(sp0 + 588u);
            c.budget -= 3;
            c.r[a1].d[0] = 0ull; CALL(fn::motion_advance_half_step_clear_tracks_001521C0, 0x001B1124u);
        }
L_001B1124:;
        for (;;) {
            li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
            li(c, v0, reg(c, v0) + reg(c, s6));
            li(c, a0, ld32(reg(c, v0) + 8u));
            c.budget -= 5;
            { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B1148; } }
            c.budget -= 2;
            CALL(fn::fade_done_001CFAE0, 0x001B1140u);
L_001B1140:;
            c.budget -= 2;
            { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[v0].d[0] & 255ull;  if (t) { goto L_001B1150; } }
L_001B1148:;
            li(c, v0, 1u);
            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
            c.budget -= 2;
L_001B1150:;
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1ED4; } }
            li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
            li(c, a1, reg(c, v0) + reg(c, s6));
            c.r[v0].d[0] = ld16(reg(c, a1) + 12u);
            c.r[v0].d[0] = c.r[v0].d[0] & 32768ull;
            c.budget -= 6;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001B15B0; } }
            li(c, a0, sp0 + 432u);
            c.budget -= 3;
            li(c, a2, 1u); CALL(fn::object_select_entry_and_build_matrix_001B6680, 0x001B117Cu);
L_001B117C:;
            for (;;) {
                li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
                li(c, a1, reg(c, v0) + reg(c, s6));
                c.r[a0].d[0] = ld16(reg(c, a1) + 28u);
                c.r[at].d[0] = c.r[a0].d[0] < u64(14ll) ? 1ull : 0ull;
                c.budget -= 6;
                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B15B0; } }
                c.r[v1].sd[0] = sx(0x00460000u);
                li(c, v0, reg(c, a0) << 2);
                li(c, v1, reg(c, v1) + 25168u);
                li(c, v0, reg(c, v0) + reg(c, v1));
                li(c, v0, ld32(reg(c, v0)));
                c.budget -= 7;
                { const std::uint32_t tt = reg(c, v0); c.pc = tt; switch (tt) { case 0x001B0DF0u: goto L_001B0DF0; case 0x001B0E30u: goto L_001B0E30; case 0x001B0E3Cu: goto L_001B0E3C; case 0x001B0E54u: goto L_001B0E54; case 0x001B0E80u: goto L_001B0E80; case 0x001B0EE0u: goto L_001B0EE0; case 0x001B0EF4u: goto L_001B0EF4; case 0x001B0F04u: goto L_001B0F04; case 0x001B0F18u: goto L_001B0F18; case 0x001B0F30u: goto L_001B0F30; case 0x001B0F44u: goto L_001B0F44; case 0x001B0F50u: goto L_001B0F50; case 0x001B0F58u: goto L_001B0F58; case 0x001B0F74u: goto L_001B0F74; case 0x001B0FD8u: goto L_001B0FD8; case 0x001B1008u: goto L_001B1008; case 0x001B1030u: goto L_001B1030; case 0x001B1048u: goto L_001B1048; case 0x001B1070u: goto L_001B1070; case 0x001B1080u: goto L_001B1080; case 0x001B1090u: goto L_001B1090; case 0x001B10A4u: goto L_001B10A4; case 0x001B10D8u: goto L_001B10D8; case 0x001B10F0u: goto L_001B10F0; case 0x001B110Cu: goto L_001B110C; case 0x001B1124u: goto L_001B1124; case 0x001B1140u: goto L_001B1140; case 0x001B117Cu: goto L_001B117C; case 0x001B11B0u: goto L_001B11B0; case 0x001B11BCu: goto L_001B11BC; case 0x001B11ECu: goto L_001B11EC; case 0x001B1214u: goto L_001B1214; case 0x001B1228u: goto L_001B1228; case 0x001B1240u: goto L_001B1240; case 0x001B1270u: goto L_001B1270; case 0x001B1298u: goto L_001B1298; case 0x001B12B0u: goto L_001B12B0; case 0x001B12BCu: goto L_001B12BC; case 0x001B12ECu: goto L_001B12EC; case 0x001B1314u: goto L_001B1314; case 0x001B1328u: goto L_001B1328; case 0x001B1334u: goto L_001B1334; case 0x001B1364u: goto L_001B1364; case 0x001B138Cu: goto L_001B138C; case 0x001B13A0u: goto L_001B13A0; case 0x001B13ACu: goto L_001B13AC; case 0x001B13DCu: goto L_001B13DC; case 0x001B1404u: goto L_001B1404; case 0x001B1418u: goto L_001B1418; case 0x001B1430u: goto L_001B1430; case 0x001B1460u: goto L_001B1460; case 0x001B1488u: goto L_001B1488; case 0x001B14A0u: goto L_001B14A0; case 0x001B14C0u: goto L_001B14C0; case 0x001B14F0u: goto L_001B14F0; case 0x001B1518u: goto L_001B1518; case 0x001B1530u: goto L_001B1530; case 0x001B1544u: goto L_001B1544; case 0x001B1574u: goto L_001B1574; case 0x001B159Cu: goto L_001B159C; case 0x001B15B0u: goto L_001B15B0; case 0x001B15D0u: goto L_001B15D0; case 0x001B165Cu: goto L_001B165C; case 0x001B166Cu: goto L_001B166C; case 0x001B168Cu: goto L_001B168C; case 0x001B169Cu: goto L_001B169C; case 0x001B16E0u: goto L_001B16E0; case 0x001B1770u: goto L_001B1770; case 0x001B1788u: goto L_001B1788; case 0x001B17A0u: goto L_001B17A0; case 0x001B17F8u: goto L_001B17F8; case 0x001B1808u: goto L_001B1808; case 0x001B1838u: goto L_001B1838; case 0x001B1848u: goto L_001B1848; case 0x001B1878u: goto L_001B1878; case 0x001B1888u: goto L_001B1888; case 0x001B18B8u: goto L_001B18B8; case 0x001B1924u: goto L_001B1924; case 0x001B19ACu: goto L_001B19AC; case 0x001B19C4u: goto L_001B19C4; case 0x001B19CCu: goto L_001B19CC; case 0x001B1A98u: goto L_001B1A98; case 0x001B1AE0u: goto L_001B1AE0; case 0x001B1B2Cu: goto L_001B1B2C; case 0x001B1B78u: goto L_001B1B78; case 0x001B1BC4u: goto L_001B1BC4; case 0x001B1BE0u: goto L_001B1BE0; case 0x001B1C4Cu: goto L_001B1C4C; case 0x001B1C68u: goto L_001B1C68; case 0x001B1CF4u: goto L_001B1CF4; case 0x001B1D38u: goto L_001B1D38; case 0x001B1D58u: goto L_001B1D58; case 0x001B1D70u: goto L_001B1D70; case 0x001B1E54u: goto L_001B1E54; case 0x001B1E78u: goto L_001B1E78; case 0x001B1ECCu: goto L_001B1ECC; case 0x001B1F20u: goto L_001B1F20; default: break; } return tail(c, tt, depth); }
                break;
            }
            break;
        }
        break;
    }
L_001B11B0:;
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
L_001B11BC:;
    c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B18A4; } }
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { goto L_001B18A4; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B1218; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32296u); VCALL(0x001B11ECu);
L_001B11EC:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1218; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.r[a2].d[0] = 0ull;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32296u);
    li(c, a3, ld32(reg(c, s4) + 56u));
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B1214u);
L_001B1214:;
    c.r[s2].d[0] = c.r[v0].d[0];
    c.budget -= 1;
L_001B1218:;
    li(c, s0, reg(c, s0) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 1u);  if (t) { YIELD_AT(0x001B11BCu); goto L_001B11BC; } }
L_001B1228:;
    c.r[v0].d[0] = ld16(reg(c, a1) + 12u);
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.r[v0].d[0] = c.r[v0].d[0] | 32768ull;
    st16(reg(c, a1) + 12u, u16(reg(c, v0)));
    c.budget -= 6;
L_001B1240:;
    c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B1AA0; } }
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { goto L_001B1AA0; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B12A0; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32292u); VCALL(0x001B1270u);
L_001B1270:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B12A0; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.r[a2].d[0] = 0ull;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32292u);
    li(c, a3, ld32(reg(c, s4) + 56u));
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B1298u);
L_001B1298:;
    c.r[s2].d[0] = c.r[v0].d[0];
    c.budget -= 2;
L_001B12A0:;
    li(c, s0, reg(c, s0) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 1u);  if (t) { YIELD_AT(0x001B1240u); goto L_001B1240; } }
L_001B12B0:;
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
L_001B12BC:;
    c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B1AE8; } }
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { goto L_001B1AE8; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B1318; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32288u); VCALL(0x001B12ECu);
L_001B12EC:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1318; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.r[a2].d[0] = 0ull;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32288u);
    li(c, a3, ld32(reg(c, s4) + 56u));
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B1314u);
L_001B1314:;
    c.r[s2].d[0] = c.r[v0].d[0];
    c.budget -= 1;
L_001B1318:;
    li(c, s0, reg(c, s0) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 1u);  if (t) { YIELD_AT(0x001B12BCu); goto L_001B12BC; } }
L_001B1328:;
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
L_001B1334:;
    c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B1B34; } }
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { goto L_001B1B34; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B1390; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32284u); VCALL(0x001B1364u);
L_001B1364:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1390; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.r[a2].d[0] = 0ull;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32284u);
    li(c, a3, ld32(reg(c, s4) + 56u));
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B138Cu);
L_001B138C:;
    c.r[s2].d[0] = c.r[v0].d[0];
    c.budget -= 1;
L_001B1390:;
    li(c, s0, reg(c, s0) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 1u);  if (t) { YIELD_AT(0x001B1334u); goto L_001B1334; } }
L_001B13A0:;
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
L_001B13AC:;
    c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B1B80; } }
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { goto L_001B1B80; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B1408; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32280u); VCALL(0x001B13DCu);
L_001B13DC:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1408; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.r[a2].d[0] = 0ull;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32280u);
    li(c, a3, ld32(reg(c, s4) + 56u));
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B1404u);
L_001B1404:;
    c.r[s2].d[0] = c.r[v0].d[0];
    c.budget -= 1;
L_001B1408:;
    li(c, s0, reg(c, s0) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 1u);  if (t) { YIELD_AT(0x001B13ACu); goto L_001B13AC; } }
L_001B1418:;
    li(c, v0, ld32(reg(c, a1) + 24u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001B15B0; } }
    c.r[s2].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
L_001B1430:;
    c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B1BCC; } }
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { goto L_001B1BCC; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B1490; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32276u); VCALL(0x001B1460u);
L_001B1460:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1490; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.r[a2].d[0] = 0ull;
    c.r[a1].d[0] = ld16(reg(c, gp) - 32276u);
    li(c, a3, ld32(reg(c, s4) + 56u));
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B1488u);
L_001B1488:;
    c.r[s2].d[0] = c.r[v0].d[0];
    c.budget -= 2;
L_001B1490:;
    li(c, s0, reg(c, s0) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 1u);  if (t) { YIELD_AT(0x001B1430u); goto L_001B1430; } }
L_001B14A0:;
    li(c, v0, ld32(reg(c, a1) + 24u));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001B15B0; } }
    li(c, v0, reg(c, a0) + 27u);
    c.r[s2].d[0] = 0ull;
    c.r[s5].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 5;
L_001B14C0:;
    c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B1E10; } }
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { goto L_001B1E10; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B1520; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s5].d[0]; VCALL(0x001B14F0u);
L_001B14F0:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B1520; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.r[a1].d[0] = c.r[s5].d[0];
    li(c, a3, ld32(reg(c, s4) + 56u));
    c.r[a2].d[0] = 0ull;
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B1518u);
L_001B1518:;
    c.r[s2].d[0] = c.r[v0].d[0];
    c.budget -= 2;
L_001B1520:;
    li(c, s0, reg(c, s0) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 1u);  if (t) { YIELD_AT(0x001B14C0u); goto L_001B14C0; } }
L_001B1530:;
    li(c, v0, reg(c, a0) + 236u);
    c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[s5].d[0] = 0ull;
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s4].d[0];
    c.budget -= 5;
L_001B1544:;
    c.r[at].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001B1E88; } }
    c.budget -= 2;
    { const bool t = c.r[s5].d[0] != 0ull;  if (t) { goto L_001B1E88; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001B15A0; } }
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 140u));
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s2].d[0]; VCALL(0x001B1574u);
L_001B1574:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B15A0; } }
    li(c, a0, ld32(reg(c, s0) + 112u));
    c.r[a1].d[0] = c.r[s2].d[0];
    li(c, a3, ld32(reg(c, s4) + 56u));
    c.r[a2].d[0] = 0ull;
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, t9, ld32(reg(c, t9) + 128u));
    c.budget -= 8;
    c.r[t0].d[0] = 0ull; VCALL(0x001B159Cu);
L_001B159C:;
    c.r[s5].d[0] = c.r[v0].d[0];
    c.budget -= 1;
L_001B15A0:;
    li(c, s0, reg(c, s0) + 4u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 1u);  if (t) { YIELD_AT(0x001B1544u); goto L_001B1544; } }
L_001B15B0:;
    c.r[v0].d[0] = ld16(reg(c, s4) + escena_combate::cantidad_animaciones);
    li(c, s7, reg(c, s7) + 1u);
    c.r[v0].d[0] = c.r[s7].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s6, reg(c, s6) + 32u);  if (t) { YIELD_AT(0x001B10F0u); goto L_001B10F0; } }
L_001B15C4:;
    c.r[a0].d[0] = c.r[s4].d[0];
    c.budget -= 3;
    li(c, a1, sp0 + 588u); CALL(fn::scene_apply_timed_entries_to_slots_001B5000, 0x001B15D0u);
L_001B15D0:;
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s3, reg(c, s3) + 1u);
        c.budget -= 1;
    }
    c.budget -= 2;
    c.r[v0].d[0] = 0ull < c.r[s3].d[0] ? 1ull : 0ull;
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
    RETURN_FRAME(592);
L_001B1650:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 1ull;  if (t) { YIELD_AT(0x001B0E80u); goto L_001B0E80; } }
L_001B1658:;
    c.r[s0].d[0] = 0ull;
    c.budget -= 1;
L_001B165C:;
    li(c, v0, ld32(reg(c, s4) + 104u));
    li(c, a1, sp0 + 588u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + reg(c, s0)); CALL(fn::object_dispatch_on_kind_and_copy_001D88C0, 0x001B166Cu);
L_001B166C:;
    c.r[v0].d[0] = ld16(reg(c, s4) + escena_combate::cantidad_entradas_tipo_1);
    li(c, s1, reg(c, s1) + 1u);
    c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 28u);  if (t) { YIELD_AT(0x001B165Cu); goto L_001B165C; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + 132u);  if (t) { YIELD_AT(0x001B0EF4u); goto L_001B0EF4; } }
L_001B1688:;
    c.r[s1].d[0] = 0ull;
    c.budget -= 1;
L_001B168C:;
    li(c, v0, ld32(reg(c, s4) + 108u));
    li(c, a1, sp0 + 588u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + reg(c, s1)); CALL(fn::object_dispatch_on_kind_and_copy_001D88C0, 0x001B169Cu);
L_001B169C:;
    c.r[v0].d[0] = ld16(reg(c, s4) + 132u);
    li(c, s0, reg(c, s0) + 1u);
    c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 28u);  if (t) { YIELD_AT(0x001B168Cu); goto L_001B168C; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + 134u);  if (t) { YIELD_AT(0x001B0F04u); goto L_001B0F04; } }
L_001B16B8:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] != 0ull;  if (t) { YIELD_AT(0x001B0F58u); goto L_001B0F58; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, s3, reg(c, s3) + 1u);  if (t) { YIELD_AT(0x001B0F58u); goto L_001B0F58; } }
L_001B16C8:;
    c.budget -= 2;
    { const bool t = c.r[s5].d[0] == 0ull;  if (t) { goto L_001B17A0; } }
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_modelos));
    li(c, v0, reg(c, v0) + reg(c, s6));
    c.budget -= 4;
    c.r[a0].d[0] = ld16(reg(c, v0) + 24u); CALL(fn::map_variant_character_id_to_base_001D8740, 0x001B16E0u);
L_001B16E0:;
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[a0].sd[0] = sx(f32(1.0f));
    li(c, v1, reg(c, v0) << 4);
    st32(sp0 + 528u, 0u);
    li(c, v0, sp0 + 536u);
    st32(reg(c, s8), 0u);
    st32(reg(c, v0), 0u);
    c.f[0] = ld32(reg(c, gp) - 32300u);
    c.r[v0].sd[0] = sx(0x00470000u);
    st32(sp0 + 496u, 0u);
    li(c, v0, reg(c, v0) - 16944u);
    li(c, a1, 3u);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a2, sp0 + 528u);
    ld128(align16(reg(c, v0)), c.r[a3]);
    c.r[v1].sd[0] = sx(f32(4.0f));
    st32(sp0 + 512u, reg(c, v1));
    li(c, v0, sp0 + 524u);
    st128(align16(sp0 + 528u), c.r[a3]);
    st32(reg(c, v0), reg(c, a0));
    li(c, v0, sp0 + 508u);
    st32(reg(c, v0), reg(c, a0));
    li(c, v0, sp0 + 516u);
    st32(reg(c, v0), reg(c, v1));
    li(c, v0, sp0 + 520u);
    st32(reg(c, v0), reg(c, v1));
    li(c, v0, sp0 + 500u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 540u);
    st32(reg(c, v0), c.f[0]);
    li(c, v0, sp0 + 504u);
    st32(reg(c, v0), 0u);
    li(c, t9, ld32(reg(c, s5) + 144u));
    li(c, t9, ld32(reg(c, t9) + 88u));
    c.budget -= 36;
    c.r[a0].d[0] = c.r[s5].d[0]; VCALL(0x001B1770u);
L_001B1770:;
    li(c, t9, ld32(reg(c, s5) + 144u));
    c.r[a0].d[0] = c.r[s5].d[0];
    li(c, a1, 5u);
    li(c, t9, ld32(reg(c, t9) + 88u));
    c.budget -= 6;
    li(c, a2, sp0 + 512u); VCALL(0x001B1788u);
L_001B1788:;
    li(c, t9, ld32(reg(c, s5) + 144u));
    c.r[a0].d[0] = c.r[s5].d[0];
    li(c, a1, 7u);
    li(c, t9, ld32(reg(c, t9) + 88u));
    c.budget -= 6;
    li(c, a2, sp0 + 496u); VCALL(0x001B17A0u);
L_001B17A0:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_modelos));
    li(c, v1, reg(c, v0) + reg(c, s6));
    c.r[v0].d[0] = ld16(reg(c, v1) + 26u);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, v1) + 26u, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_modelos));
    li(c, v0, reg(c, v0) + reg(c, s6));
    c.r[v1].d[0] = ld16(reg(c, v0) + 26u);
    li(c, a0, reg(c, v0) + 26u);
    li(c, v0, ld32(reg(c, v0) + 4u));
    c.budget -= 12;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = ld16(reg(c, v0) + 56u);
    } else {
        c.r[v0].d[0] = 0ull;
        c.budget -= 1;
    }
    c.r[v0].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { YIELD_AT(0x001B1048u); goto L_001B1048; } }
    li(c, v0, 1u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st16(reg(c, a0), u16(reg(c, v0)));  if (t) { YIELD_AT(0x001B1048u); goto L_001B1048; } }
L_001B17F4:;
    c.r[s1].d[0] = 0ull;
    c.budget -= 1;
L_001B17F8:;
    li(c, v0, ld32(reg(c, s4) + 160u));
    li(c, a1, sp0 + 588u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + reg(c, s1)); CALL(fn::object_call_chain_and_copy_64_bytes_001B65B0, 0x001B1808u);
L_001B1808:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, s3, reg(c, s3) + 1u);
        c.budget -= 2;
    }
    c.r[v0].d[0] = ld16(reg(c, s4) + 136u);
    li(c, s0, reg(c, s0) + 1u);
    c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 36u);  if (t) { YIELD_AT(0x001B17F8u); goto L_001B17F8; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + 140u);  if (t) { YIELD_AT(0x001B1070u); goto L_001B1070; } }
L_001B1834:;
    c.r[s1].d[0] = 0ull;
    c.budget -= 1;
L_001B1838:;
    li(c, v0, ld32(reg(c, s4) + 168u));
    li(c, a1, sp0 + 588u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + reg(c, s1)); CALL(fn::scene_advance_motion_update_matrix_001B64E0, 0x001B1848u);
L_001B1848:;
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        li(c, s3, reg(c, s3) + 1u);
        c.budget -= 2;
    }
    c.r[v0].d[0] = ld16(reg(c, s4) + 140u);
    li(c, s0, reg(c, s0) + 1u);
    c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 36u);  if (t) { YIELD_AT(0x001B1838u); goto L_001B1838; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s4) + 138u);  if (t) { YIELD_AT(0x001B1080u); goto L_001B1080; } }
L_001B1874:;
    c.r[s1].d[0] = 0ull;
    c.budget -= 1;
L_001B1878:;
    li(c, v0, ld32(reg(c, s4) + 164u));
    li(c, a1, sp0 + 588u);
    c.budget -= 4;
    li(c, a0, reg(c, v0) + reg(c, s1)); CALL(fn::object_call_chain_variant_b_001B5FD0, 0x001B1888u);
L_001B1888:;
    c.r[v0].d[0] = ld16(reg(c, s4) + 138u);
    li(c, s0, reg(c, s0) + 1u);
    c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 40u);  if (t) { YIELD_AT(0x001B1878u); goto L_001B1878; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, ld32(reg(c, s4) + escena_combate::reparto_activo));  if (t) { YIELD_AT(0x001B1090u); goto L_001B1090; } }
L_001B18A4:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    c.r[v0].sd[0] = sx(f32(12.0f));
    c.budget -= 3;
    st32(sp0 + 584u, reg(c, v0)); CALL(fn::random_next_mt19937_001AF5B0, 0x001B18B8u);
L_001B18B8:;
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[4] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[4] = fp::cvt_s_w(c.f[0]);
        c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[4]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v0);
    c.f[3] = ld32(reg(c, s8));
    c.f[4] = fp::ee::div(c.fcr31, c.f[4], c.f[0]);
    c.r[v0].sd[0] = sx(f32(12.0f));
    c.f[2] = reg(c, v0);
    c.f[0] = 0u;
    c.r[v0].sd[0] = sx(f32(-6.0f));
    c.f[1] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    c.budget -= 15;
    st32(reg(c, s8), c.f[0]); CALL(fn::random_next_mt19937_001AF5B0, 0x001B1924u);
L_001B1924:;
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[4] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[4] = fp::cvt_s_w(c.f[0]);
        c.f[4] = fp::ee::add(c.fcr31, c.f[4], c.f[4]);
        c.budget -= 7;
    }
    li(c, v0, sp0 + 488u);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.f[3] = ld32(reg(c, v0));
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v0);
    c.f[4] = fp::ee::div(c.fcr31, c.f[4], c.f[0]);
    c.r[v0].sd[0] = sx(f32(12.0f));
    c.f[2] = reg(c, v0);
    c.f[0] = 0u;
    c.r[v0].sd[0] = sx(f32(-6.0f));
    c.f[1] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    li(c, v0, sp0 + 488u);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[3], c.f[0]);
    st32(reg(c, v0), c.f[0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 100u));
    c.budget -= 22;
    li(c, a1, sp0 + 432u); VCALL(0x001B19ACu);
L_001B19AC:;
    li(c, t9, ld32(reg(c, s2) + 144u));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, a1, 5u);
    li(c, t9, ld32(reg(c, t9) + 88u));
    c.budget -= 6;
    li(c, a2, sp0 + 584u); VCALL(0x001B19C4u);
L_001B19C4:;
    c.budget -= 2;
    CALL(fn::random_next_mt19937_001AF5B0, 0x001B19CCu);
L_001B19CC:;
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[7] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[7] = fp::cvt_s_w(c.f[0]);
        c.f[7] = fp::ee::add(c.fcr31, c.f[7], c.f[7]);
        c.budget -= 7;
    }
    c.r[v0].sd[0] = sx(0x4F800000u);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.f[6] = reg(c, v0);
    li(c, a1, 3u);
    c.f[3] = 0u;
    c.r[v0].sd[0] = sx(0x3F190000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.6f
    c.r[v0].sd[0] = sx(0x3ECC0000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.4f
    c.f[4] = reg(c, v0);
    c.f[5] = reg(c, v1);
    c.facc = fp::ee::add(c.fcr31, c.f[3], c.f[4]);
    c.r[v0].sd[0] = sx(0x3F630000u);
    c.f[3] = fp::ee::div(c.fcr31, c.f[7], c.f[6]);
    c.f[2] = reg(c, v0);
    c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[3]);
    c.r[v0].sd[0] = sx(0x3F4B0000u);
    c.f[1] = reg(c, v0);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
    c.r[v0].sd[0] = sx(0x3F230000u);
    c.f[0] = reg(c, v0);
    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    li(c, v0, sp0 + 428u);
    st32(reg(c, v0), reg(c, v1));
    li(c, v0, sp0 + 420u);
    st32(reg(c, v0), c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[3]);
    li(c, v0, sp0 + 424u);
    st32(sp0 + 416u, c.f[2]);
    st32(reg(c, v0), c.f[0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 88u));
    c.budget -= 39;
    li(c, a2, sp0 + 416u); VCALL(0x001B1A98u);
L_001B1A98:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
L_001B1AA0:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    li(c, v0, sp0 + 484u);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.f[1] = ld32(reg(c, v0));
    c.r[v0].sd[0] = sx(0xBC230000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;  // = -0.01f
    c.f[0] = reg(c, v0);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 484u);
    st32(reg(c, v0), c.f[0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 100u));
    c.budget -= 14;
    li(c, a1, sp0 + 432u); VCALL(0x001B1AE0u);
L_001B1AE0:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
L_001B1AE8:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 332u);
    st32(reg(c, v0), reg(c, v1));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, v0, sp0 + 324u);
    st32(sp0 + 320u, 0u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 328u);
    st32(reg(c, v0), 0u);
    ld128(align16(reg(c, s8)), c.r[v0]);
    st128(align16(sp0 + 320u), c.r[v0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 96u));
    c.budget -= 15;
    li(c, a1, sp0 + 320u); VCALL(0x001B1B2Cu);
L_001B1B2C:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
L_001B1B34:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 316u);
    st32(reg(c, v0), reg(c, v1));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, v0, sp0 + 308u);
    st32(sp0 + 304u, 0u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 312u);
    st32(reg(c, v0), 0u);
    ld128(align16(reg(c, s8)), c.r[v0]);
    st128(align16(sp0 + 304u), c.r[v0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 96u));
    c.budget -= 15;
    li(c, a1, sp0 + 304u); VCALL(0x001B1B78u);
L_001B1B78:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
L_001B1B80:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 300u);
    st32(reg(c, v0), reg(c, v1));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, v0, sp0 + 292u);
    st32(sp0 + 288u, 0u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 296u);
    st32(reg(c, v0), 0u);
    ld128(align16(reg(c, s8)), c.r[v0]);
    st128(align16(sp0 + 288u), c.r[v0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 96u));
    c.budget -= 15;
    li(c, a1, sp0 + 288u); VCALL(0x001B1BC4u);
L_001B1BC4:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
L_001B1BCC:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - 29064u));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v1].sd[0] = sx(0x3CA30000u);
        c.r[v0].sd[0] = sx(0x00460000u);
        c.r[a0].d[0] = c.r[v1].d[0] | 55050ull;  // = 0.02f
        st32(reg(c, v0) + 25120u, reg(c, a0));
        c.r[v1].sd[0] = sx(0x3ECC0000u);
        c.r[a0].d[0] = c.r[v1].d[0] | 52429ull;  // = 0.4f
        c.r[v0].sd[0] = sx(0x00460000u);
        c.r[v1].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25128u, 0u);
        st32(reg(c, v1) + 25124u, reg(c, a0));
        c.r[v0].sd[0] = sx(0x00460000u);
        c.r[a0].sd[0] = sx(f32(1.0f));
        st32(reg(c, v0) + 25132u, reg(c, a0));
        c.r[v0].sd[0] = sx(0x3D230000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;  // = 0.04f
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25136u, reg(c, v1));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25140u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25144u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25148u, reg(c, a0));
        c.r[v0].sd[0] = sx(0xBD230000u);
        c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;  // = -0.04f
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25152u, reg(c, v1));
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25156u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25160u, 0u);
        c.r[v0].sd[0] = sx(0x00460000u);
        st32(reg(c, v0) + 25164u, reg(c, a0));
        li(c, v0, 1u);
        c.budget -= 36;
        st8(reg(c, gp) - 29064u, u8(reg(c, v0)));
        YIELD_AT(0x001B1BE0u);
    }
L_001B1BE0:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
    c.r[v1].sd[0] = sx(0x00460000u);
    c.r[a0].sd[0] = sx(f32(1.0f));
    li(c, v1, reg(c, v1) + 25120u);
    c.f[12] = 0u;
    li(c, v0, reg(c, v0) + reg(c, s6));
    c.r[a1].d[0] = ld16(reg(c, v0) + 28u);
    li(c, v0, sp0 + 412u);
    li(c, s1, reg(c, a1) - 11u);
    st32(reg(c, v0), reg(c, a0));
    li(c, v0, reg(c, s1) << 4);
    st32(sp0 + 400u, 0u);
    li(c, v1, reg(c, v1) + reg(c, v0));
    ld128(align16(reg(c, v1)), c.r[v1]);
    li(c, v0, sp0 + 404u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 408u);
    st32(reg(c, v0), 0u);
    st128(align16(sp0 + 400u), c.r[v1]);
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
    li(c, v0, reg(c, v0) + reg(c, s6));
    li(c, s0, ld32(reg(c, v0) + 4u));
    c.budget -= 24;
    { const bool t = c.r[s0].d[0] == 0ull;  if (t) { goto L_001B1CFC; } }
    li(c, a1, ld32(reg(c, s0) + 52u));
    c.budget -= 3;
    li(c, a0, sp0 + 272u); CALL(fn::vec4_from_object_4_or_origin_00318610, 0x001B1C4Cu);
L_001B1C4C:;
    c.r[v0].sd[0] = sx(f32(1.0f));
    li(c, a1, ld32(reg(c, s0) + 52u));
    c.f[12] = reg(c, v0);
    li(c, a0, sp0 + 256u);
    ld128(align16(sp0 + 272u), c.r[v0]);
    c.budget -= 7;
    st128(align16(sp0 + 384u), c.r[v0]); CALL(fn::vec4_from_object_4_or_origin_00318610, 0x001B1C68u);
L_001B1C68:;
    li(c, v0, sp0 + 388u);
    c.r[v1].sd[0] = sx(f32(0.5f));
    c.f[3] = ld32(reg(c, v0));
    c.r[a0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 368u, 0u);
    c.f[5] = ld32(sp0 + 384u);
    c.f[12] = reg(c, v1);
    li(c, a1, sp0 + 208u);
    li(c, v0, sp0 + 372u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 392u);
    c.f[1] = ld32(reg(c, v0));
    li(c, v0, sp0 + 376u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 380u);
    st32(reg(c, v0), reg(c, a0));
    li(c, v0, sp0 + 220u);
    st32(reg(c, v0), reg(c, a0));
    ld128(align16(sp0 + 256u), c.r[v0]);
    li(c, a0, sp0 + 224u);
    st128(align16(sp0 + 368u), c.r[v0]);
    li(c, v0, sp0 + 372u);
    c.f[2] = ld32(reg(c, v0));
    c.f[4] = ld32(sp0 + 368u);
    li(c, v0, sp0 + 376u);
    c.f[0] = ld32(reg(c, v0));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    li(c, v0, sp0 + 212u);
    st32(reg(c, v0), c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    li(c, v0, sp0 + 216u);
    st32(sp0 + 208u, c.f[4]);
    c.budget -= 35;
    st32(reg(c, v0), c.f[0]); CALL(fn::vec4_scale_00323B10, 0x001B1CF4u);
L_001B1CF4:;
    ld128(align16(sp0 + 224u), c.r[v0]);
    st128(align16(sp0 + 400u), c.r[v0]);
    c.budget -= 2;
L_001B1CFC:;
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 204u);
    st32(reg(c, v0), reg(c, v1));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, v0, sp0 + 196u);
    st32(sp0 + 192u, 0u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 200u);
    st32(reg(c, v0), 0u);
    ld128(align16(reg(c, s8)), c.r[v0]);
    st128(align16(sp0 + 192u), c.r[v0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 96u));
    c.budget -= 15;
    li(c, a1, sp0 + 192u); VCALL(0x001B1D38u);
L_001B1D38:;
    li(c, v0, ld32(reg(c, s4) + 96u));
    li(c, v1, reg(c, s1) << 6);
    li(c, t9, ld32(reg(c, s2) + 144u));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, v0, ld32(reg(c, v0) + 12u));
    li(c, t9, ld32(reg(c, t9) + 60u));
    c.budget -= 8;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x001B1D58u);
L_001B1D58:;
    li(c, t9, ld32(reg(c, s2) + 144u));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, a1, 9u);
    li(c, t9, ld32(reg(c, t9) + 88u));
    c.budget -= 6;
    li(c, a2, sp0 + 400u); VCALL(0x001B1D70u);
L_001B1D70:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
    li(c, v0, reg(c, v0) + reg(c, s6));
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st32(reg(c, v0) + 24u, reg(c, s2));  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
L_001B1E10:;
    c.budget -= 2;
    { const bool t = c.r[s2].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 188u);
    st32(reg(c, v0), reg(c, v1));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, v0, sp0 + 180u);
    st32(sp0 + 176u, 0u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 184u);
    st32(reg(c, v0), 0u);
    ld128(align16(reg(c, s8)), c.r[v0]);
    st128(align16(sp0 + 176u), c.r[v0]);
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, t9, ld32(reg(c, t9) + 96u));
    c.budget -= 15;
    li(c, a1, sp0 + 176u); VCALL(0x001B1E54u);
L_001B1E54:;
    li(c, v0, ld32(reg(c, s4) + 96u));
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, t9, ld32(reg(c, s2) + 144u));
    li(c, v1, ld32(reg(c, gp) - 32272u));
    li(c, v0, ld32(reg(c, v0) + 12u));
    li(c, t9, ld32(reg(c, t9) + 60u));
    li(c, v1, reg(c, v1) << 6);
    c.budget -= 9;
    li(c, a1, reg(c, v0) + reg(c, v1)); VCALL(0x001B1E78u);
L_001B1E78:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
    li(c, v0, reg(c, v0) + reg(c, s6));
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st32(reg(c, v0) + 24u, reg(c, s2));  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
L_001B1E88:;
    c.budget -= 2;
    { const bool t = c.r[s5].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    c.r[v1].sd[0] = sx(f32(1.0f));
    li(c, v0, sp0 + 172u);
    st32(reg(c, v0), reg(c, v1));
    c.r[a0].d[0] = c.r[s5].d[0];
    li(c, v0, sp0 + 164u);
    st32(sp0 + 160u, 0u);
    st32(reg(c, v0), 0u);
    li(c, v0, sp0 + 168u);
    st32(reg(c, v0), 0u);
    ld128(align16(reg(c, s8)), c.r[v0]);
    st128(align16(sp0 + 160u), c.r[v0]);
    li(c, t9, ld32(reg(c, s5) + 144u));
    li(c, t9, ld32(reg(c, t9) + 96u));
    c.budget -= 15;
    li(c, a1, sp0 + 160u); VCALL(0x001B1ECCu);
L_001B1ECC:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
L_001B1ED4:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
    li(c, v1, reg(c, v0) + reg(c, s6));
    c.r[v0].d[0] = ld16(reg(c, v1) + 12u);
    c.r[v0].d[0] = c.r[v0].d[0] & 32767ull;
    st16(reg(c, v1) + 12u, u16(reg(c, v0)));
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
    li(c, v1, reg(c, v0) + reg(c, s6));
    li(c, v0, ld32(reg(c, v1) + 24u));
    c.budget -= 10;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
    li(c, a0, ld32(reg(c, s4) + 112u));
    c.r[v0].d[0] = ld16(reg(c, v1) + 28u);
    li(c, t9, ld32(reg(c, a0) + 56u));
    li(c, v0, reg(c, v0) - 5u);
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, reg(c, v0) + 32u);
    li(c, t9, ld32(reg(c, t9) + 136u));
    c.budget -= 9;
    c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; VCALL(0x001B1F20u);
L_001B1F20:;
    li(c, v0, ld32(reg(c, s4) + escena_combate::arreglo_animaciones));
    li(c, v0, reg(c, v0) + reg(c, s6));
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st32(reg(c, v0) + 24u, 0u);  if (t) { YIELD_AT(0x001B15B0u); goto L_001B15B0; } }
}

// FUN_001B3960: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 13D2B0, 14F130, 1523F0, 152900, 152DE0. Evidencia: traduccion. Confianza: baja.
bool scene_create_and_apply_motion_data_001B3960(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    c.r[s1].d[0] = c.r[a1].d[0];
    st128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::model_relocate_entries_once_0013D2B0, 0x001B3984u);
    c.budget -= 2;
    li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x001B398Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (!t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_00152DE0, 0x001B399Cu);
        }
    }
    st32(reg(c, s2) + escena_con_movimiento::datos_movimiento, reg(c, s0));
    li(c, a0, ld32(reg(c, s2) + escena_con_movimiento::datos_movimiento));
    c.budget -= 4;
    c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::motion_data_build_arrays_from_source_00152900, 0x001B39ACu);
    li(c, s0, ld32(reg(c, s2) + escena_con_movimiento::modelo));
    c.f[12] = 0u;
    li(c, a1, ld32(reg(c, s2) + escena_con_movimiento::datos_movimiento));
    c.r[a2].d[0] = 0ull;
    c.budget -= 6;
    li(c, a0, reg(c, s0) + 704u); CALL(fn::motion_play_with_crossfade_001523F0, 0x001B39C4u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 64u, 0u);
    st32(sp0 + 68u, 0u);
    c.f[12] = 0u;
    st32(sp0 + 76u, reg(c, v0));
    st32(sp0 + 72u, 0u);
    ld128(align16(sp0 + 64u), c.r[v0]);
    st128(align16(reg(c, s0) + 848u), c.r[v0]);
    li(c, a0, ld32(reg(c, s2) + escena_con_movimiento::modelo));
    c.budget -= 11;
    c.r[a1].d[0] = 0ull; CALL(fn::model_instance_update_motion_matrices_0014F130, 0x001B39F0u);
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(80);
}

// FUN_001B3C60: deja dos identidades en la pila, copia la Mat4 de la pila a +288 de a1 y llama a node_tree_mark_dirty_bit_recursive_003189D0(a1 + 288),
// mat4_set_identity_00322CE0(*(a1 + 880)), pone +1568 = 1 y +1569 = 0, llama a clear_001524E0(a1 + 704) y recorre el u16 de +866 elementos
// llamando a object_copy_mat4_208_to_0_then_call_0013FF00(get_272_byte_element_at_868_0014F060(a1, i)). Evidencia: traduccion. Confianza: baja.
bool object_reset_mats_and_walk(Cpu &c, std::uint32_t depth) {
    enter(c, 112, 32);
    li(c, a0, reg(c, sp) + 48u);
    save(c, s1, 16);
    save(c, s0, 0);
    c.budget -= 7;
    move(c, s0, a1);
    CALL(fn::mat4_set_identity_00322CE0, 0x001B3C7Cu);
    c.budget -= 2;
    li(c, a0, reg(c, sp) + 48u);
    CALL(fn::mat4_set_identity_00322CE0, 0x001B3C84u);
    const std::uint32_t t = reg(c, sp);
    ld128(align16(t + 48u), c.r[v0]);
    li(c, a0, reg(c, s0) + 288u);
    st128(align16(reg(c, s0) + 288u), c.r[v0]);
    ld128(align16(t + 64u), c.r[v0]);
    st128(align16(reg(c, s0) + 304u), c.r[v0]);
    ld128(align16(t + 80u), c.r[v0]);
    st128(align16(reg(c, s0) + 320u), c.r[v0]);
    ld128(align16(t + 96u), c.r[v0]);
    c.budget -= 10;
    st128(align16(reg(c, s0) + 336u), c.r[v0]);
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001B3CACu);
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s0) + 880u));
    CALL(fn::mat4_set_identity_00322CE0, 0x001B3CB4u);
    li(c, v0, 1u);
    li(c, a0, reg(c, s0) + 704u);
    st8(reg(c, s0) + 1568u, u8(reg(c, v0)));
    c.budget -= 5;
    st8(reg(c, s0) + 1569u, 0);
    CALL(fn::clear_001524E0, 0x001B3CC8u);
    c.r[v1].d[0] = ld16(reg(c, s0) + 866u);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    const bool any = c.r[v1].d[0] != 0ull;
    c.r[s1].d[0] = 0;
    if (any) {
        for (;;) {
            c.r[a1].d[0] = c.r[s1].d[0] & 65535ull;
            c.budget -= 3;
            move(c, a0, s0);
            CALL(fn::get_272_byte_element_at_868_0014F060, 0x001B3CECu);
            c.budget -= 2;
            move(c, a0, v0);
            CALL(fn::object_copy_mat4_208_to_0_then_call_0013FF00, 0x001B3CF4u);
            c.r[v1].d[0] = ld16(reg(c, s0) + 866u);
            li(c, s1, reg(c, s1) + 1u);
            c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            if (c.r[v1].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x001B3CE0u | kUnwind;
                    return true;
                }
                continue;
            }
            c.budget -= 2;
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x001B3CD8u | kUnwind;
                return true;
            }
            break;
        }
    }
    c.budget -= 2;
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 4;
    return leave(c, 112);
}

// FUN_001B5FD0: si *(a0+8) != 0 llama motion_advance_time_with_end_check_001CFBA0 con ese valor. Si *(a0+20) != 0: f12 = *a1, llama motion_advance_half_step_clear_tracks_001521C0(*(a0+20), 0) y guarda su
// resultado & 255. Si *(a0+8) != 0: llama apply_channel_001CF790(*(a0+8), y) con y = **(a0+32) si *(a0+32) != 0, y si no con y = *(*(a0+36)+4)
// (y = 0 si *(a0+36) == 0). Si *(a0+20) releido != 0: llama object_select_entry_and_build_matrix_001B6680(sp+64, a0, 1) y, con *(a0+32) != 0, copia 64 bytes de sp+64 a
// *(*(a0+32)+4) y llama node_tree_mark_dirty_bit_recursive_003189D0 dos veces (sobre esa direccion, la segunda con el valor releido); si *(a0+32) == 0 lo mismo con
// *(*(a0+36)+8). Devuelve el byte guardado (0 si *(a0+20) == 0). Evidencia: traduccion. Confianza: baja.
bool object_call_chain_variant_b(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a1);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    li(c, a0, ld32(reg(c, a0) + 8u));
    c.budget -= 10;
    li(c, s0, 0u);
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        CALL(fn::motion_advance_time_with_end_check_001CFBA0, 0x001B6000u);
    }
    li(c, a0, ld32(reg(c, s1) + 20u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[12] = ld32(reg(c, s2));
        c.budget -= 3;
        li(c, a1, 0u);
        CALL(fn::motion_advance_half_step_clear_tracks_001521C0, 0x001B6018u);
        c.r[s0].d[0] = c.r[v0].d[0] & 255ull;
        c.budget -= 1;
    }
    li(c, a0, ld32(reg(c, s1) + 8u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, a1, ld32(reg(c, s1) + 32u));
        c.budget -= 3;
        if (c.r[a1].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a1, ld32(reg(c, a1)));
            c.budget -= 1;
            c.budget -= 2;
            CALL(fn::apply_channel_001CF790, 0x001B6048u);
            c.budget -= 2;
            li(c, v0, ld32(reg(c, s1) + 20u));
        } else {
            li(c, a1, ld32(reg(c, s1) + 36u));
            c.budget -= 3;
            if (c.r[a1].d[0] != 0ull) {
                li(c, a1, ld32(reg(c, a1) + 4u));
                c.budget -= 1;
            }
            c.budget -= 2;
            CALL(fn::apply_channel_001CF790, 0x001B6068u);
            li(c, v0, ld32(reg(c, s1) + 20u));
            c.budget -= 1;
        }
    } else {
        li(c, v0, ld32(reg(c, s1) + 20u));
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, t + 64u);
        move(c, a1, s1);
        c.budget -= 4;
        li(c, a2, 1u);
        CALL(fn::object_select_entry_and_build_matrix_001B6680, 0x001B608Cu);
        li(c, v0, ld32(reg(c, s1) + 32u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, ld32(reg(c, v0) + 4u));
            ld128(align16(t + 64u), c.r[v0]);
            st128(align16(reg(c, a0)), c.r[v0]);
            ld128(align16(t + 80u), c.r[v0]);
            st128(align16(reg(c, a0) + 16u), c.r[v0]);
            ld128(align16(t + 96u), c.r[v0]);
            st128(align16(reg(c, a0) + 32u), c.r[v0]);
            ld128(align16(t + 112u), c.r[v0]);
            c.budget -= 10;
            st128(align16(reg(c, a0) + 48u), c.r[v0]);
            CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001B60C0u);
            li(c, v0, ld32(reg(c, s1) + 32u));
            c.budget -= 3;
            li(c, a0, ld32(reg(c, v0) + 4u));
            CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001B60CCu);
        } else {
            li(c, v1, ld32(reg(c, s1) + 36u));
            ld128(align16(t + 64u), c.r[v0]);
            li(c, a0, ld32(reg(c, v1) + 8u));
            st128(align16(reg(c, a0)), c.r[v0]);
            ld128(align16(t + 80u), c.r[v0]);
            st128(align16(reg(c, a0) + 16u), c.r[v0]);
            ld128(align16(t + 96u), c.r[v0]);
            st128(align16(reg(c, a0) + 32u), c.r[v0]);
            ld128(align16(t + 112u), c.r[v0]);
            c.budget -= 11;
            st128(align16(reg(c, a0) + 48u), c.r[v0]);
            CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001B6100u);
            li(c, v0, ld32(reg(c, s1) + 36u));
            c.budget -= 3;
            li(c, a0, ld32(reg(c, v0) + 8u));
            CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001B610Cu);
        }
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x001B6074u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    move(c, v0, s0);
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 128);
}

// FUN_001B64E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1521C0, 1B6680, 1CF790, 1CFBA0, 3189D0. Evidencia: traduccion. Confianza: baja.
bool scene_advance_motion_update_matrix_001B64E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    li(c, a0, ld32(reg(c, a0) + 8u));
    c.budget -= 10;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[s0].d[0] = 0ull;
        if (!t) {
            c.budget -= 2;
            CALL(fn::motion_advance_time_with_end_check_001CFBA0, 0x001B6510u);
        }
    }
    li(c, a0, ld32(reg(c, s2) + escena_avance_movimiento::movimiento_medio_paso));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[12] = ld32(reg(c, s1));
        c.budget -= 3;
        c.r[a1].d[0] = 0ull; CALL(fn::motion_advance_half_step_clear_tracks_001521C0, 0x001B6528u);
        c.r[s0].d[0] = c.r[v0].d[0] & 255ull;
        c.budget -= 1;
    }
    li(c, a0, ld32(reg(c, s2) + escena_avance_movimiento::movimiento));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, a1, ld32(reg(c, s2) + escena_avance_movimiento::destino_matriz));
        c.budget -= 3;
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, ld32(reg(c, a1)));
            c.budget -= 1;
        }
        c.budget -= 2;
        CALL(fn::apply_channel_001CF790, 0x001B6550u);
    }
    li(c, a0, sp0 + 64u);
    c.r[a1].d[0] = c.r[s2].d[0];
    c.budget -= 4;
    li(c, a2, 1u); CALL(fn::object_select_entry_and_build_matrix_001B6680, 0x001B6560u);
    li(c, v1, ld32(reg(c, s2) + escena_avance_movimiento::destino_matriz));
    ld128(align16(sp0 + 64u), c.r[v0]);
    li(c, a0, ld32(reg(c, v1) + 4u));
    st128(align16(reg(c, a0)), c.r[v0]);
    ld128(align16(sp0 + 80u), c.r[v0]);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    ld128(align16(sp0 + 96u), c.r[v0]);
    st128(align16(reg(c, a0) + 32u), c.r[v0]);
    ld128(align16(sp0 + 112u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001B658Cu);
    c.r[v0].d[0] = c.r[s0].d[0];
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(128);
}

// ---- bloque 27 ---------------------------------------------------------------------------------------------------------

// FUN_001B65B0: si *(a0+8) != 0 llama motion_advance_time_with_end_check_001CFBA0 con ese valor. Si *(a0+20) != 0: f12 = *a1 y llama motion_advance_half_step_clear_tracks_001521C0(*(a0+20), 0), y guarda
// su resultado & 255. Si *(a0+8) != 0 llama apply_channel_001CF790(*(a0+8), x) con x = *(*(a0+32)) (o *(a0+32) si es 0). Luego llama
// object_select_entry_and_build_matrix_001B6680(sp+64, a0, 1), copia 64 bytes de sp+64 a *(*(a0+32)+4) y llama node_tree_mark_dirty_bit_recursive_003189D0. Devuelve el byte guardado (0 si no
// hubo llamada a 0x1521C0). Evidencia: traduccion. Confianza: baja.
bool object_call_chain_and_copy_64_bytes(Cpu &c, std::uint32_t depth) {
    enter(c, 128, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    move(c, s1, a1);
    const std::uint32_t t = reg(c, sp);
    li(c, a0, ld32(reg(c, a0) + 8u));
    c.budget -= 10;
    li(c, s0, 0u);
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        CALL(fn::motion_advance_time_with_end_check_001CFBA0, 0x001B65E0u);
    }
    li(c, a0, ld32(reg(c, s2) + 20u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[12] = ld32(reg(c, s1));
        c.budget -= 3;
        li(c, a1, 0u);
        CALL(fn::motion_advance_half_step_clear_tracks_001521C0, 0x001B65F8u);
        c.r[s0].d[0] = c.r[v0].d[0] & 255ull;
        c.budget -= 1;
    }
    li(c, a0, ld32(reg(c, s2) + 8u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, a1, ld32(reg(c, s2) + 32u));
        c.budget -= 3;
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, ld32(reg(c, a1)));
            c.budget -= 1;
        }
        c.budget -= 2;
        CALL(fn::apply_channel_001CF790, 0x001B6620u);
    }
    li(c, a0, t + 64u);
    move(c, a1, s2);
    c.budget -= 4;
    li(c, a2, 1u);
    CALL(fn::object_select_entry_and_build_matrix_001B6680, 0x001B6630u);
    li(c, v1, ld32(reg(c, s2) + 32u));
    ld128(align16(t + 64u), c.r[v0]);
    li(c, a0, ld32(reg(c, v1) + 4u));
    st128(align16(reg(c, a0)), c.r[v0]);
    ld128(align16(t + 80u), c.r[v0]);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    ld128(align16(t + 96u), c.r[v0]);
    st128(align16(reg(c, a0) + 32u), c.r[v0]);
    ld128(align16(t + 112u), c.r[v0]);
    c.budget -= 11;
    st128(align16(reg(c, a0) + 48u), c.r[v0]);
    CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001B665Cu);
    move(c, v0, s0);
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 7;
    return leave(c, 128);
}

// FUN_001B6680: mat4_set_identity_00322CE0(sp+192). Con r = *(a1+20) != 0: y = *(a1+4); n = (y != 0 ? u16(y+56) : 0); i = a2 si a2 < n (comparacion con signo de 64
// bits), si no n-1; a1' = *(y+52) + ((i & 0xFFFF) << 4) (lee *(y+52) aunque y sea 0, sin comprobarlo); f12 = 0.0 salvo que u16(*(r+28)+16) != 0 y *(r+64) != 0 (entonces f12 = *(*(r+64)+28));
// object_combine_three_slot_vec4s_00318450(sp+64, a1', f12); mat4_set_identity_00322CE0(sp+128); copia 64 bytes de sp+64 a sp+128 y de ahi a sp+192. Con r == 0: solo mat4_set_identity_00322CE0(sp+192).
// En ambos casos mat4_set_identity_00322CE0(a0) y copia 64 bytes de sp+192 a a0. Evidencia: traduccion. Confianza: baja.
bool object_select_entry_and_build_matrix(Cpu &c, std::uint32_t depth) {
    enter(c, 256, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a1);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a2);
    move(c, s0, a0);
    c.budget -= 10;
    li(c, a0, t + 192u);
    CALL(fn::mat4_set_identity_00322CE0, 0x001B66A8u);
    li(c, a2, ld32(reg(c, s2) + 20u));
    c.budget -= 3;
    if (c.r[a2].d[0] == 0ull) {
        c.budget -= 2;
        li(c, a0, t + 192u);
        CALL(fn::mat4_set_identity_00322CE0, 0x001B67B0u);
        c.budget -= 2;
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x001B6778u | kUnwind;
            return true;
        }
    } else {
        li(c, v1, ld32(reg(c, s2) + 4u));
        c.budget -= 3;
        if (c.r[v1].d[0] == 0ull) {
            c.r[v0].d[0] = 0ull;
            c.budget -= 1;
        } else {
            c.budget -= 2;
            c.r[v0].d[0] = ld16(reg(c, v1) + 56u);
        }
        c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            if (c.r[v1].d[0] == 0ull) {
                c.r[v0].d[0] = 0ull;
                c.budget -= 1;
            } else {
                c.budget -= 2;
                c.r[v0].d[0] = ld16(reg(c, v1) + 56u);
            }
            li(c, s1, reg(c, v0) - 1u);
            c.budget -= 1;
        }
        c.r[v0].d[0] = c.r[s1].d[0] & 65535ull;
        li(c, v1, ld32(reg(c, v1) + 52u));
        li(c, a0, reg(c, v0) << 4);
        li(c, v0, ld32(reg(c, a2) + 28u));
        c.f[12] = 0u;
        c.r[v0].d[0] = ld16(reg(c, v0) + 16u);
        c.budget -= 8;
        li(c, a1, reg(c, v1) + reg(c, a0));
        bool skip = c.r[v0].d[0] == 0ull;
        if (!skip) {
            li(c, v0, ld32(reg(c, a2) + 64u));
            c.budget -= 3;
            skip = c.r[v0].d[0] == 0ull;
        }
        if (!skip) {
            c.f[12] = ld32(reg(c, v0) + 28u);
            c.budget -= 1;
        }
        c.budget -= 2;
        li(c, a0, t + 64u);
        CALL(fn::object_combine_three_slot_vec4s_00318450, 0x001B6728u);
        c.budget -= 2;
        li(c, a0, t + 128u);
        CALL(fn::mat4_set_identity_00322CE0, 0x001B6730u);
        li(c, v0, t + 64u);
        li(c, a2, t + 128u);
        ld128(align16(reg(c, v0)), c.r[a1]);
        ld128(align16(reg(c, v0) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 32u), c.r[v1]);
        st128(align16(reg(c, a2)), c.r[a1]);
        st128(align16(reg(c, a2) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 48u), c.r[v0]);
        st128(align16(reg(c, a2) + 32u), c.r[v1]);
        ld128(align16(t + 128u), c.r[a1]);
        ld128(align16(t + 144u), c.r[a0]);
        ld128(align16(t + 160u), c.r[v1]);
        st128(align16(reg(c, a2) + 48u), c.r[v0]);
        ld128(align16(t + 176u), c.r[v0]);
        st128(align16(t + 192u), c.r[a1]);
        st128(align16(t + 208u), c.r[a0]);
        st128(align16(t + 224u), c.r[v1]);
        st128(align16(t + 240u), c.r[v0]);
        c.budget -= 18;
    }
    // 0x1B6778
    c.budget -= 2;
    move(c, a0, s0);
    CALL(fn::mat4_set_identity_00322CE0, 0x001B6780u);
    li(c, a0, t + 192u);
    ld128(align16(reg(c, a0)), c.r[v1]);
    st128(align16(reg(c, s0)), c.r[v1]);
    ld128(align16(reg(c, a0) + 16u), c.r[v1]);
    st128(align16(reg(c, s0) + 16u), c.r[v1]);
    ld128(align16(reg(c, a0) + 32u), c.r[v1]);
    st128(align16(reg(c, s0) + 32u), c.r[v1]);
    ld128(align16(reg(c, a0) + 48u), c.r[v1]);
    c.budget -= 10;
    st128(align16(reg(c, s0) + 48u), c.r[v1]);
    restore_ra(c, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 6;
    return leave(c, 256);
}

// FUN_001B6F00: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 13D2B0, 1523F0, 152900, 152DE0, 153E90, 1CFC70, 1D8740, 1FA110; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool scene_create_character_motion_data_001B6F00(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    li(c, v1, ld32(reg(c, a2)));
    st64(sp0 + 128u, c.r[ra].d[0]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    c.r[s7].d[0] = c.r[t1].d[0];
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a3].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[t0].d[0];
    st128(align16(sp0), c.r[s0]);
    li(c, a1, ld32(reg(c, a1)));
    li(c, a0, ld32(reg(c, a0)));
    li(c, a1, reg(c, a1) << 5);
    li(c, s0, reg(c, a0) + reg(c, a1));
    c.budget -= 22;
    { const bool t = c.r[s3].d[0] == 0ull; st16(reg(c, s0), u16(reg(c, v1)));
        if (!t) {
            li(c, v0, reg(c, v1) << 2);
            li(c, v0, reg(c, v0) + reg(c, s4));
            li(c, s1, ld32(reg(c, v0) + 4u));
            c.budget -= 5;
            c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::model_relocate_entries_once_0013D2B0, 0x001B6F6Cu);
            c.budget -= 2;
            li(c, a0, 64u); CALL(fn::operator_new_00100590, 0x001B6F74u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull; c.r[s5].d[0] = c.r[v0].d[0];
                if (!t) {
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::construct_00152DE0, 0x001B6F84u);
                }
            }
            st32(reg(c, s0) + 12u, reg(c, s5));
            li(c, a0, ld32(reg(c, s0) + 12u));
            c.budget -= 4;
            c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::motion_data_build_arrays_from_source_00152900, 0x001B6F94u);
            c.budget -= 2;
            if (c.r[s1].d[0] != 0ull) {
                c.r[v1].d[0] = ld8(reg(c, s0) + 6u);
                c.budget -= 3;
                if (c.r[v1].d[0] == 0ull) {
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::character_ensure_created_and_query_method16_001FA110, 0x001B6FB0u);
                    c.budget -= 2;
                    if (c.r[v0].d[0] == 0ull) {
                        li(c, a1, ld32(reg(c, s0) + 12u));
                        c.budget -= 3;
                        if (c.r[a1].d[0] != 0ull) {
                            c.f[12] = 0u;
                            li(c, a0, reg(c, s1) + 704u);
                            c.budget -= 4;
                            c.r[a2].d[0] = 0ull; CALL(fn::motion_play_with_crossfade_001523F0, 0x001B6FD4u);
                            c.r[v1].sd[0] = sx(f32(1.0f));
                            st32(sp0 + 144u, 0u);
                            st32(sp0 + 156u, reg(c, v1));
                            st32(sp0 + 148u, 0u);
                            li(c, v1, 1u);
                            st32(sp0 + 152u, 0u);
                            ld128(align16(sp0 + 144u), c.r[a0]);
                            st128(align16(reg(c, s1) + 848u), c.r[a0]);
                            st8(reg(c, s0) + 6u, u8(reg(c, v1)));
                            c.budget -= 9;
                        }
                    }
                }
            }
            c.budget -= 2;
            if (c.r[s2].d[0] != 0ull) {
                c.r[s0].d[0] = c.r[s7].d[0] & 65535ull;
                c.r[a0].d[0] = c.r[s2].d[0];
                li(c, v0, reg(c, s0) + 900u);
                c.r[a2].d[0] = 0ull;
                c.budget -= 6;
                c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; CALL(fn::find_file_entry_by_id_occurrence_00153E90, 0x001B7018u);
                c.r[a0].d[0] = c.r[s7].d[0];
                c.budget -= 3;
                c.r[s3].d[0] = c.r[v0].d[0]; CALL(fn::map_variant_character_id_to_base_001D8740, 0x001B7024u);
                c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
                c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
                c.budget -= 4;
                if (c.r[v0].d[0] != 0ull) {
                    c.budget -= 2;
                    c.r[v0].d[0] = 0ull;
                    YIELD_AT(0x001B704Cu);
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
                c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
                c.budget -= 3;
                { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001B7108; } }
L_001B7058:;
                c.budget -= 2;
                if (c.r[s3].d[0] != 0ull) {
                    c.budget -= 2;
                    if (c.r[s3].d[0] != 0ull) {
                        li(c, v1, ld32(reg(c, s6)));
                        li(c, a0, 48u);
                        li(c, v0, ld32(reg(c, s4)));
                        li(c, v1, reg(c, v1) << 5);
                        c.budget -= 6;
                        li(c, s1, reg(c, v0) + reg(c, v1)); CALL(fn::operator_new_00100590, 0x001B7080u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            c.r[v1].sd[0] = sx(0x004C0000u);
                            li(c, v1, reg(c, v1) - 1680u);
                            st32(reg(c, v0) + 44u, reg(c, v1));
                            st32(reg(c, v0) + 32u, 0u);
                            st16(reg(c, v0) + 40u, u16(0u));
                            c.budget -= 7;
                            st8(reg(c, v0) + 42u, u8(0u));
                            YIELD_AT(0x001B7088u);
                        }
                        li(c, v1, ld32(reg(c, gp) - 32348u));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v1, reg(c, v1) + reg(c, s1));
                        st32(reg(c, v1) + 16u, reg(c, v0));
                        li(c, v0, ld32(reg(c, gp) - 32348u));
                        li(c, v0, reg(c, v0) << 2);
                        li(c, v0, reg(c, v0) + reg(c, s1));
                        li(c, a0, ld32(reg(c, v0) + 16u));
                        li(c, t9, ld32(reg(c, a0) + 44u));
                        li(c, t9, ld32(reg(c, t9) + 12u));
                        c.budget -= 12;
                        VCALL(0x001B70B8u);
                        li(c, v0, ld32(reg(c, gp) - 32348u));
                        li(c, v0, reg(c, v0) << 2);
                        li(c, v0, reg(c, v0) + reg(c, s1));
                        li(c, a0, ld32(reg(c, v0) + 16u));
                        c.budget -= 6;
                        c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::motion_bind_data_and_index_tracks_001CFC70, 0x001B70D0u);
                    }
                }
                li(c, v0, reg(c, s0) + 3000u);
                c.r[a0].d[0] = c.r[s2].d[0];
                c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
                c.budget -= 5;
                c.r[a2].d[0] = 0ull; CALL(fn::find_file_entry_by_id_occurrence_00153E90, 0x001B70E4u);
                li(c, v1, ld32(reg(c, s6)));
                li(c, a0, ld32(reg(c, s4)));
                li(c, v1, reg(c, v1) << 5);
                li(c, v1, reg(c, v1) + reg(c, a0));
                st32(reg(c, v1) + 28u, reg(c, v0));
                c.budget -= 7;
                c.r[ra].d[0] = ld64(sp0 + 128u);
                ld128(align16(sp0 + 112u), c.r[s7]);
                ld128(align16(sp0 + 96u), c.r[s6]);
                ld128(align16(sp0 + 80u), c.r[s5]);
                ld128(align16(sp0 + 64u), c.r[s4]);
                ld128(align16(sp0 + 48u), c.r[s3]);
                ld128(align16(sp0 + 32u), c.r[s2]);
                ld128(align16(sp0 + 16u), c.r[s1]);
                ld128(align16(sp0), c.r[s0]);
                c.budget -= 10;
                RETURN_FRAME(160);
L_001B7108:;
                li(c, v0, reg(c, s0) + 700u);
                c.r[a0].d[0] = c.r[s2].d[0];
                c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
                c.budget -= 5;
                c.r[a2].d[0] = 0ull; CALL(fn::find_file_entry_by_id_occurrence_00153E90, 0x001B711Cu);
                c.r[s1].d[0] = c.r[v0].d[0];
                c.budget -= 3;
                { const bool t = c.r[s1].d[0] == 0ull;  if (t) { YIELD_AT(0x001B7058u); goto L_001B7058; } }
                c.budget -= 2;
                { const bool t = c.r[s1].d[0] == 0ull;  if (t) { YIELD_AT(0x001B7058u); goto L_001B7058; } }
                li(c, v1, ld32(reg(c, s6)));
                li(c, a0, 48u);
                li(c, v0, ld32(reg(c, s4)));
                li(c, v1, reg(c, v1) << 5);
                c.budget -= 6;
                li(c, s5, reg(c, v0) + reg(c, v1)); CALL(fn::operator_new_00100590, 0x001B7148u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v1].sd[0] = sx(0x004C0000u);
                    li(c, v1, reg(c, v1) - 1680u);
                    st32(reg(c, v0) + 44u, reg(c, v1));
                    st32(reg(c, v0) + 32u, 0u);
                    st16(reg(c, v0) + 40u, u16(0u));
                    c.budget -= 7;
                    st8(reg(c, v0) + 42u, u8(0u));
                    YIELD_AT(0x001B7150u);
                }
                li(c, v1, ld32(reg(c, gp) - 32352u));
                li(c, v1, reg(c, v1) << 2);
                li(c, v1, reg(c, v1) + reg(c, s5));
                st32(reg(c, v1) + 16u, reg(c, v0));
                li(c, v0, ld32(reg(c, gp) - 32352u));
                li(c, v0, reg(c, v0) << 2);
                li(c, v0, reg(c, v0) + reg(c, s5));
                li(c, a0, ld32(reg(c, v0) + 16u));
                li(c, t9, ld32(reg(c, a0) + 44u));
                li(c, t9, ld32(reg(c, t9) + 12u));
                c.budget -= 12;
                VCALL(0x001B7180u);
                li(c, v0, ld32(reg(c, gp) - 32352u));
                li(c, v0, reg(c, v0) << 2);
                li(c, v0, reg(c, v0) + reg(c, s5));
                li(c, a0, ld32(reg(c, v0) + 16u));
                c.budget -= 6;
                c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::motion_bind_data_and_index_tracks_001CFC70, 0x001B7198u);
                c.budget -= 2;
                { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001B7058u); goto L_001B7058; } }
            }
        }
    }
    c.r[ra].d[0] = ld64(sp0 + 128u);
    c.budget -= 1;
    ld128(align16(sp0 + 112u), c.r[s7]);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 10;
    RETURN_FRAME(160);
}

// ---- bloque 28 ---------------------------------------------------------------------------------------------------------

// FUN_001B7670: busca el primer i en 0..11 con *(a0+4+4*i) == 0 (si no hay, i = -1). Si a1 != 0: guarda a1 en *(a0+4+4*i) y 0 en el
// byte a0+52+i (con i = -1 escribe en a0+0 y a0+51: la traduccion no lo evita). Solo si ademas a2 != 0 llama get_game_001363C0 (r) y, si *(*r+48) != 0: llama model_child_get_word_888_or_zero_001557F0(a1) y, si devuelve != 0, llama
// otra vez model_child_get_word_888_or_zero_001557F0(a1) y escribe en resultado+48 los floats (1, 0, 0, 1). Luego (siempre dentro de ese caso) llama get_game_001363C0,
// con *(a1+972) != 0 llama object_bind_source_cache_field_16_0032E730(*(a1+972), *(*r+48)), llama get_game_001363C0 y fighter_call_attached_object_method80_001F62D0(a1, *(*r+48)). Devuelve i.
// Evidencia: traduccion. Confianza: baja.
bool object_insert_in_first_free_slot(Cpu &c, std::uint32_t depth) {
    enter(c, 64, 32);
    move(c, v1, a0);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a1);
    li(c, s0, 0u);
    c.budget -= 7;
    for (;;) {
        li(c, v0, ld32(reg(c, v1) + 4u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            li(c, s0, reg(c, s0) + 1u);
            c.r[v0].d[0] = c.r[s0].sd[0] < 12ll ? 1ull : 0ull;
            c.budget -= 4;
            li(c, v1, reg(c, v1) + 4u);
            if (c.r[v0].d[0] != 0ull) {
                if (c.budget < 0 && preempt(c)) {
                    c.pc = 0x001B768Cu | kUnwind;
                    return true;
                }
                continue;
            }
            li(c, s0, 0u - 1u);
            c.budget -= 1;
            break;
        }
        c.budget -= 2;
        break;
    }
    c.budget -= 2;
    if (c.r[s1].d[0] != 0ull) {
        li(c, v1, reg(c, s0) << 2);
        li(c, v0, reg(c, s0) + reg(c, a0));
        li(c, v1, reg(c, v1) + reg(c, a0));
        st32(reg(c, v1) + 4u, reg(c, s1));
        c.budget -= 6;
        st8(reg(c, v0) + 52u, 0u);
        if (c.r[a2].d[0] != 0ull) {
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001B76DCu);
            li(c, v0, ld32(reg(c, v0)));
            li(c, v0, ld32(reg(c, v0) + 48u));
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                move(c, a0, s1);
                CALL(fn::model_child_get_word_888_or_zero_001557F0, 0x001B76F4u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v0, f32(1.0f));
                    move(c, a0, s1);
                    st32(t + 48u, reg(c, v0));
                    st32(t + 60u, reg(c, v0));
                    st32(t + 52u, 0u);
                    c.budget -= 7;
                    st32(t + 56u, 0u);
                    CALL(fn::model_child_get_word_888_or_zero_001557F0, 0x001B7758u);
                    ld128(align16(t + 48u), c.r[v1]);
                    c.budget -= 3;
                    st128(align16(reg(c, v0) + 48u), c.r[v1]);
                    if (c.budget < 0 && preempt(c)) {
                        c.pc = 0x001B76FCu | kUnwind;
                        return true;
                    }
                }
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x001B7704u);
                li(c, v0, ld32(reg(c, v0)));
                li(c, a0, ld32(reg(c, s1) + 972u));
                c.budget -= 4;
                li(c, a1, ld32(reg(c, v0) + 48u));
                if (c.r[a0].d[0] != 0ull) {
                    c.budget -= 2;
                    CALL(fn::object_bind_source_cache_field_16_0032E730, 0x001B771Cu);
                }
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x001B7724u);
                li(c, v0, ld32(reg(c, v0)));
                li(c, a1, ld32(reg(c, v0) + 48u));
                c.budget -= 4;
                move(c, a0, s1);
                CALL(fn::fighter_call_attached_object_method80_001F62D0, 0x001B7734u);
            }
        }
    }
    c.budget -= 2;
    move(c, v0, s0);
    restore_ra(c, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 5;
    return leave(c, 64);
}

// FUN_001B7A40: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 13EE30, 1523F0, 1557F0, 157E90, 1B8290, 1D8740, 1F6150, 1F62D0, 1FA110, 32E730; 6 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool init_scene_cast_actors_001B7A40(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, v1, ld32(reg(c, a0) + 64u));
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 17;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s0].d[0] = 0ull;
            li(c, s6, sp0 + 180u);
            li(c, s7, sp0 + 184u);
            li(c, s8, sp0 + 188u);
            c.budget -= 4;
L_001B7A94:;
            li(c, v1, ld32(reg(c, s3)));
            li(c, v1, reg(c, v1) + reg(c, s0));
            c.r[v1].d[0] = ld16(reg(c, v1));
            li(c, v1, reg(c, v1) << 2);
            li(c, v1, reg(c, s3) + reg(c, v1));
            li(c, s1, ld32(reg(c, v1) + 4u));
            c.budget -= 8;
            { const bool t = c.r[s1].d[0] == 0ull;  if (t) { goto L_001B7C88; } }
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s1) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x001B7ABCu);
            li(c, v1, 1u);
            c.budget -= 3;
            { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001B7C88; } }
            li(c, v1, ld32(reg(c, s3)));
            li(c, v1, reg(c, v1) + reg(c, s0));
            li(c, v1, ld32(reg(c, v1) + 12u));
            c.budget -= 5;
            { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_001B7C88; } }
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001B7AE4u);
            li(c, v0, ld32(reg(c, v0)));
            li(c, v0, ld32(reg(c, v0) + 48u));
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001B7CA4; } }
            li(c, v0, reg(c, s3) + reg(c, s2));
            c.budget -= 1;
L_001B7AF8:;
            c.r[v0].d[0] = ld8(reg(c, v0) + 52u);
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                li(c, t9, ld32(reg(c, s1) + 276u));
                li(c, t9, ld32(reg(c, t9) + 200u));
                c.budget -= 4;
                c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001B7D2Cu);
                li(c, a1, 1u);
                c.r[a0].d[0] = c.r[s1].d[0];
                c.r[a2].d[0] = 0ull;
                c.r[a3].d[0] = 0ull;
                c.r[t0].d[0] = 0ull;
                c.r[t1].d[0] = c.r[a1].d[0];
                c.budget -= 8;
                c.r[t2].d[0] = 0ull; CALL(fn::release_buffers_00157E90, 0x001B7D4Cu);
                c.budget -= 2;
                li(c, v0, ld32(reg(c, s3)));
                YIELD_AT(0x001B7B08u);
            } else {
                li(c, v0, ld32(reg(c, s3)));
                c.budget -= 1;
            }
            c.budget -= 2;
            { const bool t = c.r[s1].d[0] == 0ull; li(c, s4, reg(c, v0) + reg(c, s0));
                if (!t) {
                    c.r[v0].d[0] = ld8(reg(c, s4) + 6u);
                    c.budget -= 3;
                    if (c.r[v0].d[0] == 0ull) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::character_ensure_created_and_query_method16_001FA110, 0x001B7B24u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, a1, ld32(reg(c, s4) + 12u));
                            c.budget -= 3;
                            if (c.r[a1].d[0] != 0ull) {
                                c.f[12] = 0u;
                                li(c, a0, reg(c, s1) + 704u);
                                c.budget -= 4;
                                c.r[a2].d[0] = 0ull; CALL(fn::motion_play_with_crossfade_001523F0, 0x001B7B48u);
                                c.r[v1].sd[0] = sx(f32(1.0f));
                                li(c, v0, sp0 + 172u);
                                st32(reg(c, v0), reg(c, v1));
                                li(c, v0, sp0 + 164u);
                                st32(sp0 + 160u, 0u);
                                st32(reg(c, v0), 0u);
                                li(c, v1, 1u);
                                li(c, v0, sp0 + 168u);
                                st32(reg(c, v0), 0u);
                                ld128(align16(sp0 + 160u), c.r[v0]);
                                st128(align16(reg(c, s1) + 848u), c.r[v0]);
                                st8(reg(c, s4) + 6u, u8(reg(c, v1)));
                                c.budget -= 12;
                            }
                        }
                    }
                }
            }
            li(c, v0, ld32(reg(c, s3)));
            li(c, v0, reg(c, v0) + reg(c, s0));
            li(c, v0, ld32(reg(c, v0) + 28u));
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                c.r[v0].d[0] = ld16(reg(c, v0) + 12u);
            } else {
                c.r[v0].d[0] = 0ull;
                c.budget -= 1;
            }
            c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, 1u);
                c.budget -= 3;
                if (c.r[v0].d[0] != c.r[v1].d[0]) {
                    li(c, v1, 2u);
                    c.budget -= 3;
                    if (c.r[v0].d[0] != c.r[v1].d[0]) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; li(c, v0, ld32(reg(c, s3)));  if (t) { goto L_001B7BE8; } }
                    }
                    li(c, v0, ld32(reg(c, s1) + 256u));
                    c.budget -= 3;
                    st32(reg(c, v0) + 4u, reg(c, v1));
                } else {
                    li(c, v0, ld32(reg(c, s1) + 256u));
                    c.budget -= 3;
                    st32(reg(c, v0) + 4u, reg(c, v1));
                }
            } else {
                li(c, v0, ld32(reg(c, s1) + 256u));
                st32(reg(c, v0) + 4u, 0u);
                c.budget -= 2;
            }
            li(c, v0, ld32(reg(c, s3)));
            c.budget -= 1;
L_001B7BE8:;
            li(c, a1, reg(c, gp) - 32380u);
            c.r[a2].d[0] = c.r[s1].d[0];
            c.budget -= 4;
            li(c, a0, reg(c, v0) + reg(c, s0)); CALL(fn::object_update_and_read_flags_001B8290, 0x001B7BF8u);
            li(c, t9, ld32(reg(c, s1) + 276u));
            c.r[a0].d[0] = c.r[s1].d[0];
            li(c, t9, ld32(reg(c, t9) + 140u));
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s5].d[0]; VCALL(0x001B7C0Cu);
            li(c, t9, ld32(reg(c, s1) + 276u));
            li(c, t9, ld32(reg(c, t9) + 196u));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001B7C1Cu);
            li(c, t9, ld32(reg(c, s1) + 276u));
            li(c, t9, ld32(reg(c, t9) + 232u));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001B7C2Cu);
            li(c, v0, ld32(reg(c, s3)));
            li(c, v0, reg(c, v0) + reg(c, s0));
            li(c, v0, ld32(reg(c, v0) + 28u));
            c.budget -= 5;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                li(c, s4, ld32(reg(c, v0) + 8u));
            } else {
                c.r[s4].d[0] = 0ull;
                c.budget -= 1;
            }
            c.budget -= 2;
            c.r[a0].d[0] = ld16(reg(c, s1) + 886u); CALL(fn::map_variant_character_id_to_base_001D8740, 0x001B7C54u);
            c.r[a0].d[0] = c.r[v0].d[0] & 65535ull;
            li(c, v1, 3u);
            c.budget -= 4;
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                li(c, t9, ld32(reg(c, s1) + 276u));
                c.r[v0].d[0] = c.r[s4].d[0] & 1ull;
                c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                c.r[a0].d[0] = c.r[s1].d[0];
                li(c, t9, ld32(reg(c, t9) + 188u));
                c.budget -= 7;
                c.r[a1].d[0] = c.r[v0].d[0] ^ 1ull; VCALL(0x001B7D70u);
                c.budget -= 2;
                c.r[v1].d[0] = c.r[s4].d[0] & 2ull;
                YIELD_AT(0x001B7C68u);
            } else {
                c.r[v1].d[0] = c.r[s4].d[0] & 2ull;
                c.budget -= 1;
            }
            c.budget -= 2;
            if (c.r[v1].d[0] != 0ull) {
                li(c, t9, ld32(reg(c, s1) + 276u));
                c.r[a0].d[0] = c.r[s1].d[0];
                li(c, t9, ld32(reg(c, t9) + 208u));
                c.budget -= 5;
                li(c, a1, 1u); VCALL(0x001B7D8Cu);
                c.budget -= 2;
                c.r[v1].d[0] = c.r[s4].d[0] & 4ull;
                YIELD_AT(0x001B7C74u);
            } else {
                c.r[v1].d[0] = c.r[s4].d[0] & 4ull;
                c.budget -= 1;
            }
            c.budget -= 2;
            if (c.r[v1].d[0] != 0ull) {
                c.r[a0].d[0] = c.r[s1].d[0];
                c.budget -= 3;
                c.r[a1].d[0] = 0ull; CALL(fn::fighter_toggle_attached_render_state_001F6150, 0x001B7C88u);
            }
L_001B7C88:;
            li(c, v1, ld32(reg(c, s3) + reparto_de_escena::cantidad_actores));
            li(c, s2, reg(c, s2) + 1u);
            c.r[v1].d[0] = c.r[s2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 32u);  if (t) { YIELD_AT(0x001B7A94u); goto L_001B7A94; } }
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
            RETURN_FRAME(192);
L_001B7CA4:;
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::model_child_get_word_888_or_zero_001557F0, 0x001B7CACu);
            c.budget -= 2;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(f32(1.0f));
                c.r[a0].d[0] = c.r[s1].d[0];
                st32(sp0 + 176u, reg(c, v0));
                st32(reg(c, s8), reg(c, v0));
                st32(reg(c, s6), 0u);
                c.budget -= 7;
                st32(reg(c, s7), 0u); CALL(fn::model_child_get_word_888_or_zero_001557F0, 0x001B7D10u);
                ld128(align16(sp0 + 176u), c.r[v1]);
                c.budget -= 3;
                st128(align16(reg(c, v0) + 48u), c.r[v1]);
                YIELD_AT(0x001B7CB4u);
            }
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001B7CBCu);
            li(c, v0, ld32(reg(c, v0)));
            li(c, a0, ld32(reg(c, s1) + 972u));
            c.budget -= 4;
            { const bool t = c.r[a0].d[0] == 0ull; li(c, a1, ld32(reg(c, v0) + 48u));
                if (!t) {
                    c.budget -= 2;
                    CALL(fn::object_bind_source_cache_field_16_0032E730, 0x001B7CD4u);
                }
            }
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001B7CDCu);
            li(c, v0, ld32(reg(c, v0)));
            li(c, a1, ld32(reg(c, v0) + 48u));
            c.budget -= 4;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::fighter_call_attached_object_method80_001F62D0, 0x001B7CECu);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; li(c, v0, reg(c, s3) + reg(c, s2));  if (t) { YIELD_AT(0x001B7AF8u); goto L_001B7AF8; } }
        }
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
    RETURN_FRAME(192);
}

// FUN_001B8290: llama motion_advance_time_with_end_check_001CFBA0(*(a0+16+4*i), a1) para i = 0..2 (si el puntero no es 0), pone *(a0+8) = *(a0+8) + 0.5 * *a1 (madd de la FPU)
// y, si p = *(a0+28) != 0 y *(p+4) != 0, llama r = camera_track_find_key_above_001591C0(p+16, p+4, a0+8) y con w = *r: si (w & 0x10000000) != 0 llama
// find_entry_00155C10(a2, w & 255) y select_entry_00155B50(a2, (w >> 8) & 15). Luego, si (w & 0x20000000) != 0: *r = 0 y devuelve (w & 0xFF000) >> 12;
// en otro caso devuelve 0. Evidencia: traduccion. Confianza: baja.
bool object_update_and_read_flags(Cpu &c, std::uint32_t depth) {
    enter(c, 112, 96);
    save(c, s5, 80);
    save(c, s4, 64);
    move(c, s5, a0);
    save(c, s3, 48);
    move(c, s4, a1);
    save(c, s2, 32);
    move(c, s3, a2);
    save(c, s1, 16);
    li(c, s2, 0u);
    save(c, s0, 0);
    li(c, s1, 0u);
    move(c, s0, s5);
    c.budget -= 14;
    for (;;) {
        li(c, a0, ld32(reg(c, s0) + 16u));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            move(c, a1, s4);
            CALL(fn::motion_advance_time_with_end_check_001CFBA0, 0x001B82DCu);
            c.budget -= 1;
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 3ll ? 1ull : 0ull;
        c.budget -= 4;
        li(c, s0, reg(c, s0) + 4u);
        if (c.r[v0].d[0] != 0ull) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x001B82C8u | kUnwind;
                return true;
            }
            continue;
        }
        break;
    }
    c.f[1] = ld32(reg(c, s5) + 8u);
    li(c, v0, f32(0.5f));
    c.f[2] = ld32(reg(c, s4));
    c.f[0] = 0u;
    c.f[3] = reg(c, v0);
    c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
    st32(reg(c, s5) + 8u, c.f[0]);
    li(c, v1, ld32(reg(c, s5) + 28u));
    c.budget -= 11;
    bool do_837c = false;
    bool do_8350 = false;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, ld32(reg(c, v1) + 4u));
        c.budget -= 3;
        li(c, a1, reg(c, v1) + 4u);
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, reg(c, v1) + 16u);
            c.budget -= 3;
            li(c, a2, reg(c, s5) + 8u);
            CALL(fn::camera_track_find_key_above_001591C0, 0x001B8334u);
            li(c, s0, ld32(reg(c, v0)));
            move(c, s1, v0);
            c.r[v0].sd[0] = i32(0x10000000u);
            c.r[v0].d[0] = c.r[s0].d[0] & c.r[v0].d[0];
            c.budget -= 6;
            if (c.r[v0].d[0] != 0ull) {
                do_837c = true;
            } else {
                c.r[v0].sd[0] = i32(0x20000000u);
                c.budget -= 1;
                do_8350 = true;
            }
        }
    }
    if (do_837c) {
        c.r[a1].d[0] = c.r[s0].d[0] & 255ull;
        c.budget -= 3;
        move(c, a0, s3);
        CALL(fn::find_entry_00155C10, 0x001B8388u);
        c.r[v0].d[0] = c.r[s0].d[0] & 3840ull;
        move(c, a0, s3);
        li(c, v0, reg(c, v0) >> 8);
        c.budget -= 5;
        c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
        CALL(fn::select_entry_00155B50, 0x001B839Cu);
        c.budget -= 2;
        c.r[v0].sd[0] = i32(0x20000000u);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x001B8350u | kUnwind;
            return true;
        }
        do_8350 = true;
    }
    if (do_8350) {
        c.r[v0].d[0] = c.r[s0].d[0] & c.r[v0].d[0];
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].sd[0] = i32(0x000F0000u);
            st32(reg(c, s1), 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 61440ull;
            c.r[v0].d[0] = c.r[s0].d[0] & c.r[v0].d[0];
            li(c, v0, reg(c, v0) >> 12);
            c.r[s2].d[0] = c.r[v0].d[0] & 65535ull;
            c.budget -= 6;
        }
    }
    c.budget -= 2;
    move(c, v0, s2);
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

// FUN_001B8B80: *out = Vec4 en +672 del objeto a1 (a0 = out, a1 = objeto). Igual que vec4_copy_001FD0B0: escribe (0,0,0,1) y despues
// el valor; a1 queda en 1.0f. Mismo campo +672 que escribe object_store_vec4_in_three_entries_0015CF20. Confianza: baja.
bool vec4_copy_from_object_672(Cpu &c, std::uint32_t) {
    ld128(align16(reg(c, a1) + 672u), c.r[v1]);
    st32(reg(c, a0), 0u);
    st32(reg(c, a0) + 4u, 0u);
    st32(reg(c, a0) + 8u, 0u);
    li(c, a1, f32(1.0f));
    st32(reg(c, a0) + 12u, reg(c, a1));
    c.budget -= 8;
    const std::uint32_t back = reg(c, ra);
    st128(align16(reg(c, a0)), c.r[v1]);
    c.pc = back;
    return true;
}

// ---- bloque 65 ---------------------------------------------------------------------------------------------------------

// object_dispatch_on_kind_and_copy_001D88C0(a0, a1): si *a0 == 0, termina. Escribe sp+96 = 0, sp+100 = 0, sp+104 = 0, sp+108 = 1.0. Con d = *a0: si *(a0+20) < *(d+4), *(a0+20) = (0.0 + *(a0+20)) + 0.5 * *a1
// (a1 tal como llega, leido como puntero); si no, sigue. Luego con k = u16(*a0+10): si k != 0, camera_sample_vec3_keyframes_00159620(sp+80, *(a0+4), sp+124 = k, a0+20), copia 16 bytes de sp+80 a sp+96 y llama
// (*(*(*(a0+16)+32)+16))(*(a0+16), sp+96); despues, con p = *a0 (a1 = p) y m = u16(p+8) (m = 0 si p == 0): si m == 1 o m == 3 sigue; si no, termina. Para m == 3: si u16(p+12) != 0,
// camera_sample_vec3_keyframes_00159620(sp+64, *(a0+8), sp+120 = u16(p+12), a0+20) y copia 16 bytes de sp+64 a sp+96 y a *(a0+16)+48; luego con q = u16(*a0+14): si q < 3 (con signo) termina; si no,
// camera_track_sample_keyed_float_00159270(*(a0+12), sp+116 = q, a0+20, 1) y *(*(a0+16)+64) = f0. Para m == 1: si u16(p+12) == 0 termina; si no, camera_sample_vec3_keyframes_00159620(sp+48, *(a0+8), sp+112 = u16(p+12), a0+20), copia 16 bytes
// de sp+48 a sp+96, invierte el signo del float de sp+104 si u8(a0+24) != 0 y copia sp+96 (16 bytes) a *(a0+16)+48. Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool object_dispatch_on_kind_and_copy(Cpu &c, std::uint32_t depth) {
    enum Lb { L8910, L8924, L8938, L8958, L8964, L899C, L89E4, L89F0, L8A18, L8A58, L8A88, L8A8C };
    enter(c, 128, 32);
    save(c, s1, 16);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    li(c, v1, ld32(reg(c, a0)));
    c.budget -= 7;
    move(c, s1, a0);
    Lb l = L8A88;
    if (c.r[v1].d[0] != 0ull) {
        li(c, s0, t + 104u);
        li(c, v1, f32(1.0f));
        st32(t + 96u, 0u);
        c.f[2] = 0u;
        st32(t + 100u, 0u);
        st32(reg(c, s0), 0u);
        st32(t + 108u, reg(c, v1));
        li(c, v1, ld32(reg(c, s1)));
        c.f[1] = ld32(reg(c, s1) + 20u);
        c.f[0] = ld32(reg(c, v1) + 4u);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 13;
        l = L8910;
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.f[0] = ld32(reg(c, a1));
            li(c, v1, f32(0.5f));
            c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
            c.f[1] = reg(c, v1);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[0]);
            c.budget -= 8;
            st32(reg(c, s1) + 20u, c.f[0]);
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x001D8910u | kUnwind;
                return true;
            }
        }
    }
    for (;;) {
        switch (l) {
        case L8910:
            li(c, v1, ld32(reg(c, s1)));
            c.r[v1].d[0] = ld16(reg(c, v1) + 10u);
            c.budget -= 4;
            if (c.r[v1].d[0] != 0ull) {
                l = L8A18;
                continue;
            }
            li(c, a1, ld32(reg(c, s1)));
            c.budget -= 1;
            l = L8924;
            continue;
        case L8924:
            c.budget -= 2;
            if (c.r[a1].d[0] == 0ull) {
                c.r[a0].d[0] = 0ull;
                c.budget -= 1;
            } else {
                c.budget -= 2;
                c.r[a0].d[0] = ld16(reg(c, a1) + 8u);
            }
            l = L8938;
            continue;
        case L8938:
            li(c, v1, 1u);
            c.budget -= 3;
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                l = L899C;
                continue;
            }
            li(c, v1, 3u);
            c.budget -= 3;
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                l = L8958;
                continue;
            }
            c.budget -= 2;
            l = L89F0;
            continue;
        case L8958:
            c.r[v1].d[0] = ld16(reg(c, a1) + 12u);
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                l = L8A58;
                continue;
            }
            l = L8964;
            continue;
        case L8964:
            li(c, v1, ld32(reg(c, s1)));
            c.r[v1].d[0] = ld16(reg(c, v1) + 14u);
            c.r[at].d[0] = c.r[v1].sd[0] < 3ll ? 1ull : 0ull;
            c.budget -= 5;
            if (c.r[at].d[0] != 0ull) {
                l = L8A88;
                continue;
            }
            st32(t + 116u, reg(c, v1));
            li(c, a1, t + 116u);
            li(c, a0, ld32(reg(c, s1) + 12u));
            li(c, a2, reg(c, s1) + 20u);
            c.budget -= 6;
            li(c, a3, 1u);
            CALL(fn::camera_track_sample_keyed_float_00159270, 0x001D8990u);
            li(c, v1, ld32(reg(c, s1) + 16u));
            c.budget -= 3;
            st32(reg(c, v1) + 64u, c.f[0]);
            l = L89F0;
            continue;
        case L899C:
            c.r[v1].d[0] = ld16(reg(c, a1) + 12u);
            c.budget -= 3;
            if (c.r[v1].d[0] == 0ull) {
                l = L8A88;
                continue;
            }
            c.r[v0].d[0] = c.r[v1].d[0] & 65535ull;
            li(c, a0, t + 48u);
            st32(t + 112u, reg(c, v0));
            li(c, a2, t + 112u);
            li(c, a1, ld32(reg(c, s1) + 8u));
            c.budget -= 7;
            li(c, a3, reg(c, s1) + 20u);
            CALL(fn::camera_sample_vec3_keyframes_00159620, 0x001D89C4u);
            ld128(align16(t + 48u), c.r[v1]);
            st128(align16(t + 96u), c.r[v1]);
            c.r[v1].d[0] = ld8(reg(c, s1) + 24u);
            c.budget -= 5;
            if (c.r[v1].d[0] != 0ull) {
                c.f[0] = ld32(t + 104u);
                c.f[0] = c.f[0] ^ fp::kSign;
                st32(reg(c, s0), c.f[0]);
                c.budget -= 3;
            }
            l = L89E4;
            continue;
        case L89E4:
            li(c, v1, ld32(reg(c, s1) + 16u));
            ld128(align16(t + 96u), c.r[a0]);
            st128(align16(reg(c, v1) + 48u), c.r[a0]);
            c.budget -= 3;
            l = L89F0;
            continue;
        case L89F0:
            c.budget -= 2;
            restore_ra(c, 32);
            l = L8A8C;
            continue;
        case L8A18:
            c.r[v0].d[0] = c.r[v1].d[0] & 65535ull;
            li(c, a0, t + 80u);
            st32(t + 124u, reg(c, v0));
            li(c, a2, t + 124u);
            li(c, a1, ld32(reg(c, s1) + 4u));
            c.budget -= 7;
            li(c, a3, reg(c, s1) + 20u);
            CALL(fn::camera_sample_vec3_keyframes_00159620, 0x001D8A34u);
            ld128(align16(t + 80u), c.r[v0]);
            st128(align16(t + 96u), c.r[v0]);
            li(c, a0, ld32(reg(c, s1) + 16u));
            li(c, t9, ld32(reg(c, a0) + 32u));
            li(c, t9, ld32(reg(c, t9) + 16u));
            c.budget -= 7;
            li(c, a1, t + 96u);
            if (!jalv(c, 0x001D8A50u, depth)) return true;
            c.budget -= 2;
            li(c, a1, ld32(reg(c, s1)));
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x001D8924u | kUnwind;
                return true;
            }
            l = L8924;
            continue;
        case L8A58:
            c.r[v0].d[0] = c.r[v1].d[0] & 65535ull;
            li(c, a0, t + 64u);
            st32(t + 120u, reg(c, v0));
            li(c, a2, t + 120u);
            li(c, a1, ld32(reg(c, s1) + 8u));
            c.budget -= 7;
            li(c, a3, reg(c, s1) + 20u);
            CALL(fn::camera_sample_vec3_keyframes_00159620, 0x001D8A74u);
            ld128(align16(t + 64u), c.r[a0]);
            st128(align16(t + 96u), c.r[a0]);
            li(c, v1, ld32(reg(c, s1) + 16u));
            c.budget -= 5;
            st128(align16(reg(c, v1) + 48u), c.r[a0]);
            if (c.budget < 0 && preempt(c)) {
                c.pc = 0x001D8964u | kUnwind;
                return true;
            }
            l = L8964;
            continue;
        case L8A88:
            restore_ra(c, 32);
            c.budget -= 1;
            l = L8A8C;
            continue;
        case L8A8C:
            restore(c, s1, 16);
            restore(c, s0, 0);
            c.budget -= 4;
            return leave(c, 128);
        }
    }
}

// FUN_001DC2D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 137CA0, 145500, 145530, 14F060, 14F080, 1B0DF0, 1CC8C0, 1CE8B0, 1CF190, 1CF330, 1CF5B0, 3239D0, 323F00; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool update_scene_camera_streams_and_sounds_001DC2D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 448u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0];
    c.f[20] = c.f[12];
    c.budget -= 16;
    st8(sp0 + 176u, u8(0u)); CALL(fn::update_scene_camera_actors_and_effects_001B0DF0, 0x001DC310u);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = 1ull;
        st8(sp0 + 176u, u8(reg(c, v0)));
        c.budget -= 2;
    }
    li(c, v1, ld32(reg(c, s0) + escena_combate::id_flujo_b));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x001DC338u);
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x001DC340u);
        li(c, a0, ld32(reg(c, s0) + escena_combate::id_flujo_b));
        c.budget -= 3;
        { const bool t = c.r[a0].sd[0] < 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
            if (!t) {
                li(c, v0, ld32(reg(c, v0) + 4u));
                li(c, v1, reg(c, a0) << 2);
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v1, reg(c, v1) << 3);
                c.budget -= 6;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_state_ready_001CF190, 0x001DC364u);
                c.budget -= 2;
                c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
            } else {
                c.r[v0].d[0] = 0ull;
                c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                c.budget -= 2;
            }
        }
        c.budget -= 2;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001DC384u);
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001DC38Cu);
            li(c, a0, ld32(reg(c, s0) + escena_combate::id_flujo_b));
            c.budget -= 3;
            { const bool t = c.r[a0].sd[0] < 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
                if (!t) {
                    li(c, v0, ld32(reg(c, v0) + 4u));
                    li(c, v1, reg(c, a0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 3);
                    c.budget -= 6;
                    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_busy_001CF330, 0x001DC3B0u);
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                } else {
                    c.r[v0].d[0] = 0ull;
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    c.budget -= 2;
                }
            }
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001DC3CC; } }
        }
        st8(sp0 + 176u, u8(0u));
        c.budget -= 1;
    }
L_001DC3CC:;
    li(c, a2, ld32(reg(c, s0) + escena_combate::tarea_escenario_224));
    c.budget -= 3;
    if (c.r[a2].d[0] != 0ull) {
        c.r[a1].d[0] = ld16(reg(c, a2) + tarea_escenario::cantidad_vectores_camara);
        c.r[a0].sd[0] = sx(f32(1.0f));
        li(c, v1, sp0 + 436u);
        li(c, v0, sp0 + 440u);
        c.f[1] = 0u;
        st32(sp0 + 432u, 0u);
        c.f[0] = reg(c, a0);
        st32(reg(c, v1), 0u);
        st32(reg(c, v0), 0u);
        c.budget -= 11;
        { const bool t = c.r[a1].sd[0] <= 0; st32(sp0 + 444u, reg(c, a0));
            if (t) {
                c.r[a0].sd[0] = sx(0x3C230000u);
                c.r[t1].d[0] = ld16(reg(c, a2) + tarea_escenario::id_escenario);
                c.r[a0].d[0] = c.r[a0].d[0] | 55050ull;  // = 0.01f
                c.r[a1].sd[0] = sx(f32(800.0f));
                c.f[4] = reg(c, a0);
                c.r[a3].sd[0] = sx(0x00490000u);
                c.r[t0].sd[0] = sx(0x00490000u);
                li(c, a3, reg(c, a3) - 19614u);
                st32(sp0 + 348u, c.f[0]);
                c.r[a0].sd[0] = sx(f32(600.0f));
                c.f[0] = reg(c, a0);
                li(c, t0, reg(c, t0) - 19616u);
                c.r[a2].sd[0] = sx(0x00490000u);
                li(c, a0, reg(c, t1) << 3);
                li(c, a2, reg(c, a2) - 19612u);
                li(c, a0, reg(c, a0) - reg(c, t1));
                li(c, a0, reg(c, a0) << 2);
                c.f[2] = reg(c, a1);
                li(c, t0, reg(c, t0) + reg(c, a0));
                li(c, a1, reg(c, a3) + reg(c, a0));
                c.r[a1].sd[0] = i16(ld16(reg(c, a1)));
                li(c, a0, reg(c, a2) + reg(c, a0));
                c.r[a2].sd[0] = i16(ld16(reg(c, t0)));
                c.r[a0].sd[0] = i16(ld16(reg(c, a0)));
                c.f[1] = reg(c, a1);
                c.f[3] = reg(c, a2);
                c.f[1] = fp::cvt_s_w(c.f[1]);
                st32(sp0 + 340u, c.f[1]);
                c.f[1] = reg(c, a0);
                c.f[3] = fp::cvt_s_w(c.f[3]);
                c.f[1] = fp::cvt_s_w(c.f[1]);
                st32(sp0 + 336u, c.f[3]);
                st32(sp0 + 344u, c.f[1]);
                ld128(align16(sp0 + 336u), c.r[a0]);
                st128(align16(sp0 + 432u), c.r[a0]);
                c.f[5] = ld32(sp0 + 432u);
                c.f[3] = ld32(reg(c, v0));
                c.f[1] = ld32(reg(c, v1));
                c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                st32(sp0 + 432u, c.f[4]);
                st32(reg(c, v0), c.f[2]);
                c.budget -= 45;
                st32(reg(c, v1), c.f[0]);
                YIELD_AT(0x001DC458u);
            } else {
                li(c, a0, ld32(reg(c, a2) + tarea_escenario::puntero_vectores_camara));
                ld128(align16(reg(c, a0)), c.r[a0]);
                st128(align16(sp0 + 432u), c.r[a0]);
                c.f[0] = ld32(sp0 + 432u);
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                c.budget -= 7;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.f[0] = ld32(reg(c, gp) - 31704u);
                    c.budget -= 3;
                    st32(sp0 + 432u, c.f[0]);
                    YIELD_AT(0x001DC420u);
                }
                c.f[0] = ld32(sp0 + 436u);
                c.f[1] = 0u;
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                c.budget -= 6;
                if ((c.fcr31 & kFpuCondition) != 0) {
                    c.f[0] = ld32(reg(c, gp) - 31700u);
                    c.budget -= 3;
                    st32(reg(c, v1), c.f[0]);
                    YIELD_AT(0x001DC438u);
                }
                c.f[0] = ld32(sp0 + 440u);
                c.f[1] = 0u;
                fpu_compare(c, fp::key(c.f[1]) == fp::key(c.f[0]));
                c.budget -= 6;
                if (!(!(c.fcr31 & kFpuCondition))) {
                    c.f[0] = ld32(reg(c, gp) - 31696u);
                    st32(reg(c, v0), c.f[0]);
                    c.budget -= 2;
                }
            }
        }
        ld128(align16(sp0 + 432u), c.r[v1]);
        li(c, v0, ld32(reg(c, s0) + escena_combate::tarea_escenario_224));
        st128(align16(reg(c, v0) + tarea_escenario::vector_camara), c.r[v1]);
        c.budget -= 3;
    }
    c.r[v0].d[0] = ld8(reg(c, s0) + 289u);
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v1, ld32(reg(c, s0) + 176u));
        c.budget -= 3;
        if (c.r[v1].d[0] != 0ull) {
            li(c, v0, ld32(reg(c, v1)));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x00480000u);
                c.f[1] = ld32(reg(c, v1) + 8u);
                c.f[0] = ld32(reg(c, v0) - 25512u);
                fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
                c.budget -= 6;
                if (!(!(c.fcr31 & kFpuCondition))) {
                    li(c, s1, ld32(reg(c, s0) + escena_combate::id_flujo_b));
                    li(c, v0, 0u - 1u);
                    c.budget -= 4;
                    if (c.r[s1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        CALL(fn::get_game_001363C0, 0x001DC4B8u);
                        c.budget -= 2;
                        CALL(fn::get_game_001363C0, 0x001DC4C0u);
                        c.budget -= 2;
                        { const bool t = c.r[s1].sd[0] >= 0; li(c, s2, ld32(reg(c, v0) + juego::reproductor_flujos));
                            if (t) {
                                c.r[v0].sd[0] = sx(f32(1.0f));
                                c.r[a0].d[0] = c.r[s2].d[0];
                                c.f[12] = reg(c, v0);
                                c.budget -= 5;
                                c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::stream_player_set_volume_001CE8B0, 0x001DC5D0u);
                                li(c, v0, ld32(reg(c, s2) + 4u));
                                li(c, v1, reg(c, s1) << 2);
                                li(c, v1, reg(c, v1) + reg(c, s1));
                                c.r[a1].d[0] = 0ull;
                                li(c, v1, reg(c, v1) << 3);
                                c.f[12] = 0u;
                                c.budget -= 8;
                                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_fade_001CF5B0, 0x001DC5F0u);
                                c.budget -= 2;
                                li(c, v0, 1u);
                                YIELD_AT(0x001DC4CCu);
                            } else {
                                li(c, v0, 1u);
                                c.budget -= 1;
                            }
                        }
                        st8(reg(c, s0) + 289u, u8(reg(c, v0)));
                        c.budget -= 1;
                    }
                }
                li(c, v0, ld32(reg(c, s0) + 176u));
                c.r[v1].d[0] = ld16(reg(c, v0) + 12u);
                c.r[v0].d[0] = ld16(reg(c, v0) + 14u);
                c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 6;
                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001DC634; } }
                c.budget -= 2;
                { const bool t = 0ull == 0ull; st8(sp0 + 176u, u8(0u));  if (t) { goto L_001DC634; } }
            }
        }
        c.f[1] = ld32(reg(c, s0) + escena_combate::temporizador);
        c.f[0] = 0u;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[20]);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 7;
        { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s0) + escena_combate::temporizador, c.f[1]);
            if (!t) {
                c.budget -= 2;
                li(c, s1, ld32(reg(c, s0) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DC61Cu);
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x001DC624u);
                c.budget -= 2;
                { const bool t = c.r[s1].sd[0] >= 0; li(c, s2, ld32(reg(c, v0) + juego::reproductor_flujos));
                    if (t) {
                        c.r[v0].sd[0] = sx(f32(1.0f));
                        c.r[a0].d[0] = c.r[s2].d[0];
                        c.f[12] = reg(c, v0);
                        c.budget -= 5;
                        c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::stream_player_set_volume_001CE8B0, 0x001DC8F4u);
                        li(c, v0, ld32(reg(c, s2) + 4u));
                        li(c, v1, reg(c, s1) << 2);
                        li(c, v1, reg(c, v1) + reg(c, s1));
                        c.r[a1].d[0] = 0ull;
                        li(c, v1, reg(c, v1) << 3);
                        c.f[12] = 0u;
                        c.budget -= 8;
                        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_fade_001CF5B0, 0x001DC914u);
                        c.budget -= 2;
                        li(c, v0, 1u);
                        YIELD_AT(0x001DC630u);
                    } else {
                        li(c, v0, 1u);
                        c.budget -= 1;
                    }
                }
                st8(reg(c, s0) + 289u, u8(reg(c, v0)));
                c.budget -= 1;
            }
        }
    }
L_001DC634:;
    li(c, a0, ld32(reg(c, s0) + escena_combate::banco_sonidos));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, a2, ld32(reg(c, s0) + escena_combate::reparto_escena));
        li(c, v1, ld32(reg(c, gp) - 31692u));
        li(c, a1, ld32(reg(c, gp) - 31692u));
        li(c, v0, ld32(reg(c, a2) + 64u));
        c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 7;
        { const bool t = c.r[at].d[0] == 0ull; c.r[a3].d[0] = 0ull;
            if (!t) {
                li(c, v0, ld32(reg(c, a2)));
                li(c, v1, reg(c, a1) << 5);
                li(c, v0, reg(c, v0) + reg(c, v1));
                c.r[a3].d[0] = ld16(reg(c, v0) + 4u);
                c.budget -= 4;
            }
        }
        c.budget -= 2;
        if (c.r[a3].d[0] != 0ull) {
            c.r[a1].d[0] = c.r[a3].d[0] & 65535ull;
            c.r[v0].d[0] = c.r[a1].sd[0] < 100ll ? 1ull : 0ull;
            c.budget -= 4;
            if (c.r[v0].d[0] != 0ull) {
                li(c, a2, 127u);
                c.budget -= 3;
                li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x001DC928u);
                c.budget -= 2;
                li(c, a1, ld32(reg(c, s0) + escena_combate::reparto_escena));
                YIELD_AT(0x001DC6C4u);
            } else {
                c.r[v0].d[0] = c.r[a1].sd[0] < 200ll ? 1ull : 0ull;
                c.budget -= 3;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[v0].d[0] = ld16(reg(c, s0) + escena_combate::indice_luchador_activo);
                    li(c, a1, reg(c, a1) - 100u);
                    li(c, a2, 127u);
                    li(c, v0, reg(c, v0) << 2);
                    li(c, v0, reg(c, v0) + reg(c, s0));
                    li(c, v0, ld32(reg(c, v0) + 256u));
                    li(c, a0, ld32(reg(c, v0) + luchador::banco_voces));
                    c.budget -= 9;
                    li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x001DC954u);
                    c.budget -= 2;
                    YIELD_AT(0x001DC6C0u);
                } else {
                    c.r[at].d[0] = c.r[a1].sd[0] < 300ll ? 1ull : 0ull;
                    c.budget -= 3;
                    if (c.r[at].d[0] != 0ull) {
                        c.r[v0].d[0] = ld16(reg(c, s0) + escena_combate::indice_luchador_activo);
                        li(c, a1, reg(c, a1) - 200u);
                        li(c, a2, 127u);
                        li(c, v0, reg(c, v0) << 2);
                        li(c, v0, reg(c, v0) + reg(c, s0));
                        li(c, v0, ld32(reg(c, v0) + 256u));
                        li(c, a0, ld32(reg(c, v0) + luchador::banco_sonidos));
                        c.budget -= 9;
                        li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x001DC6C0u);
                    }
                }
                li(c, a1, ld32(reg(c, s0) + escena_combate::reparto_escena));
                c.budget -= 1;
            }
            li(c, v1, ld32(reg(c, gp) - 31688u));
            li(c, v0, ld32(reg(c, a1) + 64u));
            c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[at].d[0] == 0ull; li(c, a0, ld32(reg(c, gp) - 31688u));
                if (!t) {
                    li(c, v0, ld32(reg(c, a1)));
                    li(c, v1, reg(c, a0) << 5);
                    li(c, v0, reg(c, v0) + reg(c, v1));
                    st16(reg(c, v0) + 4u, u16(0u));
                    c.budget -= 4;
                }
            }
        }
        li(c, a1, ld32(reg(c, s0) + escena_combate::reparto_escena));
        li(c, v1, ld32(reg(c, gp) - 31684u));
        li(c, a0, ld32(reg(c, gp) - 31684u));
        li(c, v0, ld32(reg(c, a1) + 64u));
        c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 7;
        { const bool t = c.r[at].d[0] == 0ull; c.r[a2].d[0] = 0ull;
            if (!t) {
                li(c, v0, ld32(reg(c, a1)));
                li(c, v1, reg(c, a0) << 5);
                li(c, v0, reg(c, v0) + reg(c, v1));
                c.r[a2].d[0] = ld16(reg(c, v0) + 4u);
                c.budget -= 4;
            }
        }
        c.budget -= 2;
        if (c.r[a2].d[0] != 0ull) {
            li(c, v0, ld32(reg(c, s0) + escena_combate::luchador_a));
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.r[v1].d[0] = ld16(reg(c, v0) + 1078u);
                li(c, v0, 15u);
                c.budget -= 4;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, a0, ld32(reg(c, s0) + escena_combate::banco_sonidos));
                    c.r[a1].d[0] = c.r[a2].d[0] & 65535ull;
                    li(c, a2, 127u);
                    c.budget -= 5;
                    li(c, a3, 64u); CALL(fn::sound_bank_play_001CC8C0, 0x001DC74Cu);
                    li(c, a1, ld32(reg(c, s0) + escena_combate::reparto_escena));
                    li(c, v1, ld32(reg(c, gp) - 31680u));
                    li(c, v0, ld32(reg(c, a1) + 64u));
                    c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    { const bool t = c.r[at].d[0] == 0ull; li(c, a0, ld32(reg(c, gp) - 31680u));
                        if (!t) {
                            li(c, v0, ld32(reg(c, a1)));
                            li(c, v1, reg(c, a0) << 5);
                            li(c, v0, reg(c, v0) + reg(c, v1));
                            st16(reg(c, v0) + 4u, u16(0u));
                            c.budget -= 4;
                        }
                    }
                }
            }
        }
    }
    c.r[s5].d[0] = 0ull;
    c.r[s4].d[0] = c.r[s0].d[0];
    li(c, s3, sp0 + 276u);
    li(c, s2, sp0 + 280u);
    li(c, s6, sp0 + 284u);
    li(c, s7, sp0 + 260u);
    li(c, s8, sp0 + 264u);
    c.budget -= 7;
    { bool again;
    do {
        li(c, s1, ld32(reg(c, s4) + 256u));
        c.budget -= 3;
        if (c.r[s1].d[0] != 0ull) {
            c.r[v1].d[0] = ld16(reg(c, s1) + 1078u);
            li(c, v0, 4u);
            c.budget -= 4;
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                c.r[v0].sd[0] = sx(0x003E0000u);
                li(c, a1, ld32(reg(c, v0) - 84u));
                c.budget -= 4;
                li(c, a0, reg(c, s1) + 192u); CALL(fn::model_find_part_by_32_bytes_0014F080, 0x001DC7BCu);
                c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
                c.budget -= 3;
                li(c, a0, reg(c, s1) + 192u); CALL(fn::get_272_byte_element_at_868_0014F060, 0x001DC7C8u);
                li(c, a1, reg(c, v0) + 64u);
                c.budget -= 3;
                li(c, a0, sp0 + 192u); CALL(fn::mat4_copy_00137CA0, 0x001DC7D4u);
                c.budget -= 2;
                li(c, a0, sp0 + 192u); CALL(fn::get_address_at_offset_48_00145530, 0x001DC7DCu);
                c.budget -= 2;
                c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::vec4_set_origin_00145500, 0x001DC7E4u);
                li(c, a0, sp0 + 368u);
                c.budget -= 3;
                li(c, a1, sp0 + 192u); CALL(fn::mat4_copy_00137CA0, 0x001DC7F0u);
                c.r[v0].sd[0] = sx(f32(0.5f));
                c.r[v1].sd[0] = sx(f32(1.0f));
                st32(reg(c, s3), reg(c, v0));
                li(c, a0, sp0 + 256u);
                li(c, v0, sp0 + 268u);
                st32(reg(c, s2), 0u);
                st32(sp0 + 272u, reg(c, v1));
                st32(reg(c, s6), reg(c, v1));
                st32(reg(c, v0), reg(c, v1));
                ld128(align16(sp0 + 272u), c.r[v0]);
                st32(sp0 + 256u, 0u);
                st32(reg(c, s7), 0u);
                st32(reg(c, s8), 0u);
                c.budget -= 15;
                st128(align16(sp0 + 256u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x001DC82Cu);
                c.r[v1].sd[0] = sx(f32(1.0f));
                li(c, v0, sp0 + 300u);
                st32(reg(c, v0), reg(c, v1));
                li(c, a0, sp0 + 304u);
                li(c, v0, sp0 + 292u);
                st32(sp0 + 288u, 0u);
                st32(reg(c, v0), 0u);
                li(c, a1, sp0 + 288u);
                li(c, v0, sp0 + 296u);
                li(c, a2, sp0 + 368u);
                st32(reg(c, v0), 0u);
                ld128(align16(sp0 + 256u), c.r[v0]);
                c.budget -= 14;
                st128(align16(sp0 + 288u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x001DC864u);
                c.r[v1].sd[0] = sx(f32(1.0f));
                li(c, v0, sp0 + 364u);
                st32(reg(c, v0), reg(c, v1));
                li(c, v0, sp0 + 356u);
                st32(sp0 + 352u, 0u);
                st32(reg(c, v0), 0u);
                li(c, v0, sp0 + 360u);
                st32(reg(c, v0), 0u);
                ld128(align16(sp0 + 304u), c.r[v0]);
                st128(align16(sp0 + 352u), c.r[v0]);
                li(c, a0, ld32(reg(c, s1) + 3584u));
                c.budget -= 13;
                if (c.r[a0].d[0] != 0ull) {
                    li(c, t9, ld32(reg(c, a0) + 168u));
                    c.r[v0].sd[0] = sx(f32(0.5f));
                    c.f[12] = reg(c, v0);
                    li(c, t9, ld32(reg(c, t9) + 44u));
                    c.budget -= 6;
                    li(c, a1, sp0 + 352u); VCALL(0x001DC8B0u);
                }
            }
        }
        li(c, s5, reg(c, s5) + 1u);
        c.r[v0].d[0] = c.r[s5].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s4, reg(c, s4) + 4u);
        if (again) { YIELD_AT(0x001DC790u); }
    } while (again); }
    c.r[v0].d[0] = ld8(sp0 + 176u);
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = ld8(reg(c, s0) + 287u);
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.budget -= 2;
            li(c, v0, 1u);
            c.r[ra].d[0] = ld64(sp0 + 160u);
            c.f[20] = ld32(sp0);
            ld128(align16(sp0 + 144u), c.r[s8]);
            ld128(align16(sp0 + 128u), c.r[s7]);
            ld128(align16(sp0 + 112u), c.r[s6]);
            ld128(align16(sp0 + 96u), c.r[s5]);
            ld128(align16(sp0 + 80u), c.r[s4]);
            ld128(align16(sp0 + 64u), c.r[s3]);
            ld128(align16(sp0 + 48u), c.r[s2]);
            ld128(align16(sp0 + 32u), c.r[s1]);
            ld128(align16(sp0 + 16u), c.r[s0]);
            c.budget -= 13;
            RETURN_FRAME(448);
        }
    }
    st8(reg(c, s0) + 287u, u8(0u));
    c.r[v0].d[0] = 0ull;
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 13;
    RETURN_FRAME(448);
}

// ---- bloque 86 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_001DCBE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100400, 1363C0, 153E90, 153FE0, 154110, 154200, 1588C0, 161630, 188A10, 188AC0, 188F20, 1892C0, 1B6F00, 1B72E0, 1B7670, 1B7A40, 1B81D0, 1CC980, 1CE930, 1CEAA0, 1CF0F0, 1CF190, 1CF330, 1CF3B0, 1CF5B0, 1DBF20, 1DC2D0, 1DE630, 1F6D90, 1FA110, 1FAB80, 2A7D30, 2AF7A0, 3189D0, 32FE80; 21 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool run_match_intro_sequence_001DCBE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(0x00460000u);
    st64(sp0 + 160u, c.r[ra].d[0]);
    c.r[v0].sd[0] = sx(0x00460000u);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    li(c, s8, sp0 + 208u);
    st128(align16(sp0 + 112u), c.r[s6]);
    li(c, s7, sp0 + 192u);
    st128(align16(sp0 + 96u), c.r[s5]);
    c.r[s6].d[0] = 1ull;
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st32(sp0 + 8u, c.f[22]);
    c.r[s0].d[0] = 0ull;
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.f[21] = ld32(reg(c, v1) + 21720u);
    c.f[20] = ld32(reg(c, v0) + 21712u);
    c.f[22] = c.f[12];
    c.budget -= 24;
L_001DCC40:;
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v1, paso_intro_combate::anima_cambio_bando);
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0]; c.r[s5].d[0] = 0ull;  if (t) { goto L_001DD4F8; } }
    li(c, v1, paso_intro_combate::espera_dialogo_cambio);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD47C; } }
    li(c, v1, paso_intro_combate::reproduce_voz_cambio);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD3CC; } }
    li(c, v1, paso_intro_combate::espera_voz_cambio);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD368; } }
    li(c, v1, paso_intro_combate::espera_fundido_salida);
    c.budget -= 3;
    if (c.r[v0].d[0] == c.r[v1].d[0]) {
        li(c, v1, ld32(reg(c, s1) + escena_combate::fundido_pantalla_240));
        c.r[v0].sd[0] = sx(0x00510000u);
        li(c, a0, ld32(reg(c, v1)));
        c.budget -= 5;
        c.f[12] = ld32(reg(c, v0) + 5904u); CALL(fn::screen_fade_update_00188AC0, 0x001DD34Cu);
        li(c, v0, ld32(reg(c, s1) + escena_combate::fundido_pantalla_240));
        c.budget -= 3;
        li(c, a0, ld32(reg(c, v0))); CALL(fn::screen_fade_is_done_00188A10, 0x001DD358u);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DDAB8; } }
        c.budget -= 2;
        { const bool t = 0ull == 0ull; c.r[s0].d[0] = 1ull;  if (t) { goto L_001DD558; } }
    }
    li(c, v1, 30u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD2C0; } }
    li(c, v1, 25u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD1D8; } }
    li(c, v1, 15u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD1D8; } }
    li(c, v1, 24u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD1B4; } }
    li(c, v1, 14u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD1B4; } }
    li(c, v1, 23u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD044; } }
    li(c, v1, 13u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD044; } }
    li(c, v1, 22u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD024; } }
    li(c, v1, 12u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DD024; } }
    li(c, v1, 21u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DCFD8; } }
    li(c, v1, 11u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DCFD8; } }
    li(c, v1, 10u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DCE24; } }
    li(c, v1, 20u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DCE24; } }
    li(c, v1, 2u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DCDBC; } }
    li(c, v1, 1u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == c.r[v1].d[0];  if (t) { goto L_001DCD5C; } }
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        { const bool t = 0ull == 0ull; li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));  if (t) { goto L_001DD540; } }
    }
    li(c, v0, ld32(reg(c, s1) + escena_combate::id_voz_a));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s1) + escena_combate::id_voz_a);  if (t) { goto L_001DD584; } }
L_001DCD50:;
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));
    c.budget -= 3;
L_001DCD5C:;
    li(c, v1, ld32(reg(c, s1) + escena_combate::fundido_pantalla_240));
    c.r[v0].sd[0] = sx(0x00510000u);
    li(c, a0, ld32(reg(c, v1)));
    c.budget -= 5;
    c.f[12] = ld32(reg(c, v0) + 5904u); CALL(fn::screen_fade_update_00188AC0, 0x001DCD70u);
    li(c, a0, ld32(reg(c, s1) + escena_combate::banco_sonidos));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[s0].d[0] = 1ull;
        if (!t) {
            c.budget -= 2;
            CALL(fn::sound_bank_load_step_return_pending_001CC980, 0x001DCD84u);
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DD558; } }
        }
    }
    li(c, v0, ld32(reg(c, s1) + escena_combate::fundido_pantalla_240));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, v0))); CALL(fn::screen_fade_is_done_00188A10, 0x001DCD98u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001DD558; } }
    c.r[v0].d[0] = ld8(reg(c, s1) + escena_combate::bandera_cambio_bando);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s1].d[0];
        c.budget -= 3;
        c.r[a1].d[0] = 0ull; CALL(fn::scene_show_dialogue_line_for_side_001DBF20, 0x001DD698u);
        li(c, v0, 101u);
        c.budget -= 3;
        { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { YIELD_AT(0x001DD558u); goto L_001DD558; } }
    }
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DCDBC:;
    li(c, v0, ld32(reg(c, s1) + escena_combate::controlador_camara_80));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = 1ull;  if (t) { goto L_001DD558; } }
    c.r[v0].sd[0] = sx(0x00510000u);
    c.f[0] = ld32(reg(c, v0) + 5904u);
    st32(sp0 + 268u, c.f[0]);
    li(c, a0, ld32(reg(c, s1) + escena_combate::controlador_camara_80));
    c.budget -= 6;
    li(c, a1, sp0 + 268u); CALL(fn::camera_rig_advance_animation_001588C0, 0x001DCDE0u);
    li(c, v1, ld32(reg(c, s1) + escena_combate::controlador_camara_80));
    li(c, v0, ld32(reg(c, v1) + controlador_camara::animacion));
    c.budget -= 4;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001DD6A4; } }
    c.f[1] = ld32(reg(c, v1) + controlador_camara::tiempo);
    c.f[0] = ld32(reg(c, v0) + 4u);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.budget -= 5;
    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001DD6A4; } }
    c.r[v0].d[0] = 0ull;
    c.budget -= 1;
L_001DCE08:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DD6AC; } }
    c.r[v0].d[0] = ld8(reg(c, s1) + 287u);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001DD558; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st8(reg(c, s1) + 287u, u8(0u));  if (t) { goto L_001DD6B0; } }
L_001DCE24:;
    li(c, v1, ld32(reg(c, s1) + escena_combate::id_flujo_b));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s0].d[0] = 1ull;
        if (!t) {
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001DCE3Cu);
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x001DCE44u);
            li(c, a0, ld32(reg(c, s1) + escena_combate::id_flujo_b));
            c.budget -= 3;
            { const bool t = c.r[a0].sd[0] < 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
                if (!t) {
                    li(c, v0, ld32(reg(c, v0) + 4u));
                    li(c, v1, reg(c, a0) << 2);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 3);
                    c.budget -= 6;
                    li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_state_ready_001CF190, 0x001DCE68u);
                    c.budget -= 2;
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                } else {
                    c.r[v0].d[0] = 0ull;
                    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    c.budget -= 2;
                }
            }
            c.budget -= 2;
            { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DD558; } }
        }
    }
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    c.r[s3].d[0] = 0ull;
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s1) + reg(c, v0));
    li(c, a0, ld32(reg(c, v0) + 256u));
    c.budget -= 7;
    li(c, s2, reg(c, v0) + 256u); CALL(fn::fighter_sounds_still_loading_002A7D30, 0x001DCE9Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s3].d[0] = 1ull;
        c.budget -= 1;
    }
    li(c, v0, ld32(reg(c, s2)));
    c.budget -= 3;
    li(c, a0, reg(c, v0) + 192u); CALL(fn::character_ensure_created_and_query_method16_001FA110, 0x001DCEB4u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s3].d[0] = 1ull;
        c.budget -= 1;
    }
    c.budget -= 2;
    if (c.r[s3].d[0] == 0ull) {
        li(c, a2, ld32(reg(c, s2)));
        c.r[a1].d[0] = 0ull;
        c.budget -= 4;
        li(c, a0, reg(c, a2) + 192u); CALL(fn::fighter_model_init_parts_and_aura_001F6D90, 0x001DD714u);
        c.budget -= 2;
        YIELD_AT(0x001DCEC8u);
    }
    c.budget -= 2;
    { const bool t = c.r[s3].d[0] != 0ull;  if (t) { goto L_001DD558; } }
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    c.r[s5].d[0] = 1ull;
    li(c, s3, reg(c, v0) + 1u);
    li(c, v0, reg(c, s3) << 2);
    li(c, v0, reg(c, s1) + reg(c, v0));
    li(c, s2, ld32(reg(c, v0) + 196u));
    c.budget -= 8;
    { const bool t = c.r[s2].d[0] == 0ull; c.r[s4].d[0] = 0ull;
        if (!t) {
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s2) + 8u)); CALL(fn::memory_alloc_from_global_heap_00100270, 0x001DCEF8u);
            c.r[v1].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
            li(c, v1, reg(c, v1) << 2);
            li(c, v1, reg(c, s1) + reg(c, v1));
            st32(reg(c, v1) + 216u, reg(c, v0));
            c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
            li(c, v0, reg(c, v0) << 2);
            li(c, v0, reg(c, s1) + reg(c, v0));
            li(c, a1, ld32(reg(c, v0) + 216u));
            c.budget -= 10;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::decompress_then_10f6e0_001892C0, 0x001DCF20u);
            li(c, v0, ld32(reg(c, s1) + escena_combate::tabla_entradas));
            li(c, v1, reg(c, s3) << 3);
            li(c, v1, reg(c, v1) + reg(c, s3));
            li(c, s2, reg(c, v1) << 2);
            c.budget -= 6;
            li(c, a0, reg(c, v0) + reg(c, s2)); CALL(fn::clear_fields_then_154ca0_00154110, 0x001DCF38u);
            c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
            li(c, v1, ld32(reg(c, s1) + escena_combate::tabla_entradas));
            li(c, v0, reg(c, v0) << 2);
            li(c, v0, reg(c, s1) + reg(c, v0));
            li(c, a1, ld32(reg(c, v0) + 216u));
            c.budget -= 7;
            li(c, a0, reg(c, v1) + reg(c, s2)); CALL(fn::request_bind_header_00153FE0, 0x001DCF54u);
            li(c, v0, reg(c, s3) << 1);
            li(c, v1, ld32(reg(c, s1) + escena_combate::tabla_entradas));
            li(c, v0, reg(c, s1) + reg(c, v0));
            c.r[a2].d[0] = 0ull;
            c.r[v0].d[0] = ld16(reg(c, v0) + 276u);
            li(c, a0, reg(c, v1) + reg(c, s2));
            li(c, v0, reg(c, v0) + 10u);
            c.budget -= 9;
            c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; CALL(fn::find_file_entry_by_id_occurrence_00153E90, 0x001DCF78u);
            c.r[s4].d[0] = c.r[v0].d[0];
            c.budget -= 1;
        }
    }
    li(c, v1, reg(c, s3) << 1);
    li(c, v0, 255u);
    li(c, v1, reg(c, s1) + reg(c, v1));
    c.r[v1].d[0] = ld16(reg(c, v1) + 276u);
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_001DD71C; } }
L_001DCF94:;
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DCFC8; } }
    li(c, v1, ld32(reg(c, s1) + escena_combate::id_flujo_b));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_001DD87C; } }
L_001DCFB0:;
    li(c, v0, ld32(reg(c, s1) + escena_combate::id_voz_b));
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s4, reg(c, s1) + escena_combate::id_voz_b);  if (t) { goto L_001DD8C8; } }
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s1) + escena_combate::indice_luchador_activo, u16(reg(c, v0)));
    c.budget -= 3;
L_001DCFC8:;
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 10u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DCFD8:;
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    c.f[12] = 0u;
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s1) + reg(c, v0));
    li(c, v0, ld32(reg(c, v0) + 256u));
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 192u); CALL(fn::character_apply_value_to_child_method28_001FAB80, 0x001DCFF4u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s1) + reg(c, v0));
    li(c, v0, ld32(reg(c, v0) + 256u));
    li(c, t9, ld32(reg(c, v0) + 468u));
    li(c, t9, ld32(reg(c, t9) + 196u));
    c.budget -= 8;
    li(c, a0, reg(c, v0) + 192u); VCALL(0x001DD014u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DD024:;
    li(c, a0, ld32(reg(c, s1) + 244u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 5;
    VCALL(0x001DD038u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));
    c.budget -= 3;
L_001DD044:;
    c.r[a0].d[0] = c.r[s1].d[0];
    c.r[s0].d[0] = 1ull;
    c.budget -= 4;
    c.f[12] = c.f[22]; CALL(fn::update_scene_camera_streams_and_sounds_001DC2D0, 0x001DD054u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DD558; } }
    li(c, v1, ld32(reg(c, s1) + escena_combate::id_flujo_b));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_001DD9D0; } }
L_001DD06C:;
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        li(c, v0, ld32(reg(c, s1) + escena_combate::id_voz_b));
        c.budget -= 3;
        { const bool t = c.r[v0].d[0] == 0ull; li(c, s4, reg(c, s1) + escena_combate::id_voz_b);
            if (!t) {
                c.budget -= 2;
                c.r[s2].d[0] = ld16(reg(c, gp) - gp_::idioma_voces); CALL(fn::get_game_001363C0, 0x001DD08Cu);
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x001DD094u);
                c.r[a2].d[0] = c.r[s2].d[0];
                c.r[a1].sd[0] = sx(0x00470000u);
                li(c, s2, ld32(reg(c, v0) + juego::reproductor_flujos));
                li(c, a0, ld32(reg(c, s4)));
                c.budget -= 6;
                li(c, a1, reg(c, a1) - 20176u); CALL(fn::file_id_variant_00154200, 0x001DD0ACu);
                c.r[a0].d[0] = c.r[s2].d[0];
                c.budget -= 3;
                c.r[a1].d[0] = c.r[v0].d[0]; CALL(fn::stream_player_play_file_001CEAA0, 0x001DD0B8u);
                st32(reg(c, s1) + escena_combate::id_flujo_b, reg(c, v0));
                c.budget -= 3;
                li(c, s3, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD0C4u);
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x001DD0CCu);
                c.budget -= 2;
                { const bool t = c.r[s3].sd[0] < 0; li(c, s2, ld32(reg(c, v0) + juego::reproductor_flujos));
                    if (!t) {
                        c.r[v0].sd[0] = sx(f32(1.0f));
                        c.r[a0].d[0] = c.r[s2].d[0];
                        c.f[12] = reg(c, v0);
                        c.budget -= 5;
                        c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::stream_set_volume_scaled_001CE930, 0x001DD0E8u);
                        li(c, v0, ld32(reg(c, s2) + 4u));
                        li(c, v1, reg(c, s3) << 2);
                        li(c, v1, reg(c, v1) + reg(c, s3));
                        c.r[a1].d[0] = 0ull;
                        li(c, v1, reg(c, v1) << 3);
                        c.f[12] = 0u;
                        c.budget -= 8;
                        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_fade_001CF5B0, 0x001DD108u);
                    }
                }
                c.budget -= 2;
                li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD110u);
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x001DD118u);
                c.budget -= 2;
                { const bool t = c.r[s2].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
                    if (t) {
                        li(c, v0, ld32(reg(c, v0) + 4u));
                        li(c, v1, reg(c, s2) << 2);
                        li(c, v1, reg(c, v1) + reg(c, s2));
                        li(c, a1, 1u);
                        li(c, v1, reg(c, v1) << 3);
                        c.budget -= 7;
                        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::voice_handle_toggle_001CF0F0, 0x001DDA38u);
                        c.budget -= 2;
                        li(c, v1, ld32(reg(c, s4)));
                        YIELD_AT(0x001DD124u);
                    } else {
                        li(c, v1, ld32(reg(c, s4)));
                        c.budget -= 1;
                    }
                }
                li(c, v0, 636u);
                c.budget -= 3;
                if (c.r[v1].d[0] != c.r[v0].d[0]) {
                    li(c, v0, 437u);
                    c.budget -= 3;
                    if (c.r[v1].d[0] != c.r[v0].d[0]) {
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull; c.r[v0].sd[0] = sx(f32(1.0f));  if (t) { goto L_001DD15C; } }
                    }
                    c.r[v0].sd[0] = sx(f32(80.0f));
                    c.budget -= 3;
                    { const bool t = 0ull == 0ull; st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));  if (t) { goto L_001DD160; } }
                }
                c.r[v0].sd[0] = sx(f32(60.0f));
                c.budget -= 3;
                { const bool t = 0ull == 0ull; st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));  if (t) { goto L_001DD160; } }
L_001DD15C:;
                st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
                c.budget -= 1;
L_001DD160:;
                st8(reg(c, s1) + 289u, u8(0u));
                c.budget -= 1;
            }
        }
    }
    li(c, a0, ld32(reg(c, s1) + escena_combate::ventana_dialogo_248));
    li(c, t9, ld32(reg(c, a0) + ventana_de_dialogo::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 376u));
    c.budget -= 5;
    VCALL(0x001DD178u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD180u);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    li(c, a0, ld32(reg(c, s1) + 244u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 112u));
    c.budget -= 5;
    VCALL(0x001DD1A4u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DD1B4:;
    li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));
    li(c, a1, ld32(reg(c, s1) + 56u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DD1C8u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DD1D8:;
    li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DD1E8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001DD558; } }
    li(c, a0, ld32(reg(c, s1) + escena_combate::ventana_dialogo_248));
    li(c, t9, ld32(reg(c, a0) + ventana_de_dialogo::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 364u));
    c.budget -= 5;
    VCALL(0x001DD204u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_001DD558; } }
    li(c, a0, ld32(reg(c, s1) + escena_combate::ventana_dialogo_248));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + ventana_de_dialogo::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 156u));
        c.budget -= 4;
        li(c, a1, 1u); VCALL(0x001DD228u);
    }
    st32(reg(c, s1) + escena_combate::ventana_dialogo_248, 0u);
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s1) + escena_combate::bufer_propio)); CALL(fn::operator_delete_00100400, 0x001DD234u);
    st32(reg(c, s1) + escena_combate::bufer_propio, 0u);
    li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DD248u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::id_personaje_a);
        li(c, v1, 255u);
        c.budget -= 4;
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::id_personaje_b);
            c.budget -= 3;
            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                li(c, a0, ld32(reg(c, s1) + escena_combate::luchador_a));
                li(c, t9, ld32(reg(c, a0) + 12u));
                li(c, t9, ld32(reg(c, t9) + 44u));
                c.budget -= 5;
                li(c, a1, ld32(reg(c, s1) + 56u)); VCALL(0x001DD284u);
            }
        }
        c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
        li(c, v0, reg(c, v0) + 1u);
        st16(reg(c, s1) + escena_combate::indice_luchador_activo, u16(reg(c, v0)));
        c.budget -= 3;
    }
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s1) + escena_combate::reparto_escena)); CALL(fn::scene_cast_release_all_slots_001B72E0, 0x001DD298u);
    li(c, s2, ld32(reg(c, s1) + escena_combate::reparto_escena));
    li(c, v0, ld32(reg(c, s2) + 64u));
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s4].d[0] = 0ull;
        if (t) {
            c.r[s3].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s2)));
                c.budget -= 3;
                li(c, a0, reg(c, v0) + reg(c, s3)); CALL(fn::scene_release_four_owned_objects_001B81D0, 0x001DDA50u);
                li(c, v0, ld32(reg(c, s2) + 64u));
                li(c, s4, reg(c, s4) + 1u);
                c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 32u);
                if (again) { YIELD_AT(0x001DDA44u); }
            } while (again); }
            c.budget -= 2;
            c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
            YIELD_AT(0x001DD2B0u);
        } else {
            c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
            c.budget -= 1;
        }
    }
    c.r[s5].d[0] = 1ull;
    li(c, v0, reg(c, v0) + 5u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DD2C0:;
    li(c, v1, ld32(reg(c, s1) + escena_combate::id_flujo_a));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_001DDA6C; } }
L_001DD2D0:;
    li(c, a0, ld32(reg(c, s1) + escena_combate::ventana_dialogo_248));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + ventana_de_dialogo::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 376u));
        c.budget -= 4;
        VCALL(0x001DD2ECu);
    }
    li(c, a0, ld32(reg(c, s1) + 244u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 5;
    VCALL(0x001DD300u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD308u);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    li(c, v0, ld32(reg(c, s1) + escena_combate::fundido_pantalla_240));
    li(c, a0, ld32(reg(c, v0)));
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(fn::screen_fade_start_00188F20, 0x001DD328u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DD368:;
    li(c, v1, ld32(reg(c, s1) + escena_combate::id_flujo_b));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x001DD380u);
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x001DD388u);
        li(c, a0, ld32(reg(c, s1) + escena_combate::id_flujo_b));
        c.budget -= 3;
        { const bool t = c.r[a0].sd[0] < 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
            if (!t) {
                li(c, v0, ld32(reg(c, v0) + 4u));
                li(c, v1, reg(c, a0) << 2);
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v1, reg(c, v1) << 3);
                c.budget -= 6;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_state_ready_001CF190, 0x001DD3ACu);
                c.budget -= 2;
                c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
            } else {
                c.r[v0].d[0] = 0ull;
                c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                c.budget -= 2;
            }
        }
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DD558; } }
    }
    li(c, v0, 102u);
    st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));
    c.budget -= 2;
L_001DD3CC:;
    li(c, v1, ld32(reg(c, s1) + escena_combate::id_flujo_b));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] == c.r[v0].d[0]; c.r[s0].d[0] = 1ull;
        if (!t) {
            c.r[v0].d[0] = ld8(reg(c, s1) + 289u);
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x001DD3F0u);
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x001DD3F8u);
                li(c, a0, ld32(reg(c, s1) + escena_combate::id_flujo_b));
                c.budget -= 3;
                { const bool t = c.r[a0].sd[0] < 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
                    if (!t) {
                        li(c, v0, ld32(reg(c, v0) + 4u));
                        li(c, v1, reg(c, a0) << 2);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 3);
                        c.budget -= 6;
                        li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_busy_001CF330, 0x001DD41Cu);
                        c.budget -= 2;
                        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                    } else {
                        c.r[v0].d[0] = 0ull;
                        c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                        c.budget -= 2;
                    }
                }
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    st32(sp0 + 252u, 0u);
                    c.budget -= 3;
                    li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD440u);
                    c.budget -= 2;
                    CALL(fn::get_game_001363C0, 0x001DD448u);
                    c.budget -= 2;
                    { const bool t = c.r[s2].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
                        if (t) {
                            li(c, v0, ld32(reg(c, v0) + 4u));
                            li(c, v1, reg(c, s2) << 2);
                            li(c, v1, reg(c, v1) + reg(c, s2));
                            li(c, a1, sp0 + 252u);
                            li(c, v1, reg(c, v1) << 3);
                            c.budget -= 7;
                            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::update_fade_001CF3B0, 0x001DDB20u);
                            c.budget -= 2;
                            li(c, v0, 0u - 1u);
                            YIELD_AT(0x001DD454u);
                        } else {
                            li(c, v0, 0u - 1u);
                            c.budget -= 1;
                        }
                    }
                    st32(reg(c, s1) + escena_combate::id_flujo_b, reg(c, v0));
                    c.budget -= 1;
                }
            }
        }
    }
    li(c, v1, ld32(reg(c, s1) + escena_combate::id_flujo_b));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    if (c.r[v1].d[0] == c.r[v0].d[0]) {
        li(c, a0, ld32(reg(c, s1) + escena_combate::ventana_dialogo_248));
        li(c, t9, ld32(reg(c, a0) + ventana_de_dialogo::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 376u));
        c.budget -= 5;
        VCALL(0x001DDB3Cu);
        c.r[v1].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
        li(c, v0, 103u);
        li(c, v1, reg(c, v1) + 1u);
        st16(reg(c, s1) + escena_combate::indice_luchador_activo, u16(reg(c, v1)));
        c.budget -= 6;
        st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));
        YIELD_AT(0x001DD468u);
    }
    c.r[a0].d[0] = c.r[s1].d[0];
    c.budget -= 3;
    c.f[12] = c.f[22]; CALL(fn::update_scene_camera_streams_and_sounds_001DC2D0, 0x001DD474u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_001DD558; } }
L_001DD47C:;
    li(c, a0, ld32(reg(c, s1) + escena_combate::ventana_dialogo_248));
    li(c, t9, ld32(reg(c, a0) + ventana_de_dialogo::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 364u));
    c.budget -= 5;
    VCALL(0x001DD490u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, ld32(reg(c, s1) + escena_combate::ventana_dialogo_248));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, a0) + ventana_de_dialogo::tabla_virtual));
            li(c, t9, ld32(reg(c, t9) + 156u));
            c.budget -= 4;
            li(c, a1, 1u); VCALL(0x001DD4B4u);
        }
        st32(reg(c, s1) + escena_combate::ventana_dialogo_248, 0u);
        c.budget -= 3;
        li(c, a0, ld32(reg(c, s1) + escena_combate::bufer_propio)); CALL(fn::operator_delete_00100400, 0x001DD4C0u);
        st32(reg(c, s1) + escena_combate::bufer_propio, 0u);
        li(c, v0, ld32(reg(c, s1) + escena_combate::id_voz_b));
        c.budget -= 4;
        { const bool t = c.r[v0].d[0] != 0ull; li(c, s4, reg(c, s1) + escena_combate::id_voz_b);  if (t) { goto L_001DDB54; } }
        c.r[a0].d[0] = c.r[s1].d[0];
        c.budget -= 3;
        li(c, a1, 1u); CALL(fn::scene_show_dialogue_line_for_side_001DBF20, 0x001DD4DCu);
        li(c, v0, 105u);
        st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));
        c.budget -= 2;
    }
    c.r[a0].d[0] = c.r[s1].d[0];
    c.budget -= 3;
    c.f[12] = c.f[22]; CALL(fn::update_scene_camera_streams_and_sounds_001DC2D0, 0x001DD4F0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_001DD558; } }
L_001DD4F8:;
    c.r[a0].d[0] = c.r[s1].d[0];
    c.r[s0].d[0] = 1ull;
    c.budget -= 4;
    c.f[12] = c.f[22]; CALL(fn::update_scene_camera_streams_and_sounds_001DC2D0, 0x001DD508u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DD558; } }
    li(c, v1, ld32(reg(c, s1) + escena_combate::id_flujo_b));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_001DDC5C; } }
    li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));
    li(c, a1, ld32(reg(c, s1) + 56u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DD534u);
    li(c, v0, 30u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DD540:;
    li(c, t9, ld32(reg(c, t9) + 16u));
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DD54Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[s6].d[0] = 0ull;
        c.budget -= 1;
    }
L_001DD558:;
    c.budget -= 2;
    { const bool t = c.r[s5].d[0] != 0ull;  if (t) { YIELD_AT(0x001DCC40u); goto L_001DCC40; } }
    li(c, a0, ld32(reg(c, s1) + escena_combate::tarea_escenario_224));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        if (c.r[s0].d[0] != 0ull) {
            c.budget -= 2;
            c.f[12] = c.f[22]; CALL(fn::stage_aim_fighter_cameras_and_update_cells_0032FE80, 0x001DD57Cu);
        }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s6].d[0];
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[22] = ld32(sp0 + 8u);
    ld128(align16(sp0 + 144u), c.r[s8]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 128u), c.r[s7]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 15;
    RETURN_FRAME(272);
L_001DD584:;
    c.budget -= 2;
    c.r[s0].d[0] = ld16(reg(c, gp) - gp_::idioma_voces); CALL(fn::get_game_001363C0, 0x001DD58Cu);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD594u);
    c.r[a2].d[0] = c.r[s0].d[0];
    c.r[a1].sd[0] = sx(0x00470000u);
    li(c, s0, ld32(reg(c, v0) + juego::reproductor_flujos));
    li(c, a0, ld32(reg(c, s3)));
    c.budget -= 6;
    li(c, a1, reg(c, a1) - 20176u); CALL(fn::file_id_variant_00154200, 0x001DD5ACu);
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 3;
    c.r[a1].d[0] = c.r[v0].d[0]; CALL(fn::stream_player_play_file_001CEAA0, 0x001DD5B8u);
    st32(reg(c, s1) + escena_combate::id_flujo_b, reg(c, v0));
    c.budget -= 3;
    li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD5C4u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD5CCu);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] < 0; li(c, s0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (!t) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[a0].d[0] = c.r[s0].d[0];
            c.f[12] = reg(c, v0);
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::stream_set_volume_scaled_001CE930, 0x001DD5E8u);
            li(c, v0, ld32(reg(c, s0) + 4u));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            c.r[a1].d[0] = 0ull;
            li(c, v1, reg(c, v1) << 3);
            c.f[12] = 0u;
            c.budget -= 8;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_fade_001CF5B0, 0x001DD608u);
        }
    }
    c.budget -= 2;
    li(c, s0, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD610u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD618u);
    c.budget -= 2;
    { const bool t = c.r[s0].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s0) << 2);
            li(c, v1, reg(c, v1) + reg(c, s0));
            li(c, a1, 1u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::voice_handle_toggle_001CF0F0, 0x001DD684u);
            c.budget -= 2;
            li(c, v1, ld32(reg(c, s3)));
            YIELD_AT(0x001DD624u);
        } else {
            li(c, v1, ld32(reg(c, s3)));
            c.budget -= 1;
        }
    }
    li(c, v0, 636u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 437u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
            c.budget -= 1;
            c.budget -= 2;
            { const bool t = 0ull == 0ull; st8(reg(c, s1) + 289u, u8(0u));  if (t) { YIELD_AT(0x001DCD50u); goto L_001DCD50; } }
        }
        c.r[v0].sd[0] = sx(f32(80.0f));
        c.budget -= 3;
        st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
        c.budget -= 2;
        { const bool t = 0ull == 0ull; st8(reg(c, s1) + 289u, u8(0u));  if (t) { YIELD_AT(0x001DCD50u); goto L_001DCD50; } }
    }
    c.r[v0].sd[0] = sx(f32(60.0f));
    c.budget -= 3;
    st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st8(reg(c, s1) + 289u, u8(0u));  if (t) { YIELD_AT(0x001DCD50u); goto L_001DCD50; } }
L_001DD6A4:;
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = 1ull;  if (t) { YIELD_AT(0x001DCE08u); goto L_001DCE08; } }
L_001DD6AC:;
    st8(reg(c, s1) + 287u, u8(0u));
    c.budget -= 1;
L_001DD6B0:;
    st16(reg(c, s1) + escena_combate::indice_luchador_activo, u16(0u));
    li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));
    li(c, t9, ld32(reg(c, t9) + 36u));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DD6C4u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::banderas);
    c.r[v0].d[0] = c.r[v0].d[0] & 65534ull;
    c.budget -= 4;
    st16(reg(c, s1) + escena_combate::banderas, u16(reg(c, v0))); CALL(fn::get_game_001363C0, 0x001DD6D4u);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    li(c, a0, ld32(reg(c, s1) + 244u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 112u));
    c.budget -= 5;
    VCALL(0x001DD6F8u);
    li(c, v0, 10u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { YIELD_AT(0x001DD558u); goto L_001DD558; } }
L_001DD71C:;
    c.budget -= 2;
    { const bool t = c.r[s4].d[0] == 0ull;  if (t) { YIELD_AT(0x001DCF94u); goto L_001DCF94; } }
    li(c, v0, ld32(reg(c, s1) + escena_combate::reparto_escena));
    st32(reg(c, s1) + escena_combate::reparto_activo, reg(c, v0));
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s1) + reg(c, v0));
    li(c, a1, ld32(reg(c, v0) + 256u));
    c.budget -= 8;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + 192u);
        c.budget -= 1;
    }
    li(c, a0, ld32(reg(c, s1) + escena_combate::reparto_escena));
    c.budget -= 3;
    li(c, a2, 1u); CALL(fn::object_insert_in_first_free_slot_001B7670, 0x001DD754u);
    li(c, v0, reg(c, s3) << 3);
    li(c, v1, ld32(reg(c, s1) + escena_combate::tabla_entradas));
    li(c, v0, reg(c, v0) + reg(c, s3));
    li(c, a0, ld32(reg(c, s1) + escena_combate::reparto_escena));
    li(c, t0, reg(c, v0) << 2);
    c.r[a3].d[0] = c.r[s4].d[0];
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    li(c, a1, reg(c, gp) - 31716u);
    li(c, a2, reg(c, gp) - 31712u);
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s1) + reg(c, v0));
    li(c, v0, ld32(reg(c, v0) + 256u));
    c.r[t1].d[0] = ld16(reg(c, v0) + 1078u);
    c.budget -= 15;
    li(c, t0, reg(c, v1) + reg(c, t0)); CALL(fn::scene_create_character_motion_data_001B6F00, 0x001DD790u);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    li(c, a0, sp0 + 176u);
    c.r[a1].d[0] = ld16(reg(c, s1) + escena_combate::id_escenario);
    c.budget -= 5;
    c.r[a2].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull; CALL(fn::scene_build_placement_matrix_002AF7A0, 0x001DD7A4u);
    li(c, v1, ld32(reg(c, s1) + escena_combate::tarea_escenario_224));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        ld128(align16(sp0 + 176u), c.r[v0]);
        li(c, a0, reg(c, v1) + tarea_escenario::matriz_escenario);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario), c.r[v0]);
        ld128(align16(reg(c, s7)), c.r[v0]);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_1), c.r[v0]);
        ld128(align16(reg(c, s8)), c.r[v0]);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_2), c.r[v0]);
        li(c, v0, sp0 + 224u);
        ld128(align16(reg(c, v0)), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_3), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001DD7DCu);
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::scene_apply_active_side_data_mirror_vectors_001DE630, 0x001DD7E4u);
    li(c, a1, ld32(reg(c, s1) + 56u));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s1) + escena_combate::reparto_escena)); CALL(fn::init_scene_cast_actors_001B7A40, 0x001DD7F0u);
    li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));
    li(c, a1, ld32(reg(c, s1) + 56u));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DD804u);
    c.r[a1].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::scene_show_dialogue_line_for_side_001DBF20, 0x001DD810u);
    li(c, a0, ld32(reg(c, s1) + escena_combate::tarea_escenario_224));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
        li(c, a1, 1u);
        c.budget -= 4;
        c.r[a2].d[0] = c.r[v0].d[0] ^ 1ull; CALL(fn::stage_call_on_grid_cell_objects_00161630, 0x001DD82Cu);
        c.r[a2].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
        li(c, a0, ld32(reg(c, s1) + escena_combate::tarea_escenario_224));
        c.budget -= 4;
        c.r[a1].d[0] = 0ull; CALL(fn::stage_call_on_grid_cell_objects_00161630, 0x001DD83Cu);
    }
    li(c, a0, ld32(reg(c, s1) + escena_combate::controlador_camara_80));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a1, reg(c, gp) - 31708u); CALL(fn::camera_rig_advance_animation_001588C0, 0x001DD850u);
    }
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    c.f[12] = 0u;
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, s1) + reg(c, v0));
    li(c, v0, ld32(reg(c, v0) + 256u));
    c.budget -= 7;
    li(c, a0, reg(c, v0) + 192u); CALL(fn::character_apply_value_to_child_method28_001FAB80, 0x001DD86Cu);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { YIELD_AT(0x001DD558u); goto L_001DD558; } }
L_001DD87C:;
    st32(sp0 + 264u, 0u);
    c.budget -= 3;
    li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD888u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD890u);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            li(c, a1, sp0 + 264u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::update_fade_001CF3B0, 0x001DD8C0u);
            c.budget -= 2;
            li(c, v0, 0u - 1u);
            YIELD_AT(0x001DD89Cu);
        } else {
            li(c, v0, 0u - 1u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s1) + escena_combate::id_flujo_b, reg(c, v0));  if (t) { YIELD_AT(0x001DCFB0u); goto L_001DCFB0; } }
L_001DD8C8:;
    c.budget -= 2;
    c.r[s2].d[0] = ld16(reg(c, gp) - gp_::idioma_voces); CALL(fn::get_game_001363C0, 0x001DD8D0u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD8D8u);
    c.r[a2].d[0] = c.r[s2].d[0];
    c.r[a1].sd[0] = sx(0x00470000u);
    li(c, s2, ld32(reg(c, v0) + juego::reproductor_flujos));
    li(c, a0, ld32(reg(c, s4)));
    c.budget -= 6;
    li(c, a1, reg(c, a1) - 20176u); CALL(fn::file_id_variant_00154200, 0x001DD8F0u);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.budget -= 3;
    c.r[a1].d[0] = c.r[v0].d[0]; CALL(fn::stream_player_play_file_001CEAA0, 0x001DD8FCu);
    st32(reg(c, s1) + escena_combate::id_flujo_b, reg(c, v0));
    c.budget -= 3;
    li(c, s3, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD908u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD910u);
    c.budget -= 2;
    { const bool t = c.r[s3].sd[0] < 0; li(c, s2, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (!t) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[a0].d[0] = c.r[s2].d[0];
            c.f[12] = reg(c, v0);
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::stream_set_volume_scaled_001CE930, 0x001DD92Cu);
            li(c, v0, ld32(reg(c, s2) + 4u));
            li(c, v1, reg(c, s3) << 2);
            li(c, v1, reg(c, v1) + reg(c, s3));
            c.r[a1].d[0] = 0ull;
            li(c, v1, reg(c, v1) << 3);
            c.f[12] = 0u;
            c.budget -= 8;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_fade_001CF5B0, 0x001DD94Cu);
        }
    }
    c.budget -= 2;
    li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD954u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD95Cu);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            li(c, a1, 1u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::voice_handle_toggle_001CF0F0, 0x001DD9C8u);
            c.budget -= 2;
            li(c, v1, ld32(reg(c, s4)));
            YIELD_AT(0x001DD968u);
        } else {
            li(c, v1, ld32(reg(c, s4)));
            c.budget -= 1;
        }
    }
    li(c, v0, 636u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 437u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
            c.budget -= 1;
            c.budget -= 2;
            st8(reg(c, s1) + 289u, u8(0u));
            YIELD_AT(0x001DCFBCu);
            c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
            li(c, v0, reg(c, v0) + 1u);
            st16(reg(c, s1) + escena_combate::indice_luchador_activo, u16(reg(c, v0)));
            c.budget -= 3;
            c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
            li(c, v0, reg(c, v0) + 10u);
            c.budget -= 4;
            { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
        }
        c.r[v0].sd[0] = sx(f32(80.0f));
        c.budget -= 3;
        st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
        c.budget -= 2;
        st8(reg(c, s1) + 289u, u8(0u));
        YIELD_AT(0x001DCFBCu);
        c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
        li(c, v0, reg(c, v0) + 1u);
        st16(reg(c, s1) + escena_combate::indice_luchador_activo, u16(reg(c, v0)));
        c.budget -= 3;
        c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
        li(c, v0, reg(c, v0) + 10u);
        c.budget -= 4;
        { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
    }
    c.r[v0].sd[0] = sx(f32(60.0f));
    c.budget -= 3;
    st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
    c.budget -= 2;
    st8(reg(c, s1) + 289u, u8(0u));
    YIELD_AT(0x001DCFBCu);
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::indice_luchador_activo);
    li(c, v0, reg(c, v0) + 1u);
    st16(reg(c, s1) + escena_combate::indice_luchador_activo, u16(reg(c, v0)));
    c.budget -= 3;
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 10u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
L_001DD9D0:;
    st32(sp0 + 260u, 0u);
    c.budget -= 3;
    li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DD9DCu);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DD9E4u);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            li(c, a1, sp0 + 260u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::update_fade_001CF3B0, 0x001DDA14u);
            c.budget -= 2;
            li(c, v0, 0u - 1u);
            YIELD_AT(0x001DD9F0u);
        } else {
            li(c, v0, 0u - 1u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s1) + escena_combate::id_flujo_b, reg(c, v0));  if (t) { YIELD_AT(0x001DD06Cu); goto L_001DD06C; } }
L_001DDA6C:;
    st32(sp0 + 256u, c.f[21]);
    c.budget -= 3;
    li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_a)); CALL(fn::get_game_001363C0, 0x001DDA78u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DDA80u);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            li(c, a1, sp0 + 256u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::update_fade_001CF3B0, 0x001DDAB0u);
            c.budget -= 2;
            li(c, v0, 0u - 1u);
            YIELD_AT(0x001DDA8Cu);
        } else {
            li(c, v0, 0u - 1u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s1) + escena_combate::id_flujo_a, reg(c, v0));  if (t) { YIELD_AT(0x001DD2D0u); goto L_001DD2D0; } }
L_001DDAB8:;
    li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));
    li(c, a1, ld32(reg(c, s1) + 56u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DDACCu);
    li(c, a0, ld32(reg(c, s1) + escena_combate::tarea_escenario_224));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.r[a1].d[0] = 0ull;
        c.budget -= 3;
        c.r[a2].d[0] = 0ull; CALL(fn::stage_call_on_grid_cell_objects_00161630, 0x001DDAE4u);
        li(c, a0, ld32(reg(c, s1) + escena_combate::tarea_escenario_224));
        c.r[a1].d[0] = 0ull;
        c.budget -= 4;
        li(c, a2, 1u); CALL(fn::stage_call_on_grid_cell_objects_00161630, 0x001DDAF4u);
    }
    c.r[v0].d[0] = ld16(reg(c, s1) + escena_combate::paso);
    li(c, v0, reg(c, v0) + 1u);
    c.budget -= 4;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { YIELD_AT(0x001DD558u); goto L_001DD558; } }
L_001DDB54:;
    c.budget -= 2;
    c.r[s2].d[0] = ld16(reg(c, gp) - gp_::idioma_voces); CALL(fn::get_game_001363C0, 0x001DDB5Cu);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DDB64u);
    c.r[a2].d[0] = c.r[s2].d[0];
    c.r[a1].sd[0] = sx(0x00470000u);
    li(c, s2, ld32(reg(c, v0) + juego::reproductor_flujos));
    li(c, a0, ld32(reg(c, s4)));
    c.budget -= 6;
    li(c, a1, reg(c, a1) - 20176u); CALL(fn::file_id_variant_00154200, 0x001DDB7Cu);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.budget -= 3;
    c.r[a1].d[0] = c.r[v0].d[0]; CALL(fn::stream_player_play_file_001CEAA0, 0x001DDB88u);
    st32(reg(c, s1) + escena_combate::id_flujo_b, reg(c, v0));
    c.budget -= 3;
    li(c, s3, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DDB94u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DDB9Cu);
    c.budget -= 2;
    { const bool t = c.r[s3].sd[0] < 0; li(c, s2, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (!t) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[a0].d[0] = c.r[s2].d[0];
            c.f[12] = reg(c, v0);
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::stream_set_volume_scaled_001CE930, 0x001DDBB8u);
            li(c, v0, ld32(reg(c, s2) + 4u));
            li(c, v1, reg(c, s3) << 2);
            li(c, v1, reg(c, v1) + reg(c, s3));
            c.r[a1].d[0] = 0ull;
            li(c, v1, reg(c, v1) << 3);
            c.f[12] = 0u;
            c.budget -= 8;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_fade_001CF5B0, 0x001DDBD8u);
        }
    }
    c.budget -= 2;
    li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DDBE0u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DDBE8u);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            li(c, a1, 1u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::voice_handle_toggle_001CF0F0, 0x001DDC54u);
            c.budget -= 2;
            li(c, v1, ld32(reg(c, s4)));
            YIELD_AT(0x001DDBF4u);
        } else {
            li(c, v1, ld32(reg(c, s4)));
            c.budget -= 1;
        }
    }
    li(c, v0, 636u);
    c.budget -= 3;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        li(c, v0, 437u);
        c.budget -= 3;
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.budget -= 2;
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
            c.budget -= 1;
            c.budget -= 2;
            st8(reg(c, s1) + 289u, u8(0u));
            YIELD_AT(0x001DD4D0u);
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 3;
            li(c, a1, 1u); CALL(fn::scene_show_dialogue_line_for_side_001DBF20, 0x001DD4DCu);
            li(c, v0, 105u);
            st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0];
            c.budget -= 3;
            c.f[12] = c.f[22]; CALL(fn::update_scene_camera_streams_and_sounds_001DC2D0, 0x001DD4F0u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull;  if (t) { goto L_001DD558; } }
        }
        c.r[v0].sd[0] = sx(f32(80.0f));
        c.budget -= 3;
        st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
        c.budget -= 2;
        st8(reg(c, s1) + 289u, u8(0u));
        YIELD_AT(0x001DD4D0u);
        c.r[a0].d[0] = c.r[s1].d[0];
        c.budget -= 3;
        li(c, a1, 1u); CALL(fn::scene_show_dialogue_line_for_side_001DBF20, 0x001DD4DCu);
        li(c, v0, 105u);
        st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s1].d[0];
        c.budget -= 3;
        c.f[12] = c.f[22]; CALL(fn::update_scene_camera_streams_and_sounds_001DC2D0, 0x001DD4F0u);
        c.budget -= 2;
        { const bool t = 0ull == 0ull;  if (t) { goto L_001DD558; } }
    }
    c.r[v0].sd[0] = sx(f32(60.0f));
    c.budget -= 3;
    st32(reg(c, s1) + escena_combate::temporizador, reg(c, v0));
    c.budget -= 2;
    st8(reg(c, s1) + 289u, u8(0u));
    YIELD_AT(0x001DD4D0u);
    c.r[a0].d[0] = c.r[s1].d[0];
    c.budget -= 3;
    li(c, a1, 1u); CALL(fn::scene_show_dialogue_line_for_side_001DBF20, 0x001DD4DCu);
    li(c, v0, 105u);
    st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s1].d[0];
    c.budget -= 3;
    c.f[12] = c.f[22]; CALL(fn::update_scene_camera_streams_and_sounds_001DC2D0, 0x001DD4F0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_001DD558; } }
L_001DDC5C:;
    st32(sp0 + 248u, 0u);
    c.budget -= 3;
    li(c, s2, ld32(reg(c, s1) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DDC68u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DDC70u);
    c.budget -= 2;
    { const bool t = c.r[s2].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s2) << 2);
            li(c, v1, reg(c, v1) + reg(c, s2));
            li(c, a1, sp0 + 248u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::update_fade_001CF3B0, 0x001DDCA0u);
            c.budget -= 2;
            li(c, v0, 0u - 1u);
            YIELD_AT(0x001DDC7Cu);
        } else {
            li(c, v0, 0u - 1u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st32(reg(c, s1) + escena_combate::id_flujo_b, reg(c, v0));
    YIELD_AT(0x001DD520u);
    li(c, t9, ld32(reg(c, s1) + escena_combate::tabla_virtual));
    li(c, a1, ld32(reg(c, s1) + 56u));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 5;
    c.r[a0].d[0] = c.r[s1].d[0]; VCALL(0x001DD534u);
    li(c, v0, 30u);
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st16(reg(c, s1) + escena_combate::paso, u16(reg(c, v0)));  if (t) { goto L_001DD558; } }
}

// FUN_001DDE70: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 1AFD70, 1B77F0, 1CF3B0, 3189D0, 322CE0, 322D30; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool scene_reset_cast_fade_streams_001DDE70(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    li(c, v0, 0u - 1u);
    st64(sp0 + 128u, c.r[ra].d[0]);
    st128(align16(sp0 + 112u), c.r[s3]);
    st128(align16(sp0 + 96u), c.r[s2]);
    st128(align16(sp0 + 80u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s0]);
    li(c, v1, ld32(reg(c, a0) + escena_combate::id_flujo_b));
    c.budget -= 11;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0]; c.r[s1].d[0] = c.r[a1].d[0];  if (t) { goto L_001DDFB8; } }
L_001DDE9C:;
    li(c, v1, ld32(reg(c, s2) + escena_combate::id_flujo_a));
    li(c, v0, 0u - 1u);
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != c.r[v0].d[0];  if (t) { goto L_001DE004; } }
L_001DDEAC:;
    li(c, a0, ld32(reg(c, s2) + escena_combate::tarea_escenario_224));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + tarea_escenario::tabla_virtual));
        li(c, a1, ld32(reg(c, s2) + 60u));
        li(c, t9, ld32(reg(c, t9) + 136u));
        c.budget -= 5;
        c.r[a2].d[0] = c.r[s1].d[0]; VCALL(0x001DDECCu);
        c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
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
            c.f[19] = c.f[13]; CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x001DE0A0u);
            li(c, v0, 1u);
            c.budget -= 3;
            st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
            YIELD_AT(0x001DDED8u);
        }
        c.budget -= 2;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_set_identity_00322CE0, 0x001DDEE0u);
        c.r[v0].sd[0] = sx(0x00410000u);
        li(c, a2, sp0 + 144u);
        li(c, v0, reg(c, v0) - 30736u);
        ld128(align16(reg(c, v0)), c.r[a1]);
        ld128(align16(reg(c, v0) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 32u), c.r[v1]);
        st128(align16(reg(c, a2)), c.r[a1]);
        st128(align16(reg(c, a2) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 48u), c.r[v0]);
        st128(align16(reg(c, a2) + 32u), c.r[v1]);
        st128(align16(reg(c, a2) + 48u), c.r[v0]);
        li(c, v1, ld32(reg(c, s2) + escena_combate::tarea_escenario_224));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + tarea_escenario::matriz_escenario);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_1), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_2), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 22;
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_3), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001DDF38u);
    }
    c.r[s3].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s2].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, a0, ld32(reg(c, s0) + 256u));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, a0) + 12u));
            li(c, t9, ld32(reg(c, t9) + 44u));
            c.budget -= 4;
            c.r[a1].d[0] = c.r[s1].d[0]; VCALL(0x001DDF5Cu);
            c.budget -= 1;
        }
        li(c, s3, reg(c, s3) + 1u);
        c.r[v0].d[0] = c.r[s3].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x001DDF40u); }
    } while (again); }
    li(c, a1, ld32(reg(c, s2) + 56u));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s2) + escena_combate::reparto_escena)); CALL(fn::scene_cast_reset_fighters_per_entry_001B77F0, 0x001DDF7Cu);
    li(c, a0, ld32(reg(c, s2) + escena_combate::fundido_pantalla_240));
    li(c, t9, ld32(reg(c, a0) + 12u));
    li(c, t9, ld32(reg(c, t9) + 24u));
    c.budget -= 5;
    VCALL(0x001DDF90u);
    li(c, a0, ld32(reg(c, s2) + 244u));
    li(c, t9, ld32(reg(c, a0) + 8u));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 5;
    VCALL(0x001DDFA4u);
    c.r[a0].d[0] = c.r[s2].d[0];
    c.budget -= 3;
    c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::scene_start_components_if_ready_001AFD70, 0x001DDFB0u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 128u);
    ld128(align16(sp0 + 112u), c.r[s3]);
    ld128(align16(sp0 + 96u), c.r[s2]);
    ld128(align16(sp0 + 80u), c.r[s1]);
    ld128(align16(sp0 + 64u), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
L_001DDFB8:;
    st32(sp0 + 220u, 0u);
    c.budget -= 3;
    li(c, s0, ld32(reg(c, s2) + escena_combate::id_flujo_b)); CALL(fn::get_game_001363C0, 0x001DDFC4u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DDFCCu);
    c.budget -= 2;
    { const bool t = c.r[s0].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s0) << 2);
            li(c, v1, reg(c, v1) + reg(c, s0));
            li(c, a1, sp0 + 220u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::update_fade_001CF3B0, 0x001DDFFCu);
            c.budget -= 2;
            li(c, v0, 0u - 1u);
            YIELD_AT(0x001DDFD8u);
        } else {
            li(c, v0, 0u - 1u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s2) + escena_combate::id_flujo_b, reg(c, v0));  if (t) { YIELD_AT(0x001DDE9Cu); goto L_001DDE9C; } }
L_001DE004:;
    st32(sp0 + 216u, 0u);
    c.budget -= 3;
    li(c, s0, ld32(reg(c, s2) + escena_combate::id_flujo_a)); CALL(fn::get_game_001363C0, 0x001DE010u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DE018u);
    c.budget -= 2;
    { const bool t = c.r[s0].sd[0] >= 0; li(c, v0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (t) {
            li(c, v0, ld32(reg(c, v0) + 4u));
            li(c, v1, reg(c, s0) << 2);
            li(c, v1, reg(c, v1) + reg(c, s0));
            li(c, a1, sp0 + 216u);
            li(c, v1, reg(c, v1) << 3);
            c.budget -= 7;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::update_fade_001CF3B0, 0x001DE048u);
            c.budget -= 2;
            li(c, v0, 0u - 1u);
            YIELD_AT(0x001DE024u);
        } else {
            li(c, v0, 0u - 1u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; st32(reg(c, s2) + escena_combate::id_flujo_a, reg(c, v0));  if (t) { YIELD_AT(0x001DDEACu); goto L_001DDEAC; } }
}

// FUN_001DE0F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100270, 100590, 1363C0, 153FE0, 154110, 154CD0, 154D40, 15E240, 189000, 1892C0, 1AFFD0, 1B6950, 1B6F00, 1B7210, 1B7670, 1B8AF0, 1B8B50, 1CE930, 1CEAA0, 1CF5B0, 2AF7A0, 3189D0, 3309B0, 3315D0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool scene_start_build_cast_and_play_music_001DE0F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64(sp0 + 112u, c.r[ra].d[0]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, a0, ld32(reg(c, a0) + 224u));
    c.budget -= 14;
    { const bool t = c.r[a0].d[0] == 0ull; c.r[s4].d[0] = c.r[a2].d[0];
        if (!t) {
            c.budget -= 2;
            CALL(fn::bind_views_to_grid_cells_once_003309B0, 0x001DE130u);
        }
    }
    st32(reg(c, s5) + 56u, reg(c, s6));
    c.budget -= 3;
    st32(reg(c, s5) + 64u, reg(c, s4)); CALL(fn::get_game_001363C0, 0x001DE13Cu);
    li(c, a1, ld32(reg(c, v0) + juego::camara_principal));
    c.budget -= 3;
    if (c.r[a1].d[0] != 0ull) {
        li(c, a1, reg(c, a1) + camara::gestor_tareas);
        c.budget -= 1;
    }
    li(c, v1, ld32(reg(c, s5) + escena_combate::fundido_pantalla_240));
    c.r[v0].sd[0] = sx(0x00460000u);
    li(c, a0, ld32(reg(c, v1)));
    c.budget -= 5;
    c.f[12] = ld32(reg(c, v0) + 21712u); CALL(fn::object_reset_rows_and_notify_00189000, 0x001DE160u);
    c.budget -= 2;
    { const bool t = c.r[s4].d[0] == 0ull; c.r[v0].d[0] = ld16(reg(c, s5) + escena_combate::id_escenario);  if (t) { goto L_001DE360; } }
    c.r[v1].d[0] = c.r[v0].d[0] & 65535ull;
    c.r[v0].sd[0] = sx(0x00490000u);
    li(c, v1, reg(c, v1) << 4);
    li(c, v0, reg(c, v0) - 18848u);
    li(c, a3, reg(c, v0) + reg(c, v1));
    c.r[a2].d[0] = ld8(reg(c, a3) + 8u);
    c.r[a1].d[0] = ld8(reg(c, a3) + 9u);
    c.r[a0].d[0] = ld8(reg(c, a3) + 10u);
    c.r[v1].d[0] = ld8(reg(c, a3) + 11u);
    c.r[v0].d[0] = ld8(reg(c, a3) + 12u);
    st8(sp0 + 232u, u8(reg(c, a2)));
    st8(sp0 + 233u, u8(reg(c, a1)));
    st8(sp0 + 234u, u8(reg(c, a0)));
    c.budget -= 15;
    { const bool t = c.r[v0].sd[0] < 0; st8(sp0 + 235u, u8(reg(c, v1)));
        if (!t) {
            c.f[0] = reg(c, v0);
            c.budget -= 3;
            c.f[14] = fp::cvt_s_w(c.f[0]);
        } else {
            li(c, v1, reg(c, v0) >> 1);
            c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
            c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
            c.f[0] = reg(c, v1);
            c.f[14] = fp::cvt_s_w(c.f[0]);
            c.f[14] = fp::ee::add(c.fcr31, c.f[14], c.f[14]);
            c.budget -= 7;
        }
    }
    c.r[v0].d[0] = ld8(reg(c, a3) + 13u);
    c.budget -= 3;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[15] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, v1, reg(c, v0) >> 1);
        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
        c.r[v1].d[0] = c.r[v1].d[0] | c.r[v0].d[0];
        c.f[0] = reg(c, v1);
        c.f[15] = fp::cvt_s_w(c.f[0]);
        c.f[15] = fp::ee::add(c.fcr31, c.f[15], c.f[15]);
        c.budget -= 7;
    }
    c.f[12] = ld32(reg(c, a3));
    c.r[a0].d[0] = c.r[s4].d[0];
    c.f[13] = ld32(reg(c, a3) + 4u);
    c.budget -= 5;
    li(c, a1, sp0 + 232u); CALL(fn::forward_member_592_0015E240, 0x001DE214u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, 72u);  if (t) { goto L_001DE364; } }
L_001DE21C:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_vtable_at_68_clear_word_0_001B8B50, 0x001DE224u);
L_001DE224:;
    st32(reg(c, s5) + escena_combate::reparto_escena, reg(c, s0));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s5) + escena_combate::reparto_escena)); CALL(fn::clear_two_groups_of_six_flags_and_words_001B8AF0, 0x001DE230u);
    li(c, a1, ld32(reg(c, s5) + 84u));
    c.budget -= 3;
    li(c, a0, ld32(reg(c, s5) + escena_combate::reparto_escena)); CALL(fn::check_and_attach_001B6950, 0x001DE23Cu);
    c.r[s1].d[0] = 0ull;
    c.r[s0].d[0] = c.r[s5].d[0];
    c.budget -= 2;
    { bool again;
    do {
        li(c, v0, ld32(reg(c, s0) + 256u));
        c.budget -= 3;
        if (c.r[v0].d[0] != 0ull) {
            li(c, t9, ld32(reg(c, v0) + 468u));
            li(c, a0, reg(c, v0) + 192u);
            li(c, t9, ld32(reg(c, t9) + 164u));
            c.budget -= 5;
            li(c, a1, reg(c, s5) + escena_combate::bloque_vec4_secundario); VCALL(0x001DE264u);
            li(c, v0, ld32(reg(c, s0) + 256u));
            li(c, a1, reg(c, s5) + escena_combate::bloque_vec4_principal_a);
            li(c, t9, ld32(reg(c, v0) + 468u));
            li(c, t9, ld32(reg(c, t9) + 164u));
            c.budget -= 6;
            li(c, a0, reg(c, v0) + 192u); VCALL(0x001DE27Cu);
            li(c, v0, ld32(reg(c, s0) + 256u));
            li(c, a1, reg(c, s5) + escena_combate::bloque_vec4_principal_b);
            li(c, t9, ld32(reg(c, v0) + 468u));
            li(c, t9, ld32(reg(c, t9) + 164u));
            c.budget -= 6;
            li(c, a0, reg(c, v0) + 192u); VCALL(0x001DE294u);
            c.budget -= 1;
        }
        li(c, s1, reg(c, s1) + 1u);
        c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x001DE244u); }
    } while (again); }
    c.r[v0].d[0] = ld8(reg(c, s5) + escena_combate::bandera_cambio_bando);
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { goto L_001DE37C; } }
    li(c, a0, ld32(reg(c, s5) + escena_combate::reparto_escena));
    c.budget -= 3;
    li(c, a1, 1u); CALL(fn::create_array_001B7210, 0x001DE2C0u);
L_001DE2C0:;
    c.r[a1].d[0] = c.r[s6].d[0];
    c.r[a2].d[0] = c.r[s4].d[0];
    c.r[a0].d[0] = c.r[s5].d[0];
    c.budget -= 5;
    st16(reg(c, s5) + escena_combate::paso, u16(paso_intro_combate::inicia_intro)); CALL(fn::start_scene_camera_cast_and_effects_001AFFD0, 0x001DE2D4u);
    li(c, v1, ld32(reg(c, s5) + escena_combate::tarea_escenario_224));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.r[s1].d[0] = 0ull;
        c.r[s0].d[0] = c.r[s5].d[0];
        c.budget -= 2;
        { bool again;
        do {
            li(c, v1, ld32(reg(c, s0) + 256u));
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                c.r[v0].d[0] = ld8(reg(c, v1) + 1889u);
                c.budget -= 3;
                if (c.r[v0].d[0] != 0ull) {
                    li(c, a1, ld32(reg(c, s5) + escena_combate::tarea_escenario_224));
                    li(c, a0, reg(c, v1) + 192u);
                    c.budget -= 4;
                    c.r[a2].d[0] = c.r[s1].d[0] & 65535ull; CALL(fn::stage_register_owner_word_1700_in_slot_003315D0, 0x001DE310u);
                }
            }
            li(c, s1, reg(c, s1) + 1u);
            c.r[v0].d[0] = c.r[s1].sd[0] < 2ll ? 1ull : 0ull;
            c.budget -= 4;
            again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
            if (again) { YIELD_AT(0x001DE2E8u); }
        } while (again); }
        li(c, a0, ld32(reg(c, s5) + escena_combate::tarea_escenario_224));
        li(c, a2, ld32(reg(c, s5) + 56u));
        li(c, t9, ld32(reg(c, a0) + tarea_escenario::tabla_virtual));
        li(c, t9, ld32(reg(c, t9) + 128u));
        c.budget -= 6;
        li(c, a1, ld32(reg(c, s5) + 60u)); VCALL(0x001DE338u);
    }
    c.r[a0].d[0] = ld16(reg(c, s5) + escena_combate::id_escenario);
    c.r[v1].sd[0] = sx(0x00470000u);
    li(c, v1, reg(c, v1) - 23120u);
    li(c, a0, reg(c, a0) << 2);
    li(c, s0, reg(c, v1) + reg(c, a0));
    li(c, v1, ld32(reg(c, s0)));
    c.budget -= 8;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_001DE570; } }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 112u);
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
L_001DE360:;
    li(c, a0, 72u);
    c.budget -= 1;
L_001DE364:;
    c.budget -= 2;
    CALL(fn::operator_new_00100590, 0x001DE36Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];  if (t) { YIELD_AT(0x001DE224u); goto L_001DE224; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001DE21Cu); goto L_001DE21C; } }
L_001DE37C:;
    li(c, a0, ld32(reg(c, s5) + escena_combate::reparto_escena));
    c.budget -= 3;
    li(c, a1, 2u); CALL(fn::create_array_001B7210, 0x001DE388u);
    st32(sp0 + 236u, 0u);
    c.r[v1].d[0] = 0ull;
    li(c, s1, sp0 + 208u);
    c.budget -= 3;
    { bool again;
    do {
        c.r[v0].d[0] = c.r[v1].d[0] << 32;
        c.r[v0].d[0] = u64(c.r[v0].sd[0] >> 32);
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s5) + reg(c, v0));
        li(c, a1, ld32(reg(c, v0) + 256u));
        c.budget -= 7;
        if (c.r[a1].d[0] != 0ull) {
            li(c, a1, reg(c, a1) + 192u);
            c.budget -= 2;
        }
        li(c, a0, ld32(reg(c, s5) + escena_combate::reparto_escena));
        c.budget -= 3;
        li(c, a2, 1u); CALL(fn::object_insert_in_first_free_slot_001B7670, 0x001DE3C4u);
        li(c, v0, ld32(sp0 + 236u));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, s5) + reg(c, v0));
        li(c, s0, ld32(reg(c, v0) + 200u));
        c.budget -= 6;
        if (c.r[s0].d[0] != 0ull) {
            c.budget -= 2;
            li(c, a0, ld32(reg(c, s0) + 8u)); CALL(fn::memory_alloc_from_global_heap_00100270, 0x001DE3E4u);
            li(c, v1, ld32(sp0 + 236u));
            li(c, v1, reg(c, v1) << 2);
            li(c, v1, reg(c, s5) + reg(c, v1));
            st32(reg(c, v1) + 216u, reg(c, v0));
            li(c, v0, ld32(sp0 + 236u));
            li(c, v0, reg(c, v0) << 2);
            li(c, v0, reg(c, s5) + reg(c, v0));
            li(c, a1, ld32(reg(c, v0) + 216u));
            c.budget -= 10;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::decompress_then_10f6e0_001892C0, 0x001DE40Cu);
            li(c, v1, ld32(sp0 + 236u));
            li(c, v0, ld32(reg(c, s5) + escena_combate::tabla_entradas));
            li(c, a0, reg(c, v1) + 1u);
            li(c, v1, reg(c, a0) << 3);
            li(c, v1, reg(c, v1) + reg(c, a0));
            li(c, v1, reg(c, v1) << 2);
            c.budget -= 8;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::clear_fields_then_154ca0_00154110, 0x001DE42Cu);
            li(c, v0, ld32(sp0 + 236u));
            li(c, v1, ld32(reg(c, s5) + escena_combate::tabla_entradas));
            li(c, a1, reg(c, v0) + 1u);
            li(c, v0, reg(c, v0) << 2);
            li(c, a0, reg(c, a1) << 3);
            li(c, v0, reg(c, s5) + reg(c, v0));
            li(c, a0, reg(c, a0) + reg(c, a1));
            li(c, a1, ld32(reg(c, v0) + 216u));
            li(c, v0, reg(c, a0) << 2);
            c.budget -= 11;
            li(c, a0, reg(c, v1) + reg(c, v0)); CALL(fn::request_bind_header_00153FE0, 0x001DE458u);
        }
        li(c, a1, ld32(sp0 + 236u));
        li(c, s3, sp0 + 192u);
        li(c, v0, ld32(reg(c, s5) + 496u));
        li(c, v1, ld32(reg(c, s5) + escena_combate::tabla_entradas));
        c.r[a0].d[0] = c.r[s3].d[0];
        li(c, s0, ld32(reg(c, s5) + 72u));
        li(c, a2, reg(c, a1) + 1u);
        li(c, a1, reg(c, a2) << 3);
        li(c, a2, reg(c, a1) + reg(c, a2));
        li(c, a1, reg(c, v0) << 2);
        li(c, v0, reg(c, a2) << 2);
        li(c, v0, reg(c, v1) + reg(c, v0));
        li(c, v1, ld32(reg(c, v0) + 20u));
        li(c, v1, reg(c, v1) + reg(c, a1));
        li(c, v0, ld32(reg(c, v0) + 24u));
        li(c, v1, ld32(reg(c, v1)));
        c.budget -= 18;
        li(c, s2, reg(c, v0) + reg(c, v1)); CALL(fn::file_request_construct_00154D40, 0x001DE4A0u);
        c.r[v0].sd[0] = sx(0x004C0000u);
        c.r[a1].d[0] = c.r[s0].d[0];
        li(c, v0, reg(c, v0) - 22960u);
        c.r[a0].d[0] = c.r[s3].d[0];
        c.budget -= 6;
        st32(reg(c, s1), reg(c, v0)); CALL(fn::request_bind_header_00153FE0, 0x001DE4B8u);
        c.r[t1].d[0] = ld16(sp0 + 236u);
        li(c, a1, sp0 + 236u);
        li(c, a0, ld32(reg(c, s5) + escena_combate::reparto_escena));
        c.r[a3].d[0] = c.r[s2].d[0];
        c.r[a2].d[0] = c.r[a1].d[0];
        c.budget -= 7;
        c.r[t0].d[0] = c.r[s3].d[0]; CALL(fn::scene_create_character_motion_data_001B6F00, 0x001DE4D4u);
        c.budget -= 2;
        c.r[v0].sd[0] = sx(0x004C0000u);
        c.r[a0].d[0] = c.r[s3].d[0];
        li(c, v0, reg(c, v0) - 22960u);
        c.budget -= 5;
        st32(reg(c, s1), reg(c, v0)); CALL(fn::clear_fields_then_154ca0_00154110, 0x001DE55Cu);
        c.r[a0].d[0] = c.r[s3].d[0];
        c.budget -= 3;
        c.r[a1].d[0] = 0ull; CALL(fn::file_request_destruct_00154CD0, 0x001DE568u);
        c.budget -= 2;
        YIELD_AT(0x001DE4E0u);
        li(c, v0, ld32(sp0 + 236u));
        li(c, v1, reg(c, v0) + 1u);
        c.r[v0].d[0] = c.r[v1].sd[0] < 2ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; st32(sp0 + 236u, reg(c, v1));
        if (again) { YIELD_AT(0x001DE394u); }
    } while (again); }
    c.r[v0].d[0] = ld16(reg(c, s5) + escena_combate::indice_luchador_activo);
    li(c, a0, sp0 + 128u);
    c.r[a1].d[0] = ld16(reg(c, s5) + escena_combate::id_escenario);
    c.budget -= 5;
    c.r[a2].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull; CALL(fn::scene_build_placement_matrix_002AF7A0, 0x001DE508u);
    li(c, v1, ld32(reg(c, s5) + escena_combate::tarea_escenario_224));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        ld128(align16(sp0 + 128u), c.r[v0]);
        li(c, a0, reg(c, v1) + tarea_escenario::matriz_escenario);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario), c.r[v0]);
        ld128(align16(sp0 + 144u), c.r[v0]);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_1), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_2), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        c.budget -= 10;
        st128(align16(reg(c, v1) + tarea_escenario::matriz_escenario_fila_3), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001DE53Cu);
    }
    li(c, v0, ld32(reg(c, s5) + escena_combate::reparto_escena));
    c.budget -= 3;
    { const bool t = 0ull == 0ull; st32(reg(c, s5) + escena_combate::reparto_activo, reg(c, v0));  if (t) { YIELD_AT(0x001DE2C0u); goto L_001DE2C0; } }
L_001DE570:;
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DE578u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DE580u);
    li(c, a0, ld32(reg(c, v0) + juego::reproductor_flujos));
    c.budget -= 3;
    li(c, a1, ld32(reg(c, s0))); CALL(fn::stream_player_play_file_001CEAA0, 0x001DE58Cu);
    st32(reg(c, s5) + escena_combate::id_flujo_a, reg(c, v0));
    c.budget -= 3;
    li(c, s1, ld32(reg(c, s5) + escena_combate::id_flujo_a)); CALL(fn::get_game_001363C0, 0x001DE598u);
    c.budget -= 2;
    CALL(fn::get_game_001363C0, 0x001DE5A0u);
    c.budget -= 2;
    { const bool t = c.r[s1].sd[0] < 0; li(c, s0, ld32(reg(c, v0) + juego::reproductor_flujos));
        if (!t) {
            c.r[v0].sd[0] = sx(f32(1.0f));
            c.r[a0].d[0] = c.r[s0].d[0];
            c.f[12] = reg(c, v0);
            c.budget -= 5;
            c.r[a1].d[0] = c.r[s1].d[0]; CALL(fn::stream_set_volume_scaled_001CE930, 0x001DE5BCu);
            li(c, v0, ld32(reg(c, s0) + 4u));
            li(c, v1, reg(c, s1) << 2);
            li(c, v1, reg(c, v1) + reg(c, s1));
            c.r[a1].d[0] = 0ull;
            li(c, v1, reg(c, v1) << 3);
            c.f[12] = 0u;
            c.budget -= 8;
            li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stream_fade_001CF5B0, 0x001DE5DCu);
            c.budget -= 2;
            YIELD_AT(0x001DE358u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64(sp0 + 112u);
        } else {
            c.r[ra].d[0] = ld64(sp0 + 112u);
            c.budget -= 1;
        }
    }
    ld128(align16(sp0 + 96u), c.r[s6]);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(240);
}

// FUN_001DE630: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool scene_apply_active_side_data_mirror_vectors_001DE630(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, s2, ld32(reg(c, a0) + 104u));
    c.r[s0].d[0] = c.r[a0].d[0];
    c.r[s1].d[0] = ld16(reg(c, a0) + 130u);
    st32(reg(c, a0) + 104u, 0u);
    st16(reg(c, a0) + 130u, u16(0u));
    c.r[v0].d[0] = ld16(reg(c, a0) + 272u);
    li(c, t9, ld32(reg(c, a0) + escena_combate::tabla_virtual));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, t9, ld32(reg(c, t9) + 44u));
    c.budget -= 17;
    li(c, a1, ld32(reg(c, v0) + 216u)); VCALL(0x001DE674u);
    st32(reg(c, s0) + 104u, reg(c, s2));
    st16(reg(c, s0) + escena_combate::cantidad_entradas_tipo_1, u16(reg(c, s1)));
    c.r[v1].d[0] = ld16(reg(c, s0) + escena_combate::cantidad_entradas_tipo_1);
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[a2].d[0] = 0ull;
        if (!t) {
            c.r[a1].d[0] = 0ull;
            li(c, a0, 1u);
            c.budget -= 2;
            { bool again;
            do {
                li(c, v1, ld32(reg(c, s0) + 104u));
                li(c, v1, reg(c, v1) + reg(c, a1));
                st32(reg(c, v1) + 20u, 0u);
                c.r[v1].d[0] = ld16(reg(c, s0) + escena_combate::indice_luchador_activo);
                c.budget -= 6;
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v1, ld32(reg(c, s0) + 104u));
                    li(c, v1, reg(c, v1) + reg(c, a1));
                    c.budget -= 4;
                    { const bool t = 0ull == 0ull; st8(reg(c, v1) + 24u, u8(reg(c, a0)));  if (t) { YIELD_AT(0x001DE6B0u); goto L_001DE6B0; } }
                }
                c.budget -= 1;
L_001DE6B0:;
                c.r[v1].d[0] = ld16(reg(c, s0) + escena_combate::cantidad_entradas_tipo_1);
                li(c, a2, reg(c, a2) + 1u);
                c.r[v1].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, a1, reg(c, a1) + 28u);
                if (again) { YIELD_AT(0x001DE694u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = ld16(reg(c, s0) + escena_combate::indice_luchador_activo);
    c.budget -= 3;
    if (c.r[v1].d[0] == 0ull) {
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 48u);
        ld128(align16(sp0 + 32u), c.r[s2]);
        ld128(align16(sp0 + 16u), c.r[s1]);
        ld128(align16(sp0), c.r[s0]);
        c.budget -= 5;
        RETURN_FRAME(112);
    }
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 108u, reg(c, v1));
    ld128(align16(reg(c, s0) + escena_combate::vector_principal_a), c.r[v1]);
    st32(sp0 + 96u, 0u);
    st32(sp0 + 100u, 0u);
    st32(sp0 + 104u, 0u);
    st128(align16(sp0 + 96u), c.r[v1]);
    c.f[0] = ld32(sp0 + 96u);
    c.f[0] = c.f[0] ^ fp::kSign;
    st32(sp0 + 96u, c.f[0]);
    ld128(align16(sp0 + 96u), c.r[v1]);
    st128(align16(reg(c, s0) + escena_combate::vector_principal_a), c.r[v1]);
    ld128(align16(reg(c, s0) + escena_combate::vector_principal_b), c.r[v1]);
    st128(align16(sp0 + 96u), c.r[v1]);
    c.f[0] = ld32(sp0 + 96u);
    c.f[0] = c.f[0] ^ fp::kSign;
    st32(sp0 + 96u, c.f[0]);
    ld128(align16(sp0 + 96u), c.r[v1]);
    c.budget -= 20;
    st128(align16(reg(c, s0) + escena_combate::vector_principal_b), c.r[v1]);
    YIELD_AT(0x001DE6D4u);
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(112);
}

// FUN_001DED50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0, 1561C0, 1D8740. Evidencia: traduccion. Confianza: baja.
bool combat_scene_init_from_stage_and_fighters_001DED50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    st32(reg(c, a0) + 480u, 0u);
    c.r[s0].d[0] = c.r[a3].d[0];
    c.budget -= 14;
    li(c, a0, 196u); CALL(fn::operator_new_array_00100480, 0x001DED88u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s3].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x001D0000u);
            c.r[a2].sd[0] = sx(0x00140000u);
            c.r[a0].d[0] = c.r[s3].d[0];
            li(c, a1, reg(c, a1) + 22368u);
            li(c, a2, reg(c, a2) - 24448u);
            li(c, a3, 36u);
            c.budget -= 8;
            li(c, t0, 5u); CALL(fn::construct_new_array_001022A0, 0x001DEF90u);
            c.budget -= 2;
            c.r[s3].d[0] = c.r[v0].d[0];
            YIELD_AT(0x001DED90u);
        }
    }
    st32(reg(c, s2) + escena_combate::tabla_entradas, reg(c, s3));
    st16(reg(c, s2) + escena_combate::id_escenario, u16(reg(c, s4)));
    c.r[v1].d[0] = ld16(reg(c, s1) + 1078u);
    c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 6;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
        YIELD_AT(0x001DEDC0u);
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
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        st16(reg(c, s2) + escena_combate::id_personaje_a, u16(reg(c, v1)));
    } else {
        li(c, v1, 255u);
        st16(reg(c, s2) + escena_combate::id_personaje_a, u16(reg(c, v1)));
        c.budget -= 2;
    }
    c.r[v1].d[0] = ld16(reg(c, s0) + 1078u);
    c.r[v0].d[0] = c.r[v1].sd[0] < 29ll ? 1ull : 0ull;
    c.budget -= 4;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
        YIELD_AT(0x001DEE04u);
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
    c.r[v0].d[0] = c.r[v0].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        st16(reg(c, s2) + escena_combate::id_personaje_b, u16(reg(c, v1)));
    } else {
        li(c, v1, 255u);
        st16(reg(c, s2) + escena_combate::id_personaje_b, u16(reg(c, v1)));
        c.budget -= 2;
    }
    c.budget -= 2;
    c.r[a0].d[0] = ld16(reg(c, s2) + escena_combate::id_personaje_a); CALL(fn::map_variant_character_id_to_base_001D8740, 0x001DEE28u);
    st16(reg(c, s2) + escena_combate::codigo_personaje_a, u16(reg(c, v0)));
    c.budget -= 3;
    c.r[a0].d[0] = ld16(reg(c, s2) + escena_combate::id_personaje_b); CALL(fn::map_variant_character_id_to_base_001D8740, 0x001DEE34u);
    st16(reg(c, s2) + escena_combate::codigo_personaje_b, u16(reg(c, v0)));
    c.r[v1].sd[0] = sx(0x00490000u);
    st32(reg(c, s2) + escena_combate::luchador_a, reg(c, s1));
    li(c, v1, reg(c, v1) - 13664u);
    st32(reg(c, s2) + escena_combate::luchador_b, reg(c, s0));
    li(c, a0, ld32(reg(c, s1) + 3520u));
    st32(reg(c, s2) + 116u, reg(c, a0));
    li(c, a0, ld32(reg(c, s0) + 3520u));
    st32(reg(c, s2) + 120u, reg(c, a0));
    c.r[a1].d[0] = ld16(reg(c, s2) + escena_combate::id_escenario);
    li(c, a0, reg(c, a1) << 2);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 1);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 4);
    li(c, a1, reg(c, v1) + reg(c, a0));
    ld128(align16(reg(c, a1)), c.r[a0]);
    st128(align16(reg(c, s2) + escena_combate::bloque_vec4_secundario), c.r[a0]);
    li(c, a0, ld32(reg(c, a1) + 16u));
    st32(reg(c, s2) + 320u, reg(c, a0));
    c.f[2] = ld32(reg(c, a1) + 20u);
    c.f[1] = ld32(reg(c, a1) + 24u);
    c.f[0] = ld32(reg(c, a1) + 28u);
    st32(reg(c, s2) + 324u, c.f[2]);
    st32(reg(c, s2) + 328u, c.f[1]);
    st32(reg(c, s2) + 332u, c.f[0]);
    c.r[a1].d[0] = ld16(reg(c, s2) + escena_combate::id_escenario);
    li(c, a0, reg(c, a1) << 2);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 1);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 4);
    li(c, a1, reg(c, v1) + reg(c, a0));
    ld128(align16(reg(c, a1) + 48u), c.r[a0]);
    st128(align16(reg(c, s2) + escena_combate::bloque_vec4_principal_a), c.r[a0]);
    li(c, a0, ld32(reg(c, a1) + 64u));
    st32(reg(c, s2) + 368u, reg(c, a0));
    c.f[2] = ld32(reg(c, a1) + 68u);
    c.f[1] = ld32(reg(c, a1) + 72u);
    c.f[0] = ld32(reg(c, a1) + 76u);
    st32(reg(c, s2) + 372u, c.f[2]);
    st32(reg(c, s2) + 376u, c.f[1]);
    st32(reg(c, s2) + 380u, c.f[0]);
    ld128(align16(reg(c, a1) + 96u), c.r[a0]);
    st128(align16(reg(c, s2) + escena_combate::vector_principal_a), c.r[a0]);
    c.r[a1].d[0] = ld16(reg(c, s2) + escena_combate::id_escenario);
    li(c, a0, reg(c, a1) << 2);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 1);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 4);
    li(c, a0, reg(c, v1) + reg(c, a0));
    ld128(align16(reg(c, a0) + 112u), c.r[v1]);
    st128(align16(reg(c, s2) + escena_combate::bloque_vec4_principal_b), c.r[v1]);
    li(c, v1, ld32(reg(c, a0) + 128u));
    st32(reg(c, s2) + 432u, reg(c, v1));
    c.f[2] = ld32(reg(c, a0) + 132u);
    c.f[1] = ld32(reg(c, a0) + 136u);
    c.f[0] = ld32(reg(c, a0) + 140u);
    st32(reg(c, s2) + 436u, c.f[2]);
    st32(reg(c, s2) + 440u, c.f[1]);
    st32(reg(c, s2) + 444u, c.f[0]);
    ld128(align16(reg(c, a0) + 160u), c.r[v1]);
    c.budget -= 65;
    { const bool t = c.r[s1].d[0] == 0ull; st128(align16(reg(c, s2) + escena_combate::vector_principal_b), c.r[v1]);
        if (!t) {
            c.f[12] = 0u;
            li(c, a0, reg(c, s1) + 192u);
            c.r[a1].d[0] = 0ull;
            c.budget -= 5;
            c.r[a2].d[0] = 0ull; CALL(fn::model_set_motion_code_with_blend_tracks_001561C0, 0x001DEF4Cu);
        }
    }
    c.budget -= 2;
    if (c.r[s0].d[0] != 0ull) {
        c.f[12] = 0u;
        li(c, a0, reg(c, s0) + 192u);
        c.r[a1].d[0] = 0ull;
        c.budget -= 5;
        c.r[a2].d[0] = 0ull; CALL(fn::model_set_motion_code_with_blend_tracks_001561C0, 0x001DEF68u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 80u);
    } else {
        c.r[ra].d[0] = ld64(sp0 + 80u);
        c.budget -= 1;
    }
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(96);
}

// FUN_001F1DE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 15FF50. Evidencia: traduccion. Confianza: baja.
bool effect_cull_child_stage_for_view_001F1DE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    st64(sp0, c.r[ra].d[0]);
    li(c, v1, ld32(reg(c, a0) + 156u));
    c.budget -= 5;
    if (c.r[v1].d[0] != 0ull) {
        c.r[v0].sd[0] = sx(f32(1.0f));
        ld128(align16(reg(c, a2)), c.r[v1]);
        st32(sp0 + 28u, reg(c, v0));
        st32(sp0 + 44u, reg(c, v0));
        ld128(align16(reg(c, a1)), c.r[v0]);
        st32(sp0 + 16u, 0u);
        st32(sp0 + 20u, 0u);
        st32(sp0 + 24u, 0u);
        li(c, a2, sp0 + 16u);
        st32(sp0 + 32u, 0u);
        st32(sp0 + 36u, 0u);
        st32(sp0 + 40u, 0u);
        st128(align16(sp0 + 16u), c.r[v1]);
        st128(align16(sp0 + 32u), c.r[v0]);
        li(c, a0, ld32(reg(c, a0) + 156u));
        c.budget -= 17;
        li(c, a1, sp0 + 32u); CALL(fn::update_grid_cell_visibility_from_camera_0015FF50, 0x001F1E40u);
        c.budget -= 2;
        YIELD_AT(0x001F1DF4u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0);
    c.budget -= 2;
    RETURN_FRAME(48);
}

// FUN_001F22E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 1521C0, 1CF790, 1CFBA0, 1F4510, 1F4850, 318450, 3189D0, 322740, 322CE0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool effect_advance_time_and_update_nodes_001F22E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1216u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(2.0f));
    c.f[1] = ld32(reg(c, a1));
    st64(sp0 + 160u, c.r[ra].d[0]);
    c.f[2] = reg(c, v0);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[2]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.f[0] = ld32(reg(c, a0) + 216u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
    st32(reg(c, a0) + 216u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 220u);
    c.f[0] = ld32(reg(c, a0) + 216u);
    fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
    c.budget -= 26;
    { const bool t = !(c.fcr31 & kFpuCondition); st32(sp0 + 188u, reg(c, a2));
        if (t) {
            c.budget -= 2;
            st32(reg(c, s5) + efecto_matrices_movimiento::tiempo, c.f[1]);
            YIELD_AT(0x001F2348u);
        }
    }
    li(c, a0, ld32(reg(c, s5) + 156u));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 56u));
        li(c, t9, ld32(reg(c, t9) + 152u));
        c.budget -= 4;
        c.f[12] = ld32(reg(c, s2)); VCALL(0x001F2364u);
    }
    li(c, a0, ld32(reg(c, s5) + 152u));
    c.budget -= 3;
    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001F2610; } }
    c.budget -= 2;
    c.r[a1].d[0] = c.r[s2].d[0]; CALL(fn::motion_advance_time_with_end_check_001CFBA0, 0x001F2378u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = ld16(reg(c, s5) + 212u);  if (t) { goto L_001F2614; } }
L_001F2390:;
    c.budget -= 2;
    li(c, a0, sp0 + 1152u); CALL(fn::mat4_set_identity_00322CE0, 0x001F2398u);
    c.budget -= 2;
    li(c, a0, sp0 + 1088u); CALL(fn::mat4_set_identity_00322CE0, 0x001F23A0u);
    c.r[v1].d[0] = ld16(reg(c, s5) + 212u);
    c.f[20] = ld32(reg(c, s5) + efecto_matrices_movimiento::tiempo);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s1].d[0] = 0ull;
        if (t) {
            c.r[s0].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 144u));
                c.f[12] = ld32(reg(c, s2));
                li(c, v0, reg(c, v0) + reg(c, s0));
                li(c, a0, ld32(reg(c, v0)));
                c.budget -= 6;
                c.r[a1].d[0] = 0ull; CALL(fn::motion_advance_half_step_clear_tracks_001521C0, 0x001F2640u);
                li(c, v1, ld32(reg(c, s5) + 144u));
                c.f[20] = 0u;
                li(c, v1, reg(c, v1) + reg(c, s0));
                li(c, a0, ld32(reg(c, v1)));
                li(c, v1, ld32(reg(c, a0) + 28u));
                c.r[v1].d[0] = ld16(reg(c, v1) + 16u);
                c.budget -= 8;
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v1, ld32(reg(c, a0) + 64u));
                    c.budget -= 3;
                    if (c.r[v1].d[0] != 0ull) {
                        c.f[20] = ld32(reg(c, v1) + 28u);
                        c.budget -= 1;
                    }
                }
                c.r[v1].d[0] = ld16(reg(c, s5) + 212u);
                li(c, s1, reg(c, s1) + 1u);
                c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 12u);
                if (again) { YIELD_AT(0x001F2628u); }
            } while (again); }
            c.budget -= 2;
            c.r[v1].d[0] = ld16(reg(c, s5) + efecto_matrices_movimiento::cantidad_nodos);
            YIELD_AT(0x001F23B8u);
        } else {
            c.r[v1].d[0] = ld16(reg(c, s5) + efecto_matrices_movimiento::cantidad_nodos);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_001F2794; } }
    c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s7].d[0] = 0ull;  if (t) { goto L_001F25F0; } }
    c.r[s0].d[0] = 0ull;
    c.budget -= 1;
L_001F23D4:;
    li(c, v1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_partes));
    li(c, v1, reg(c, v1) + reg(c, s0));
    li(c, v1, ld32(reg(c, v1) + 8u));
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_001F2710; } }
    li(c, a1, ld32(reg(c, v1) + 52u));
    li(c, a0, sp0 + 960u);
    c.budget -= 4;
    c.f[12] = c.f[20]; CALL(fn::object_combine_three_slot_vec4s_00318450, 0x001F23F8u);
    c.budget -= 2;
    li(c, a0, sp0 + 1024u); CALL(fn::mat4_set_identity_00322CE0, 0x001F2400u);
    li(c, v1, sp0 + 960u);
    li(c, a3, sp0 + 1024u);
    ld128(align16(reg(c, v1)), c.r[a2]);
    ld128(align16(reg(c, v1) + 16u), c.r[a1]);
    ld128(align16(reg(c, v1) + 32u), c.r[a0]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a1]);
    ld128(align16(reg(c, v1) + 48u), c.r[v1]);
    st128(align16(reg(c, a3) + 32u), c.r[a0]);
    st128(align16(reg(c, a3) + 48u), c.r[v1]);
    li(c, v1, sp0 + 1040u);
    ld128(align16(sp0 + 1024u), c.r[a3]);
    ld128(align16(reg(c, v1)), c.r[a2]);
    st128(align16(sp0 + 1088u), c.r[a3]);
    li(c, v1, sp0 + 1056u);
    ld128(align16(reg(c, v1)), c.r[a1]);
    li(c, v1, sp0 + 1072u);
    ld128(align16(reg(c, v1)), c.r[a0]);
    li(c, v1, sp0 + 1104u);
    st128(align16(reg(c, v1)), c.r[a2]);
    li(c, v1, sp0 + 1120u);
    st128(align16(reg(c, v1)), c.r[a1]);
    li(c, v1, sp0 + 1136u);
    st128(align16(reg(c, v1)), c.r[a0]);
    li(c, v1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_partes));
    li(c, v1, reg(c, v1) + reg(c, s0));
    c.r[v1].d[0] = ld16(reg(c, v1) + 12u);
    c.r[at].d[0] = c.r[v1].sd[0] < 2ll ? 1ull : 0ull;
    c.budget -= 30;
    { const bool t = c.r[at].d[0] != 0ull;  if (t) { goto L_001F268C; } }
    li(c, s4, reg(c, v1) - 1u);
    c.budget -= 3;
    { const bool t = c.r[s4].sd[0] < 0;  if (t) { goto L_001F2710; } }
    c.budget -= 2;
    { const bool t = c.r[s4].sd[0] < 0; li(c, s8, sp0 + 320u);  if (t) { goto L_001F2710; } }
    li(c, v0, reg(c, s4) << 1);
    li(c, v0, reg(c, v0) + reg(c, s4));
    li(c, s6, reg(c, v0) << 8);
    c.budget -= 3;
    { bool again;
    do {
        li(c, v0, sp0 + 1104u);
        ld128(align16(reg(c, v0)), c.r[a1]);
        li(c, s3, reg(c, s4) + 1u);
        ld128(align16(sp0 + 1088u), c.r[a2]);
        li(c, v0, sp0 + 1120u);
        ld128(align16(reg(c, v0)), c.r[a0]);
        st128(align16(sp0 + 1152u), c.r[a2]);
        li(c, v0, sp0 + 1136u);
        ld128(align16(reg(c, v0)), c.r[v1]);
        li(c, v0, sp0 + 1168u);
        st128(align16(reg(c, v0)), c.r[a1]);
        li(c, v0, sp0 + 1184u);
        st128(align16(reg(c, v0)), c.r[a0]);
        li(c, v0, sp0 + 1200u);
        c.budget -= 16;
        { const bool t = c.r[s3].sd[0] <= 0; st128(align16(reg(c, v0)), c.r[v1]);
            if (!t) {
                li(c, s2, sp0 + 832u);
                c.budget -= 3;
                { const bool t = c.r[s3].sd[0] <= 0; li(c, s1, sp0 + 896u);
                    if (!t) {
                        c.budget -= 1;
                        { bool again;
                        do {
                            li(c, a1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_partes));
                            c.r[v0].d[0] = c.r[s3].d[0] & 65535ull;
                            li(c, a0, sp0 + 832u);
                            li(c, v1, reg(c, v0) << 4);
                            c.f[12] = c.f[20];
                            li(c, v0, reg(c, s0) + reg(c, a1));
                            li(c, v0, ld32(reg(c, v0) + 8u));
                            li(c, v0, ld32(reg(c, v0) + 52u));
                            c.budget -= 10;
                            li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::object_combine_three_slot_vec4s_00318450, 0x001F2510u);
                            c.budget -= 2;
                            li(c, a0, sp0 + 896u); CALL(fn::mat4_set_identity_00322CE0, 0x001F2518u);
                            ld128(align16(reg(c, s2)), c.r[t0]);
                            li(c, a0, sp0 + 1152u);
                            ld128(align16(reg(c, s2) + 16u), c.r[a3]);
                            c.r[a1].d[0] = c.r[a0].d[0];
                            ld128(align16(reg(c, s2) + 32u), c.r[v1]);
                            li(c, a2, sp0 + 896u);
                            ld128(align16(reg(c, s2) + 48u), c.r[v0]);
                            st128(align16(reg(c, s1)), c.r[t0]);
                            st128(align16(reg(c, s1) + 16u), c.r[a3]);
                            st128(align16(reg(c, s1) + 32u), c.r[v1]);
                            c.budget -= 12;
                            st128(align16(reg(c, s1) + 48u), c.r[v0]); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x001F2548u);
                            li(c, s3, reg(c, s3) - 1u);
                            c.budget -= 3;
                            again = c.r[s3].sd[0] > 0;
                            if (again) { YIELD_AT(0x001F24E8u); }
                        } while (again); }
                        c.budget -= 1;
                    }
                }
            }
        }
        li(c, a0, sp0 + 320u);
        li(c, a1, sp0 + 1152u);
        c.budget -= 4;
        li(c, a2, reg(c, s5) + efecto_matrices_movimiento::matriz_mundo); CALL(fn::mat4_multiply_00322740, 0x001F2568u);
        c.budget -= 2;
        li(c, a0, sp0 + 768u); CALL(fn::mat4_set_identity_00322CE0, 0x001F2570u);
        ld128(align16(reg(c, s8)), c.r[a2]);
        li(c, v0, sp0 + 768u);
        ld128(align16(reg(c, s8) + 16u), c.r[a1]);
        ld128(align16(reg(c, s8) + 32u), c.r[a0]);
        ld128(align16(reg(c, s8) + 48u), c.r[v1]);
        st128(align16(reg(c, v0)), c.r[a2]);
        st128(align16(reg(c, v0) + 16u), c.r[a1]);
        st128(align16(reg(c, v0) + 32u), c.r[a0]);
        st128(align16(reg(c, v0) + 48u), c.r[v1]);
        li(c, v1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_partes));
        ld128(align16(sp0 + 768u), c.r[v0]);
        li(c, v1, reg(c, s0) + reg(c, v1));
        li(c, v1, ld32(reg(c, v1)));
        li(c, v1, reg(c, v1) + reg(c, s6));
        li(c, a0, ld32(reg(c, v1) + 4u));
        st128(align16(reg(c, a0)), c.r[v0]);
        li(c, v0, sp0 + 784u);
        ld128(align16(reg(c, v0)), c.r[v0]);
        st128(align16(reg(c, a0) + 16u), c.r[v0]);
        li(c, v0, sp0 + 800u);
        ld128(align16(reg(c, v0)), c.r[v0]);
        st128(align16(reg(c, a0) + 32u), c.r[v0]);
        li(c, v0, sp0 + 816u);
        ld128(align16(reg(c, v0)), c.r[v0]);
        c.budget -= 26;
        st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001F25D8u);
        li(c, s4, reg(c, s4) - 1u);
        c.budget -= 3;
        again = c.r[s4].sd[0] >= 0; li(c, s6, reg(c, s6) - 768u);
        if (again) { YIELD_AT(0x001F2498u); }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_001F2710; } }
L_001F25F0:;
    c.r[v1].d[0] = ld16(reg(c, s5) + 210u);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = 0ull;
        if (t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                c.f[1] = ld32(reg(c, s5) + efecto_matrices_movimiento::tiempo);
                li(c, v0, ld32(reg(c, s5) + 136u));
                c.f[0] = ld32(reg(c, s5) + 220u);
                li(c, a1, ld32(sp0 + 188u));
                li(c, a0, reg(c, v0) + reg(c, s1));
                c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 10;
                CALL(fn::effect_draw_shrinking_trail_pieces_001F4850, 0x001F2974u);
                c.r[v1].d[0] = ld16(reg(c, s5) + 210u);
                li(c, s0, reg(c, s0) + 1u);
                c.r[v1].d[0] = c.r[s0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 24u);
                if (again) { YIELD_AT(0x001F294Cu); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x001F2600u);
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 12;
    RETURN_FRAME(1216);
L_001F2610:;
    c.r[v0].d[0] = ld16(reg(c, s5) + 212u);
    c.budget -= 1;
L_001F2614:;
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull;  if (t) { YIELD_AT(0x001F2390u); goto L_001F2390; } }
    c.budget -= 2;
    YIELD_AT(0x001F2380u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::effect_update_child_matrices_001F4510, 0x001F2388u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { goto L_001F25F0; } }
L_001F268C:;
    li(c, a0, sp0 + 256u);
    li(c, a1, sp0 + 1088u);
    c.budget -= 4;
    li(c, a2, reg(c, s5) + efecto_matrices_movimiento::matriz_mundo); CALL(fn::mat4_multiply_00322740, 0x001F269Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 704u); CALL(fn::mat4_set_identity_00322CE0, 0x001F26A4u);
    li(c, v0, sp0 + 256u);
    li(c, a2, sp0 + 704u);
    ld128(align16(reg(c, v0)), c.r[a1]);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a2)), c.r[a1]);
    st128(align16(reg(c, a2) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a2) + 32u), c.r[v1]);
    st128(align16(reg(c, a2) + 48u), c.r[v0]);
    li(c, v1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_partes));
    ld128(align16(sp0 + 704u), c.r[v0]);
    li(c, v1, reg(c, v1) + reg(c, s0));
    li(c, v1, ld32(reg(c, v1)));
    li(c, a0, ld32(reg(c, v1) + 4u));
    st128(align16(reg(c, a0)), c.r[v0]);
    li(c, v0, sp0 + 720u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    st128(align16(reg(c, a0) + 16u), c.r[v0]);
    li(c, v0, sp0 + 736u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    st128(align16(reg(c, a0) + 32u), c.r[v0]);
    li(c, v0, sp0 + 752u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    c.budget -= 26;
    st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001F270Cu);
    c.budget -= 1;
L_001F2710:;
    li(c, v1, ld32(reg(c, s5) + 152u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        li(c, v1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_partes));
        li(c, a0, reg(c, v1) + reg(c, s0));
        c.r[v1].d[0] = ld16(reg(c, a0) + 12u);
        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 6;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
            if (!t) {
                c.r[s2].d[0] = 0ull;
                c.budget -= 1;
                { bool again;
                do {
                    li(c, v0, ld32(reg(c, a0)));
                    li(c, a1, reg(c, v0) + reg(c, s2));
                    c.budget -= 4;
                    if (c.r[a1].d[0] != 0ull) {
                        li(c, a1, ld32(reg(c, a1)));
                        c.budget -= 2;
                    }
                    c.budget -= 2;
                    li(c, a0, ld32(reg(c, s5) + 152u)); CALL(fn::apply_channel_001CF790, 0x001F2758u);
                    li(c, v1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_partes));
                    li(c, s1, reg(c, s1) + 1u);
                    li(c, a0, reg(c, s0) + reg(c, v1));
                    c.r[v1].d[0] = ld16(reg(c, a0) + 12u);
                    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                    c.budget -= 7;
                    again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 768u);
                    if (again) { YIELD_AT(0x001F2738u); }
                } while (again); }
                c.budget -= 1;
            }
        }
    }
    c.r[v1].d[0] = ld16(reg(c, s5) + efecto_matrices_movimiento::cantidad_nodos);
    li(c, s7, reg(c, s7) + 1u);
    c.r[v1].d[0] = c.r[s7].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 16u);  if (t) { YIELD_AT(0x001F23D4u); goto L_001F23D4; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001F25F0u); goto L_001F25F0; } }
L_001F2794:;
    li(c, v0, ld32(reg(c, s5) + 144u));
    li(c, a0, sp0 + 576u);
    li(c, v0, ld32(reg(c, v0) + 4u));
    li(c, a1, ld32(reg(c, v0) + 52u));
    c.budget -= 6;
    c.f[12] = c.f[20]; CALL(fn::object_combine_three_slot_vec4s_00318450, 0x001F27ACu);
    c.budget -= 2;
    li(c, a0, sp0 + 640u); CALL(fn::mat4_set_identity_00322CE0, 0x001F27B4u);
    li(c, v0, sp0 + 576u);
    li(c, a2, sp0 + 640u);
    ld128(align16(reg(c, v0)), c.r[a1]);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a2)), c.r[a1]);
    st128(align16(reg(c, a2) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a2) + 32u), c.r[v1]);
    st128(align16(reg(c, a2) + 48u), c.r[v0]);
    ld128(align16(sp0 + 640u), c.r[v0]);
    st128(align16(reg(c, s5)), c.r[v0]);
    ld128(align16(sp0 + 656u), c.r[v0]);
    st128(align16(reg(c, s5) + 16u), c.r[v0]);
    ld128(align16(sp0 + 672u), c.r[v0]);
    st128(align16(reg(c, s5) + 32u), c.r[v0]);
    ld128(align16(sp0 + 688u), c.r[v0]);
    st128(align16(reg(c, s5) + 48u), c.r[v0]);
    c.r[v0].d[0] = ld16(reg(c, s5) + efecto_matrices_movimiento::cantidad_hijos);
    li(c, s1, reg(c, v0) - 1u);
    c.budget -= 22;
    if (c.r[s1].sd[0] >= 0) {
        li(c, s7, sp0 + 192u);
        li(c, s6, sp0 + 384u);
        c.budget -= 4;
        { const bool t = c.r[s1].sd[0] < 0; li(c, s8, sp0 + 400u);
            if (!t) {
                li(c, v0, reg(c, s1) << 2);
                li(c, v1, reg(c, v0) + reg(c, s1));
                li(c, v0, reg(c, v1) << 2);
                li(c, v0, reg(c, v1) + reg(c, v0));
                li(c, s2, reg(c, v0) << 4);
                c.budget -= 5;
                { bool again;
                do {
                    c.budget -= 2;
                    li(c, a0, sp0 + 1152u); CALL(fn::mat4_set_identity_00322CE0, 0x001F2838u);
                    li(c, s0, reg(c, s1) + 1u);
                    c.budget -= 3;
                    if (c.r[s0].sd[0] >= 0) {
                        li(c, s4, sp0 + 448u);
                        c.budget -= 3;
                        { const bool t = c.r[s0].sd[0] < 0; li(c, s3, sp0 + 512u);
                            if (!t) {
                                { bool again;
                                do {
                                    li(c, a1, ld32(reg(c, s5) + 144u));
                                    c.r[v0].d[0] = c.r[s0].d[0] & 65535ull;
                                    li(c, a0, sp0 + 448u);
                                    li(c, v1, reg(c, v0) << 4);
                                    c.f[12] = c.f[20];
                                    li(c, v0, ld32(reg(c, a1) + 4u));
                                    li(c, v0, ld32(reg(c, v0) + 52u));
                                    c.budget -= 9;
                                    li(c, a1, reg(c, v0) + reg(c, v1)); CALL(fn::object_combine_three_slot_vec4s_00318450, 0x001F2874u);
                                    c.budget -= 2;
                                    li(c, a0, sp0 + 512u); CALL(fn::mat4_set_identity_00322CE0, 0x001F287Cu);
                                    ld128(align16(reg(c, s4)), c.r[t0]);
                                    li(c, a0, sp0 + 1152u);
                                    ld128(align16(reg(c, s4) + 16u), c.r[a3]);
                                    c.r[a1].d[0] = c.r[a0].d[0];
                                    ld128(align16(reg(c, s4) + 32u), c.r[v1]);
                                    li(c, a2, sp0 + 512u);
                                    ld128(align16(reg(c, s4) + 48u), c.r[v0]);
                                    st128(align16(reg(c, s3)), c.r[t0]);
                                    st128(align16(reg(c, s3) + 16u), c.r[a3]);
                                    st128(align16(reg(c, s3) + 32u), c.r[v1]);
                                    c.budget -= 12;
                                    st128(align16(reg(c, s3) + 48u), c.r[v0]); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x001F28ACu);
                                    li(c, s0, reg(c, s0) - 1u);
                                    c.budget -= 3;
                                    again = c.r[s0].sd[0] >= 0;
                                    if (again) { YIELD_AT(0x001F2850u); }
                                } while (again); }
                            }
                        }
                    }
                    li(c, a0, sp0 + 192u);
                    li(c, a1, sp0 + 1152u);
                    c.budget -= 4;
                    li(c, a2, reg(c, s5) + efecto_matrices_movimiento::matriz_mundo); CALL(fn::mat4_multiply_00322740, 0x001F28C8u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 384u); CALL(fn::mat4_set_identity_00322CE0, 0x001F28D0u);
                    ld128(align16(reg(c, s7)), c.r[a1]);
                    ld128(align16(reg(c, s7) + 16u), c.r[a0]);
                    ld128(align16(reg(c, s7) + 32u), c.r[v1]);
                    ld128(align16(reg(c, s7) + 48u), c.r[v0]);
                    st128(align16(reg(c, s6)), c.r[a1]);
                    st128(align16(reg(c, s6) + 16u), c.r[a0]);
                    st128(align16(reg(c, s6) + 32u), c.r[v1]);
                    st128(align16(reg(c, s6) + 48u), c.r[v0]);
                    li(c, v1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_hijos));
                    ld128(align16(reg(c, s6)), c.r[v0]);
                    li(c, v1, reg(c, v1) + reg(c, s2));
                    st128(align16(reg(c, v1) + 64u), c.r[v0]);
                    li(c, a0, reg(c, v1) + 64u);
                    ld128(align16(reg(c, s8)), c.r[v0]);
                    st128(align16(reg(c, v1) + 80u), c.r[v0]);
                    li(c, v0, sp0 + 416u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st128(align16(reg(c, v1) + 96u), c.r[v0]);
                    li(c, v0, sp0 + 432u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    c.budget -= 22;
                    st128(align16(reg(c, v1) + 112u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001F2928u);
                    li(c, s1, reg(c, s1) - 1u);
                    c.budget -= 3;
                    again = c.r[s1].sd[0] >= 0; li(c, s2, reg(c, s2) - 400u);
                    if (again) { YIELD_AT(0x001F2830u); }
                } while (again); }
                c.budget -= 1;
            }
        }
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::effect_update_child_matrices_001F4510, 0x001F2940u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001F25F0u); goto L_001F25F0; } }
}

// FUN_001F32D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1F3360, 1F38A0, 1F3A30, 1F4370. Evidencia: traduccion. Confianza: baja.
bool effect_set_placement_and_load_its_file_001F32D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    c.r[s0].d[0] = c.r[a0].d[0];
    st32(reg(c, a0) + 148u, reg(c, s1));
    li(c, a1, ld32(reg(c, s0) + efecto_con_archivo::registro_colocacion));
    c.budget -= 10;
    li(c, a0, sp0 + 48u); CALL(fn::effect_build_placement_matrix_from_record_001F38A0, 0x001F32F8u);
    ld128(align16(sp0 + 48u), c.r[v0]);
    c.r[a0].d[0] = c.r[s1].d[0];
    st128(align16(reg(c, s0) + efecto_con_archivo::matriz_efecto), c.r[v0]);
    ld128(align16(sp0 + 64u), c.r[v0]);
    st128(align16(reg(c, s0) + efecto_con_archivo::matriz_efecto + 16u), c.r[v0]);
    ld128(align16(sp0 + 80u), c.r[v0]);
    st128(align16(reg(c, s0) + efecto_con_archivo::matriz_efecto + 32u), c.r[v0]);
    ld128(align16(sp0 + 96u), c.r[v0]);
    c.budget -= 10;
    st128(align16(reg(c, s0) + efecto_con_archivo::matriz_efecto + 48u), c.r[v0]); CALL(fn::maybe_effect_map_id_to_file_001F3360, 0x001F3320u);
    st32(sp0 + 124u, reg(c, v0));
    li(c, v1, ld32(reg(c, s0) + efecto_con_archivo::id_archivo));
    c.budget -= 4;
    if (c.r[v1].d[0] != c.r[v0].d[0]) {
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::release_lists_001F4370, 0x001F3340u);
        }
    }
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 3;
    li(c, a1, sp0 + 124u); CALL(fn::effect_change_file_and_load_001F3A30, 0x001F334Cu);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(128);
}

// FUN_001F38A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 159920, 159950, 1599B0, 17BD90, 198E10, 198E70, 322740, 3229D0, 322B90, 322CE0, 3239D0. Evidencia: traduccion. Confianza: baja.
bool effect_build_placement_matrix_from_record_001F38A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 496u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    c.r[s0].d[0] = c.r[a0].d[0];
    c.budget -= 8;
    li(c, a0, sp0 + 432u); CALL(fn::mat4_set_identity_00322CE0, 0x001F38C0u);
    c.budget -= 2;
    li(c, a0, sp0 + 432u); CALL(fn::mat4_set_identity_00322CE0, 0x001F38C8u);
    c.budget -= 2;
    li(c, a0, sp0 + 176u); CALL(fn::identity_return_self_001599B0, 0x001F38D0u);
    c.f[12] = ld32(reg(c, gp) - 31500u);
    c.budget -= 3;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::rotation_matrix_about_z_00322B90, 0x001F38DCu);
    c.r[a1].d[0] = c.r[v0].d[0];
    li(c, a0, sp0 + 240u);
    c.budget -= 4;
    li(c, a2, sp0 + 432u); CALL(fn::mat4_multiply_00322740, 0x001F38ECu);
    li(c, a0, sp0 + 304u);
    c.budget -= 3;
    li(c, a1, sp0 + 240u); CALL(fn::mat4_copy_b_00159950, 0x001F38F8u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 432u); CALL(fn::mat4_copy_plain_00159920, 0x001F3904u);
    c.f[2] = ld32(reg(c, s1) + 32u);
    c.r[v0].sd[0] = sx(0x40490000u);
    c.f[1] = ld32(reg(c, s1) + 28u);
    c.r[a0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    c.f[0] = ld32(reg(c, s1) + 24u);
    c.r[v1].sd[0] = sx(f32(180.0f));
    c.f[4] = reg(c, a0);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[3] = reg(c, v1);
    li(c, a1, sp0 + 416u);
    li(c, a0, sp0 + 384u);
    li(c, a2, sp0 + 432u);
    c.f[2] = fp::ee::mul(c.fcr31, c.f[4], c.f[2]);
    st32(sp0 + 428u, reg(c, v0));
    c.f[1] = fp::ee::mul(c.fcr31, c.f[4], c.f[1]);
    c.f[0] = fp::ee::mul(c.fcr31, c.f[4], c.f[0]);
    c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[3]);
    c.f[1] = fp::ee::div(c.fcr31, c.f[1], c.f[3]);
    c.f[0] = fp::ee::div(c.fcr31, c.f[0], c.f[3]);
    st32(sp0 + 424u, c.f[2]);
    st32(sp0 + 420u, c.f[1]);
    st32(sp0 + 416u, c.f[0]);
    c.f[2] = ld32(reg(c, s1) + 44u);
    c.f[1] = ld32(reg(c, s1) + 40u);
    c.f[0] = ld32(reg(c, s1) + 36u);
    st32(sp0 + 400u, c.f[0]);
    st32(sp0 + 412u, reg(c, v0));
    st32(sp0 + 404u, c.f[1]);
    c.budget -= 30;
    st32(sp0 + 408u, c.f[2]); CALL(fn::vec4_transform_mat4_003239D0, 0x001F397Cu);
    ld128(align16(sp0 + 384u), c.r[v0]);
    li(c, a0, sp0 + 368u);
    li(c, a1, sp0 + 400u);
    li(c, a2, sp0 + 432u);
    c.budget -= 6;
    st128(align16(sp0 + 416u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x001F3994u);
    ld128(align16(sp0 + 368u), c.r[v0]);
    li(c, a0, sp0 + 432u);
    c.budget -= 4;
    st128(align16(sp0 + 400u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x001F39A4u);
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(fn::object_set_identity_return_self_0017BD90, 0x001F39ACu);
    c.budget -= 2;
    li(c, a0, sp0 + 112u); CALL(fn::identity_return_self_00198E70, 0x001F39B4u);
    li(c, a0, sp0 + 112u);
    c.budget -= 3;
    li(c, a1, sp0 + 416u); CALL(fn::mat4_build_from_angles_a_003229D0, 0x001F39C0u);
    li(c, a0, sp0 + 48u);
    li(c, a1, sp0 + 112u);
    c.budget -= 4;
    li(c, a2, sp0 + 432u); CALL(fn::math_matrix_multiply_twice_in_place_00198E10, 0x001F39D0u);
    li(c, a0, sp0 + 432u);
    c.budget -= 3;
    li(c, a1, sp0 + 48u); CALL(fn::mat4_copy_plain_00159920, 0x001F39DCu);
    ld128(align16(sp0 + 400u), c.r[v0]);
    c.r[a0].d[0] = c.r[s0].d[0];
    c.budget -= 4;
    st128(align16(sp0 + 480u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x001F39ECu);
    li(c, a0, sp0 + 432u);
    ld128(align16(reg(c, a0)), c.r[v1]);
    st128(align16(reg(c, s0)), c.r[v1]);
    ld128(align16(reg(c, a0) + 16u), c.r[v1]);
    st128(align16(reg(c, s0) + matriz_de_nodo::eje_y), c.r[v1]);
    ld128(align16(reg(c, a0) + 32u), c.r[v1]);
    st128(align16(reg(c, s0) + matriz_de_nodo::eje_z), c.r[v1]);
    ld128(align16(reg(c, a0) + 48u), c.r[v1]);
    st128(align16(reg(c, s0) + matriz_de_nodo::traslacion), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 14;
    RETURN_FRAME(496);
}

// FUN_001F4510: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1CFA30, 1CFAE0, 3189D0, 322740, 322CE0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool effect_update_child_matrices_001F4510(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 304u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    li(c, a0, sp0 + 160u);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[a1].d[0] = c.r[s5].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    li(c, a2, reg(c, s5) + efecto_matrices_movimiento::matriz_mundo);
    c.budget -= 16;
    st128(align16(sp0), c.r[s0]); CALL(fn::mat4_multiply_00322740, 0x001F4550u);
    c.budget -= 2;
    li(c, a0, sp0 + 240u); CALL(fn::mat4_set_identity_00322CE0, 0x001F4558u);
    li(c, v1, sp0 + 160u);
    li(c, a3, sp0 + 240u);
    ld128(align16(reg(c, v1)), c.r[a2]);
    ld128(align16(reg(c, v1) + 16u), c.r[a1]);
    ld128(align16(reg(c, v1) + 32u), c.r[a0]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a1]);
    ld128(align16(reg(c, v1) + 48u), c.r[v1]);
    st128(align16(reg(c, a3) + 32u), c.r[a0]);
    st128(align16(reg(c, a3) + 48u), c.r[v1]);
    c.r[v1].d[0] = ld16(reg(c, s5) + efecto_matrices_movimiento::cantidad_nodos);
    c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 14;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;
        if (!t) {
            c.r[s2].d[0] = 0ull;
            li(c, s6, sp0 + 256u);
            li(c, s7, sp0 + 272u);
            li(c, s8, sp0 + 288u);
            c.budget -= 4;
            { bool again;
            do {
                li(c, v1, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_partes));
                li(c, s0, reg(c, v1) + reg(c, s2));
                c.r[v1].d[0] = ld16(reg(c, s0) + 12u);
                c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 6;
                { const bool t = c.r[v1].d[0] != 0ull; c.r[s3].d[0] = 0ull;
                    if (t) {
                        c.r[s1].d[0] = 0ull;
                        c.budget -= 2;
                        { bool again;
                        do {
                            li(c, v1, ld32(reg(c, s0)));
                            ld128(align16(sp0 + 240u), c.r[v0]);
                            li(c, v1, reg(c, v1) + reg(c, s1));
                            li(c, a0, ld32(reg(c, v1) + 4u));
                            st128(align16(reg(c, a0)), c.r[v0]);
                            ld128(align16(reg(c, s6)), c.r[v0]);
                            st128(align16(reg(c, a0) + 16u), c.r[v0]);
                            ld128(align16(reg(c, s7)), c.r[v0]);
                            st128(align16(reg(c, a0) + 32u), c.r[v0]);
                            ld128(align16(reg(c, s8)), c.r[v0]);
                            c.budget -= 12;
                            st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001F4700u);
                            c.r[v1].d[0] = ld16(reg(c, s0) + 12u);
                            li(c, s3, reg(c, s3) + 1u);
                            c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 768u);
                            if (again) { YIELD_AT(0x001F46D0u); }
                        } while (again); }
                        c.budget -= 2;
                        { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x001F45B8u); goto L_001F45B8; } }
                    }
                }
L_001F45B8:;
                c.r[v1].d[0] = ld16(reg(c, s5) + efecto_matrices_movimiento::cantidad_nodos);
                li(c, s4, reg(c, s4) + 1u);
                c.r[v1].d[0] = c.r[s4].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 16u);
                if (again) { YIELD_AT(0x001F45A0u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v1, ld32(reg(c, s5) + 156u));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        ld128(align16(sp0 + 240u), c.r[v0]);
        li(c, a0, reg(c, v1) + 64u);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 256u), c.r[v0]);
        st128(align16(reg(c, v1) + 80u), c.r[v0]);
        ld128(align16(sp0 + 272u), c.r[v0]);
        st128(align16(reg(c, v1) + 96u), c.r[v0]);
        ld128(align16(sp0 + 288u), c.r[v0]);
        c.budget -= 10;
        st128(align16(reg(c, v1) + 112u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x001F4604u);
        li(c, a0, ld32(reg(c, s5) + 152u));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            CALL(fn::fade_done_001CFAE0, 0x001F4618u);
            li(c, a0, ld32(reg(c, s5) + 152u));
            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
            c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
            c.budget -= 5;
            c.r[s2].d[0] = c.r[v0].d[0] & 255ull; CALL(fn::fade_out_level_001CFA30, 0x001F462Cu);
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(sp0 + 236u, c.f[0]);
            st32(sp0 + 224u, reg(c, v0));
            st32(sp0 + 228u, reg(c, v0));
            st32(sp0 + 232u, reg(c, v0));
            li(c, a0, ld32(reg(c, s5) + 156u));
            li(c, t9, ld32(reg(c, a0) + 56u));
            li(c, t9, ld32(reg(c, t9) + 140u));
            c.budget -= 10;
            c.r[a1].d[0] = c.r[s2].d[0]; VCALL(0x001F4654u);
            li(c, a0, ld32(reg(c, s5) + 156u));
            li(c, t9, ld32(reg(c, a0) + 56u));
            li(c, t9, ld32(reg(c, t9) + 148u));
            c.budget -= 5;
            li(c, a1, sp0 + 224u); VCALL(0x001F4668u);
            c.r[v1].d[0] = ld16(reg(c, s5) + efecto_matrices_movimiento::cantidad_hijos);
            c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
                if (!t) {
                    c.r[s0].d[0] = 0ull;
                    c.budget -= 1;
                    { bool again;
                    do {
                        li(c, v0, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_hijos));
                        li(c, a0, reg(c, v0) + reg(c, s0));
                        li(c, t9, ld32(reg(c, a0) + 56u));
                        li(c, t9, ld32(reg(c, t9) + 140u));
                        c.budget -= 6;
                        c.r[a1].d[0] = c.r[s2].d[0]; VCALL(0x001F4694u);
                        li(c, v0, ld32(reg(c, s5) + efecto_matrices_movimiento::arreglo_hijos));
                        li(c, a0, reg(c, v0) + reg(c, s0));
                        li(c, t9, ld32(reg(c, a0) + 56u));
                        li(c, t9, ld32(reg(c, t9) + 148u));
                        c.budget -= 6;
                        li(c, a1, sp0 + 224u); VCALL(0x001F46ACu);
                        c.r[v1].d[0] = ld16(reg(c, s5) + efecto_matrices_movimiento::cantidad_hijos);
                        li(c, s1, reg(c, s1) + 1u);
                        c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 400u);
                        if (again) { YIELD_AT(0x001F467Cu); }
                    } while (again); }
                }
            }
        }
    }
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
    c.budget -= 12;
    RETURN_FRAME(304);
}

// FUN_001F4850: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 126CB0, 1F4AF0, 223DC0, 322CE0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool effect_draw_shrinking_trail_pieces_001F4850(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 384u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    li(c, v1, ld32(reg(c, a0) + 4u));
    c.budget -= 17;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s4].d[0] = c.r[a1].d[0];
        if (!t) {
            li(c, a0, ld32(reg(c, s5)));
            c.budget -= 3;
            if (c.r[a0].d[0] != 0ull) {
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.f[0] = reg(c, v1);
                fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                c.budget -= 6;
                if (!(!(c.fcr31 & kFpuCondition))) {
                    li(c, v1, ld32(reg(c, a0) + 8u));
                    li(c, v1, reg(c, v1) - 1u);
                    c.r[at].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                    c.budget -= 5;
                    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
                        if (!t) {
                            c.f[21] = fp::ee::sub(c.fcr31, c.f[0], c.f[12]);
                            c.r[s1].d[0] = 0ull;
                            li(c, s6, sp0 + 256u);
                            li(c, s7, sp0 + 320u);
                            li(c, s8, sp0 + 272u);
                            li(c, s0, sp0 + 356u);
                            c.budget -= 6;
                            { bool again;
                            do {
                                c.r[v1].d[0] = ld16(reg(c, s5) + 16u);
                                c.budget -= 3;
                                if (c.r[v1].d[0] != 0ull) {
                                    c.budget -= 2;
                                } else {
                                    li(c, v1, 12u);
                                    c.r[a1].d[0] = ld16(reg(c, s5) + 18u);
                                    mmi::div(c, 0, reg(c, s2), reg(c, v1));
                                    c.r[a0].d[0] = c.hi.d[0];
                                    li(c, v1, 1u);
                                    li(c, v1, reg(c, v1) << (reg(c, a0) & 31u));
                                    c.r[v1].d[0] = c.r[a1].d[0] & c.r[v1].d[0];
                                    c.budget -= 9;
                                    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_001F4A98; } }
                                    li(c, v1, ld32(reg(c, s5) + 12u));
                                    li(c, v1, reg(c, v1) + reg(c, s1));
                                    li(c, v1, ld32(reg(c, v1)));
                                    c.budget -= 5;
                                    { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_001F4A98; } }
                                    li(c, a0, sp0 + 304u);
                                    c.budget -= 3;
                                    st32(sp0 + 380u, c.f[21]); CALL(fn::mat4_set_identity_00322CE0, 0x001F493Cu);
                                    c.r[a1].sd[0] = sx(0x00470000u);
                                    li(c, a0, sp0 + 368u);
                                    li(c, a1, reg(c, a1) - 17080u);
                                    c.budget -= 5;
                                    c.r[a2].d[0] = c.r[s2].d[0]; CALL(fn::format_string_into_buffer_00126CB0, 0x001F4950u);
                                    li(c, a0, sp0 + 240u);
                                    c.r[a1].d[0] = c.r[s5].d[0];
                                    c.budget -= 4;
                                    li(c, a2, sp0 + 368u); CALL(fn::effect_get_node_matrix_by_name_001F4AF0, 0x001F4960u);
                                    li(c, v0, sp0 + 288u);
                                    ld128(align16(sp0 + 240u), c.r[a3]);
                                    ld128(align16(reg(c, v0)), c.r[v1]);
                                    c.f[20] = ld32(sp0 + 380u);
                                    ld128(align16(reg(c, s8)), c.r[a1]);
                                    li(c, a0, sp0 + 176u);
                                    ld128(align16(reg(c, s6)), c.r[a2]);
                                    st128(align16(sp0 + 304u), c.r[a3]);
                                    li(c, v0, sp0 + 336u);
                                    st128(align16(reg(c, v0)), c.r[a1]);
                                    li(c, v0, sp0 + 352u);
                                    st128(align16(reg(c, s7)), c.r[a2]);
                                    c.budget -= 14;
                                    st128(align16(reg(c, v0)), c.r[v1]); CALL(fn::mat4_set_identity_00322CE0, 0x001F4998u);
                                    c.budget -= 2;
                                    li(c, a0, sp0 + 176u); CALL(fn::mat4_set_identity_00322CE0, 0x001F49A0u);
                                    li(c, v0, sp0 + 196u);
                                    li(c, a0, sp0 + 304u);
                                    st32(reg(c, v0), c.f[20]);
                                    c.r[a1].d[0] = c.r[a0].d[0];
                                    li(c, v0, sp0 + 216u);
                                    li(c, a2, sp0 + 176u);
                                    st32(reg(c, v0), c.f[20]);
                                    c.budget -= 9;
                                    st32(sp0 + 176u, c.f[20]); CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x001F49C4u);
                                    li(c, v0, ld32(reg(c, s5) + 12u));
                                    li(c, v0, reg(c, v0) + reg(c, s1));
                                    li(c, a0, ld32(reg(c, v0)));
                                    li(c, t9, ld32(reg(c, a0) + 144u));
                                    li(c, t9, ld32(reg(c, t9) + 100u));
                                    c.budget -= 7;
                                    li(c, a1, sp0 + 304u); VCALL(0x001F49E0u);
                                    c.r[at].d[0] = c.r[s2].sd[0] < 12ll ? 1ull : 0ull;
                                    c.budget -= 3;
                                    { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_001F4A98; } }
                                    c.f[1] = ld32(sp0 + 380u);
                                    c.r[v1].sd[0] = sx(0x3E990000u);
                                    c.r[v1].d[0] = c.r[v1].d[0] | 39322ull;  // = 0.3f
                                    c.f[0] = reg(c, v1);
                                    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                                    c.budget -= 8;
                                    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_001F4A98; } }
                                    li(c, a0, ld32(reg(c, s5) + 4u));
                                    li(c, a1, 12u);
                                    c.r[a2].d[0] = 0ull;
                                    c.r[a3].d[0] = c.r[s4].d[0];
                                    li(c, t9, ld32(reg(c, a0) + 56u));
                                    li(c, t9, ld32(reg(c, t9) + 128u));
                                    c.budget -= 8;
                                    c.r[t0].d[0] = 0ull; VCALL(0x001F4A2Cu);
                                    c.r[s3].d[0] = c.r[v0].d[0];
                                    c.budget -= 3;
                                    { const bool t = c.r[s3].d[0] == 0ull;  if (t) { goto L_001F4A98; } }
                                    li(c, a0, ld32(reg(c, s5) + 8u));
                                    c.budget -= 3;
                                    { const bool t = c.r[a0].d[0] == 0ull;  if (t) { goto L_001F4A50; } }
                                    c.budget -= 2;
                                    c.r[a1].d[0] = c.r[s3].d[0]; CALL(fn::texture_anim_submit_all_entries_00223DC0, 0x001F4A4Cu);
                                    c.budget -= 1;
L_001F4A50:;
                                    li(c, t9, ld32(reg(c, s3) + 144u));
                                    c.r[a0].d[0] = c.r[s3].d[0];
                                    li(c, a1, 5u);
                                    li(c, t9, ld32(reg(c, t9) + 88u));
                                    c.budget -= 6;
                                    li(c, a2, sp0 + 380u); VCALL(0x001F4A68u);
                                    c.f[1] = ld32(reg(c, s0));
                                    c.r[v0].sd[0] = sx(0x3DCC0000u);
                                    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.1f
                                    c.r[a0].d[0] = c.r[s3].d[0];
                                    c.f[0] = reg(c, v0);
                                    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                                    st32(reg(c, s0), c.f[0]);
                                    li(c, t9, ld32(reg(c, s3) + 144u));
                                    li(c, t9, ld32(reg(c, t9) + 100u));
                                    c.budget -= 12;
                                    li(c, a1, sp0 + 304u); VCALL(0x001F4A98u);
                                }
L_001F4A98:;
                                li(c, v1, ld32(reg(c, s5)));
                                li(c, s2, reg(c, s2) + 1u);
                                li(c, v1, ld32(reg(c, v1) + 8u));
                                li(c, v1, reg(c, v1) - 1u);
                                c.r[v1].d[0] = c.r[s2].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                                c.budget -= 7;
                                again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
                                if (again) { YIELD_AT(0x001F48E4u); }
                            } while (again); }
                            c.budget -= 1;
                        }
                    }
                }
            }
        }
    }
    c.r[ra].d[0] = ld64(sp0 + 160u);
    ld128(align16(sp0 + 144u), c.r[s8]);
    c.f[21] = ld32(sp0 + 4u);
    ld128(align16(sp0 + 128u), c.r[s7]);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 14;
    RETURN_FRAME(384);
}

// FUN_001F4AF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1272F8, 322CE0, 322D30. Evidencia: traduccion. Confianza: baja.
bool effect_get_node_matrix_by_name_001F4AF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 160u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s4]);
    st128(align16(sp0 + 112u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 96u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 80u), c.r[s1]);
    st128(align16(sp0 + 64u), c.r[s0]);
    li(c, v1, ld32(reg(c, a1)));
    c.budget -= 12;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s2].d[0] = c.r[a2].d[0];
        if (!t) {
            li(c, v0, ld32(reg(c, v1) + 8u));
            c.r[at].d[0] = c.r[v0].d[0] < u64(2ll) ? 1ull : 0ull;
            c.budget -= 4;
            { const bool t = c.r[at].d[0] != 0ull; li(c, s1, 1u);
                if (!t) {
                    li(c, s0, 96u);
                    c.budget -= 1;
                    { bool again;
                    do {
                        li(c, v0, ld32(reg(c, v1) + 12u));
                        c.r[a0].d[0] = c.r[s2].d[0];
                        li(c, v0, reg(c, v0) + reg(c, s0));
                        c.budget -= 5;
                        li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_null_terminated_001272F8, 0x001F4B48u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, a1, ld32(reg(c, s3)));
                            li(c, v0, reg(c, s1) << 1);
                            li(c, v0, reg(c, v0) + reg(c, s1));
                            c.r[a0].d[0] = c.r[s4].d[0];
                            li(c, v1, reg(c, v0) << 5);
                            li(c, v0, ld32(reg(c, a1) + 12u));
                            c.budget -= 8;
                            li(c, s0, reg(c, v0) + reg(c, v1)); CALL(fn::mat4_set_identity_00322CE0, 0x001F4B70u);
                            ld128(align16(reg(c, s0)), c.r[v1]);
                            st128(align16(reg(c, s4)), c.r[v1]);
                            ld128(align16(reg(c, s0) + 16u), c.r[v1]);
                            st128(align16(reg(c, s4) + matriz_de_nodo::eje_y), c.r[v1]);
                            ld128(align16(reg(c, s0) + 32u), c.r[v1]);
                            st128(align16(reg(c, s4) + matriz_de_nodo::eje_z), c.r[v1]);
                            ld128(align16(reg(c, s0) + 48u), c.r[v1]);
                            c.budget -= 9;
                            st128(align16(reg(c, s4) + matriz_de_nodo::traslacion), c.r[v1]);
                            c.r[ra].d[0] = ld64(sp0 + 144u);
                            ld128(align16(sp0 + 128u), c.r[s4]);
                            ld128(align16(sp0 + 112u), c.r[s3]);
                            ld128(align16(sp0 + 96u), c.r[s2]);
                            ld128(align16(sp0 + 80u), c.r[s1]);
                            ld128(align16(sp0 + 64u), c.r[s0]);
                            c.budget -= 8;
                            RETURN_FRAME(160);
                        }
                        li(c, v1, ld32(reg(c, s3)));
                        li(c, s1, reg(c, s1) + 1u);
                        li(c, v0, ld32(reg(c, v1) + 8u));
                        c.r[v0].d[0] = c.r[s1].d[0] < c.r[v0].d[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 96u);
                        if (again) { YIELD_AT(0x001F4B34u); }
                    } while (again); }
                    c.budget -= 1;
                }
            }
        }
    }
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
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
        c.f[19] = c.f[13]; CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x001F4C40u);
        li(c, v0, 1u);
        c.budget -= 3;
        st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
        YIELD_AT(0x001F4BBCu);
    }
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x001F4BC4u);
    c.r[a0].sd[0] = sx(0x00410000u);
    li(c, a0, reg(c, a0) - 30736u);
    ld128(align16(reg(c, a0)), c.r[v1]);
    st128(align16(reg(c, s4)), c.r[v1]);
    ld128(align16(reg(c, a0) + 16u), c.r[v1]);
    st128(align16(reg(c, s4) + matriz_de_nodo::eje_y), c.r[v1]);
    ld128(align16(reg(c, a0) + 32u), c.r[v1]);
    st128(align16(reg(c, s4) + matriz_de_nodo::eje_z), c.r[v1]);
    ld128(align16(reg(c, a0) + 48u), c.r[v1]);
    c.budget -= 11;
    st128(align16(reg(c, s4) + matriz_de_nodo::traslacion), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 144u);
    ld128(align16(sp0 + 128u), c.r[s4]);
    ld128(align16(sp0 + 112u), c.r[s3]);
    ld128(align16(sp0 + 96u), c.r[s2]);
    ld128(align16(sp0 + 80u), c.r[s1]);
    ld128(align16(sp0 + 64u), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(160);
}

// FUN_001F4C70: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 126CB0, 1F4AF0, 223DC0, 322CE0; 4 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool effect_draw_pieces_at_named_nodes_001F4C70(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 432u); sp0 = reg(c, sp);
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
    li(c, v1, ld32(reg(c, a0) + 4u));
    c.budget -= 16;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s3].d[0] = c.r[a2].d[0];
        if (!t) {
            li(c, v1, ld32(reg(c, s5)));
            c.budget -= 3;
            if (c.r[v1].d[0] != 0ull) {
                st16(reg(c, s5) + 18u, u16(0u));
                li(c, v1, ld32(reg(c, s5)));
                li(c, v1, ld32(reg(c, v1) + 8u));
                li(c, v1, reg(c, v1) - 1u);
                c.r[at].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                c.budget -= 7;
                { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
                    if (!t) {
                        c.r[s1].d[0] = 0ull;
                        li(c, s6, sp0 + 240u);
                        li(c, s7, sp0 + 368u);
                        li(c, s8, sp0 + 256u);
                        c.budget -= 4;
                        { bool again;
                        do {
                            c.r[a1].sd[0] = sx(0x00470000u);
                            li(c, a0, sp0 + 424u);
                            li(c, a1, reg(c, a1) - 17080u);
                            c.budget -= 5;
                            c.r[a2].d[0] = c.r[s2].d[0]; CALL(fn::format_string_into_buffer_00126CB0, 0x001F4CFCu);
                            c.r[a0].d[0] = ld16(reg(c, s5) + 16u);
                            c.budget -= 3;
                            if (c.r[a0].d[0] != 0ull) {
                                li(c, v1, 1u);
                                c.budget -= 3;
                                if (c.r[a0].d[0] != c.r[v1].d[0]) {
                                    c.budget -= 2;
                                    { const bool t = 0ull == 0ull;  if (t) { goto L_001F4F10; } }
                                }
                                li(c, v1, 12u);
                                mmi::div(c, 0, reg(c, s2), reg(c, v1));
                                c.r[a1].d[0] = c.hi.d[0];
                                li(c, v1, ld32(reg(c, s3)));
                                li(c, a0, 2u);
                                li(c, a0, reg(c, a0) << (reg(c, a1) & 31u));
                                c.r[v1].d[0] = c.r[v1].d[0] & c.r[a0].d[0];
                                c.budget -= 9;
                                { const bool t = c.r[v1].d[0] != 0ull;  if (t) { goto L_001F4F10; } }
                                li(c, a0, ld32(reg(c, s5) + 4u));
                                li(c, a1, 387u);
                                c.r[a2].d[0] = 0ull;
                                c.r[a3].d[0] = c.r[s4].d[0];
                                li(c, t9, ld32(reg(c, a0) + 56u));
                                li(c, t9, ld32(reg(c, t9) + 128u));
                                c.budget -= 8;
                                c.r[t0].d[0] = 0ull; VCALL(0x001F4D64u);
                                li(c, v1, ld32(reg(c, s5) + 12u));
                                li(c, v1, reg(c, v1) + reg(c, s1));
                                st32(reg(c, v1), reg(c, v0));
                                li(c, v1, ld32(reg(c, s5) + 12u));
                                li(c, v1, reg(c, v1) + reg(c, s1));
                                li(c, v1, ld32(reg(c, v1)));
                                c.budget -= 8;
                                { const bool t = c.r[v1].d[0] == 0ull;  if (t) { goto L_001F4F10; } }
                                c.budget -= 2;
                                li(c, a0, sp0 + 352u); CALL(fn::mat4_set_identity_00322CE0, 0x001F4D8Cu);
                                li(c, a0, ld32(reg(c, s5) + 8u));
                                c.budget -= 3;
                                if (c.r[a0].d[0] != 0ull) {
                                    li(c, v0, ld32(reg(c, s5) + 12u));
                                    li(c, v0, reg(c, v0) + reg(c, s1));
                                    c.budget -= 4;
                                    li(c, a1, ld32(reg(c, v0))); CALL(fn::texture_anim_submit_all_entries_00223DC0, 0x001F4DA8u);
                                }
                                li(c, a0, sp0 + 224u);
                                c.r[a1].d[0] = c.r[s5].d[0];
                                c.budget -= 4;
                                li(c, a2, sp0 + 424u); CALL(fn::effect_get_node_matrix_by_name_001F4AF0, 0x001F4DB8u);
                                li(c, v0, sp0 + 272u);
                                ld128(align16(sp0 + 224u), c.r[a3]);
                                ld128(align16(reg(c, v0)), c.r[v1]);
                                ld128(align16(reg(c, s8)), c.r[a0]);
                                ld128(align16(reg(c, s6)), c.r[a2]);
                                st128(align16(sp0 + 352u), c.r[a3]);
                                li(c, v0, sp0 + 384u);
                                st128(align16(reg(c, v0)), c.r[a0]);
                                li(c, v0, sp0 + 400u);
                                st128(align16(reg(c, s7)), c.r[a2]);
                                st128(align16(reg(c, v0)), c.r[v1]);
                                li(c, v0, ld32(reg(c, s5) + 12u));
                                li(c, v0, reg(c, v0) + reg(c, s1));
                                li(c, a0, ld32(reg(c, v0)));
                                li(c, t9, ld32(reg(c, a0) + 144u));
                                li(c, t9, ld32(reg(c, t9) + 100u));
                                c.budget -= 18;
                                li(c, a1, sp0 + 352u); VCALL(0x001F4E00u);
                                c.budget -= 2;
                            } else {
                                li(c, v1, 12u);
                                mmi::div(c, 0, reg(c, s2), reg(c, v1));
                                c.r[s0].d[0] = c.hi.d[0];
                                li(c, v1, ld32(reg(c, s3)));
                                li(c, a0, 2u);
                                li(c, a0, reg(c, a0) << (reg(c, s0) & 31u));
                                c.r[v1].d[0] = c.r[v1].d[0] & c.r[a0].d[0];
                                c.budget -= 9;
                                if (c.r[v1].d[0] == 0ull) {
                                    li(c, a0, ld32(reg(c, s5) + 4u));
                                    li(c, a1, 386u);
                                    c.r[a2].d[0] = 0ull;
                                    c.r[a3].d[0] = c.r[s4].d[0];
                                    li(c, t9, ld32(reg(c, a0) + 56u));
                                    li(c, t9, ld32(reg(c, t9) + 128u));
                                    c.budget -= 8;
                                    c.r[t0].d[0] = 0ull; VCALL(0x001F4E4Cu);
                                    li(c, v1, ld32(reg(c, s5) + 12u));
                                    li(c, v1, reg(c, v1) + reg(c, s1));
                                    st32(reg(c, v1), reg(c, v0));
                                    li(c, v1, ld32(reg(c, s5) + 12u));
                                    li(c, v1, reg(c, v1) + reg(c, s1));
                                    li(c, v1, ld32(reg(c, v1)));
                                    c.budget -= 8;
                                    if (c.r[v1].d[0] != 0ull) {
                                        c.budget -= 2;
                                        li(c, a0, sp0 + 288u); CALL(fn::mat4_set_identity_00322CE0, 0x001F4E74u);
                                        li(c, a0, ld32(reg(c, s5) + 8u));
                                        c.budget -= 3;
                                        if (c.r[a0].d[0] != 0ull) {
                                            li(c, v0, ld32(reg(c, s5) + 12u));
                                            li(c, v0, reg(c, v0) + reg(c, s1));
                                            c.budget -= 4;
                                            li(c, a1, ld32(reg(c, v0))); CALL(fn::texture_anim_submit_all_entries_00223DC0, 0x001F4E90u);
                                        }
                                        li(c, a0, sp0 + 160u);
                                        c.r[a1].d[0] = c.r[s5].d[0];
                                        c.budget -= 4;
                                        li(c, a2, sp0 + 424u); CALL(fn::effect_get_node_matrix_by_name_001F4AF0, 0x001F4EA0u);
                                        li(c, v0, 8192u);
                                        ld128(align16(sp0 + 160u), c.r[t0]);
                                        li(c, a0, reg(c, v0) << (reg(c, s0) & 31u));
                                        li(c, v1, ld32(reg(c, s3)));
                                        li(c, v0, sp0 + 176u);
                                        ld128(align16(reg(c, v0)), c.r[a3]);
                                        li(c, v0, sp0 + 192u);
                                        ld128(align16(reg(c, v0)), c.r[a2]);
                                        li(c, v0, sp0 + 208u);
                                        ld128(align16(reg(c, v0)), c.r[a1]);
                                        li(c, v0, sp0 + 304u);
                                        st128(align16(reg(c, v0)), c.r[a3]);
                                        li(c, v0, sp0 + 320u);
                                        st128(align16(reg(c, v0)), c.r[a2]);
                                        li(c, v0, sp0 + 336u);
                                        st128(align16(reg(c, v0)), c.r[a1]);
                                        c.r[v0].d[0] = c.r[v1].d[0] & c.r[a0].d[0];
                                        c.budget -= 19;
                                        { const bool t = c.r[v0].d[0] != 0ull; st128(align16(sp0 + 288u), c.r[t0]);
                                            if (t) {
                                                c.r[v0].d[0] = ld16(reg(c, s5) + 18u);
                                                li(c, v1, 1u);
                                                li(c, v1, reg(c, v1) << (reg(c, s0) & 31u));
                                                c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
                                                c.r[v0].d[0] = c.r[v0].d[0] | c.r[v1].d[0];
                                                c.budget -= 7;
                                                { const bool t = 0ull == 0ull; st16(reg(c, s5) + 18u, u16(reg(c, v0)));  if (t) { YIELD_AT(0x001F4EF0u); goto L_001F4EF0; } }
                                            }
                                        }
                                        c.budget -= 1;
L_001F4EF0:;
                                        li(c, v0, ld32(reg(c, s5) + 12u));
                                        li(c, v0, reg(c, v0) + reg(c, s1));
                                        li(c, a0, ld32(reg(c, v0)));
                                        li(c, t9, ld32(reg(c, a0) + 144u));
                                        li(c, t9, ld32(reg(c, t9) + 100u));
                                        c.budget -= 7;
                                        li(c, a1, sp0 + 288u); VCALL(0x001F4F0Cu);
                                        c.budget -= 1;
                                    }
                                }
                            }
L_001F4F10:;
                            li(c, v1, ld32(reg(c, s5)));
                            li(c, s2, reg(c, s2) + 1u);
                            li(c, v1, ld32(reg(c, v1) + 8u));
                            li(c, v1, reg(c, v1) - 1u);
                            c.r[v1].d[0] = c.r[s2].d[0] < c.r[v1].d[0] ? 1ull : 0ull;
                            c.budget -= 7;
                            again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
                            if (again) { YIELD_AT(0x001F4CE8u); }
                        } while (again); }
                        c.budget -= 1;
                    }
                }
            }
        }
    }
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
    c.budget -= 12;
    RETURN_FRAME(432);
}

// FUN_0021FC10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool node_copy_vec4_to_offset_256_0021FC10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    ld128(align16(reg(c, a1)), c.r[v1]);
    c.budget -= 3;
    { const std::uint32_t to = reg(c, ra); st128(align16(reg(c, a0) + 256u), c.r[v1]);  c.pc = to; return true; }
}

// FUN_002AD070: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 165350, 2AD3D0, 323B10, 323E30, 323F00. Evidencia: traduccion. Confianza: baja.
bool stage_grid_sweep_movement_resolve_collisions_002AD070(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(f32(1.0f));
    st64(sp0 + 160u, c.r[ra].d[0]);
    li(c, v0, sp0 + 308u);
    st128(align16(sp0 + 144u), c.r[s8]);
    c.f[5] = ld32(reg(c, a3) + 8u);
    st128(align16(sp0 + 128u), c.r[s7]);
    c.f[4] = ld32(reg(c, a3) + 24u);
    st128(align16(sp0 + 112u), c.r[s6]);
    c.f[3] = ld32(reg(c, a3) + 4u);
    st128(align16(sp0 + 96u), c.r[s5]);
    c.f[2] = ld32(reg(c, a3) + 20u);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(reg(c, a3) + 16u), c.r[a0]);
    c.f[1] = ld32(reg(c, a3));
    st32(reg(c, v0), 0u);
    c.f[0] = ld32(reg(c, a3) + 16u);
    li(c, v0, sp0 + 312u);
    st128(align16(sp0 + 64u), c.r[s3]);
    st32(reg(c, v0), 0u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    li(c, v0, sp0 + 320u);
    st128(align16(sp0 + 48u), c.r[s2]);
    st32(sp0 + 324u, 0u);
    c.r[s2].d[0] = c.r[t0].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s4].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    st32(sp0 + 328u, 0u);
    c.r[s3].d[0] = c.r[a2].d[0];
    st32(reg(c, v0), 0u);
    c.r[s8].d[0] = 0ull;
    st32(sp0 + 332u, reg(c, v1));
    st32(sp0 + 12u, c.f[23]);
    st128(align16(reg(c, v0)), c.r[a0]);
    st32(sp0 + 8u, c.f[22]);
    ld128(align16(reg(c, a3)), c.r[v0]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0 + 304u, 0u);
    st32(sp0, c.f[20]);
    st32(sp0 + 316u, reg(c, v1));
    st128(align16(reg(c, s2)), c.r[a0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 220u, reg(c, v1));
    li(c, a0, sp0 + 208u);
    st128(align16(sp0 + 304u), c.r[v0]);
    c.f[23] = c.f[12];
    st32(sp0 + 216u, c.f[4]);
    st32(sp0 + 212u, c.f[2]);
    c.budget -= 53;
    st32(sp0 + 208u, c.f[0]); CALL(fn::vec3_length_00323E30, 0x002AD144u);
    c.f[22] = c.f[0];
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[5] = ld32(sp0 + 320u);
    st32(sp0 + 236u, reg(c, v0));
    c.f[4] = ld32(sp0 + 304u);
    st32(sp0 + 204u, reg(c, v0));
    c.f[3] = ld32(sp0 + 324u);
    st32(sp0 + 192u, 0u);
    c.f[2] = ld32(sp0 + 308u);
    st32(sp0 + 196u, 0u);
    c.f[1] = ld32(sp0 + 328u);
    st32(sp0 + 200u, 0u);
    c.f[0] = ld32(sp0 + 312u);
    li(c, a0, sp0 + 192u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 224u, c.f[4]);
    st32(sp0 + 228u, c.f[2]);
    st32(sp0 + 232u, c.f[0]);
    ld128(align16(sp0 + 224u), c.r[v0]);
    c.budget -= 23;
    st128(align16(sp0 + 192u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x002AD1A0u);
    c.f[0] = 0u;
    ld128(align16(sp0 + 192u), c.r[v1]);
    c.r[v0].sd[0] = sx(f32(0.5f));
    c.r[s1].d[0] = 0ull;
    fpu_compare(c, fp::key(c.f[22]) <= fp::key(c.f[0]));
    c.f[0] = reg(c, v0);
    c.f[21] = fp::ee::mul(c.fcr31, c.f[0], c.f[23]);
    c.budget -= 10;
    { const bool t = !(c.fcr31 & kFpuCondition); st128(align16(sp0 + 288u), c.r[v1]);
        if (t) {
            li(c, s6, sp0 + 260u);
            li(c, s7, sp0 + 264u);
            c.budget -= 2;
            { bool again;
            do {
                li(c, v0, sp0 + 320u);
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.f[4] = ld32(reg(c, v0));
                li(c, a0, sp0 + 176u);
                c.f[5] = ld32(sp0 + 304u);
                li(c, v0, sp0 + 308u);
                c.f[3] = ld32(reg(c, v0));
                c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                st32(sp0 + 176u, c.f[4]);
                li(c, v0, sp0 + 188u);
                st32(reg(c, v0), reg(c, v1));
                li(c, v0, sp0 + 324u);
                c.f[2] = ld32(reg(c, v0));
                li(c, v0, sp0 + 312u);
                c.f[1] = ld32(reg(c, v0));
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                li(c, v0, sp0 + 328u);
                c.f[0] = ld32(reg(c, v0));
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 180u);
                st32(reg(c, v0), c.f[2]);
                li(c, v0, sp0 + 184u);
                c.budget -= 24;
                st32(reg(c, v0), c.f[0]); CALL(fn::vec3_length_00323E30, 0x002AD238u);
                c.f[1] = 0u;
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
                c.budget -= 5;
                { const bool t = (c.fcr31 & kFpuCondition) != 0; c.f[20] = c.f[0];  if (t) { YIELD_AT(0x002AD1C8u); goto L_002AD1C8; } }
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[21]));
                c.budget -= 3;
                if ((c.fcr31 & kFpuCondition) == 0) {
                    c.budget -= 2;
                    c.f[20] = c.f[21];
                } else {
                    c.r[v0].sd[0] = sx(0x38D10000u);
                    c.r[v0].d[0] = c.r[v0].d[0] | 46871ull;
                    c.f[1] = reg(c, v0);
                    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
                    c.budget -= 7;
                    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { YIELD_AT(0x002AD1C8u); goto L_002AD1C8; } }
                    li(c, v0, reg(c, s1) + 1u);
                    c.r[s1].d[0] = c.r[v0].d[0] & 65535ull;
                    c.r[at].d[0] = c.r[s1].sd[0] < 21ll ? 1ull : 0ull;
                    c.budget -= 5;
                    { const bool t = c.r[at].d[0] == 0ull;  if (t) { YIELD_AT(0x002AD1C8u); goto L_002AD1C8; } }
                }
                li(c, a0, sp0 + 240u);
                li(c, a1, sp0 + 288u);
                c.budget -= 4;
                c.f[12] = c.f[20]; CALL(fn::vec4_scale_00323B10, 0x002AD2A0u);
                li(c, v0, sp0 + 308u);
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.f[3] = ld32(reg(c, v0));
                st32(sp0 + 256u, 0u);
                st32(reg(c, s6), 0u);
                c.f[5] = ld32(sp0 + 304u);
                st32(reg(c, s7), 0u);
                c.r[a0].d[0] = c.r[s5].d[0];
                li(c, a1, sp0 + 272u);
                li(c, a2, sp0 + 348u);
                li(c, a3, sp0 + 344u);
                li(c, v0, sp0 + 312u);
                c.f[1] = ld32(reg(c, v0));
                li(c, v0, sp0 + 268u);
                st32(reg(c, v0), reg(c, v1));
                li(c, v0, sp0 + 284u);
                st32(reg(c, v0), reg(c, v1));
                ld128(align16(sp0 + 240u), c.r[v0]);
                st128(align16(sp0 + 256u), c.r[v0]);
                c.f[2] = ld32(reg(c, s6));
                li(c, v0, sp0 + 276u);
                c.f[4] = ld32(sp0 + 256u);
                c.f[0] = ld32(reg(c, s7));
                c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                st32(reg(c, v0), c.f[2]);
                c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 280u);
                st32(sp0 + 272u, c.f[4]);
                c.budget -= 31;
                st32(reg(c, v0), c.f[0]); CALL(fn::grid_cell_00165350, 0x002AD31Cu);
                li(c, a3, ld32(sp0 + 348u));
                c.r[a0].d[0] = c.r[s5].d[0];
                li(c, t0, ld32(sp0 + 344u));
                c.r[a1].d[0] = c.r[s4].d[0];
                c.f[12] = c.f[23];
                c.r[a2].d[0] = c.r[s3].d[0];
                li(c, t1, sp0 + 272u);
                c.budget -= 9;
                c.r[s0].d[0] = 0ull; CALL(fn::stage_grid_resolve_cell_movement_002AD3D0, 0x002AD340u);
                c.budget -= 2;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[s0].d[0] = 1ull;
                    c.budget -= 2;
                }
                c.budget -= 2;
                if (c.r[s0].d[0] != 0ull) {
                    ld128(align16(sp0 + 272u), c.r[v0]);
                    c.r[s8].d[0] = 1ull;
                    c.budget -= 4;
                    { const bool t = 0ull == 0ull; st128(align16(reg(c, s2)), c.r[v0]);  if (t) { YIELD_AT(0x002AD358u); goto L_002AD358; } }
                }
L_002AD358:;
                ld128(align16(sp0 + 272u), c.r[v0]);
                c.f[22] = fp::ee::sub(c.fcr31, c.f[22], c.f[20]);
                c.f[0] = 0u;
                fpu_compare(c, fp::key(c.f[22]) <= fp::key(c.f[0]));
                c.budget -= 7;
                again = !(c.fcr31 & kFpuCondition); st128(align16(sp0 + 304u), c.r[v0]);
                if (again) { YIELD_AT(0x002AD1D8u); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x002AD1C8u);
        }
    }
L_002AD1C8:;
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s8].d[0];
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
    RETURN_FRAME(352);
}

// FUN_002AD3D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146840, 1474E0, 160590, 1FD0B0, 285F60, 285FA0, 323B10, 323E30. Evidencia: traduccion. Confianza: baja.
bool stage_grid_resolve_cell_movement_002AD3D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 352u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    li(c, s7, sp0 + 344u);
    st128(align16(sp0 + 96u), c.r[s5]);
    li(c, s6, sp0 + 340u);
    st128(align16(sp0 + 80u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 64u), c.r[s3]);
    c.r[a1].d[0] = c.r[a3].d[0] << 48;
    st128(align16(sp0 + 48u), c.r[s2]);
    c.r[s4].d[0] = c.r[t1].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 48);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s3].d[0] = 0ull;
    st32(sp0, c.f[20]);
    c.r[s0].d[0] = c.r[a2].d[0];
    st32(sp0 + 336u, 0u);
    c.r[a2].d[0] = c.r[t0].d[0] << 48;
    st32(reg(c, s6), 0u);
    c.f[20] = c.f[12];
    st32(reg(c, s7), 0u);
    c.r[a2].d[0] = u64(c.r[a2].sd[0] >> 48);
    st32(sp0 + 348u, reg(c, v0));
    ld128(align16(reg(c, s4)), c.r[v0]);
    c.budget -= 31;
    st128(align16(sp0 + 336u), c.r[v0]); CALL(fn::cell_address_00160590, 0x002AD44Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].d[0] = c.r[s0].d[0] & 65535ull;
        li(c, v1, 1u);
        c.budget -= 4;
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            c.budget -= 2;
            li(c, s2, ld32(reg(c, v0)));
        } else {
            li(c, s2, ld32(reg(c, v0) + 4u));
            c.budget -= 1;
        }
        c.budget -= 2;
        if (c.r[s2].d[0] != 0ull) {
            c.r[v0].d[0] = ld16(reg(c, s2));
            li(c, s1, ld32(reg(c, s2) + 4u));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 5;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = 0ull;
                if (!t) {
                    li(c, s8, sp0 + 244u);
                    c.budget -= 1;
                    { bool again;
                    do {
                        c.r[v0].d[0] = ld16(reg(c, s1) + 70u);
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, v1, ld32(reg(c, s1) + 64u));
                            c.r[v0].sd[0] = sx(0x00020000u);
                            c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
                            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                            c.budget -= 6;
                            if (c.r[v0].d[0] != 0ull) {
                                c.r[v1].sd[0] = sx(f32(1.0f));
                                li(c, v0, sp0 + 332u);
                                st32(reg(c, v0), reg(c, v1));
                                c.r[a0].d[0] = c.r[s1].d[0];
                                li(c, v0, sp0 + 324u);
                                li(c, a1, sp0 + 336u);
                                st32(reg(c, v0), 0u);
                                li(c, a2, sp0 + 320u);
                                li(c, v0, sp0 + 328u);
                                st32(sp0 + 320u, 0u);
                                st32(reg(c, v0), 0u);
                                c.budget -= 13;
                                c.f[12] = c.f[20]; CALL(fn::math_test_sphere_against_triangle_00146840, 0x002AD4F0u);
                                c.budget -= 2;
                                if (c.r[v0].d[0] != 0ull) {
                                    c.r[v0].sd[0] = sx(f32(-1.0f));
                                    ld128(align16(reg(c, s1) + 48u), c.r[v1]);
                                    c.f[6] = reg(c, v0);
                                    c.r[a1].sd[0] = sx(f32(1.0f));
                                    c.f[3] = ld32(reg(c, s6));
                                    st32(sp0 + 240u, 0u);
                                    li(c, v0, sp0 + 248u);
                                    st32(reg(c, s8), 0u);
                                    st32(reg(c, v0), 0u);
                                    c.f[5] = ld32(sp0 + 336u);
                                    li(c, v0, sp0 + 252u);
                                    li(c, a0, sp0 + 288u);
                                    st32(reg(c, v0), reg(c, a1));
                                    c.f[4] = ld32(sp0 + 320u);
                                    li(c, v0, sp0 + 324u);
                                    st128(align16(sp0 + 240u), c.r[v1]);
                                    c.f[2] = ld32(reg(c, v0));
                                    st32(sp0 + 304u, 0u);
                                    c.f[1] = ld32(reg(c, s7));
                                    li(c, v0, sp0 + 328u);
                                    c.f[0] = ld32(reg(c, v0));
                                    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                                    c.f[3] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                                    li(c, v0, sp0 + 308u);
                                    st32(reg(c, v0), 0u);
                                    li(c, v0, sp0 + 312u);
                                    st32(reg(c, v0), 0u);
                                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                                    li(c, v0, sp0 + 316u);
                                    st32(reg(c, v0), reg(c, a1));
                                    li(c, v0, sp0 + 300u);
                                    st32(reg(c, v0), reg(c, a1));
                                    c.f[4] = ld32(sp0 + 240u);
                                    li(c, v0, sp0 + 292u);
                                    st32(reg(c, v0), c.f[2]);
                                    li(c, v0, sp0 + 296u);
                                    st32(reg(c, v0), c.f[0]);
                                    c.f[1] = ld32(reg(c, s8));
                                    li(c, v0, sp0 + 248u);
                                    c.f[0] = fp::ee::mul(c.fcr31, c.f[4], c.f[6]);
                                    st32(sp0 + 240u, c.f[0]);
                                    c.f[0] = ld32(reg(c, v0));
                                    c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[6]);
                                    c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[6]);
                                    st32(reg(c, s8), c.f[1]);
                                    st32(reg(c, v0), c.f[0]);
                                    ld128(align16(sp0 + 240u), c.r[v0]);
                                    st32(sp0 + 288u, c.f[3]);
                                    c.budget -= 50;
                                    st128(align16(sp0 + 304u), c.r[v0]); CALL(fn::vec3_length_00323E30, 0x002AD5C0u);
                                    c.f[12] = fp::ee::sub(c.fcr31, c.f[20], c.f[0]);
                                    c.r[v0].sd[0] = sx(0x38D10000u);
                                    c.r[v0].d[0] = c.r[v0].d[0] | 46871ull;
                                    c.f[0] = reg(c, v0);
                                    fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
                                    c.budget -= 8;
                                    if ((c.fcr31 & kFpuCondition) == 0) {
                                        li(c, a0, sp0 + 256u);
                                        c.budget -= 3;
                                        li(c, a1, sp0 + 304u); CALL(fn::vec4_scale_00323B10, 0x002AD5ECu);
                                        c.r[v1].sd[0] = sx(f32(1.0f));
                                        li(c, v0, sp0 + 284u);
                                        st32(reg(c, v0), reg(c, v1));
                                        c.f[3] = ld32(reg(c, s6));
                                        li(c, v0, sp0 + 276u);
                                        st32(sp0 + 272u, 0u);
                                        st32(reg(c, v0), 0u);
                                        c.f[1] = ld32(reg(c, s7));
                                        li(c, v0, sp0 + 280u);
                                        li(c, v1, 255u);
                                        st32(reg(c, v0), 0u);
                                        c.f[5] = ld32(sp0 + 336u);
                                        ld128(align16(sp0 + 256u), c.r[v0]);
                                        st128(align16(sp0 + 272u), c.r[v0]);
                                        li(c, v0, sp0 + 276u);
                                        c.f[2] = ld32(reg(c, v0));
                                        c.f[4] = ld32(sp0 + 272u);
                                        li(c, v0, sp0 + 280u);
                                        c.f[0] = ld32(reg(c, v0));
                                        c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
                                        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
                                        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
                                        st32(sp0 + 336u, c.f[4]);
                                        st32(reg(c, s6), c.f[2]);
                                        st32(reg(c, s7), c.f[0]);
                                        li(c, v0, ld32(reg(c, s1) + 64u));
                                        c.r[v0].d[0] = c.r[v0].d[0] & 15ull;
                                        li(c, a0, reg(c, s5) + reg(c, v0));
                                        c.r[v0].d[0] = ld8(reg(c, a0) + 1u);
                                        li(c, v0, reg(c, v0) + 1u);
                                        st8(reg(c, a0) + 1u, u8(reg(c, v0)));
                                        c.r[v0].d[0] = ld8(reg(c, s5));
                                        c.budget -= 34;
                                        { const bool t = c.r[v0].d[0] != c.r[v1].d[0]; c.r[s3].d[0] = 1ull;
                                            if (t) {
                                                li(c, v0, reg(c, v0) + 1u);
                                                c.budget -= 3;
                                                { const bool t = 0ull == 0ull; st8(reg(c, s5), u8(reg(c, v0)));  if (t) { YIELD_AT(0x002AD674u); goto L_002AD674; } }
                                            }
                                        }
L_002AD674:;
                                        li(c, v1, ld32(reg(c, s1) + 64u));
                                        li(c, v0, 255u);
                                        c.r[v1].d[0] = c.r[v1].d[0] & 240ull;
                                        li(c, v1, reg(c, v1) >> 4);
                                        c.r[v1].d[0] = c.r[v1].d[0] & 65535ull;
                                        li(c, a0, reg(c, s5) + reg(c, v1));
                                        c.r[v1].d[0] = ld8(reg(c, a0) + 7u);
                                        li(c, v1, reg(c, v1) + 1u);
                                        st8(reg(c, a0) + 7u, u8(reg(c, v1)));
                                        c.r[v1].d[0] = ld8(reg(c, s5));
                                        c.budget -= 12;
                                        if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                            li(c, v0, reg(c, v1) + 1u);
                                            c.budget -= 3;
                                            { const bool t = 0ull == 0ull; st8(reg(c, s5), u8(reg(c, v0)));  if (t) { YIELD_AT(0x002AD6A4u); goto L_002AD6A4; } }
                                        }
L_002AD6A4:;
                                        ld128(align16(sp0 + 304u), c.r[v1]);
                                        li(c, v0, 2u);
                                        st128(align16(reg(c, s5) + 32u), c.r[v1]);
                                        li(c, v1, ld32(reg(c, s1) + 64u));
                                        c.r[v1].d[0] = c.r[v1].d[0] & 15ull;
                                        c.budget -= 7;
                                        if (c.r[v1].d[0] == c.r[v0].d[0]) {
                                            c.r[v0].d[0] = ld16(reg(c, s1) + 68u);
                                            c.budget -= 3;
                                            { const bool t = 0ull == 0ull; st8(reg(c, s5) + 21u, u8(reg(c, v0)));  if (t) { YIELD_AT(0x002AD6C0u); goto L_002AD6C0; } }
                                        }
L_002AD6C0:;
                                        li(c, v1, ld32(reg(c, s1) + 64u));
                                        li(c, v0, 5u);
                                        c.r[v1].d[0] = c.r[v1].d[0] & 15ull;
                                        c.budget -= 5;
                                        if (c.r[v1].d[0] == c.r[v0].d[0]) {
                                            c.r[v0].d[0] = ld16(reg(c, s1) + 68u);
                                            c.budget -= 3;
                                            { const bool t = 0ull == 0ull; st8(reg(c, s5) + 22u, u8(reg(c, v0)));  if (t) { YIELD_AT(0x002AD6D4u); goto L_002AD6D4; } }
                                        }
L_002AD6D4:;
                                        li(c, v1, ld32(reg(c, s1) + 64u));
                                        li(c, v0, 4u);
                                        c.r[v1].d[0] = c.r[v1].d[0] & 15ull;
                                        c.budget -= 5;
                                        if (c.r[v1].d[0] == c.r[v0].d[0]) {
                                            c.r[v0].d[0] = ld16(reg(c, s5) + 48u);
                                            c.budget -= 3;
                                            if (c.r[v0].d[0] == 0ull) {
                                                li(c, a0, reg(c, s5) + 64u);
                                                c.budget -= 3;
                                                li(c, a1, sp0 + 320u); CALL(fn::vec4_assign_001474E0, 0x002AD700u);
                                                c.budget -= 2;
                                                c.r[v1].d[0] = ld16(reg(c, s5) + 48u);
                                            } else {
                                                li(c, a0, sp0 + 176u);
                                                li(c, a1, sp0 + 320u);
                                                c.budget -= 4;
                                                li(c, a2, reg(c, s5) + 64u); CALL(fn::subtract_vec3_set_w_one_00285FA0, 0x002AD718u);
                                                c.r[v0].sd[0] = sx(f32(0.5f));
                                                li(c, a0, sp0 + 192u);
                                                c.f[12] = reg(c, v0);
                                                c.budget -= 5;
                                                li(c, a1, sp0 + 176u); CALL(fn::vec4_scale_00323B10, 0x002AD72Cu);
                                                li(c, a0, sp0 + 208u);
                                                c.budget -= 3;
                                                li(c, a1, sp0 + 192u); CALL(fn::vec4_copy_001FD0B0, 0x002AD738u);
                                                c.r[a2].d[0] = c.r[v0].d[0];
                                                li(c, a0, sp0 + 224u);
                                                c.budget -= 4;
                                                li(c, a1, reg(c, s5) + 64u); CALL(fn::add_vec3_set_w_one_00285F60, 0x002AD748u);
                                                li(c, a0, reg(c, s5) + 64u);
                                                c.budget -= 3;
                                                li(c, a1, sp0 + 224u); CALL(fn::vec4_assign_001474E0, 0x002AD754u);
                                                c.r[v1].d[0] = ld16(reg(c, s5) + 48u);
                                                c.budget -= 1;
                                            }
                                            c.r[v0].d[0] = 0ull | 65535ull;
                                            c.budget -= 3;
                                            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                                                li(c, v0, reg(c, v1) + 1u);
                                                st16(reg(c, s5) + 48u, u16(reg(c, v0)));
                                                c.budget -= 2;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        li(c, v0, reg(c, s0) + 1u);
                        c.r[s0].d[0] = c.r[v0].d[0] & 65535ull;
                        c.r[v0].d[0] = ld16(reg(c, s2));
                        c.r[v0].d[0] = c.r[s0].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 96u);
                        if (again) { YIELD_AT(0x002AD490u); }
                    } while (again); }
                }
            }
        }
    }
    c.budget -= 2;
    if (c.r[s3].d[0] != 0ull) {
        ld128(align16(sp0 + 336u), c.r[v0]);
        c.budget -= 3;
        st128(align16(reg(c, s4)), c.r[v0]);
        YIELD_AT(0x002AD78Cu);
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s3].d[0];
    c.r[ra].d[0] = ld64(sp0 + 160u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 144u), c.r[s8]);
    ld128(align16(sp0 + 128u), c.r[s7]);
    ld128(align16(sp0 + 112u), c.r[s6]);
    ld128(align16(sp0 + 96u), c.r[s5]);
    ld128(align16(sp0 + 80u), c.r[s4]);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 13;
    RETURN_FRAME(352);
}

// ---- bloque 74 (traduccion mecanica con tools/re/auto_to_manual.py) ----

// FUN_002AD810: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146EA0, 160590, 165350. Evidencia: traduccion. Confianza: baja.
bool stage_grid_find_nearest_vertical_surface_hit_002AD810(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    li(c, a3, sp0 + 280u);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    st32(sp0, c.f[20]);
    li(c, a2, sp0 + 284u);
    c.f[20] = c.f[12];
    c.budget -= 20;
    c.r[s0].d[0] = 0ull; CALL(fn::grid_cell_00165350, 0x002AD860u);
    c.r[a1].sd[0] = i16(ld16(sp0 + 284u));
    c.r[a2].sd[0] = i16(ld16(sp0 + 280u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::cell_address_00160590, 0x002AD870u);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s3, ld32(reg(c, v0)));
        c.budget -= 3;
        if (c.r[s3].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(f32(0.5f));
            c.r[a0].sd[0] = sx(f32(1.0f));
            c.f[0] = reg(c, v0);
            li(c, a1, sp0 + 260u);
            li(c, v1, sp0 + 244u);
            st32(sp0 + 256u, 0u);
            ld128(align16(reg(c, s2)), c.r[v0]);
            c.f[6] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
            st32(reg(c, a1), 0u);
            st32(sp0 + 264u, 0u);
            st32(sp0 + 268u, reg(c, a0));
            st32(sp0 + 240u, 0u);
            st32(reg(c, v1), 0u);
            st128(align16(sp0 + 256u), c.r[v0]);
            c.f[5] = ld32(reg(c, a1));
            st32(sp0 + 248u, 0u);
            st32(sp0 + 252u, reg(c, a0));
            c.f[3] = ld32(sp0 + 256u);
            st128(align16(sp0 + 240u), c.r[v0]);
            c.f[0] = ld32(sp0 + 264u);
            c.f[4] = ld32(sp0 + 240u);
            st32(sp0 + 236u, reg(c, a0));
            c.f[1] = ld32(sp0 + 248u);
            c.f[2] = ld32(reg(c, v1));
            c.f[5] = fp::ee::sub(c.fcr31, c.f[5], c.f[6]);
            st32(reg(c, a1), c.f[5]);
            c.f[5] = fp::ee::add(c.fcr31, c.f[2], c.f[6]);
            ld128(align16(sp0 + 256u), c.r[v0]);
            c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
            st32(reg(c, v1), c.f[5]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.f[2] = ld32(sp0 + 260u);
            c.f[3] = ld32(sp0 + 244u);
            st32(sp0 + 224u, c.f[4]);
            st32(sp0 + 232u, c.f[0]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            st32(sp0 + 228u, c.f[1]);
            st128(align16(reg(c, s1)), c.r[v0]);
            c.f[0] = ld32(reg(c, gp) - 30356u);
            st32(reg(c, s1) + 4u, c.f[0]);
            c.r[v0].d[0] = ld16(reg(c, s3));
            li(c, s5, ld32(reg(c, s3) + 4u));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 45;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;
                if (!t) {
                    li(c, s6, sp0 + 212u);
                    li(c, s7, sp0 + 216u);
                    li(c, s8, sp0 + 220u);
                    c.budget -= 3;
                    { bool again;
                    do {
                        c.r[v0].d[0] = ld16(reg(c, s5) + 70u);
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        if (c.r[v0].d[0] == 0ull) {
                            li(c, v1, ld32(reg(c, s5) + 64u));
                            c.r[v0].sd[0] = sx(0x00010000u);
                            c.r[v0].d[0] = c.r[v1].d[0] & c.r[v0].d[0];
                            c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                            c.budget -= 6;
                            if (c.r[v0].d[0] != 0ull) {
                                c.r[v0].sd[0] = sx(f32(1.0f));
                                c.r[a0].d[0] = c.r[s5].d[0];
                                st32(reg(c, s8), reg(c, v0));
                                li(c, a1, sp0 + 256u);
                                li(c, a2, sp0 + 240u);
                                li(c, a3, sp0 + 208u);
                                li(c, t0, sp0 + 224u);
                                st32(sp0 + 208u, 0u);
                                st32(reg(c, s6), 0u);
                                c.budget -= 11;
                                st32(reg(c, s7), 0u); CALL(fn::math_test_segment_against_triangle_00146EA0, 0x002AD99Cu);
                                c.budget -= 2;
                                if (c.r[v0].d[0] != 0ull) {
                                    c.f[8] = ld32(reg(c, s2) + 8u);
                                    c.r[v1].sd[0] = sx(f32(1.0f));
                                    c.f[5] = ld32(reg(c, s1) + 8u);
                                    li(c, v0, sp0 + 204u);
                                    st32(reg(c, v0), reg(c, v1));
                                    c.f[6] = ld32(reg(c, s2) + 4u);
                                    li(c, v0, sp0 + 188u);
                                    c.f[2] = ld32(reg(c, s1) + 4u);
                                    st32(reg(c, v0), reg(c, v1));
                                    c.f[1] = ld32(reg(c, s7));
                                    li(c, v0, sp0 + 196u);
                                    c.f[4] = ld32(reg(c, s2));
                                    c.f[7] = fp::ee::sub(c.fcr31, c.f[8], c.f[5]);
                                    c.f[5] = fp::ee::sub(c.fcr31, c.f[6], c.f[2]);
                                    c.f[3] = ld32(reg(c, s1));
                                    c.f[2] = fp::ee::sub(c.fcr31, c.f[8], c.f[1]);
                                    c.f[0] = ld32(sp0 + 208u);
                                    c.f[1] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
                                    c.facc = fp::ee::mul(c.fcr31, c.f[5], c.f[5]);
                                    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[1]);
                                    st32(sp0 + 192u, c.f[1]);
                                    c.f[1] = ld32(reg(c, s6));
                                    c.f[0] = fp::ee::sub(c.fcr31, c.f[4], c.f[0]);
                                    st32(reg(c, v0), c.f[5]);
                                    li(c, v0, sp0 + 200u);
                                    st32(reg(c, v0), c.f[7]);
                                    li(c, v0, sp0 + 184u);
                                    st32(reg(c, v0), c.f[2]);
                                    c.f[1] = fp::ee::sub(c.fcr31, c.f[6], c.f[1]);
                                    li(c, v0, sp0 + 180u);
                                    c.f[3] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[7]);
                                    c.facc = fp::ee::mul(c.fcr31, c.f[1], c.f[1]);
                                    st32(sp0 + 176u, c.f[0]);
                                    c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
                                    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[2]);
                                    fpu_compare(c, fp::key(c.f[3]) <= fp::key(c.f[0]));
                                    c.budget -= 38;
                                    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, v0), c.f[1]);
                                        if (!t) {
                                            ld128(align16(sp0 + 208u), c.r[v0]);
                                            c.r[s0].d[0] = 1ull;
                                            st128(align16(reg(c, s1)), c.r[v0]);
                                            c.budget -= 3;
                                        }
                                    }
                                }
                            }
                        }
                        li(c, v0, reg(c, s4) + 1u);
                        c.r[s4].d[0] = c.r[v0].d[0] & 65535ull;
                        c.r[v0].d[0] = ld16(reg(c, s3));
                        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        again = c.r[v0].d[0] != 0ull; li(c, s5, reg(c, s5) + 96u);
                        if (again) { YIELD_AT(0x002AD944u); }
                    } while (again); }
                }
            }
        }
    }
    c.r[v0].d[0] = c.r[s0].d[0];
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
    c.budget -= 14;
    RETURN_FRAME(288);
}

// FUN_002ADAA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146EA0, 160590, 165350. Evidencia: traduccion. Confianza: baja.
bool stage_grid_find_highest_surface_at_point_002ADAA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 128u, c.r[ra].d[0]);
    li(c, a3, sp0 + 216u);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a1].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a2].d[0];
    c.f[0] = ld32(reg(c, gp) - 30360u);
    c.r[s0].d[0] = 0ull;
    st32(reg(c, a2) + 4u, c.f[0]);
    c.budget -= 19;
    li(c, a2, sp0 + 220u); CALL(fn::grid_cell_00165350, 0x002ADAECu);
    c.r[a1].sd[0] = i16(ld16(sp0 + 220u));
    c.r[a2].sd[0] = i16(ld16(sp0 + 216u));
    c.budget -= 4;
    c.r[a0].d[0] = c.r[s3].d[0]; CALL(fn::cell_address_00160590, 0x002ADAFCu);
    c.budget -= 2;
    if (c.r[v0].d[0] != 0ull) {
        li(c, s3, ld32(reg(c, v0)));
        c.budget -= 3;
        if (c.r[s3].d[0] != 0ull) {
            ld128(align16(reg(c, s2)), c.r[a0]);
            c.r[a1].sd[0] = sx(f32(1.0f));
            li(c, a2, sp0 + 196u);
            li(c, v1, sp0 + 180u);
            c.r[v0].sd[0] = sx(0x47C30000u);
            st32(sp0 + 192u, 0u);
            c.r[v0].d[0] = c.r[v0].d[0] | 20480ull;  // = 100000.0f
            st32(reg(c, a2), 0u);
            st32(sp0 + 200u, 0u);
            c.f[6] = reg(c, v0);
            st32(sp0 + 204u, reg(c, a1));
            st128(align16(sp0 + 192u), c.r[a0]);
            c.f[0] = ld32(reg(c, a2));
            st32(sp0 + 176u, 0u);
            st32(reg(c, v1), 0u);
            c.f[3] = ld32(sp0 + 192u);
            st32(sp0 + 184u, 0u);
            st32(sp0 + 188u, reg(c, a1));
            st128(align16(sp0 + 176u), c.r[a0]);
            c.f[2] = ld32(reg(c, v1));
            st32(sp0 + 172u, reg(c, a1));
            c.f[5] = fp::ee::sub(c.fcr31, c.f[0], c.f[6]);
            c.f[4] = ld32(sp0 + 176u);
            st32(reg(c, a2), c.f[5]);
            c.f[5] = fp::ee::add(c.fcr31, c.f[2], c.f[6]);
            c.f[4] = fp::ee::sub(c.fcr31, c.f[4], c.f[3]);
            st32(reg(c, v1), c.f[5]);
            c.f[1] = ld32(sp0 + 184u);
            c.f[0] = ld32(sp0 + 200u);
            c.f[2] = ld32(sp0 + 196u);
            c.f[3] = ld32(sp0 + 180u);
            st32(sp0 + 160u, c.f[4]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
            c.f[1] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
            st32(sp0 + 168u, c.f[0]);
            st32(sp0 + 164u, c.f[1]);
            c.r[v0].d[0] = ld16(reg(c, s3));
            li(c, s5, ld32(reg(c, s3) + 4u));
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 41;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;
                if (!t) {
                    li(c, s2, sp0 + 148u);
                    li(c, s6, sp0 + 152u);
                    li(c, s7, sp0 + 156u);
                    c.budget -= 3;
                    { bool again;
                    do {
                        c.r[v0].d[0] = ld16(reg(c, s5) + 70u);
                        c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
                        c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        if (c.r[v0].d[0] == 0ull) {
                            c.r[v0].sd[0] = sx(f32(1.0f));
                            c.r[a0].d[0] = c.r[s5].d[0];
                            st32(reg(c, s7), reg(c, v0));
                            li(c, a1, sp0 + 192u);
                            li(c, a2, sp0 + 176u);
                            li(c, a3, sp0 + 144u);
                            li(c, t0, sp0 + 160u);
                            st32(sp0 + 144u, 0u);
                            st32(reg(c, s2), 0u);
                            c.budget -= 11;
                            st32(reg(c, s6), 0u); CALL(fn::math_test_segment_against_triangle_00146EA0, 0x002ADC24u);
                            c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
                            c.budget -= 3;
                            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x002ADBD8u); goto L_002ADBD8; } }
                            c.f[1] = ld32(reg(c, s1) + 4u);
                            c.f[0] = ld32(reg(c, s2));
                            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
                            c.budget -= 5;
                            { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { YIELD_AT(0x002ADBD8u); goto L_002ADBD8; } }
                            ld128(align16(sp0 + 144u), c.r[v0]);
                            c.r[s0].d[0] = 1ull;
                            c.budget -= 4;
                            { const bool t = 0ull == 0ull; st128(align16(reg(c, s1)), c.r[v0]);  if (t) { YIELD_AT(0x002ADBD8u); goto L_002ADBD8; } }
                        }
                        c.budget -= 1;
L_002ADBD8:;
                        c.r[v0].d[0] = ld16(reg(c, s3));
                        li(c, v1, reg(c, s4) + 1u);
                        c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
                        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 6;
                        again = c.r[v0].d[0] != 0ull; li(c, s5, reg(c, s5) + 96u);
                        if (again) { YIELD_AT(0x002ADBC0u); }
                    } while (again); }
                }
            }
        }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s0].d[0];
    c.r[ra].d[0] = ld64(sp0 + 128u);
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

// FUN_002AE320: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 146EA0, 160590, 323DD0. Evidencia: traduccion. Confianza: baja.
bool stage_grid_find_facing_segment_hit_in_cell_002AE320(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 192u); sp0 = reg(c, sp);
    c.r[a1].d[0] = c.r[a1].d[0] << 48;
    st64(sp0 + 144u, c.r[ra].d[0]);
    c.r[a2].d[0] = c.r[a2].d[0] << 48;
    st128(align16(sp0 + 128u), c.r[s8]);
    c.r[a1].d[0] = u64(c.r[a1].sd[0] >> 48);
    st128(align16(sp0 + 112u), c.r[s7]);
    c.r[a2].d[0] = u64(c.r[a2].sd[0] >> 48);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a3].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[t0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[t1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    c.budget -= 19;
    st128(align16(sp0), c.r[s0]); CALL(fn::cell_address_00160590, 0x002AE36Cu);
    c.budget -= 2;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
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
    li(c, s0, ld32(reg(c, v0)));
    c.budget -= 3;
    if (c.r[s0].d[0] == 0ull) {
        c.budget -= 2;
        c.r[v0].d[0] = 0ull;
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
    c.f[5] = ld32(reg(c, s5) + 24u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[4] = ld32(reg(c, s5) + 8u);
    st32(sp0 + 188u, reg(c, v0));
    c.f[3] = ld32(reg(c, s5) + 20u);
    li(c, s6, reg(c, s5) + 16u);
    c.f[2] = ld32(reg(c, s5) + 4u);
    c.f[1] = ld32(reg(c, s5) + 16u);
    c.f[0] = ld32(reg(c, s5));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 184u, c.f[4]);
    st32(sp0 + 180u, c.f[2]);
    st32(sp0 + 176u, c.f[0]);
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, s2, ld32(reg(c, s0) + 4u));
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 20;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
        if (t) {
            c.budget -= 2;
            c.r[v0].d[0] = 0ull;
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
    }
    li(c, s7, sp0 + 164u);
    li(c, s8, sp0 + 168u);
    c.budget -= 2;
L_002AE3D8:;
    c.r[v0].d[0] = ld16(reg(c, s2) + 70u);
    c.r[v0].d[0] = c.r[v0].d[0] & 1ull;
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002AE410; } }
    c.budget -= 1;
L_002AE3F0:;
    c.r[v0].d[0] = ld16(reg(c, s0));
    li(c, v1, reg(c, s1) + 1u);
    c.r[s1].d[0] = c.r[v1].d[0] & 65535ull;
    c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v0].d[0] != 0ull; li(c, s2, reg(c, s2) + 96u);  if (t) { YIELD_AT(0x002AE3D8u); goto L_002AE3D8; } }
    c.budget -= 2;
    c.r[v0].d[0] = 0ull;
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
L_002AE410:;
    c.r[a0].d[0] = c.r[s2].d[0];
    c.r[a1].d[0] = c.r[s5].d[0];
    c.r[a2].d[0] = c.r[s6].d[0];
    c.r[a3].d[0] = c.r[s4].d[0];
    c.budget -= 6;
    li(c, t0, sp0 + 176u); CALL(fn::math_test_segment_against_triangle_00146EA0, 0x002AE428u);
    c.r[v0].d[0] = c.r[v0].d[0] & 255ull;
    c.budget -= 3;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x002AE3F0u); goto L_002AE3F0; } }
    c.f[5] = ld32(reg(c, s5) + 24u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[4] = ld32(reg(c, s5) + 8u);
    li(c, v0, sp0 + 172u);
    c.f[3] = ld32(reg(c, s5) + 20u);
    st32(reg(c, v0), reg(c, v1));
    c.f[2] = ld32(reg(c, s5) + 4u);
    li(c, a0, sp0 + 160u);
    c.f[1] = ld32(reg(c, s5) + 16u);
    li(c, a1, reg(c, s2) + 48u);
    c.f[0] = ld32(reg(c, s5));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 160u, c.f[0]);
    st32(reg(c, s7), c.f[2]);
    c.budget -= 18;
    st32(reg(c, s8), c.f[4]); CALL(fn::vec3_dot_00323DD0, 0x002AE47Cu);
    c.f[1] = 0u;
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 5;
    { const bool t = (c.fcr31 & kFpuCondition) != 0;  if (t) { YIELD_AT(0x002AE3F0u); goto L_002AE3F0; } }
    ld128(align16(reg(c, s2)), c.r[v1]);
    li(c, v0, 1u);
    st128(align16(reg(c, s3)), c.r[v1]);
    ld128(align16(reg(c, s2) + 16u), c.r[v1]);
    st128(align16(reg(c, s3) + 16u), c.r[v1]);
    ld128(align16(reg(c, s2) + 32u), c.r[v1]);
    st128(align16(reg(c, s3) + 32u), c.r[v1]);
    ld128(align16(reg(c, s2) + 48u), c.r[v1]);
    st128(align16(reg(c, s3) + 48u), c.r[v1]);
    c.f[1] = ld32(reg(c, s2) + 64u);
    c.f[0] = ld32(reg(c, s2) + 68u);
    st32(reg(c, s3) + 64u, c.f[1]);
    st32(reg(c, s3) + 68u, c.f[0]);
    c.f[2] = ld32(reg(c, s2) + 72u);
    c.f[1] = ld32(reg(c, s2) + 76u);
    c.f[0] = ld32(reg(c, s2) + 80u);
    st32(reg(c, s3) + 72u, c.f[2]);
    st32(reg(c, s3) + 76u, c.f[1]);
    st32(reg(c, s3) + 80u, c.f[0]);
    c.budget -= 19;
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

// FUN_002AE510: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 15FF50, 1AF5B0, 21F580, 283900, 283F30, 322CE0, 3239D0, 32FE80. Evidencia: traduccion. Confianza: baja.
bool stage_update_pieces_and_random_ambient_sound_002AE510(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 448u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    st128(align16(sp0 + 64u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    st8(reg(c, a0) + 488u, u8(0u));
    c.f[20] = c.f[12];
    c.budget -= 17;
    li(c, a0, sp0 + 384u); CALL(fn::mat4_set_identity_00322CE0, 0x002AE554u);
    li(c, v0, ld32(reg(c, s4) + grupo_escenario::arreglo_piezas_rotas));
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.r[v0].d[0] = ld16(reg(c, s4) + grupo_escenario::cantidad_efectos);
        c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull;
            if (!t) {
                li(c, s2, sp0 + 336u);
                li(c, s1, sp0 + 400u);
                li(c, s5, sp0 + 352u);
                li(c, s6, sp0 + 416u);
                li(c, s7, sp0 + 368u);
                li(c, s8, sp0 + 432u);
                c.budget -= 6;
                { bool again;
                do {
                    c.r[a0].d[0] = c.r[s3].d[0] & 65535ull;
                    li(c, v0, ld32(reg(c, s4) + grupo_escenario::arreglo_piezas_rotas));
                    li(c, v1, reg(c, a0) << 1);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, v1, reg(c, v1) << 2);
                    li(c, v1, reg(c, v1) + reg(c, a0));
                    li(c, s0, reg(c, v1) << 4);
                    c.f[12] = c.f[20];
                    c.budget -= 10;
                    li(c, a0, reg(c, v0) + reg(c, s0)); CALL(fn::broken_stage_piece_update_fall_and_land_00283900, 0x002AE5B0u);
                    li(c, v1, ld32(reg(c, s4) + grupo_escenario::arreglo_piezas_rotas));
                    li(c, v0, 3u);
                    li(c, v1, reg(c, v1) + reg(c, s0));
                    c.r[v1].d[0] = ld16(reg(c, v1));
                    c.budget -= 6;
                    if (c.r[v1].d[0] == c.r[v0].d[0]) {
                        li(c, v0, 1u);
                        li(c, a0, sp0 + 320u);
                        st8(reg(c, s4) + 488u, u8(reg(c, v0)));
                        li(c, v0, ld32(reg(c, s4) + grupo_escenario::arreglo_piezas_rotas));
                        c.budget -= 6;
                        li(c, a1, reg(c, v0) + reg(c, s0)); CALL(fn::mat4_copy_from_indexed_table_00283F30, 0x002AE76Cu);
                        ld128(align16(sp0 + 320u), c.r[a1]);
                        ld128(align16(reg(c, s2)), c.r[a0]);
                        ld128(align16(reg(c, s5)), c.r[v1]);
                        ld128(align16(reg(c, s7)), c.r[v0]);
                        st128(align16(sp0 + 384u), c.r[a1]);
                        st128(align16(reg(c, s1)), c.r[a0]);
                        st128(align16(reg(c, s6)), c.r[v1]);
                        c.budget -= 9;
                        { const bool t = 0ull == 0ull; st128(align16(reg(c, s8)), c.r[v0]);  if (t) { YIELD_AT(0x002AE5C8u); goto L_002AE5C8; } }
                    }
L_002AE5C8:;
                    li(c, v0, reg(c, s3) + 1u);
                    c.r[s3].d[0] = c.r[v0].d[0] & 65535ull;
                    c.r[v0].d[0] = ld16(reg(c, s4) + grupo_escenario::cantidad_efectos);
                    c.r[v0].d[0] = c.r[s3].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    c.budget -= 6;
                    again = c.r[v0].d[0] != 0ull;
                    if (again) { YIELD_AT(0x002AE588u); }
                } while (again); }
            }
        }
    }
    c.r[v0].d[0] = ld8(reg(c, s4) + 488u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.f[1] = ld32(reg(c, s4) + grupo_escenario::tiempo_restante);
        c.f[0] = 0u;
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[20]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        c.budget -= 7;
        { const bool t = !(c.fcr31 & kFpuCondition); st32(reg(c, s4) + grupo_escenario::tiempo_restante, c.f[1]);
            if (!t) {
                c.budget -= 2;
                CALL(fn::random_next_mt19937_001AF5B0, 0x002AE610u);
                c.budget -= 2;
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
                c.r[v1].sd[0] = sx(0x4F800000u);
                c.r[v0].sd[0] = sx(f32(5.0f));
                c.f[0] = reg(c, v1);
                c.f[1] = reg(c, v0);
                c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.f[0] = 0u;
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]);
                st32(reg(c, s4) + grupo_escenario::tiempo_restante, c.f[0]);
                li(c, a1, ld32(reg(c, gp) - gp_::puntero_combate));
                ld128(align16(sp0 + 432u), c.r[v0]);
                li(c, s1, ld32(reg(c, a1) + combate::camara));
                st32(sp0 + 316u, reg(c, v1));
                st32(sp0 + 304u, 0u);
                st32(sp0 + 308u, 0u);
                st32(sp0 + 312u, 0u);
                st128(align16(sp0 + 304u), c.r[v0]);
                li(c, s0, ld32(reg(c, a1) + combate::banco_sonidos));
                c.budget -= 23;
                li(c, a0, sp0 + 176u); CALL(fn::mat4_set_identity_00322CE0, 0x002AE69Cu);
                ld128(align16(reg(c, s1)), c.r[v0]);
                li(c, a2, sp0 + 176u);
                li(c, a0, sp0 + 240u);
                li(c, a1, sp0 + 304u);
                st128(align16(reg(c, a2)), c.r[v0]);
                ld128(align16(reg(c, s1) + camara::vista + 16u), c.r[v0]);
                st128(align16(reg(c, a2) + 16u), c.r[v0]);
                ld128(align16(reg(c, s1) + camara::vista + 32u), c.r[v0]);
                st128(align16(reg(c, a2) + 32u), c.r[v0]);
                ld128(align16(reg(c, s1) + camara::vista + 48u), c.r[v0]);
                c.budget -= 12;
                st128(align16(reg(c, a2) + 48u), c.r[v0]); CALL(fn::vec4_transform_mat4_003239D0, 0x002AE6CCu);
                c.r[v0].sd[0] = sx(f32(1.0f));
                st32(sp0 + 256u, 0u);
                st32(sp0 + 268u, reg(c, v0));
                c.r[a0].d[0] = c.r[s0].d[0];
                ld128(align16(sp0 + 240u), c.r[v0]);
                li(c, a1, 60u);
                st32(sp0 + 260u, 0u);
                li(c, a2, sp0 + 256u);
                st32(sp0 + 264u, 0u);
                c.budget -= 11;
                st128(align16(sp0 + 256u), c.r[v0]); CALL(fn::sound_bank_play_at_0021F580, 0x002AE6F8u);
            }
        }
    }
    c.f[12] = c.f[20];
    c.budget -= 3;
    c.r[a0].d[0] = c.r[s4].d[0]; CALL(fn::stage_aim_fighter_cameras_and_update_cells_0032FE80, 0x002AE704u);
    li(c, a3, ld32(reg(c, gp) - gp_::puntero_combate));
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 272u, 0u);
    c.r[a0].d[0] = c.r[s4].d[0];
    st32(sp0 + 276u, 0u);
    li(c, a1, sp0 + 288u);
    st32(sp0 + 280u, 0u);
    li(c, a2, sp0 + 272u);
    st32(sp0 + 284u, reg(c, v1));
    ld128(align16(reg(c, a3) + combate::camara_pelea + camara_pelea::objetivo), c.r[v0]);
    st128(align16(sp0 + 272u), c.r[v0]);
    st32(sp0 + 300u, reg(c, v1));
    st32(sp0 + 288u, 0u);
    st32(sp0 + 292u, 0u);
    st32(sp0 + 296u, 0u);
    ld128(align16(reg(c, a3) + combate::camara_pelea + camara_pelea::ojo), c.r[v0]);
    c.budget -= 18;
    st128(align16(sp0 + 288u), c.r[v0]); CALL(fn::update_grid_cell_visibility_from_camera_0015FF50, 0x002AE74Cu);
    c.budget -= 2;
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
    RETURN_FRAME(448);
}

// ---- bloque 49 ---------------------------------------------------------------------------------------------------------

// object_scan_entries_near_point_002AE9A0(a0, a1, f12): si *(a0+480) != 0 y n = u16(a0+308) > 0, con f20 = f12 * f12 recorre i = 0..n-1 con e = *(a0+480) + 208*i (la traduccion calcula
// ((3*i)*4 + i) * 16): solo si u16(e) == 1 llama mat4_copy_from_indexed_table_00283F30(sp+192, e), arma sp+256 con (0, 0, 0, 1.0) pisado por la fila +48 de sp+192 y calcula con
// la FPU (a1[0] - sp+256, a1[1] - sp+260, a1[2] - sp+264) y la suma de sus cuadrados. Si esa suma < f20: r1 = has_flag_bits_1_or_2_at_2_00283670(e); si es 0, r2 = test_flag_bit_2_at_offset_2_00283660(e); si
// tambien es 0, r3 = stage_piece_chain_end_00284830(e) y stage_break_matching_pieces_random_motion_00283FA0(r3, a1). Sin valor de retorno propio. Evidencia: traduccion. Confianza: baja.
bool object_scan_entries_near_point(Cpu &c, std::uint32_t depth) {
    enter(c, 272, 160);
    save(c, s8, 144);
    save(c, s7, 128);
    save(c, s6, 112);
    save(c, s5, 96);
    save(c, s4, 80);
    move(c, s5, a0);
    save(c, s3, 64);
    save(c, s2, 48);
    save(c, s1, 32);
    save(c, s0, 16);
    const std::uint32_t t = reg(c, sp);
    st32(t, c.f[20]);
    li(c, v1, ld32(reg(c, a0) + 480u));
    c.budget -= 16;
    move(c, s4, a1);
    bool run = c.r[v1].d[0] != 0ull;
    if (run) {
        c.r[v1].d[0] = ld16(reg(c, s5) + 308u);
        c.f[20] = fp::ee::mul(c.fcr31, c.f[12], c.f[12]);
        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        li(c, s3, 0u);
        run = c.r[at].d[0] != 0ull;
    }
    if (run) {
        li(c, s1, t + 260u);
        li(c, s0, t + 264u);
        li(c, s6, t + 268u);
        li(c, s7, t + 180u);
        li(c, s8, t + 184u);
        c.budget -= 5;
        auto preempt_at = [&](std::uint32_t pc) {
            if (c.budget < 0 && preempt(c)) {
                c.pc = pc | kUnwind;
                return true;
            }
            return false;
        };
        for (;;) {
            c.r[a2].d[0] = c.r[s3].d[0] & 65535ull;
            li(c, a0, ld32(reg(c, s5) + 480u));
            li(c, a1, reg(c, a2) << 1);
            li(c, v1, 1u);
            li(c, a1, reg(c, a1) + reg(c, a2));
            li(c, a1, reg(c, a1) << 2);
            li(c, a1, reg(c, a1) + reg(c, a2));
            li(c, a1, reg(c, a1) << 4);
            li(c, s2, reg(c, a0) + reg(c, a1));
            c.r[a0].d[0] = ld16(reg(c, s2));
            c.budget -= 12;
            if (c.r[a0].d[0] == c.r[v1].d[0]) {
                li(c, a0, t + 192u);
                c.budget -= 3;
                move(c, a1, s2);
                CALL(fn::mat4_copy_from_indexed_table_00283F30, 0x002AEA64u);
                li(c, v1, t + 192u);
                li(c, a1, f32(1.0f));
                ld128(align16(reg(c, v1) + 48u), c.r[a0]);
                c.f[3] = ld32(reg(c, s4) + 4u);
                st32(t + 256u, 0u);
                c.f[1] = ld32(reg(c, s4));
                st32(reg(c, s1), 0u);
                c.f[5] = ld32(reg(c, s4) + 8u);
                st32(reg(c, s0), 0u);
                st32(reg(c, s6), reg(c, a1));
                st128(align16(t + 256u), c.r[a0]);
                li(c, v1, t + 188u);
                c.f[2] = ld32(reg(c, s1));
                st32(reg(c, v1), reg(c, a1));
                c.f[0] = ld32(t + 256u);
                c.f[4] = ld32(reg(c, s0));
                c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                c.facc = fp::ee::mul(c.fcr31, c.f[2], c.f[2]);
                st32(t + 176u, c.f[0]);
                c.facc = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[0]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[4], c.f[4]);
                fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[20]));
                st32(reg(c, s7), c.f[2]);
                c.budget -= 27;
                st32(reg(c, s8), c.f[4]);
                if ((c.fcr31 & kFpuCondition) == 0) {
                    if (preempt_at(0x002AEA38u)) return true;
                } else {
                    c.budget -= 2;
                    move(c, a0, s2);
                    CALL(fn::has_flag_bits_1_or_2_at_2_00283670, 0x002AEAD8u);
                    c.budget -= 2;
                    if (c.r[v0].d[0] == 0ull) {
                        if (preempt_at(0x002AEA38u)) return true;
                    } else {
                        c.budget -= 2;
                        move(c, a0, s2);
                        CALL(fn::test_flag_bit_2_at_offset_2_00283660, 0x002AEAE8u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] != 0ull) {
                            if (preempt_at(0x002AEA38u)) return true;
                        } else {
                            c.budget -= 2;
                            move(c, a0, s2);
                            CALL(fn::stage_piece_chain_end_00284830, 0x002AEAF8u);
                            move(c, a0, v0);
                            c.budget -= 3;
                            move(c, a1, s4);
                            CALL(fn::stage_break_matching_pieces_random_motion_00283FA0, 0x002AEB04u);
                            c.budget -= 2;
                            if (preempt_at(0x002AEA38u)) return true;
                        }
                    }
                }
            }
            // 0x2AEA38
            li(c, v1, reg(c, s3) + 1u);
            c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = ld16(reg(c, s5) + 308u);
            c.r[v1].d[0] = c.r[s3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 6;
            if (c.r[v1].d[0] != 0ull) {
                if (preempt_at(0x002AEA08u)) return true;
                continue;
            }
            break;
        }
    }
    // 0x2AEA50
    c.budget -= 2;
    restore_ra(c, 160);
    restore(c, s8, 144);
    c.f[20] = ld32(t);
    restore(c, s7, 128);
    restore(c, s6, 112);
    restore(c, s5, 96);
    restore(c, s4, 80);
    restore(c, s3, 64);
    restore(c, s2, 48);
    restore(c, s1, 32);
    restore(c, s0, 16);
    c.budget -= 13;
    return leave(c, 272);
}

// FUN_002AECB0: si *(a0+480) != 0, toma el elemento a1 (de 208 bytes) y, si has_flag_bits_1_or_2_at_2_00283670 devuelve != 0 y
// test_flag_bit_2_at_offset_2_00283660 == 0, llama stage_piece_chain_end_00284830, stage_break_matching_pieces_random_motion_00283FA0(.., a2), copia la Mat4 apuntada por *(obj+124) (obj = *(gp-28968)), la
// multiplica con vec4_transform_mat4_003239D0 y llama sound_bank_play_at_0021F580(*(.. + 136), 60, Vec4); devuelve 1 si llego hasta el final, si no 0.
// Evidencia: traduccion. Confianza: baja.
bool object_try_activate_entry(Cpu &c, std::uint32_t depth) {
    enter(c, 192, 80);
    save(c, s4, 64);
    save(c, s3, 48);
    save(c, s2, 32);
    save(c, s1, 16);
    move(c, s2, a0);
    save(c, s0, 0);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a2);
    li(c, a0, ld32(reg(c, a0) + 480u));
    c.budget -= 12;
    c.r[s0].d[0] = 0;
    if (c.r[a0].d[0] != 0ull) {
        c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
        li(c, v0, reg(c, v1) << 1);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, v0, reg(c, v0) << 2);
        li(c, v0, reg(c, v0) + reg(c, v1));
        li(c, s3, reg(c, v0) << 4);
        li(c, s4, reg(c, a0) + reg(c, s3));
        c.budget -= 9;
        move(c, a0, s4);
        CALL(fn::has_flag_bits_1_or_2_at_2_00283670, 0x002AED04u);
        c.budget -= 2;
        if (c.r[v0].d[0] != 0ull) {
            c.budget -= 2;
            move(c, a0, s4);
            CALL(fn::test_flag_bit_2_at_offset_2_00283660, 0x002AED14u);
            c.budget -= 2;
            if (c.r[v0].d[0] == 0ull) {
                li(c, v0, ld32(reg(c, s2) + 480u));
                c.budget -= 3;
                li(c, a0, reg(c, v0) + reg(c, s3));
                CALL(fn::stage_piece_chain_end_00284830, 0x002AED28u);
                move(c, a0, v0);
                c.budget -= 3;
                move(c, a1, s1);
                CALL(fn::stage_break_matching_pieces_random_motion_00283FA0, 0x002AED34u);
                li(c, v0, ld32(reg(c, gp) - gp_::puntero_combate));
                li(c, s2, ld32(reg(c, v0) + 124u));
                li(c, s0, ld32(reg(c, v0) + 136u));
                c.budget -= 5;
                li(c, a0, t + 96u);
                CALL(fn::mat4_set_identity_00322CE0, 0x002AED48u);
                ld128(align16(reg(c, s2)), c.r[v0]);
                li(c, a2, t + 96u);
                move(c, a1, s1);
                li(c, a0, t + 160u);
                st128(align16(reg(c, a2)), c.r[v0]);
                ld128(align16(reg(c, s2) + 16u), c.r[v0]);
                st128(align16(reg(c, a2) + 16u), c.r[v0]);
                ld128(align16(reg(c, s2) + 32u), c.r[v0]);
                st128(align16(reg(c, a2) + 32u), c.r[v0]);
                ld128(align16(reg(c, s2) + 48u), c.r[v0]);
                c.budget -= 12;
                st128(align16(reg(c, a2) + 48u), c.r[v0]);
                CALL(fn::vec4_transform_mat4_003239D0, 0x002AED78u);
                li(c, v0, f32(1.0f));
                st32(t + 176u, 0u);
                st32(t + 188u, reg(c, v0));
                move(c, a0, s0);
                ld128(align16(t + 160u), c.r[v0]);
                li(c, a1, 60u);
                st32(t + 180u, 0u);
                li(c, a2, t + 176u);
                st32(t + 184u, 0u);
                c.budget -= 11;
                st128(align16(t + 176u), c.r[v0]);
                CALL(fn::sound_bank_play_at_0021F580, 0x002AEDA4u);
                li(c, s0, 1u);
                c.budget -= 1;
            }
        }
    }
    move(c, v0, s0);
    restore_ra(c, 80);
    restore(c, s4, 64);
    restore(c, s3, 48);
    restore(c, s2, 32);
    restore(c, s1, 16);
    restore(c, s0, 0);
    c.budget -= 9;
    return leave(c, 192);
}

// FUN_002AEE90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 1022A0, 127840, 284920, 284930, 284940, 322CE0, 323E30. Evidencia: traduccion. Confianza: baja.
bool stage_allocate_init_elements_002AEE90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 368u); sp0 = reg(c, sp);
    st64(sp0 + 160u, c.r[ra].d[0]);
    st128(align16(sp0 + 144u), c.r[s8]);
    st128(align16(sp0 + 128u), c.r[s7]);
    st128(align16(sp0 + 112u), c.r[s6]);
    st128(align16(sp0 + 96u), c.r[s5]);
    st128(align16(sp0 + 80u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = 0ull;
    st32(sp0, c.f[20]);
    c.r[s0].d[0] = ld16(reg(c, a0) + 308u);
    li(c, v0, reg(c, s0) << 1);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, v0, reg(c, v0) << 2);
    li(c, v0, reg(c, v0) + reg(c, s0));
    li(c, v0, reg(c, v0) << 4);
    c.budget -= 22;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x002AEEE8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00280000u);
            c.r[a2].sd[0] = sx(0x00280000u);
            li(c, s1, 1u);
            c.r[a0].d[0] = c.r[s2].d[0];
            li(c, a1, reg(c, a1) + 19104u);
            li(c, a2, reg(c, a2) + 19280u);
            li(c, a3, 208u);
            c.budget -= 9;
            c.r[t0].d[0] = c.r[s0].d[0]; CALL(fn::construct_new_array_001022A0, 0x002AF074u);
            c.budget -= 2;
            c.r[s2].d[0] = c.r[v0].d[0];
            YIELD_AT(0x002AEEF0u);
        }
    }
    c.r[s1].d[0] = c.r[s0].d[0] & 65535ull;
    st32(reg(c, s5) + escenario_elementos::elementos, reg(c, s2));
    c.r[v1].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = 0ull;
        if (t) {
            { bool again;
            do {
                c.r[a0].d[0] = c.r[s0].d[0] & 65535ull;
                li(c, v0, ld32(reg(c, s5) + escenario_elementos::elementos));
                li(c, v1, reg(c, a0) << 1);
                c.r[a1].d[0] = c.r[s5].d[0];
                li(c, v1, reg(c, v1) + reg(c, a0));
                c.r[a2].d[0] = c.r[s0].d[0];
                li(c, v1, reg(c, v1) << 2);
                li(c, v1, reg(c, v1) + reg(c, a0));
                li(c, v1, reg(c, v1) << 4);
                c.budget -= 11;
                li(c, a0, reg(c, v0) + reg(c, v1)); CALL(fn::stage_broken_piece_init_from_node_00284940, 0x002AF0A8u);
                li(c, v1, reg(c, s0) + 1u);
                c.r[s0].d[0] = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[s0].sd[0] < c.r[s1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x002AF07Cu); }
            } while (again); }
            c.budget -= 2;
            c.r[at].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
            YIELD_AT(0x002AEF08u);
        } else {
            c.r[at].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s0].d[0] = 0ull;
        if (!t) {
            { bool again;
            do {
                li(c, a1, ld32(reg(c, s5) + escenario_elementos::tabla_nodos));
                c.r[a0].d[0] = c.r[s0].d[0] & 65535ull;
                li(c, v1, reg(c, a0) << 3);
                li(c, v0, reg(c, a0) << 1);
                li(c, v1, reg(c, v1) - reg(c, a0));
                li(c, v0, reg(c, v0) + reg(c, a0));
                li(c, a2, reg(c, v1) << 4);
                li(c, v0, reg(c, v0) << 2);
                li(c, v0, reg(c, v0) + reg(c, a0));
                li(c, v1, ld32(reg(c, s5) + escenario_elementos::elementos));
                li(c, a0, reg(c, v0) << 4);
                li(c, a1, reg(c, a1) + reg(c, a2));
                c.r[v0].d[0] = 0ull | 65535ull;
                c.r[a1].d[0] = ld16(reg(c, a1) + 96u);
                c.budget -= 16;
                { const bool t = c.r[a1].d[0] == c.r[v0].d[0]; li(c, a0, reg(c, v1) + reg(c, a0));
                    if (!t) {
                        li(c, v0, reg(c, a1) << 1);
                        li(c, v0, reg(c, v0) + reg(c, a1));
                        li(c, v0, reg(c, v0) << 2);
                        li(c, v0, reg(c, v0) + reg(c, a1));
                        li(c, v0, reg(c, v0) << 4);
                        c.budget -= 7;
                        li(c, a1, reg(c, v1) + reg(c, v0));
                    } else {
                        c.r[a1].d[0] = 0ull;
                        c.budget -= 1;
                    }
                }
                c.budget -= 2;
                CALL(fn::set_word_at_12_00284920, 0x002AEF78u);
                li(c, v1, reg(c, s0) + 1u);
                c.r[s0].d[0] = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[s0].sd[0] < c.r[s1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x002AEF10u); }
            } while (again); }
        }
    }
    c.r[at].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
    c.budget -= 3;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s3].d[0] = 0ull;
        if (!t) {
            { bool again;
            do {
                c.r[at].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
                c.budget -= 3;
                { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
                    if (!t) {
                        c.r[a0].d[0] = c.r[s3].d[0] & 65535ull;
                        li(c, v1, reg(c, a0) << 1);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, v1, reg(c, v1) << 2);
                        li(c, v1, reg(c, v1) + reg(c, a0));
                        li(c, s0, reg(c, v1) << 4);
                        c.budget -= 7;
                        { bool again;
                        do {
                            li(c, a3, ld32(reg(c, s5) + escenario_elementos::elementos));
                            li(c, a1, reg(c, a3) + reg(c, s0));
                            li(c, a2, ld32(reg(c, a1) + 12u));
                            c.budget -= 5;
                            if (c.r[a2].d[0] != 0ull) {
                                c.r[a0].d[0] = c.r[s2].d[0] & 65535ull;
                                li(c, v1, reg(c, a0) << 1);
                                li(c, v1, reg(c, v1) + reg(c, a0));
                                li(c, v1, reg(c, v1) << 2);
                                li(c, v1, reg(c, v1) + reg(c, a0));
                                li(c, v1, reg(c, v1) << 4);
                                li(c, a0, reg(c, a3) + reg(c, v1));
                                c.budget -= 9;
                                if (c.r[a2].d[0] == c.r[a0].d[0]) {
                                    c.budget -= 2;
                                    CALL(fn::set_word_at_8_00284930, 0x002AF000u);
                                }
                            }
                            li(c, v1, reg(c, s2) + 1u);
                            c.r[s2].d[0] = c.r[v1].d[0] & 65535ull;
                            c.r[v1].d[0] = c.r[s2].sd[0] < c.r[s1].sd[0] ? 1ull : 0ull;
                            c.budget -= 5;
                            again = c.r[v1].d[0] != 0ull;
                            if (again) { YIELD_AT(0x002AEFC0u); }
                        } while (again); }
                        c.budget -= 1;
                    }
                }
                li(c, v1, reg(c, s3) + 1u);
                c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[s3].sd[0] < c.r[s1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x002AEF98u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v1].d[0] = ld16(reg(c, s5) + escenario_elementos::cuenta_entradas_con_nombre);
    c.r[a0].d[0] = ld16(reg(c, s5) + escenario_elementos::cuenta_elementos);
    st128(align16(sp0 + 176u), c.r[v1]);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s8].d[0] = 0ull;
        if (!t) {
            c.budget -= 2;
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
            RETURN_FRAME(368);
        }
    }
    c.r[s1].d[0] = c.r[a0].d[0] & 65535ull;
    li(c, s6, sp0 + 340u);
    li(c, s7, sp0 + 344u);
    c.budget -= 3;
L_002AF0D0:;
    li(c, v0, ld32(reg(c, s5) + escenario_elementos::tabla_entradas_con_nombre));
    c.r[a0].d[0] = c.r[s8].d[0] & 65535ull;
    li(c, v1, reg(c, a0) << 3);
    c.r[a1].sd[0] = sx(0x00470000u);
    li(c, v1, reg(c, v1) - reg(c, a0));
    li(c, a1, reg(c, a1) - 2312u);
    li(c, v1, reg(c, v1) << 4);
    li(c, a2, 4u);
    li(c, s0, reg(c, v0) + reg(c, v1));
    c.budget -= 11;
    li(c, a0, reg(c, s0) + 67u); CALL(fn::string_compare_n_characters_00127840, 0x002AF0FCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_002AF128; } }
    c.budget -= 1;
L_002AF108:;
    li(c, v1, reg(c, s8) + 1u);
    c.r[s8].d[0] = c.r[v1].d[0] & 65535ull;
    ld128(align16(sp0 + 176u), c.r[v1]);
    c.r[v1].d[0] = c.r[s8].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull;  if (t) { YIELD_AT(0x002AF0D0u); goto L_002AF0D0; } }
    c.budget -= 2;
    YIELD_AT(0x002AF048u);
    c.budget -= 2;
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
    RETURN_FRAME(368);
L_002AF128:;
    c.r[v0].sd[0] = sx(f32(50.0f));
    c.r[v1].d[0] = 0ull | 65535ull;
    c.f[20] = reg(c, v0);
    c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
    c.budget -= 6;
    li(c, a0, sp0 + 272u); CALL(fn::mat4_set_identity_00322CE0, 0x002AF140u);
    ld128(align16(reg(c, s0)), c.r[v1]);
    li(c, a0, sp0 + 272u);
    c.r[at].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
    c.r[s3].d[0] = 0ull;
    st128(align16(reg(c, a0)), c.r[v1]);
    ld128(align16(reg(c, s0) + 16u), c.r[v1]);
    st128(align16(reg(c, a0) + 16u), c.r[v1]);
    ld128(align16(reg(c, s0) + 32u), c.r[v1]);
    st128(align16(reg(c, a0) + 32u), c.r[v1]);
    ld128(align16(reg(c, s0) + 48u), c.r[v1]);
    st128(align16(reg(c, a0) + 48u), c.r[v1]);
    li(c, v1, sp0 + 320u);
    ld128(align16(reg(c, v1)), c.r[v1]);
    c.budget -= 15;
    { const bool t = c.r[at].d[0] == 0ull; st128(align16(sp0 + 352u), c.r[v1]);
        if (!t) {
            c.r[at].d[0] = 0ll < c.r[s1].sd[0] ? 1ull : 0ull;
            c.budget -= 3;
            { const bool t = c.r[at].d[0] == 0ull; li(c, s0, sp0 + 208u);
                if (!t) {
                    { bool again;
                    do {
                        li(c, v0, ld32(reg(c, s5) + escenario_elementos::tabla_nodos));
                        c.r[a0].d[0] = c.r[s3].d[0] & 65535ull;
                        li(c, v1, reg(c, a0) << 3);
                        li(c, v1, reg(c, v1) - reg(c, a0));
                        li(c, v1, reg(c, v1) << 4);
                        li(c, a0, sp0 + 208u);
                        c.budget -= 8;
                        li(c, s2, reg(c, v0) + reg(c, v1)); CALL(fn::mat4_set_identity_00322CE0, 0x002AF1A8u);
                        li(c, v0, sp0 + 356u);
                        c.r[v1].sd[0] = sx(f32(1.0f));
                        c.f[3] = ld32(reg(c, v0));
                        st32(sp0 + 336u, 0u);
                        st32(reg(c, s6), 0u);
                        c.f[5] = ld32(sp0 + 352u);
                        st32(reg(c, s7), 0u);
                        li(c, a0, sp0 + 192u);
                        li(c, v0, sp0 + 360u);
                        c.f[1] = ld32(reg(c, v0));
                        li(c, v0, sp0 + 348u);
                        st32(reg(c, v0), reg(c, v1));
                        ld128(align16(reg(c, s2)), c.r[v0]);
                        st128(align16(reg(c, s0)), c.r[v0]);
                        ld128(align16(reg(c, s2) + 16u), c.r[v0]);
                        st128(align16(reg(c, s0) + 16u), c.r[v0]);
                        ld128(align16(reg(c, s2) + 32u), c.r[v0]);
                        st128(align16(reg(c, s0) + 32u), c.r[v0]);
                        ld128(align16(reg(c, s2) + 48u), c.r[v0]);
                        st128(align16(reg(c, s0) + 48u), c.r[v0]);
                        li(c, v0, sp0 + 204u);
                        st32(reg(c, v0), reg(c, v1));
                        li(c, v0, sp0 + 256u);
                        ld128(align16(reg(c, v0)), c.r[v0]);
                        st128(align16(sp0 + 336u), c.r[v0]);
                        c.f[2] = ld32(reg(c, s6));
                        li(c, v0, sp0 + 196u);
                        c.f[4] = ld32(sp0 + 336u);
                        c.f[0] = ld32(reg(c, s7));
                        c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                        c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                        st32(reg(c, v0), c.f[2]);
                        c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                        li(c, v0, sp0 + 200u);
                        st32(sp0 + 192u, c.f[4]);
                        c.budget -= 37;
                        st32(reg(c, v0), c.f[0]); CALL(fn::vec3_length_00323E30, 0x002AF23Cu);
                        fpu_compare(c, fp::key(c.f[20]) <= fp::key(c.f[0]));
                        c.budget -= 3;
                        if ((c.fcr31 & kFpuCondition) == 0) {
                            c.f[20] = c.f[0];
                            c.r[s4].d[0] = c.r[s3].d[0] & 65535ull;
                            c.budget -= 2;
                        }
                        li(c, v1, reg(c, s3) + 1u);
                        c.r[s3].d[0] = c.r[v1].d[0] & 65535ull;
                        c.r[v1].d[0] = c.r[s3].sd[0] < c.r[s1].sd[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        again = c.r[v1].d[0] != 0ull;
                        if (again) { YIELD_AT(0x002AF188u); }
                    } while (again); }
                    c.budget -= 1;
                }
            }
        }
    }
    c.r[a1].d[0] = c.r[s4].d[0] & 65535ull;
    c.r[v1].d[0] = 0ull | 65535ull;
    c.budget -= 4;
    { const bool t = c.r[a1].d[0] == c.r[v1].d[0];  if (t) { YIELD_AT(0x002AF108u); goto L_002AF108; } }
    li(c, v1, ld32(reg(c, s5) + escenario_elementos::elementos));
    li(c, a0, reg(c, a1) << 1);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 2);
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, a0, reg(c, a0) << 4);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.budget -= 9;
    { const bool t = 0ull == 0ull; st16(reg(c, v1) + 18u, u16(reg(c, s8)));  if (t) { YIELD_AT(0x002AF108u); goto L_002AF108; } }
}

// FUN_002AF500: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 145500, 145530, 145610, 160E00, 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool scene_build_bba_placement_matrix_002AF500(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 960u); sp0 = reg(c, sp);
    c.r[a1].d[0] = c.r[a1].d[0] & 65535ull;
    st64(sp0 + 48u, c.r[ra].d[0]);
    li(c, v0, reg(c, a1) << 3);
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[v1].d[0] = c.r[a2].d[0] & 65535ull;
    li(c, a1, reg(c, v0) + reg(c, a1));
    c.r[s2].d[0] = c.r[a0].d[0];
    li(c, v0, reg(c, v1) << 1);
    c.r[a0].sd[0] = sx(0x00490000u);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a0, reg(c, a0) - 23504u);
    li(c, v1, reg(c, a1) << 4);
    li(c, v0, reg(c, v0) << 3);
    li(c, v1, reg(c, a0) + reg(c, v1));
    st128(align16(sp0 + 16u), c.r[s1]);
    li(c, v1, reg(c, v0) + reg(c, v1));
    st128(align16(sp0), c.r[s0]);
    c.f[1] = ld32(reg(c, v1) + 56u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = ld32(reg(c, v1) + 52u);
    li(c, s0, sp0 + 952u);
    c.f[4] = ld32(reg(c, v1) + 48u);
    li(c, s1, sp0 + 948u);
    c.f[2] = 0u;
    st32(sp0 + 956u, reg(c, v0));
    c.f[3] = reg(c, v0);
    st32(sp0 + 940u, reg(c, v0));
    st32(sp0 + 732u, reg(c, v0));
    li(c, a0, sp0 + 384u);
    st32(sp0 + 952u, c.f[1]);
    c.r[v0].sd[0] = sx(f32(-1.0f));
    st32(sp0 + 948u, c.f[0]);
    st32(sp0 + 724u, reg(c, v0));
    c.f[0] = ld32(reg(c, s0));
    st32(sp0 + 720u, 0u);
    c.f[1] = fp::ee::add(c.fcr31, c.f[4], c.f[2]);
    st32(sp0 + 728u, 0u);
    st32(sp0 + 928u, c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[3]);
    c.f[1] = ld32(reg(c, s1));
    st32(sp0 + 936u, c.f[0]);
    st32(sp0 + 944u, c.f[4]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[2]);
    c.budget -= 46;
    st32(sp0 + 932u, c.f[0]); CALL(fn::mat4_set_identity_00322CE0, 0x002AF5B8u);
    li(c, a0, sp0 + 384u);
    li(c, a1, sp0 + 928u);
    li(c, a2, sp0 + 944u);
    c.budget -= 5;
    li(c, a3, sp0 + 720u); CALL(fn::math_matrix_build_look_direction_basis_00145610, 0x002AF5CCu);
    c.budget -= 2;
    li(c, a0, sp0 + 736u); CALL(fn::mat4_set_identity_00322CE0, 0x002AF5D4u);
    li(c, v0, sp0 + 384u);
    li(c, a1, sp0 + 736u);
    ld128(align16(reg(c, v0)), c.r[a3]);
    li(c, a0, sp0 + 192u);
    ld128(align16(reg(c, v0) + 16u), c.r[a2]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a1)), c.r[a3]);
    st128(align16(reg(c, a1) + 16u), c.r[a2]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a1) + 32u), c.r[v1]);
    c.budget -= 12;
    st128(align16(reg(c, a1) + 48u), c.r[v0]); CALL(fn::mat4_copy_00137CA0, 0x002AF604u);
    c.budget -= 2;
    li(c, a0, sp0 + 192u); CALL(fn::get_address_at_offset_48_00145530, 0x002AF60Cu);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::vec4_set_origin_00145500, 0x002AF614u);
    li(c, a0, sp0 + 864u);
    c.budget -= 3;
    li(c, a1, sp0 + 192u); CALL(fn::mat4_copy_00137CA0, 0x002AF620u);
    c.budget -= 2;
    li(c, a0, sp0 + 128u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x002AF628u);
    li(c, a0, sp0 + 128u);
    c.budget -= 3;
    li(c, a1, reg(c, gp) - 30364u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x002AF634u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 592u); CALL(fn::mat4_copy_00137CA0, 0x002AF640u);
    li(c, a0, sp0 + 320u);
    li(c, a1, sp0 + 864u);
    c.budget -= 4;
    li(c, a2, sp0 + 592u); CALL(fn::mat4_multiply_00322740, 0x002AF650u);
    c.budget -= 2;
    li(c, a0, sp0 + 656u); CALL(fn::mat4_set_identity_00322CE0, 0x002AF658u);
    li(c, v0, sp0 + 320u);
    li(c, a3, sp0 + 656u);
    ld128(align16(reg(c, v0)), c.r[a2]);
    li(c, a0, sp0 + 800u);
    ld128(align16(reg(c, v0) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a3) + 32u), c.r[v1]);
    ld128(align16(sp0 + 656u), c.r[a2]);
    ld128(align16(sp0 + 672u), c.r[a1]);
    ld128(align16(sp0 + 688u), c.r[v1]);
    st128(align16(reg(c, a3) + 48u), c.r[v0]);
    ld128(align16(sp0 + 704u), c.r[v0]);
    st128(align16(sp0 + 864u), c.r[a2]);
    st128(align16(sp0 + 880u), c.r[a1]);
    st128(align16(sp0 + 896u), c.r[v1]);
    c.budget -= 20;
    st128(align16(sp0 + 912u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x002AF6A8u);
    c.f[2] = ld32(reg(c, s1));
    li(c, a0, sp0 + 64u);
    c.f[3] = ld32(sp0 + 944u);
    c.f[1] = ld32(reg(c, s0));
    c.f[0] = ld32(sp0 + 956u);
    c.f[2] = c.f[2] ^ fp::kSign;
    c.f[3] = c.f[3] ^ fp::kSign;
    c.f[1] = c.f[1] ^ fp::kSign;
    st32(sp0 + 448u, c.f[3]);
    st32(sp0 + 452u, c.f[2]);
    st32(sp0 + 456u, c.f[1]);
    c.budget -= 13;
    st32(sp0 + 460u, c.f[0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x002AF6DCu);
    li(c, a0, sp0 + 64u);
    c.budget -= 3;
    li(c, a1, sp0 + 448u); CALL(fn::set_vec4_48_return_object_00160E00, 0x002AF6E8u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 464u); CALL(fn::mat4_copy_00137CA0, 0x002AF6F4u);
    li(c, a0, sp0 + 256u);
    li(c, a1, sp0 + 464u);
    c.budget -= 4;
    li(c, a2, sp0 + 864u); CALL(fn::mat4_multiply_00322740, 0x002AF704u);
    c.budget -= 2;
    li(c, a0, sp0 + 528u); CALL(fn::mat4_set_identity_00322CE0, 0x002AF70Cu);
    li(c, v0, sp0 + 256u);
    li(c, a3, sp0 + 528u);
    ld128(align16(reg(c, v0)), c.r[a2]);
    c.r[a0].d[0] = c.r[s2].d[0];
    ld128(align16(reg(c, v0) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a3) + 32u), c.r[v1]);
    ld128(align16(sp0 + 528u), c.r[a2]);
    ld128(align16(sp0 + 544u), c.r[a1]);
    ld128(align16(sp0 + 560u), c.r[v1]);
    st128(align16(reg(c, a3) + 48u), c.r[v0]);
    ld128(align16(sp0 + 576u), c.r[v0]);
    st128(align16(sp0 + 800u), c.r[a2]);
    st128(align16(sp0 + 816u), c.r[a1]);
    st128(align16(sp0 + 832u), c.r[v1]);
    c.budget -= 20;
    st128(align16(sp0 + 848u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x002AF75Cu);
    li(c, a0, sp0 + 800u);
    ld128(align16(reg(c, a0)), c.r[v1]);
    st128(align16(reg(c, s2)), c.r[v1]);
    ld128(align16(reg(c, a0) + 16u), c.r[v1]);
    st128(align16(reg(c, s2) + matriz_de_nodo::eje_y), c.r[v1]);
    ld128(align16(reg(c, a0) + 32u), c.r[v1]);
    st128(align16(reg(c, s2) + matriz_de_nodo::eje_z), c.r[v1]);
    ld128(align16(reg(c, a0) + 48u), c.r[v1]);
    st128(align16(reg(c, s2) + matriz_de_nodo::traslacion), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 15;
    RETURN_FRAME(960);
}

// FUN_002AF7A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 145500, 145530, 145610, 160E00, 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool scene_build_placement_matrix_002AF7A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 944u); sp0 = reg(c, sp);
    c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
    st64(sp0 + 32u, c.r[ra].d[0]);
    li(c, v0, reg(c, v1) << 3);
    st128(align16(sp0 + 16u), c.r[s1]);
    li(c, v0, reg(c, v0) + reg(c, v1));
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.r[s0].d[0] = c.r[a2].d[0];
    c.r[a0].sd[0] = sx(0x00490000u);
    c.r[v1].d[0] = c.r[s0].d[0] & 65535ull;
    li(c, a1, reg(c, v0) << 4);
    li(c, v0, reg(c, v1) << 1);
    li(c, a0, reg(c, a0) - 23504u);
    li(c, v0, reg(c, v0) + reg(c, v1));
    li(c, a0, reg(c, a0) + reg(c, a1));
    li(c, v1, reg(c, v0) << 3);
    st32(sp0 + 704u, 0u);
    li(c, v1, reg(c, v1) + reg(c, a0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[5] = ld32(reg(c, v1) + 8u);
    st32(sp0 + 940u, reg(c, v0));
    c.f[4] = ld32(reg(c, v1) + 4u);
    st32(sp0 + 924u, reg(c, v0));
    c.f[3] = ld32(reg(c, v1));
    st32(sp0 + 716u, reg(c, v0));
    c.f[2] = ld32(reg(c, v1) + 20u);
    c.r[v0].sd[0] = sx(f32(-1.0f));
    c.f[1] = ld32(reg(c, v1) + 16u);
    st32(sp0 + 708u, reg(c, v0));
    c.f[0] = ld32(reg(c, v1) + 12u);
    li(c, a0, sp0 + 368u);
    st32(sp0 + 936u, c.f[5]);
    st32(sp0 + 712u, 0u);
    st32(sp0 + 932u, c.f[4]);
    st32(sp0 + 928u, c.f[3]);
    st32(sp0 + 920u, c.f[2]);
    st32(sp0 + 916u, c.f[1]);
    c.budget -= 40;
    st32(sp0 + 912u, c.f[0]); CALL(fn::mat4_set_identity_00322CE0, 0x002AF840u);
    li(c, a0, sp0 + 368u);
    li(c, a1, sp0 + 912u);
    li(c, a2, sp0 + 928u);
    c.budget -= 5;
    li(c, a3, sp0 + 704u); CALL(fn::math_matrix_build_look_direction_basis_00145610, 0x002AF854u);
    c.budget -= 2;
    li(c, a0, sp0 + 720u); CALL(fn::mat4_set_identity_00322CE0, 0x002AF85Cu);
    li(c, v0, sp0 + 368u);
    li(c, a1, sp0 + 720u);
    ld128(align16(reg(c, v0)), c.r[a3]);
    li(c, a0, sp0 + 176u);
    ld128(align16(reg(c, v0) + 16u), c.r[a2]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a1)), c.r[a3]);
    st128(align16(reg(c, a1) + 16u), c.r[a2]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a1) + 32u), c.r[v1]);
    c.budget -= 12;
    st128(align16(reg(c, a1) + 48u), c.r[v0]); CALL(fn::mat4_copy_00137CA0, 0x002AF88Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 176u); CALL(fn::get_address_at_offset_48_00145530, 0x002AF894u);
    c.budget -= 2;
    c.r[a0].d[0] = c.r[v0].d[0]; CALL(fn::vec4_set_origin_00145500, 0x002AF89Cu);
    li(c, a0, sp0 + 848u);
    c.budget -= 3;
    li(c, a1, sp0 + 176u); CALL(fn::mat4_copy_00137CA0, 0x002AF8A8u);
    c.r[v0].d[0] = c.r[s0].d[0] & 65535ull;
    c.budget -= 3;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 112u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x002AF9A0u);
        li(c, a0, sp0 + 112u);
        c.budget -= 3;
        li(c, a1, reg(c, gp) - 30368u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x002AF9ACu);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 576u); CALL(fn::mat4_copy_00137CA0, 0x002AF9B8u);
        li(c, a0, sp0 + 304u);
        li(c, a1, sp0 + 848u);
        c.budget -= 4;
        li(c, a2, sp0 + 576u); CALL(fn::mat4_multiply_00322740, 0x002AF9C8u);
        c.budget -= 2;
        li(c, a0, sp0 + 640u); CALL(fn::mat4_set_identity_00322CE0, 0x002AF9D0u);
        li(c, v0, sp0 + 304u);
        li(c, a2, sp0 + 640u);
        ld128(align16(reg(c, v0)), c.r[a1]);
        ld128(align16(reg(c, v0) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 32u), c.r[v1]);
        st128(align16(reg(c, a2)), c.r[a1]);
        st128(align16(reg(c, a2) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 48u), c.r[v0]);
        st128(align16(reg(c, a2) + 32u), c.r[v1]);
        ld128(align16(sp0 + 640u), c.r[a1]);
        ld128(align16(sp0 + 656u), c.r[a0]);
        ld128(align16(sp0 + 672u), c.r[v1]);
        st128(align16(reg(c, a2) + 48u), c.r[v0]);
        ld128(align16(sp0 + 688u), c.r[v0]);
        st128(align16(sp0 + 848u), c.r[a1]);
        st128(align16(sp0 + 864u), c.r[a0]);
        st128(align16(sp0 + 880u), c.r[v1]);
        c.budget -= 19;
        st128(align16(sp0 + 896u), c.r[v0]);
        YIELD_AT(0x002AF8B4u);
    }
    c.budget -= 2;
    li(c, a0, sp0 + 784u); CALL(fn::mat4_set_identity_00322CE0, 0x002AF8BCu);
    c.f[3] = ld32(sp0 + 928u);
    li(c, a0, sp0 + 48u);
    c.f[2] = ld32(sp0 + 932u);
    c.f[1] = ld32(sp0 + 936u);
    c.f[0] = ld32(sp0 + 940u);
    c.f[3] = c.f[3] ^ fp::kSign;
    c.f[2] = c.f[2] ^ fp::kSign;
    c.f[1] = c.f[1] ^ fp::kSign;
    st32(sp0 + 432u, c.f[3]);
    st32(sp0 + 436u, c.f[2]);
    st32(sp0 + 440u, c.f[1]);
    c.budget -= 13;
    st32(sp0 + 444u, c.f[0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x002AF8F0u);
    li(c, a0, sp0 + 48u);
    c.budget -= 3;
    li(c, a1, sp0 + 432u); CALL(fn::set_vec4_48_return_object_00160E00, 0x002AF8FCu);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 448u); CALL(fn::mat4_copy_00137CA0, 0x002AF908u);
    li(c, a0, sp0 + 240u);
    li(c, a1, sp0 + 448u);
    c.budget -= 4;
    li(c, a2, sp0 + 848u); CALL(fn::mat4_multiply_00322740, 0x002AF918u);
    c.budget -= 2;
    li(c, a0, sp0 + 512u); CALL(fn::mat4_set_identity_00322CE0, 0x002AF920u);
    li(c, v0, sp0 + 240u);
    li(c, a3, sp0 + 512u);
    ld128(align16(reg(c, v0)), c.r[a2]);
    c.r[a0].d[0] = c.r[s1].d[0];
    ld128(align16(reg(c, v0) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a1]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a3) + 32u), c.r[v1]);
    ld128(align16(sp0 + 512u), c.r[a2]);
    ld128(align16(sp0 + 528u), c.r[a1]);
    ld128(align16(sp0 + 544u), c.r[v1]);
    st128(align16(reg(c, a3) + 48u), c.r[v0]);
    ld128(align16(sp0 + 560u), c.r[v0]);
    st128(align16(sp0 + 784u), c.r[a2]);
    st128(align16(sp0 + 800u), c.r[a1]);
    st128(align16(sp0 + 816u), c.r[v1]);
    c.budget -= 20;
    st128(align16(sp0 + 832u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x002AF970u);
    li(c, a0, sp0 + 784u);
    ld128(align16(reg(c, a0)), c.r[v1]);
    st128(align16(reg(c, s1)), c.r[v1]);
    ld128(align16(reg(c, a0) + 16u), c.r[v1]);
    st128(align16(reg(c, s1) + matriz_de_nodo::eje_y), c.r[v1]);
    ld128(align16(reg(c, a0) + 32u), c.r[v1]);
    st128(align16(reg(c, s1) + matriz_de_nodo::eje_z), c.r[v1]);
    ld128(align16(reg(c, a0) + 48u), c.r[v1]);
    c.budget -= 10;
    st128(align16(reg(c, s1) + matriz_de_nodo::traslacion), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(944);
}

// FUN_0032FE80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 13EE30, 14F060, 14F080, 1597F0, 15FF20, 323B10, 323F00, 32FD30, 3300E0, 3305C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_aim_fighter_cameras_and_update_cells_0032FE80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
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
    c.budget -= 13;
    st128(align16(sp0), c.r[s0]); CALL(fn::call_member_method20_0015FF20, 0x0032FEB4u);
    c.r[v1].d[0] = ld16(reg(c, s5) + grupo_escenario_2::cantidad_vistas);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        c.r[a0].d[0] = c.r[s5].d[0]; CALL(fn::stage_grid_enable_two_layers_per_cell_003305C0, 0x0032FED0u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        li(c, a1, sp0 + 228u);
        st32(sp0 + 236u, reg(c, v0));
        li(c, v1, sp0 + 232u);
        c.r[v0].sd[0] = sx(f32(-1.0f));
        st32(sp0 + 224u, 0u);
        c.f[3] = reg(c, v0);
        st32(reg(c, a1), 0u);
        st32(reg(c, v1), 0u);
        li(c, a0, sp0 + 224u);
        ld128(align16(reg(c, s5) + grupo_escenario_2::direccion_camara), c.r[v0]);
        st128(align16(sp0 + 224u), c.r[v0]);
        c.f[2] = ld32(sp0 + 224u);
        c.f[1] = ld32(reg(c, a1));
        c.f[0] = ld32(reg(c, v1));
        c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[3]);
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
        c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[3]);
        st32(sp0 + 224u, c.f[2]);
        st32(reg(c, a1), c.f[1]);
        c.budget -= 22;
        st32(reg(c, v1), c.f[0]); CALL(fn::vec3_normalize_00323F00, 0x0032FF28u);
        c.r[v1].d[0] = ld16(reg(c, s5) + grupo_escenario_2::cantidad_vistas);
        c.r[at].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
        c.budget -= 4;
        { const bool t = c.r[at].d[0] == 0ull; c.r[s4].d[0] = 0ull;
            if (t) {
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
                RETURN_FRAME(240);
            }
        }
        li(c, s3, sp0 + 212u);
        li(c, s2, sp0 + 216u);
        li(c, s8, sp0 + 220u);
        li(c, s6, sp0 + 180u);
        li(c, s7, sp0 + 184u);
        c.budget -= 5;
        { bool again;
        do {
            c.r[v1].d[0] = c.r[s4].d[0] & 65535ull;
            li(c, v1, reg(c, v1) << 2);
            li(c, s1, reg(c, s5) + reg(c, v1));
            li(c, v1, ld32(reg(c, s1) + 412u));
            c.budget -= 6;
            if (c.r[v1].d[0] != 0ull) {
                li(c, s0, ld32(reg(c, v1) + 880u));
                c.budget -= 3;
                if (c.r[s0].d[0] != 0ull) {
                    c.budget -= 2;
                    li(c, a0, ld32(reg(c, s0) + 256u)); CALL(fn::task_finish_state_after_2_frames_0013EE30, 0x0032FF78u);
                    li(c, v1, 1u);
                    c.budget -= 3;
                    if (c.r[v0].d[0] == c.r[v1].d[0]) {
                        li(c, a0, ld32(reg(c, s0) + 256u));
                        li(c, t9, ld32(reg(c, a0) + 16u));
                        li(c, t9, ld32(reg(c, t9) + 32u));
                        c.budget -= 5;
                        VCALL(0x0032FF98u);
                        c.budget -= 2;
                        if (c.r[v0].d[0] == 0ull) {
                            c.r[v0].sd[0] = sx(0x003E0000u);
                            li(c, a1, ld32(reg(c, v0) - 92u));
                            c.budget -= 4;
                            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::model_find_part_by_32_bytes_0014F080, 0x0032FFB0u);
                            c.r[a0].d[0] = c.r[s0].d[0];
                            c.budget -= 3;
                            c.r[a1].d[0] = c.r[v0].d[0] & 65535ull; CALL(fn::get_272_byte_element_at_868_0014F060, 0x0032FFBCu);
                            c.r[v1].sd[0] = sx(f32(1.0f));
                            st32(sp0 + 208u, 0u);
                            st32(reg(c, s8), reg(c, v1));
                            c.r[a0].d[0] = c.r[s5].d[0];
                            st32(reg(c, s3), 0u);
                            li(c, a1, sp0 + 208u);
                            st32(reg(c, s2), 0u);
                            c.r[a2].d[0] = c.r[s4].d[0];
                            ld128(align16(reg(c, v0) + 112u), c.r[v0]);
                            c.budget -= 11;
                            st128(align16(sp0 + 208u), c.r[v0]); CALL(fn::touch_neighbors_003300E0, 0x0032FFE8u);
                            c.r[v0].sd[0] = sx(0x461C0000u);
                            li(c, a0, sp0 + 160u);
                            c.r[v0].d[0] = c.r[v0].d[0] | 16384ull;  // = 10000.0f
                            c.f[12] = reg(c, v0);
                            c.budget -= 6;
                            li(c, a1, sp0 + 224u); CALL(fn::vec4_scale_00323B10, 0x00330000u);
                            c.r[v1].sd[0] = sx(f32(1.0f));
                            li(c, v0, sp0 + 188u);
                            st32(reg(c, v0), reg(c, v1));
                            c.f[3] = ld32(reg(c, s3));
                            li(c, v0, sp0 + 204u);
                            li(c, s0, ld32(reg(c, s1) + 404u));
                            st32(reg(c, v0), reg(c, v1));
                            c.budget -= 7;
                            c.f[1] = ld32(reg(c, s2));
                            ld128(align16(sp0 + 160u), c.r[v0]);
                            c.f[5] = ld32(sp0 + 208u);
                            st32(sp0 + 176u, 0u);
                            c.budget -= 4;
                            st32(reg(c, s6), 0u);
                            st32(reg(c, s7), 0u);
                            c.r[a0].d[0] = c.r[s0].d[0];
                            c.budget -= 3;
                            st128(align16(sp0 + 176u), c.r[v0]);
                            c.f[2] = ld32(reg(c, s6));
                            li(c, v0, sp0 + 196u);
                            c.f[4] = ld32(sp0 + 176u);
                            c.f[0] = ld32(reg(c, s7));
                            c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
                            c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
                            st32(reg(c, v0), c.f[2]);
                            c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                            li(c, v0, sp0 + 200u);
                            c.budget -= 10;
                            st32(sp0 + 192u, c.f[4]);
                            c.budget -= 3;
                            st32(reg(c, v0), c.f[0]); CALL(fn::stage_is_first_word_nonzero_0032FD30, 0x0033006Cu);
                            li(c, v1, ld32(reg(c, s0) + 8u));
                            ld128(align16(sp0 + 192u), c.r[v0]);
                            li(c, a0, reg(c, v1) + 784u);
                            st128(align16(reg(c, v1) + 800u), c.r[v0]);
                            ld128(align16(sp0 + 208u), c.r[v0]);
                            st128(align16(reg(c, v1) + 816u), c.r[v0]);
                            c.budget -= 8;
                            st32(reg(c, v1) + 832u, 0u); CALL(fn::camera_rig_look_at_001597F0, 0x0033008Cu);
                            c.budget -= 1;
                        }
                    }
                }
            }
            li(c, v1, reg(c, s4) + 1u);
            c.r[s4].d[0] = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = ld16(reg(c, s5) + grupo_escenario_2::cantidad_vistas);
            c.r[v1].d[0] = c.r[s4].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            c.budget -= 6;
            again = c.r[v1].d[0] != 0ull;
            if (again) { YIELD_AT(0x0032FF4Cu); }
        } while (again); }
        c.budget -= 2;
        YIELD_AT(0x0032FEC0u);
    }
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
    RETURN_FRAME(240);
}

// FUN_00330C20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 15E490, 32FB40, 32FD30, 32FD40. Evidencia: traduccion. Confianza: baja.
bool stage_render_targets_construct_set_fov_00330C20(Cpu &c, std::uint32_t depth) {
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
    c.r[s2].d[0] = c.r[a3].d[0];
    st128(align16(sp0), c.r[s0]);
    st16(reg(c, a0) + 402u, u16(reg(c, a1)));
    c.r[v1].d[0] = ld16(reg(c, a0) + 402u);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 15;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s1].d[0] = 0ull;
        if (t) {
            { bool again;
            do {
                c.budget -= 2;
                li(c, a0, 20u); CALL(fn::operator_new_00100590, 0x00330C88u);
                c.budget -= 2;
                { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];
                    if (!t) {
                        c.budget -= 2;
                        c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_four_zeros_vtable_16_0032FD40, 0x00330C98u);
                    }
                }
                c.r[v0].d[0] = c.r[s1].d[0] & 65535ull;
                li(c, v0, reg(c, v0) << 2);
                c.r[a1].d[0] = c.r[s3].d[0];
                li(c, v0, reg(c, s4) + reg(c, v0));
                c.r[a2].d[0] = c.r[s2].d[0];
                st32(reg(c, v0) + 404u, reg(c, s0));
                li(c, a3, 2048u);
                li(c, a0, ld32(reg(c, v0) + 404u));
                c.budget -= 10;
                li(c, s0, reg(c, v0) + 404u); CALL(fn::render_target_construct_with_texture_0032FB40, 0x00330CC0u);
                li(c, s0, ld32(reg(c, s0)));
                c.budget -= 3;
                c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::stage_is_first_word_nonzero_0032FD30, 0x00330CCCu);
                c.r[v0].sd[0] = sx(0x3ACD0000u);
                c.r[v0].d[0] = c.r[v0].d[0] | 58159ull;  // = 0.0015707965f
                c.f[12] = reg(c, v0);
                c.budget -= 5;
                li(c, a0, ld32(reg(c, s0) + 8u)); CALL(fn::camera_set_half_fov_0015E490, 0x00330CE0u);
                c.r[v1].d[0] = ld16(reg(c, s4) + 402u);
                li(c, a0, reg(c, s1) + 1u);
                c.r[s1].d[0] = c.r[a0].d[0] & 65535ull;
                c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 6;
                again = c.r[v1].d[0] != 0ull;
                if (again) { YIELD_AT(0x00330C80u); }
            } while (again); }
            c.budget -= 2;
            c.r[v1].sd[0] = sx(f32(1.0f));
            YIELD_AT(0x00330C60u);
        } else {
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.budget -= 1;
        }
    }
    st32(sp0 + 96u, 0u);
    st32(sp0 + 108u, reg(c, v1));
    st32(sp0 + 100u, 0u);
    st32(sp0 + 104u, 0u);
    ld128(align16(sp0 + 96u), c.r[v1]);
    st128(align16(reg(c, s4) + tarea_escenario::vector_camara), c.r[v1]);
    c.budget -= 8;
    st8(reg(c, s4) + 400u, u8(0u));
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(112);
}

// FUN_00334C60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 127558, 127840, 1474F0, 17C680, 181EF0, 322CE0, 334FD0, 340C50, 3414E0, 341790. Evidencia: traduccion. Confianza: baja.
bool stage_particle_parts_build_from_names_00334C60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, s5));
    c.r[a0].sd[0] = sx(0x00480000u);
    c.budget -= 17;
    li(c, a0, reg(c, a0) - 28120u); CALL(fn::libc_strlen_00127558, 0x00334CA4u);
    c.r[s4].d[0] = c.r[v0].d[0];
    c.r[s0].d[0] = 0ull;
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 28120u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x00334CDCu);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, s0, reg(c, s0) + 1u);
                    c.budget -= 1;
                }
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 112u);
                if (again) { YIELD_AT(0x00334CC0u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x3F610000u);
    st32(sp0 + 256u, reg(c, v0));
    li(c, a0, 704u);
    c.r[v0].sd[0] = sx(0x3F410000u);
    st32(sp0 + 260u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F7F0000u);
    st32(sp0 + 264u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F5F0000u);
    st32(sp0 + 268u, reg(c, v0));
    li(c, v0, 80u);
    st8(sp0 + 284u, u8(reg(c, v0)));
    li(c, v0, 112u);
    st8(sp0 + 285u, u8(reg(c, v0)));
    li(c, v0, 128u);
    st8(sp0 + 286u, u8(reg(c, v0)));
    c.budget -= 17;
    st8(sp0 + 287u, u8(reg(c, v0))); CALL(fn::operator_new_00100590, 0x00334D44u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0017C680, 0x00334E48u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a1, 128u);
            li(c, v1, reg(c, v1) - 9424u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual, reg(c, v1));
            li(c, v0, reg(c, v0) - 9388u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_movimiento, reg(c, v0));
            li(c, v1, reg(c, v1) - 9368u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 9328u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_instancia, reg(c, v1));
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_hijo, reg(c, v0));
            li(c, a0, reg(c, s1) + objeto_escena_con_hijo::color_rgba);
            st32(reg(c, s1) + 672u, 0u);
            c.r[a2].d[0] = c.r[a1].d[0];
            st32(reg(c, s1) + 676u, 0u);
            c.r[a3].d[0] = c.r[a1].d[0];
            c.r[t0].d[0] = c.r[a1].d[0];
            c.budget -= 21;
            st16(reg(c, s1) + 680u, u16(0u)); CALL(fn::stage_set_four_bytes_return_self_00334FD0, 0x00334E9Cu);
            st8(reg(c, s1) + 688u, u8(0u));
            c.budget -= 3;
            st8(reg(c, s1) + 689u, u8(0u));
            YIELD_AT(0x00334D4Cu);
        }
    }
    st32(reg(c, s6) + escenario_particulas_nombres::parte_primera, reg(c, s1));
    c.r[v0].sd[0] = sx(f32(20.0f));
    li(c, a0, ld32(reg(c, s6) + escenario_particulas_nombres::parte_primera));
    c.f[12] = reg(c, v0);
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 256u);
    li(c, a3, sp0 + 284u);
    li(c, t0, 64u);
    c.budget -= 10;
    li(c, t1, 128u); CALL(fn::particle_construct_random_frame_set_00341790, 0x00334D74u);
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[s3].d[0] = 0ull;
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s0].d[0] = 0ull;
            li(c, s7, sp0 + 244u);
            li(c, s8, sp0 + 248u);
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 28120u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, s1, reg(c, v0) + reg(c, s0));
                c.budget -= 7;
                li(c, a1, reg(c, s1) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x00334DB0u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    c.budget -= 2;
                    li(c, a0, sp0 + 176u); CALL(fn::mat4_set_identity_00322CE0, 0x00334EB0u);
                    ld128(align16(reg(c, s1)), c.r[v0]);
                    li(c, a0, sp0 + 176u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.r[a1].d[0] = c.r[s3].d[0];
                    st128(align16(reg(c, a0)), c.r[v0]);
                    ld128(align16(reg(c, s1) + 16u), c.r[v0]);
                    st128(align16(reg(c, a0) + 16u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 32u), c.r[v0]);
                    st128(align16(reg(c, a0) + 32u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
                    st128(align16(reg(c, a0) + 48u), c.r[v0]);
                    li(c, v0, sp0 + 252u);
                    st32(sp0 + 240u, 0u);
                    st32(reg(c, v0), reg(c, v1));
                    li(c, v0, sp0 + 224u);
                    st32(reg(c, s7), 0u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st32(reg(c, s8), 0u);
                    st128(align16(sp0 + 240u), c.r[v0]);
                    li(c, a0, ld32(reg(c, s6) + escenario_particulas_nombres::parte_primera));
                    c.budget -= 22;
                    li(c, a2, sp0 + 240u); CALL(fn::build_and_apply_003414E0, 0x00334F08u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, s3, reg(c, s3) + 1u);  if (t) { YIELD_AT(0x00334DB8u); goto L_00334DB8; } }
                }
L_00334DB8:;
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 112u);
                if (again) { YIELD_AT(0x00334D94u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, 256u); CALL(fn::operator_new_00100590, 0x00334DD8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            st32(reg(c, s0), 0u);
            li(c, a0, reg(c, s0) + 16u);
            c.budget -= 4;
            st32(reg(c, s0) + 4u, 0u); CALL(fn::mat4_set_identity_00322CE0, 0x00334F20u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 80u); CALL(fn::mat4_set_identity_00322CE0, 0x00334F28u);
            st32(reg(c, s0) + 144u, 0u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(reg(c, s0) + 148u, 0u);
            li(c, a0, reg(c, s0) + 176u);
            st32(reg(c, s0) + 152u, 0u);
            st32(reg(c, s0) + 156u, reg(c, v0));
            st32(reg(c, s0) + 160u, 0u);
            st32(reg(c, s0) + 164u, 0u);
            st32(reg(c, s0) + 168u, 0u);
            c.budget -= 11;
            st32(reg(c, s0) + 172u, reg(c, v0)); CALL(fn::mat4_set_identity_00322CE0, 0x00334F54u);
            c.budget -= 2;
            li(c, a0, 768u);
            YIELD_AT(0x00334DE4u);
        } else {
            li(c, a0, 768u);
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    st32(reg(c, s6) + escenario_particulas_nombres::parte_segunda, reg(c, s0)); CALL(fn::operator_new_00100590, 0x00334DECu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_00181EF0, 0x00334F64u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 9568u);
            li(c, v0, reg(c, v0) - 9532u);
            st32(reg(c, s0) + emisor_mallas_matrices::tabla_virtual, reg(c, v1));
            li(c, a0, reg(c, s0) + 752u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s0) + emisor_mallas_matrices::tabla_virtual_secundaria, reg(c, v0));
            li(c, v1, reg(c, v1) - 9512u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 9472u);
            st32(reg(c, s0) + emisor_mallas_matrices::tabla_virtual_tercera, reg(c, v1));
            c.budget -= 14;
            st32(reg(c, s0) + emisor_mallas_matrices::tabla_virtual_cuarta, reg(c, v0)); CALL(fn::init_zero_vector_with_unit_w_001474F0, 0x00334F9Cu);
            c.budget -= 2;
            c.r[v0].sd[0] = sx(0x3E4C0000u);
            YIELD_AT(0x00334DF8u);
        } else {
            c.r[v0].sd[0] = sx(0x3E4C0000u);
            c.budget -= 1;
        }
    }
    st32(reg(c, s6) + escenario_particulas_nombres::parte_tercera, reg(c, s0));
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.2f
    li(c, a1, sp0 + 160u);
    c.r[v0].sd[0] = sx(0x3DCC0000u);
    st32(sp0 + 160u, reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.1f
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 164u, reg(c, v0));
    st32(sp0 + 168u, reg(c, v0));
    st32(sp0 + 172u, reg(c, v1));
    c.r[v0].sd[0] = sx(0x3F280000u);
    li(c, a0, ld32(reg(c, s6) + escenario_particulas_nombres::parte_tercera));
    c.r[v0].d[0] = c.r[v0].d[0] | 62915ull;  // = 0.66f
    c.f[12] = reg(c, v0);
    c.budget -= 16;
    li(c, a2, 256u); CALL(fn::stage_project_point_set_render_params_00340C50, 0x00334E38u);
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
    RETURN_FRAME(288);
}

// FUN_0033FFA0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 1272F8, 137CA0, 137DB0, 13EF40, 160E00, 17F2E0, 2B7680, 3189D0, 322CE0, 327F40, 343100, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_sprites_and_curve_0033FFA0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    c.r[s0].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s0));
    c.budget -= 12;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x0033FFD0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0034005Cu);
            c.budget -= 2;
            li(c, a0, reg(c, s2) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x00340064u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            c.budget -= 2;
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s2) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s2) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s2) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s2) + 192u, 0u);
            st32(reg(c, s2) + 204u, 0u);
            st32(reg(c, s2) + 208u, 0u);
            c.budget -= 11;
            st32(reg(c, s2) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x00340098u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s2) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s2) + 280u, 0u);
            YIELD_AT(0x0033FFD8u);
        }
    }
    st32(reg(c, s1) + efecto_sprites_con_curva::grupo_sprites, reg(c, s2));
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 224u, reg(c, v1));
    st32(sp0 + 236u, reg(c, v0));
    st32(sp0 + 228u, reg(c, v1));
    st32(sp0 + 232u, reg(c, v1));
    li(c, a0, ld32(reg(c, s1) + efecto_sprites_con_curva::grupo_sprites));
    c.budget -= 10;
    li(c, a1, sp0 + 224u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x00340000u);
    c.r[v0].d[0] = ld16(reg(c, s0) + 352u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 96u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003400B8u);
        li(c, a1, ld32(reg(c, s0) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 96u); CALL(fn::set_vec4_48_return_object_00160E00, 0x003400C4u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 160u); CALL(fn::mat4_copy_00137CA0, 0x003400D0u);
        li(c, v1, ld32(reg(c, s1) + efecto_sprites_con_curva::grupo_sprites));
        ld128(align16(sp0 + 160u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 208u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x003400FCu);
        c.budget -= 2;
        YIELD_AT(0x0034000Cu);
    }
    c.budget -= 2;
    li(c, a0, 80u); CALL(fn::operator_new_00100590, 0x00340014u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x0034010Cu);
            st32(reg(c, s2) + 64u, 0u);
            st32(reg(c, s2) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s2) + 72u, 0u);
            YIELD_AT(0x0034001Cu);
        }
    }
    li(c, a0, 704u);
    c.budget -= 1;
    c.budget -= 2;
    st32(reg(c, s1) + efecto_sprites_con_curva::anclaje_modelo, reg(c, s2)); CALL(fn::operator_new_00100590, 0x00340028u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s2].d[0]; CALL(fn::construct_scene_object_with_draw_node_a_0017F2E0, 0x00340124u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8992u);
            li(c, v0, reg(c, v0) - 8956u);
            st32(reg(c, s2) + objeto_escena_con_hijo::tabla_virtual, reg(c, v1));
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s2) + objeto_escena_con_hijo::tabla_virtual_movimiento, reg(c, v0));
            li(c, v1, reg(c, v1) - 8936u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 8896u);
            st32(reg(c, s2) + objeto_escena_con_hijo::tabla_virtual_instancia, reg(c, v1));
            c.budget -= 13;
            st32(reg(c, s2) + objeto_escena_con_hijo::tabla_virtual_hijo, reg(c, v0));
            YIELD_AT(0x00340030u);
        } else {
        }
    }
    st32(reg(c, s1) + efecto_sprites_con_curva::curva, reg(c, s2));
    c.budget -= 1;
    c.budget -= 2;
    li(c, a0, ld32(reg(c, s1) + efecto_sprites_con_curva::curva)); CALL(fn::setup_curve_00343100, 0x0034003Cu);
    c.r[v1].d[0] = ld16(reg(c, s0) + 320u);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s4].d[0] = 0ull;
        if (t) {
            c.r[s2].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s0) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 26600u);
                li(c, s3, reg(c, v0) + reg(c, s2));
                c.budget -= 6;
                li(c, a1, reg(c, s3) + 64u); CALL(fn::string_compare_null_terminated_001272F8, 0x00340174u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, v1, ld32(reg(c, s1) + efecto_sprites_con_curva::curva));
                    ld128(align16(reg(c, s3)), c.r[v0]);
                    li(c, a0, reg(c, v1) + 176u);
                    st128(align16(reg(c, v1) + 176u), c.r[v0]);
                    ld128(align16(reg(c, s3) + 16u), c.r[v0]);
                    st128(align16(reg(c, v1) + 192u), c.r[v0]);
                    ld128(align16(reg(c, s3) + 32u), c.r[v0]);
                    st128(align16(reg(c, v1) + 208u), c.r[v0]);
                    ld128(align16(reg(c, s3) + 48u), c.r[v0]);
                    c.budget -= 11;
                    st128(align16(reg(c, v1) + 224u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x003401C8u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull;  if (t) { YIELD_AT(0x00340180u); goto L_00340180; } }
                }
                c.budget -= 1;
L_00340180:;
                c.r[v1].d[0] = ld16(reg(c, s0) + 320u);
                li(c, s4, reg(c, s4) + 1u);
                c.r[v1].d[0] = c.r[s4].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 112u);
                if (again) { YIELD_AT(0x0034015Cu); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x0034004Cu);
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(240);
}

// FUN_00340430: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_eleven_sprites_a_00340430(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x0034045Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x003404A8u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x003404B0u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x003404E4u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x00340464u);
        }
    }
    st32(reg(c, s2) + efecto_once_sprites_a::grupo_sprites, reg(c, s0));
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 208u, reg(c, v1));
    st32(sp0 + 220u, reg(c, v0));
    st32(sp0 + 212u, reg(c, v1));
    st32(sp0 + 216u, reg(c, v1));
    li(c, a0, ld32(reg(c, s2) + efecto_once_sprites_a::grupo_sprites));
    c.budget -= 10;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x0034048Cu);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00340504u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00340510u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x0034051Cu);
        li(c, v1, ld32(reg(c, s2) + efecto_once_sprites_a::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00340548u);
        c.budget -= 2;
        YIELD_AT(0x00340498u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_00340570: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 14E190, 1AF5B0, 1E6140, 323B10, 323F00; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_particles_update_random_near_camera_00340570(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 416u); sp0 = reg(c, sp);
    st64(sp0 + 192u, c.r[ra].d[0]);
    st32(sp0 + 236u, c.f[12]);
    st128(align16(sp0 + 176u), c.r[s8]);
    st128(align16(sp0 + 160u), c.r[s7]);
    st128(align16(sp0 + 144u), c.r[s6]);
    st128(align16(sp0 + 128u), c.r[s5]);
    st128(align16(sp0 + 112u), c.r[s4]);
    st128(align16(sp0 + 96u), c.r[s3]);
    st128(align16(sp0 + 80u), c.r[s2]);
    st128(align16(sp0 + 64u), c.r[s1]);
    st128(align16(sp0 + 48u), c.r[s0]);
    st32(sp0 + 44u, c.f[31]);
    st32(sp0 + 40u, c.f[30]);
    st32(sp0 + 36u, c.f[29]);
    st32(sp0 + 32u, c.f[28]);
    st32(sp0 + 28u, c.f[27]);
    st32(sp0 + 24u, c.f[26]);
    st32(sp0 + 20u, c.f[25]);
    st32(sp0 + 16u, c.f[24]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.r[v0].d[0] = ld8(reg(c, a0) + particulas_cerca_camara::emision_activa);
    c.budget -= 27;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[a0].d[0];  if (t) { goto L_00340604; } }
L_003405DC:;
    c.r[v1].d[0] = ld8(reg(c, s2) + particulas_cerca_camara::emision_activa);
    c.budget -= 1;
L_003405E0:;
    c.r[s4].d[0] = 0ull;
    c.r[v0].d[0] = ld16(reg(c, s2) + particulas_cerca_camara::cantidad_entradas);
    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 7;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s5].d[0] = c.r[v1].d[0] & 255ull;  if (t) { goto L_00340AD8; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v0].d[0] = c.r[s5].d[0];  if (t) { goto L_00340BA4; } }
L_00340604:;
    c.f[1] = ld32(reg(c, s2) + 688u);
    c.f[0] = c.f[12];
    c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, s2) + 688u, c.f[0]);
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_camara));
    c.budget -= 7;
    if (c.r[v0].d[0] == 0ull) {
        c.budget -= 2;
        CALL(fn::get_game_001363C0, 0x00340A90u);
        c.budget -= 2;
        CALL(fn::call_0014e190_001363c0_0014E190, 0x00340A98u);
        c.budget -= 2;
        ld128(align16(reg(c, v0) + camara::controlador + controlador_camara::ojo), c.r[v0]);
        YIELD_AT(0x00340624u);
    } else {
        ld128(align16(reg(c, v0) + camara::controlador + controlador_camara::ojo), c.r[v0]);
        c.budget -= 1;
    }
    li(c, s1, sp0 + 404u);
    st128(align16(sp0 + 400u), c.r[v0]);
    li(c, v0, ld32(reg(c, gp) - gp_::puntero_camara));
    c.budget -= 5;
    { const bool t = c.r[v0].d[0] == 0ull; li(c, s0, sp0 + 408u);
        if (t) {
            c.budget -= 2;
            CALL(fn::get_game_001363C0, 0x00340AA8u);
            c.budget -= 2;
            CALL(fn::call_0014e190_001363c0_0014E190, 0x00340AB0u);
            c.budget -= 2;
            ld128(align16(reg(c, v0) + camara::controlador + controlador_camara::objetivo), c.r[v0]);
            YIELD_AT(0x0034063Cu);
        } else {
            ld128(align16(reg(c, v0) + camara::controlador + controlador_camara::objetivo), c.r[v0]);
            c.budget -= 1;
        }
    }
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 304u, 0u);
    c.f[4] = ld32(sp0 + 400u);
    st32(sp0 + 308u, 0u);
    c.f[2] = ld32(sp0 + 404u);
    st32(sp0 + 312u, 0u);
    c.f[0] = ld32(sp0 + 408u);
    st32(sp0 + 316u, reg(c, v1));
    li(c, a0, sp0 + 240u);
    st32(sp0 + 332u, reg(c, v1));
    st128(align16(sp0 + 304u), c.r[v0]);
    c.f[5] = ld32(sp0 + 304u);
    st32(sp0 + 252u, reg(c, v1));
    c.f[3] = ld32(sp0 + 308u);
    st32(sp0 + 240u, 0u);
    c.f[1] = ld32(sp0 + 312u);
    st32(sp0 + 244u, 0u);
    st32(sp0 + 248u, 0u);
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 320u, c.f[4]);
    st32(sp0 + 324u, c.f[2]);
    st32(sp0 + 328u, c.f[0]);
    ld128(align16(sp0 + 320u), c.r[v0]);
    c.budget -= 27;
    st128(align16(sp0 + 240u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x003406A8u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 336u, 0u);
    st32(sp0 + 348u, reg(c, v0));
    li(c, a0, sp0 + 352u);
    c.r[v0].sd[0] = sx(f32(50.0f));
    st32(sp0 + 340u, 0u);
    c.f[12] = reg(c, v0);
    st32(sp0 + 344u, 0u);
    li(c, a1, sp0 + 336u);
    ld128(align16(sp0 + 240u), c.r[v0]);
    c.budget -= 12;
    st128(align16(sp0 + 336u), c.r[v0]); CALL(fn::vec4_scale_00323B10, 0x003406D8u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 384u, 0u);
    st32(sp0 + 396u, reg(c, v0));
    c.f[1] = ld32(reg(c, s2) + 688u);
    c.f[0] = ld32(reg(c, s2) + 692u);
    ld128(align16(sp0 + 352u), c.r[v0]);
    st32(sp0 + 388u, 0u);
    c.f[3] = ld32(reg(c, s1));
    st32(sp0 + 392u, 0u);
    c.f[2] = ld32(reg(c, s0));
    c.f[5] = ld32(sp0 + 400u);
    st128(align16(sp0 + 384u), c.r[v0]);
    fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
    c.f[4] = ld32(sp0 + 384u);
    c.f[1] = ld32(sp0 + 388u);
    c.f[0] = ld32(sp0 + 392u);
    c.f[4] = fp::ee::add(c.fcr31, c.f[5], c.f[4]);
    c.f[1] = fp::ee::add(c.fcr31, c.f[3], c.f[1]);
    c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
    st32(sp0 + 400u, c.f[4]);
    st32(reg(c, s1), c.f[1]);
    c.budget -= 23;
    { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0), c.f[0]);  if (t) { YIELD_AT(0x003405DCu); goto L_003405DC; } }
    li(c, s5, sp0 + 372u);
    li(c, s4, sp0 + 376u);
    li(c, s3, sp0 + 380u);
    li(c, s6, sp0 + 292u);
    li(c, s7, sp0 + 296u);
    li(c, s8, sp0 + 300u);
    c.budget -= 6;
    { bool again;
    do {
        c.f[25] = ld32(reg(c, s2) + 728u);
        c.budget -= 3;
        c.f[31] = c.f[25] ^ fp::kSign; CALL(fn::random_next_mt19937_001AF5B0, 0x00340758u);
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
        c.f[24] = ld32(reg(c, s2) + 724u);
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 232u, c.f[0]);
        c.budget -= 8;
        c.f[30] = c.f[24] ^ fp::kSign; CALL(fn::random_next_mt19937_001AF5B0, 0x003407A8u);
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
        c.f[23] = ld32(reg(c, s2) + 720u);
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 228u, c.f[0]);
        c.budget -= 8;
        c.f[29] = c.f[23] ^ fp::kSign; CALL(fn::random_next_mt19937_001AF5B0, 0x003407F8u);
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
        c.f[22] = ld32(reg(c, s2) + 744u);
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 224u, c.f[0]);
        c.budget -= 8;
        c.f[28] = c.f[22] ^ fp::kSign; CALL(fn::random_next_mt19937_001AF5B0, 0x00340848u);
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
        c.f[21] = ld32(reg(c, s2) + 740u);
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 220u, c.f[0]);
        c.budget -= 8;
        c.f[27] = c.f[21] ^ fp::kSign; CALL(fn::random_next_mt19937_001AF5B0, 0x00340898u);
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
        c.f[20] = ld32(reg(c, s2) + 736u);
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 216u, c.f[0]);
        c.budget -= 8;
        c.f[26] = c.f[20] ^ fp::kSign; CALL(fn::random_next_mt19937_001AF5B0, 0x003408E8u);
        c.budget -= 2;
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
        c.r[v1].sd[0] = sx(0x4F800000u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[1] = reg(c, v1);
        st32(reg(c, s3), reg(c, v0));
        c.f[8] = 0u;
        st32(reg(c, s8), reg(c, v0));
        c.f[9] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[26]);
        c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[26]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[9]);
        st32(sp0 + 368u, c.f[0]);
        c.f[0] = ld32(sp0 + 216u);
        c.f[7] = fp::ee::sub(c.fcr31, c.f[21], c.f[27]);
        c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[27]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[7], c.f[0]);
        st32(reg(c, s5), c.f[0]);
        c.f[0] = ld32(sp0 + 220u);
        c.f[6] = fp::ee::sub(c.fcr31, c.f[22], c.f[28]);
        c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[28]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[6], c.f[0]);
        st32(reg(c, s4), c.f[0]);
        c.f[0] = ld32(sp0 + 224u);
        c.f[4] = ld32(sp0 + 400u);
        c.f[5] = fp::ee::sub(c.fcr31, c.f[23], c.f[29]);
        c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[29]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[5], c.f[0]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[4], c.f[0]);
        st32(sp0 + 288u, c.f[0]);
        c.f[0] = ld32(sp0 + 228u);
        c.f[2] = ld32(reg(c, s1));
        c.f[3] = fp::ee::sub(c.fcr31, c.f[24], c.f[30]);
        c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[30]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
        c.f[0] = ld32(sp0 + 232u);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[25], c.f[31]);
        c.facc = fp::ee::add(c.fcr31, c.f[8], c.f[31]);
        c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[0]);
        c.f[0] = ld32(reg(c, s0));
        st32(reg(c, s6), c.f[2]);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
        st32(reg(c, s7), c.f[0]);
        c.f[21] = ld32(reg(c, s2) + 704u);
        c.budget -= 45;
        c.f[20] = ld32(reg(c, s2) + 708u); CALL(fn::random_next_mt19937_001AF5B0, 0x003409CCu);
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
        c.r[a0].d[0] = ld16(reg(c, s2) + particulas_cerca_camara::indice_entrada);
        c.f[2] = reg(c, v1);
        li(c, v0, ld32(reg(c, s2) + particulas_cerca_camara::entradas));
        c.f[0] = 0u;
        li(c, a1, sp0 + 288u);
        c.f[2] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
        li(c, a2, sp0 + 368u);
        li(c, v1, reg(c, a0) << 2);
        li(c, v1, reg(c, v1) + reg(c, a0));
        li(c, v1, reg(c, v1) << 4);
        li(c, a0, reg(c, v0) + reg(c, v1));
        c.f[1] = fp::ee::sub(c.fcr31, c.f[20], c.f[21]);
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[21]);
        c.budget -= 16;
        c.f[12] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]); CALL(fn::init_particle_position_velocity_lifetime_001E6140, 0x00340A3Cu);
        c.r[v0].d[0] = ld16(reg(c, s2) + particulas_cerca_camara::indice_entrada);
        li(c, v0, reg(c, v0) + 1u);
        st16(reg(c, s2) + particulas_cerca_camara::indice_entrada, u16(reg(c, v0)));
        c.r[v1].d[0] = ld16(reg(c, s2) + particulas_cerca_camara::indice_entrada);
        c.r[v0].d[0] = ld16(reg(c, s2) + particulas_cerca_camara::cantidad_entradas);
        c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 8;
        if (c.r[at].d[0] == 0ull) {
            st16(reg(c, s2) + particulas_cerca_camara::indice_entrada, u16(0u));
            c.r[v0].d[0] = ld8(reg(c, s2) + 696u);
            c.budget -= 4;
            { const bool t = c.r[v0].d[0] == 0ull;  if (t) { YIELD_AT(0x00340A60u); goto L_00340A60; } }
            st8(reg(c, s2) + particulas_cerca_camara::emision_activa, u8(0u));
            c.budget -= 3;
            { const bool t = 0ull == 0ull; st32(reg(c, s2) + 688u, 0u);  if (t) { YIELD_AT(0x00340A60u); goto L_00340A60; } }
        }
        c.budget -= 1;
L_00340A60:;
        c.f[1] = ld32(reg(c, s2) + 692u);
        c.f[0] = ld32(reg(c, s2) + 688u);
        c.f[1] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        st32(reg(c, s2) + 688u, c.f[1]);
        c.f[0] = ld32(reg(c, s2) + 692u);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 8;
        again = !(c.fcr31 & kFpuCondition);
        if (again) { YIELD_AT(0x0034074Cu); }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[v1].d[0] = ld8(reg(c, s2) + particulas_cerca_camara::emision_activa);  if (t) { YIELD_AT(0x003405E0u); goto L_003405E0; } }
L_00340AD8:;
    c.r[s3].d[0] = 0ull;
    li(c, s1, sp0 + 276u);
    li(c, s0, sp0 + 280u);
    li(c, s6, sp0 + 284u);
    c.budget -= 4;
    { bool again;
    do {
        c.f[12] = ld32(sp0 + 236u);
        li(c, a0, sp0 + 256u);
        c.budget -= 4;
        li(c, a1, reg(c, s2) + particulas_cerca_camara::velocidad_deriva); CALL(fn::vec4_scale_00323B10, 0x00340AF8u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        ld128(align16(sp0 + 256u), c.r[v1]);
        st32(reg(c, s6), reg(c, v0));
        c.f[12] = ld32(sp0 + 236u);
        li(c, v0, ld32(reg(c, s2) + particulas_cerca_camara::entradas));
        st32(sp0 + 272u, 0u);
        st32(reg(c, s1), 0u);
        st32(reg(c, s0), 0u);
        st128(align16(sp0 + 272u), c.r[v1]);
        c.f[2] = ld32(sp0 + 272u);
        li(c, v0, reg(c, v0) + reg(c, s3));
        c.f[3] = ld32(reg(c, v0));
        c.f[1] = ld32(reg(c, s1));
        c.f[0] = ld32(reg(c, s0));
        c.f[2] = fp::ee::add(c.fcr31, c.f[3], c.f[2]);
        st32(reg(c, v0), c.f[2]);
        c.f[2] = ld32(reg(c, v0) + 4u);
        c.f[1] = fp::ee::add(c.fcr31, c.f[2], c.f[1]);
        st32(reg(c, v0) + 4u, c.f[1]);
        c.f[1] = ld32(reg(c, v0) + 8u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        st32(reg(c, v0) + 8u, c.f[0]);
        li(c, v0, ld32(reg(c, s2) + particulas_cerca_camara::entradas));
        li(c, a1, ld32(reg(c, s2) + particulas_cerca_camara::recurso_particula));
        li(c, a0, reg(c, v0) + reg(c, s3));
        li(c, t9, ld32(reg(c, a0) + 64u));
        li(c, t9, ld32(reg(c, t9) + 8u));
        c.budget -= 29;
        c.r[a2].d[0] = c.r[s4].d[0]; VCALL(0x00340B6Cu);
        li(c, v0, ld32(reg(c, s2) + particulas_cerca_camara::entradas));
        li(c, v0, reg(c, v0) + reg(c, s3));
        c.r[v0].d[0] = ld8(reg(c, v0) + 60u);
        c.budget -= 5;
        if (c.r[v0].d[0] != 0ull) {
            c.r[s5].d[0] = 0ull;
            c.budget -= 2;
        }
        c.r[v0].d[0] = ld16(reg(c, s2) + particulas_cerca_camara::cantidad_entradas);
        li(c, s4, reg(c, s4) + 1u);
        c.r[v0].d[0] = c.r[s4].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s3, reg(c, s3) + 80u);
        if (again) { YIELD_AT(0x00340AE8u); }
    } while (again); }
    c.budget -= 2;
    YIELD_AT(0x003405FCu);
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s5].d[0];
L_00340BA4:;
    c.r[ra].d[0] = ld64(sp0 + 192u);
    c.f[31] = ld32(sp0 + 44u);
    ld128(align16(sp0 + 176u), c.r[s8]);
    c.f[30] = ld32(sp0 + 40u);
    ld128(align16(sp0 + 160u), c.r[s7]);
    c.f[29] = ld32(sp0 + 36u);
    ld128(align16(sp0 + 144u), c.r[s6]);
    c.f[28] = ld32(sp0 + 32u);
    ld128(align16(sp0 + 128u), c.r[s5]);
    c.f[27] = ld32(sp0 + 28u);
    ld128(align16(sp0 + 112u), c.r[s4]);
    c.f[26] = ld32(sp0 + 24u);
    ld128(align16(sp0 + 96u), c.r[s3]);
    c.f[25] = ld32(sp0 + 20u);
    ld128(align16(sp0 + 80u), c.r[s2]);
    c.f[24] = ld32(sp0 + 16u);
    ld128(align16(sp0 + 64u), c.r[s1]);
    c.f[23] = ld32(sp0 + 12u);
    ld128(align16(sp0 + 48u), c.r[s0]);
    c.f[22] = ld32(sp0 + 8u);
    c.f[21] = ld32(sp0 + 4u);
    c.f[20] = ld32(sp0);
    c.budget -= 24;
    RETURN_FRAME(416);
}

// FUN_00340C50: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1E5470, 21BBB0, 21BC90. Evidencia: traduccion. Confianza: baja.
bool stage_project_point_set_render_params_00340C50(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[0] = reg(c, a2);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.f[15] = c.f[12];
    st128(align16(sp0), c.r[s0]);
    c.f[0] = fp::cvt_s_w(c.f[0]);
    st32(sp0 + 60u, reg(c, v0));
    c.r[v1].sd[0] = sx(f32(50.0f));
    st32(sp0 + 76u, reg(c, v0));
    c.r[s0].d[0] = c.r[a1].d[0];
    c.r[v0].sd[0] = sx(f32(256.0f));
    c.r[a1].d[0] = c.r[a2].d[0];
    st32(sp0 + 64u, reg(c, v1));
    c.r[s1].d[0] = c.r[a0].d[0];
    st32(sp0 + 68u, reg(c, v1));
    li(c, a2, 4u);
    c.f[1] = reg(c, v0);
    st32(sp0 + 72u, reg(c, v1));
    c.r[v1].sd[0] = sx(f32(160.0f));
    st32(sp0 + 48u, 0u);
    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    c.r[v0].sd[0] = sx(f32(200.0f));
    st32(sp0 + 52u, 0u);
    c.r[a3].d[0] = 0ull;
    st32(sp0 + 56u, 0u);
    li(c, t0, sp0 + 64u);
    li(c, t1, sp0 + 48u);
    c.f[16] = 0u;
    c.f[13] = reg(c, v1);
    c.f[14] = reg(c, v0);
    c.budget -= 35;
    CALL(fn::particle_emitter_setup_80b_element_array_001E5470, 0x00340CDCu);
    c.budget -= 2;
    li(c, a0, reg(c, s1) + 128u); CALL(fn::setup_render_params_then_call_method12_0021BBB0, 0x00340CE4u);
    c.budget -= 2;
    li(c, a0, reg(c, s1) + 32u); CALL(fn::construct_default_alpha_blend_state_0021BC90, 0x00340CECu);
    ld128(align16(reg(c, s0)), c.r[v1]);
    st128(align16(reg(c, s1) + 752u), c.r[v1]);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(80);
}

// FUN_00340E80: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 144E40, 1450F0, 1AF5B0, 3189D0, 322740, 322CE0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_node_randomize_and_orient_matrix_00340E80(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 672u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    li(c, v1, ld32(reg(c, a0)));
    c.budget -= 7;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s0].d[0] = c.r[a0].d[0];
        if (!t) {
            c.f[0] = ld32(reg(c, s0) + 4u);
            c.r[v0].sd[0] = sx(f32(600.0f));
            c.f[1] = reg(c, v0);
            c.f[2] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
            fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[1]));
            c.budget -= 8;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s0) + 4u, c.f[2]);
                if (t) {
                    c.f[20] = 0u;
                    c.budget -= 3;
                    YIELD_AT(0x00340FFCu);
                } else {
                    c.r[v0].sd[0] = sx(f32(720.0f));
                    c.f[0] = reg(c, v0);
                    fpu_compare(c, fp::key(c.f[2]) < fp::key(c.f[0]));
                    c.budget -= 6;
                    { const bool t = !(c.fcr31 & kFpuCondition);  if (t) { goto L_00341098; } }
                    c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[1]);
                    c.r[v0].sd[0] = sx(f32(120.0f));
                    li(c, a0, sp0 + 384u);
                    li(c, a1, reg(c, s0) + 144u);
                    li(c, a2, reg(c, s0) + 160u);
                    c.f[0] = reg(c, v0);
                    c.f[12] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                    c.budget -= 12;
                    CALL(fn::quaternion_slerp_00144E40, 0x00340F04u);
                    li(c, a0, sp0 + 400u);
                    c.budget -= 3;
                    li(c, a1, sp0 + 384u); CALL(fn::mat4_from_quaternion_001450F0, 0x00340F10u);
                    li(c, a0, sp0 + 176u);
                    li(c, a1, reg(c, s0) + nodo_escenario_aleatorio::matriz_local);
                    c.budget -= 4;
                    li(c, a2, sp0 + 400u); CALL(fn::mat4_multiply_00322740, 0x00340F20u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 464u); CALL(fn::mat4_set_identity_00322CE0, 0x00340F28u);
                    li(c, v0, sp0 + 176u);
                    li(c, a1, sp0 + 464u);
                    ld128(align16(reg(c, v0)), c.r[t0]);
                    li(c, a0, sp0 + 112u);
                    ld128(align16(reg(c, v0) + 16u), c.r[a3]);
                    li(c, a2, reg(c, s0) + 176u);
                    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
                    st128(align16(reg(c, a1)), c.r[t0]);
                    st128(align16(reg(c, a1) + 16u), c.r[a3]);
                    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
                    st128(align16(reg(c, a1) + 32u), c.r[v1]);
                    c.budget -= 13;
                    st128(align16(reg(c, a1) + 48u), c.r[v0]); CALL(fn::mat4_multiply_00322740, 0x00340F5Cu);
                    c.budget -= 2;
                    li(c, a0, sp0 + 528u); CALL(fn::mat4_set_identity_00322CE0, 0x00340F64u);
                    li(c, v0, sp0 + 112u);
                    li(c, a1, sp0 + 528u);
                    ld128(align16(reg(c, v0)), c.r[t0]);
                    li(c, a0, sp0 + 240u);
                    ld128(align16(reg(c, v0) + 16u), c.r[a3]);
                    li(c, a2, reg(c, s0) + 80u);
                    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
                    st128(align16(reg(c, a1)), c.r[t0]);
                    st128(align16(reg(c, a1) + 16u), c.r[a3]);
                    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
                    st128(align16(reg(c, a1) + 32u), c.r[v1]);
                    c.budget -= 13;
                    st128(align16(reg(c, a1) + 48u), c.r[v0]); CALL(fn::mat4_multiply_00322740, 0x00340F98u);
                    c.budget -= 2;
                    li(c, a0, sp0 + 592u); CALL(fn::mat4_set_identity_00322CE0, 0x00340FA0u);
                    li(c, v0, sp0 + 240u);
                    li(c, a2, sp0 + 592u);
                    ld128(align16(reg(c, v0)), c.r[a1]);
                    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
                    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
                    st128(align16(reg(c, a2)), c.r[a1]);
                    st128(align16(reg(c, a2) + 16u), c.r[a0]);
                    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
                    st128(align16(reg(c, a2) + 32u), c.r[v1]);
                    st128(align16(reg(c, a2) + 48u), c.r[v0]);
                    li(c, v1, ld32(reg(c, s0)));
                    ld128(align16(sp0 + 592u), c.r[v0]);
                    li(c, a0, reg(c, v1) + 288u);
                    st128(align16(reg(c, v1) + 288u), c.r[v0]);
                    ld128(align16(sp0 + 608u), c.r[v0]);
                    st128(align16(reg(c, v1) + 304u), c.r[v0]);
                    ld128(align16(sp0 + 624u), c.r[v0]);
                    st128(align16(reg(c, v1) + 320u), c.r[v0]);
                    ld128(align16(sp0 + 640u), c.r[v0]);
                    c.budget -= 21;
                    st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00340FF4u);
                    c.r[v0].sd[0] = sx(f32(1.0f));
                    c.f[20] = reg(c, v0);
                    c.budget -= 2;
                }
            }
L_00340FFC:;
            c.budget -= 2;
            CALL(fn::random_next_mt19937_001AF5B0, 0x00341004u);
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
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[0] = reg(c, v0);
            st32(sp0 + 304u, reg(c, v1));
            st32(sp0 + 308u, reg(c, v1));
            c.f[2] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.r[v0].sd[0] = sx(f32(0.5f));
            st32(sp0 + 312u, reg(c, v1));
            c.f[1] = reg(c, v0);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[20], c.f[0]);
            st32(sp0 + 316u, c.f[0]);
            li(c, a0, ld32(reg(c, s0)));
            li(c, t9, ld32(reg(c, a0) + 276u));
            li(c, t9, ld32(reg(c, t9) + 64u));
            c.budget -= 20;
            li(c, a1, sp0 + 304u); VCALL(0x00341084u);
            c.budget -= 2;
            c.r[ra].d[0] = ld64(sp0 + 32u);
            c.f[20] = ld32(sp0);
            ld128(align16(sp0 + 16u), c.r[s0]);
            c.budget -= 4;
            RETURN_FRAME(672);
L_00341098:;
            c.f[20] = 0u;
            c.budget -= 3;
            CALL(fn::random_next_mt19937_001AF5B0, 0x003410A4u);
            c.budget -= 2;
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
            c.r[v1].sd[0] = sx(0x4F800000u);
            c.r[v0].sd[0] = sx(f32(300.0f));
            c.f[0] = reg(c, v1);
            c.f[1] = reg(c, v0);
            c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]);
            c.budget -= 12;
            st32(reg(c, s0) + 4u, c.f[0]); CALL(fn::random_next_mt19937_001AF5B0, 0x00341104u);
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
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[0] = reg(c, v0);
            li(c, a0, sp0 + 48u);
            c.f[2] = reg(c, v1);
            c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.r[v0].sd[0] = sx(f32(-0.5f));
            c.f[1] = reg(c, v0);
            c.f[0] = 0u;
            c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
            c.budget -= 14;
            st32(sp0 + 668u, c.f[0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x0034116Cu);
            li(c, a0, sp0 + 48u);
            c.budget -= 3;
            li(c, a1, sp0 + 668u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x00341178u);
            c.r[a1].d[0] = c.r[v0].d[0];
            c.budget -= 3;
            li(c, a0, sp0 + 320u); CALL(fn::mat4_copy_00137CA0, 0x00341184u);
            ld128(align16(sp0 + 320u), c.r[v0]);
            st128(align16(reg(c, s0) + 176u), c.r[v0]);
            ld128(align16(sp0 + 336u), c.r[v0]);
            st128(align16(reg(c, s0) + nodo_escenario_aleatorio::matriz_giro_fila_1), c.r[v0]);
            ld128(align16(sp0 + 352u), c.r[v0]);
            st128(align16(reg(c, s0) + nodo_escenario_aleatorio::matriz_giro_fila_1 + 16u), c.r[v0]);
            ld128(align16(sp0 + 368u), c.r[v0]);
            c.budget -= 9;
            { const bool t = 0ull == 0ull; st128(align16(reg(c, s0) + nodo_escenario_aleatorio::matriz_giro_fila_1 + 32u), c.r[v0]);  if (t) { YIELD_AT(0x00340FFCu); goto L_00340FFC; } }
        }
    }
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.budget -= 1;
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(672);
}

// FUN_003411C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1063A0, 137BF0, 137CA0, 137D00, 137DB0, 144DA0, 145610, 145AE0, 19EEF0, 3225F0, 322CE0, 323E30, 323F00; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_node_build_matrix_facing_direction_003411C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 752u); sp0 = reg(c, sp);
    ld128(align16(reg(c, a2) + 48u), c.r[v0]);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a3].d[0];
    st32(sp0 + 76u, c.f[12]);
    c.r[s0].d[0] = c.r[t0].d[0];
    st32(reg(c, a0), reg(c, a1));
    st32(reg(c, a0) + 4u, 0u);
    li(c, a0, reg(c, s2) + nodo_escenario_direccional::matriz_local);
    c.budget -= 15;
    st128(align16(sp0 + 720u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x003411FCu);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(f32(-1.0f));
    st32(sp0 + 656u, 0u);
    c.f[1] = ld32(sp0 + 720u);
    st32(sp0 + 660u, reg(c, v0));
    c.f[0] = ld32(sp0 + 728u);
    st32(sp0 + 664u, 0u);
    li(c, a0, reg(c, s2) + nodo_escenario_direccional::matriz_local);
    st32(sp0 + 668u, reg(c, v1));
    li(c, a1, sp0 + 336u);
    ld128(align16(reg(c, s2) + nodo_escenario_direccional::matriz_local + 48u), c.r[v0]);
    li(c, a2, sp0 + 320u);
    st32(sp0 + 352u, 0u);
    li(c, a3, sp0 + 656u);
    st32(sp0 + 356u, 0u);
    st32(sp0 + 360u, 0u);
    st32(sp0 + 364u, reg(c, v1));
    st128(align16(sp0 + 352u), c.r[v0]);
    st32(sp0 + 320u, c.f[1]);
    st32(sp0 + 328u, c.f[0]);
    st32(sp0 + 332u, reg(c, v1));
    c.f[1] = ld32(sp0 + 352u);
    st32(sp0 + 348u, reg(c, v1));
    c.f[0] = ld32(sp0 + 360u);
    st32(sp0 + 324u, 0u);
    st32(sp0 + 340u, 0u);
    st32(sp0 + 336u, c.f[1]);
    c.budget -= 29;
    st32(sp0 + 344u, c.f[0]); CALL(fn::math_matrix_build_look_direction_basis_00145610, 0x00341270u);
    c.f[0] = ld32(sp0 + 356u);
    li(c, a0, reg(c, s2) + nodo_escenario_direccional::matriz_local);
    c.budget -= 4;
    st32(reg(c, s2) + nodo_escenario_direccional::matriz_local + 52u, c.f[0]); CALL(fn::mat4_invert_rigid_003225F0, 0x00341280u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.r[v1].sd[0] = sx(0x3E990000u);
    st32(sp0 + 588u, reg(c, v0));
    li(c, a0, sp0 + 208u);
    c.r[v0].d[0] = c.r[v1].d[0] | 39322ull;  // = 0.3f
    st32(sp0 + 576u, reg(c, v0));
    st32(sp0 + 580u, reg(c, v0));
    c.budget -= 9;
    st32(sp0 + 584u, reg(c, v0)); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003412A4u);
    li(c, a0, sp0 + 208u);
    c.budget -= 3;
    li(c, a1, sp0 + 576u); CALL(fn::matrix_apply_scale_from_vector_0019EEF0, 0x003412B0u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 592u); CALL(fn::mat4_copy_00137CA0, 0x003412BCu);
    li(c, a0, reg(c, s2) + nodo_escenario_direccional::matriz_local);
    li(c, a2, sp0 + 592u);
    c.budget -= 4;
    c.r[a1].d[0] = c.r[a0].d[0]; CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x003412CCu);
    c.budget -= 2;
    li(c, a0, sp0 + 144u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003412D4u);
    li(c, a0, sp0 + 144u);
    c.budget -= 3;
    li(c, a1, sp0 + 76u); CALL(fn::mat4_pre_rotate_c_00137BF0, 0x003412E0u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 512u); CALL(fn::mat4_copy_00137CA0, 0x003412ECu);
    li(c, a0, reg(c, s2) + nodo_escenario_direccional::matriz_local);
    li(c, a2, sp0 + 512u);
    c.budget -= 4;
    c.r[a1].d[0] = c.r[a0].d[0]; CALL(fn::multiply_matrices_with_interrupts_off_001063A0, 0x003412FCu);
    c.f[5] = ld32(reg(c, s0) + 8u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    c.f[4] = ld32(reg(c, s1) + 8u);
    st32(sp0 + 284u, reg(c, v0));
    c.f[3] = ld32(reg(c, s0) + 4u);
    li(c, a0, sp0 + 272u);
    c.f[2] = ld32(reg(c, s1) + 4u);
    c.f[1] = ld32(reg(c, s0));
    c.f[0] = ld32(reg(c, s1));
    c.f[4] = fp::ee::sub(c.fcr31, c.f[5], c.f[4]);
    c.f[2] = fp::ee::sub(c.fcr31, c.f[3], c.f[2]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
    st32(sp0 + 280u, c.f[4]);
    st32(sp0 + 276u, c.f[2]);
    c.budget -= 16;
    st32(sp0 + 272u, c.f[0]); CALL(fn::vec3_length_00323E30, 0x0034133Cu);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 496u, 0u);
    st32(sp0 + 504u, c.f[0]);
    st32(sp0 + 508u, reg(c, v0));
    st32(sp0 + 500u, 0u);
    c.r[a2].d[0] = c.r[s1].d[0];
    ld128(align16(sp0 + 496u), c.r[v0]);
    li(c, a0, sp0 + 736u);
    c.r[a1].d[0] = c.r[s0].d[0];
    c.budget -= 11;
    st128(align16(reg(c, s2) + nodo_escenario_direccional::matriz_local + 48u), c.r[v0]); CALL(fn::set_heading_00145AE0, 0x00341368u);
    li(c, a0, sp0 + 736u);
    li(c, t9, ld32(reg(c, a0) + 4u));
    li(c, t9, ld32(reg(c, t9) + 8u));
    c.budget -= 5;
    VCALL(0x0034137Cu);
    st32(sp0 + 748u, c.f[0]);
    c.budget -= 3;
    li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00341388u);
    li(c, a0, sp0 + 80u);
    c.budget -= 3;
    li(c, a1, sp0 + 748u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x00341394u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 432u); CALL(fn::mat4_copy_00137CA0, 0x003413A0u);
    ld128(align16(sp0 + 432u), c.r[a2]);
    c.r[v0].sd[0] = sx(f32(1600.0f));
    st32(sp0 + 416u, reg(c, v0));
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(0xC4A30000u);
    ld128(align16(reg(c, s0)), c.r[a1]);
    c.r[v0].d[0] = c.r[v0].d[0] | 49152ull;  // = -1310.0f
    st32(sp0 + 428u, reg(c, v1));
    st32(sp0 + 420u, reg(c, v0));
    li(c, a0, sp0 + 304u);
    c.r[v0].sd[0] = sx(0x44990000u);
    st128(align16(reg(c, s2) + nodo_escenario_direccional::matriz_orientacion), c.r[a2]);
    c.r[v0].d[0] = c.r[v0].d[0] | 49152ull;  // = 1230.0f
    ld128(align16(sp0 + 448u), c.r[a2]);
    st32(sp0 + 424u, reg(c, v0));
    ld128(align16(sp0 + 416u), c.r[v0]);
    st128(align16(reg(c, s2) + nodo_escenario_direccional::matriz_orientacion + 16u), c.r[a2]);
    ld128(align16(sp0 + 464u), c.r[a2]);
    st128(align16(reg(c, s2) + nodo_escenario_direccional::matriz_orientacion + 32u), c.r[a2]);
    st128(align16(reg(c, s2) + nodo_escenario_direccional::matriz_orientacion + 48u), c.r[a1]);
    st32(sp0 + 316u, reg(c, v1));
    st32(sp0 + 304u, 0u);
    st32(sp0 + 308u, 0u);
    st32(sp0 + 312u, 0u);
    st32(sp0 + 712u, reg(c, v1));
    st32(sp0 + 716u, reg(c, v1));
    st128(align16(sp0 + 304u), c.r[v0]);
    st32(sp0 + 704u, 0u);
    c.budget -= 30;
    st32(sp0 + 708u, 0u); CALL(fn::vec3_normalize_00323F00, 0x00341418u);
    c.r[v0].sd[0] = sx(f32(-800.0f));
    c.r[v1].sd[0] = sx(f32(1.0f));
    st32(sp0 + 400u, reg(c, v0));
    li(c, a0, sp0 + 288u);
    c.r[v0].sd[0] = sx(0x44990000u);
    st32(sp0 + 700u, reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 49152ull;  // = 1230.0f
    st32(sp0 + 404u, 0u);
    st32(sp0 + 408u, reg(c, v0));
    st32(sp0 + 412u, reg(c, v1));
    st32(sp0 + 300u, reg(c, v1));
    ld128(align16(sp0 + 304u), c.r[v1]);
    ld128(align16(sp0 + 400u), c.r[v0]);
    st32(sp0 + 688u, 0u);
    st32(sp0 + 692u, 0u);
    st32(sp0 + 696u, 0u);
    st32(sp0 + 288u, 0u);
    st32(sp0 + 292u, 0u);
    st32(sp0 + 296u, 0u);
    st128(align16(sp0 + 688u), c.r[v1]);
    c.budget -= 22;
    st128(align16(sp0 + 288u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x00341470u);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 672u, 0u);
    st32(sp0 + 684u, reg(c, v0));
    li(c, a0, sp0 + 384u);
    ld128(align16(sp0 + 288u), c.r[v0]);
    li(c, a1, sp0 + 704u);
    st32(sp0 + 676u, 0u);
    li(c, a2, sp0 + 688u);
    st32(sp0 + 680u, 0u);
    c.budget -= 11;
    st128(align16(sp0 + 672u), c.r[v0]); CALL(fn::op_vec3_pair_to_rotation_quaternion_00144DA0, 0x0034149Cu);
    ld128(align16(sp0 + 384u), c.r[v0]);
    li(c, a0, sp0 + 368u);
    li(c, a1, sp0 + 704u);
    li(c, a2, sp0 + 672u);
    c.budget -= 6;
    st128(align16(reg(c, s2) + nodo_escenario_direccional::rotacion_cuaternion), c.r[v0]); CALL(fn::op_vec3_pair_to_rotation_quaternion_00144DA0, 0x003414B4u);
    ld128(align16(sp0 + 368u), c.r[v0]);
    li(c, a0, reg(c, s2) + nodo_escenario_direccional::matriz_auxiliar);
    c.budget -= 4;
    st128(align16(reg(c, s2) + 160u), c.r[v0]); CALL(fn::mat4_set_identity_00322CE0, 0x003414C4u);
    c.r[ra].d[0] = ld64(sp0 + 48u);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(752);
}

// FUN_00341C20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1363C0, 14E190, 21CD80, 341920. Evidencia: traduccion. Confianza: baja.
bool stage_particles_wrap_sway_update_parts_00341C20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[v1].d[0] = ld8(reg(c, a0) + particulas_con_vaiven::bandera_sin_actualizar);
    c.budget -= 12;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s2].d[0] = c.r[a2].d[0];
        if (!t) {
            li(c, v0, ld32(reg(c, gp) - gp_::puntero_camara));
            c.budget -= 3;
            if (c.r[v0].d[0] == 0ull) {
                c.budget -= 2;
                CALL(fn::get_game_001363C0, 0x00341CCCu);
                c.budget -= 2;
                CALL(fn::call_0014e190_001363c0_0014E190, 0x00341CD4u);
                c.budget -= 2;
                c.r[v1].sd[0] = sx(f32(1.0f));
                YIELD_AT(0x00341C60u);
            } else {
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.budget -= 1;
            }
            st32(sp0 + 96u, 0u);
            st32(sp0 + 108u, reg(c, v1));
            st32(sp0 + 100u, 0u);
            st32(sp0 + 104u, 0u);
            ld128(align16(reg(c, v0) + camara::ojo), c.r[v0]);
            st128(align16(sp0 + 96u), c.r[v0]);
            c.r[v0].d[0] = ld16(reg(c, s4) + particulas_con_vaiven::cantidad_particulas);
            c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
            c.budget -= 10;
            { const bool t = c.r[at].d[0] == 0ull; c.r[s1].d[0] = 0ull;
                if (!t) {
                    c.r[s0].d[0] = 0ull;
                    c.budget -= 1;
                    { bool again;
                    do {
                        li(c, v0, ld32(reg(c, s4) + particulas_con_vaiven::lista_particulas));
                        c.f[12] = ld32(reg(c, s4) + particulas_con_vaiven::lado_caja_envoltura);
                        li(c, a1, ld32(reg(c, s4) + particulas_con_vaiven::sprites_particulas));
                        c.r[a2].d[0] = c.r[s1].d[0];
                        li(c, a3, sp0 + 96u);
                        c.budget -= 7;
                        li(c, a0, reg(c, v0) + reg(c, s0)); CALL(fn::particle_wrap_around_point_and_sway_00341920, 0x00341CA8u);
                        c.r[v0].d[0] = ld16(reg(c, s4) + particulas_con_vaiven::cantidad_particulas);
                        li(c, s1, reg(c, s1) + 1u);
                        c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                        c.budget -= 5;
                        again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 32u);
                        if (again) { YIELD_AT(0x00341C8Cu); }
                    } while (again); }
                    c.budget -= 2;
                    c.r[a0].d[0] = c.r[s4].d[0];
                } else {
                    c.r[a0].d[0] = c.r[s4].d[0];
                    c.budget -= 1;
                }
            }
            c.r[a1].d[0] = c.r[s3].d[0];
            c.budget -= 3;
            c.r[a2].d[0] = c.r[s2].d[0]; CALL(fn::scene_object_update_parts_and_list_0021CD80, 0x00341CECu);
        }
    }
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(112);
}

// FUN_00341E30: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 1AF5B0, 21BAD0, 21BD10, 21D130, 3193A0, 32EF70, 32F1C0, 32F300, 32F3E0, 32F580, 32F6A0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
// MOD-HOOK: particulas al azar del escenario: cantidad = u16 en *a1; f12 = semitamano del sprite; x y z en +-f14;
// MOD-HOOK: y entre f13-f12 y f13. Color inicial 128,128,128,128 y fase al azar de 0 a 120 en +16 de cada una.
bool stage_sprite_buffer_init_random_particles_00341E30(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64(sp0 + 176u, c.r[ra].d[0]);
    st128(align16(sp0 + 160u), c.r[s8]);
    st128(align16(sp0 + 144u), c.r[s7]);
    st128(align16(sp0 + 128u), c.r[s6]);
    st128(align16(sp0 + 112u), c.r[s5]);
    st128(align16(sp0 + 96u), c.r[s4]);
    st128(align16(sp0 + 80u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s2]);
    c.r[s3].d[0] = c.r[a2].d[0];
    st128(align16(sp0 + 48u), c.r[s1]);
    st128(align16(sp0 + 32u), c.r[s0]);
    st32(sp0 + 20u, c.f[25]);
    c.r[s0].d[0] = c.r[a1].d[0];
    st32(sp0 + 16u, c.f[24]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.f[25] = c.f[12];
    c.f[21] = c.f[13];
    c.budget -= 24;
    c.f[20] = c.f[14]; CALL(fn::object_init_with_allocated_child_0021D130, 0x00341E90u);
    c.budget -= 2;
    li(c, a0, reg(c, s4) + 128u); CALL(fn::sprite_apply_default_render_state_0021BAD0, 0x00341E98u);
    c.budget -= 2;
    li(c, a0, reg(c, s4) + 32u); CALL(fn::maybe_sprite_init_clear_head_0021BD10, 0x00341EA0u);
    li(c, v0, 1u);
    c.r[s1].d[0] = 0ull;
    st32(reg(c, s4) + 4u, reg(c, v0));
    st16(reg(c, s4) + 684u, u16(reg(c, s0)));
    st32(reg(c, s4) + 688u, c.f[21]);
    st32(reg(c, s4) + 692u, c.f[20]);
    c.r[s0].d[0] = ld16(reg(c, s4) + 684u);
    li(c, v0, reg(c, s0) << 5);
    c.budget -= 10;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00341EC8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s2].d[0] = c.r[v0].d[0];  if (t) { goto L_0034217C; } }
    c.r[a1].sd[0] = sx(0x00340000u);
    c.r[t0].d[0] = c.r[s0].d[0];
    li(c, s1, 1u);
    c.r[a0].d[0] = c.r[s2].d[0];
    li(c, a1, reg(c, a1) + 8688u);
    c.r[a2].d[0] = 0ull;
    c.budget -= 8;
    li(c, a3, 32u); CALL(fn::construct_new_array_001022A0, 0x00341EF0u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[s2].d[0] = c.r[v0].d[0];  if (t) { goto L_0034217C; } }
L_00341EF8:;
    c.budget -= 2;
    c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::sprite_double_buffered_construct_0032EF70, 0x00341F00u);
L_00341F00:;
    st32(reg(c, s4) + 676u, reg(c, s0));
    li(c, a0, ld32(reg(c, s4) + 676u));
    li(c, t9, ld32(reg(c, a0)));
    li(c, t9, ld32(reg(c, t9) + 12u));
    c.budget -= 6;
    li(c, a1, 88u); VCALL(0x00341F18u);
    c.r[v0].d[0] = ld16(reg(c, s4) + 684u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;  if (t) { goto L_00342198; } }
    c.f[22] = fp::ee::add(c.fcr31, c.f[20], c.f[20]);
    c.r[s1].d[0] = 0ull;
    li(c, s0, sp0 + 196u);
    li(c, s5, sp0 + 200u);
    li(c, s6, sp0 + 204u);
    li(c, s7, sp0 + 237u);
    li(c, s8, sp0 + 238u);
    c.f[21] = c.f[20] ^ fp::kSign;
    c.budget -= 8;
    { bool again;
    do {
        c.budget -= 2;
        CALL(fn::random_next_mt19937_001AF5B0, 0x00341F50u);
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
        c.f[20] = ld32(reg(c, s4) + 688u);
        c.f[24] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        CALL(fn::random_next_mt19937_001AF5B0, 0x00341FA0u);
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
        c.f[23] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        c.budget -= 8;
        CALL(fn::random_next_mt19937_001AF5B0, 0x00341FF0u);
        c.budget -= 2;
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
        c.r[v1].sd[0] = sx(0x4F800000u);
        c.r[v0].sd[0] = sx(f32(1.0f));
        c.f[0] = reg(c, v1);
        st32(reg(c, s6), reg(c, v0));
        c.f[1] = 0u;
        li(c, v0, ld32(reg(c, s4) + 672u));
        c.f[0] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
        li(c, v0, reg(c, v0) + reg(c, s1));
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[21]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[22], c.f[0]);
        st32(sp0 + 192u, c.f[0]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[25]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[20]);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[20]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[23]);
        st32(reg(c, s0), c.f[0]);
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[21]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[22], c.f[24]);
        st32(reg(c, s5), c.f[0]);
        ld128(align16(sp0 + 192u), c.r[v1]);
        c.budget -= 22;
        st128(align16(reg(c, v0)), c.r[v1]); CALL(fn::random_next_mt19937_001AF5B0, 0x00342078u);
        c.budget -= 2;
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
        c.r[v0].sd[0] = sx(0x4F800000u);
        c.r[v1].sd[0] = sx(f32(120.0f));
        c.f[0] = reg(c, v0);
        c.r[a1].d[0] = c.r[s2].d[0];
        c.f[1] = reg(c, v1);
        li(c, a2, sp0 + 224u);
        c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
        li(c, v0, ld32(reg(c, s4) + 672u));
        li(c, v0, reg(c, v0) + reg(c, s1));
        c.f[0] = 0u;
        c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[0]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[2]);
        st32(reg(c, v0) + 16u, c.f[0]);
        li(c, v0, ld32(reg(c, s4) + 676u));
        c.budget -= 17;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_vec3_swapping_bank_0032F6A0, 0x003420ECu);
        li(c, v1, 128u);
        li(c, v0, sp0 + 239u);
        st8(sp0 + 236u, u8(reg(c, v1)));
        c.r[a1].d[0] = c.r[s2].d[0];
        st8(reg(c, s7), u8(reg(c, v1)));
        li(c, a2, sp0 + 236u);
        st8(reg(c, s8), u8(reg(c, v1)));
        st8(reg(c, v0), u8(reg(c, v1)));
        li(c, v0, ld32(reg(c, s4) + 676u));
        c.budget -= 11;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_word_swapping_bank_0032F580, 0x00342118u);
        li(c, v0, sp0 + 220u);
        c.r[a1].d[0] = c.r[s2].d[0];
        st32(sp0 + 216u, c.f[25]);
        li(c, a2, sp0 + 216u);
        st32(reg(c, v0), c.f[25]);
        li(c, v0, ld32(reg(c, s4) + 676u));
        c.budget -= 8;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_write_half_extents_0032F3E0, 0x00342138u);
        li(c, v0, ld32(reg(c, s4) + 676u));
        c.r[a1].d[0] = c.r[s2].d[0];
        c.r[a2].d[0] = c.r[s3].d[0];
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::object_toggle_bit_and_copy_vec4_0032F300, 0x0034214Cu);
        li(c, v0, ld32(reg(c, s4) + 676u));
        c.r[a1].d[0] = c.r[s2].d[0];
        li(c, a2, reg(c, gp) - 29980u);
        c.budget -= 5;
        li(c, a0, reg(c, v0) + 112u); CALL(fn::sprite_buffer_set_entry_flag_bit15_0032F1C0, 0x00342160u);
        c.r[v0].d[0] = ld16(reg(c, s4) + 684u);
        li(c, s2, reg(c, s2) + 1u);
        c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 32u);
        if (again) { YIELD_AT(0x00341F48u); }
    } while (again); }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, a0, ld32(reg(c, s4) + 600u));  if (t) { goto L_0034219C; } }
L_0034217C:;
    li(c, a0, 144u);
    c.budget -= 3;
    st32(reg(c, s4) + 672u, reg(c, s2)); CALL(fn::operator_new_00100590, 0x00342188u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull; c.r[s0].d[0] = c.r[v0].d[0];  if (t) { YIELD_AT(0x00341F00u); goto L_00341F00; } }
    c.budget -= 2;
    { const bool t = 0ull == 0ull; c.r[a1].d[0] = ld16(reg(c, s4) + 684u);  if (t) { YIELD_AT(0x00341EF8u); goto L_00341EF8; } }
L_00342198:;
    li(c, a0, ld32(reg(c, s4) + 600u));
    c.budget -= 1;
L_0034219C:;
    c.budget -= 2;
    li(c, a1, ld32(reg(c, s4) + 676u)); CALL(fn::child_list_attach_node_to_parent_003193A0, 0x003421A4u);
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
    c.budget -= 18;
    RETURN_FRAME(240);
}

// FUN_00342210: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CE70, 11D110, 137CA0, 137DB0, 160E00, 3189D0, 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool stage_node_place_on_circle_multiply_00342210(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 320u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.f[0] = ld32(reg(c, a0) + 80u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
    st32(reg(c, a0) + 80u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 84u);
    c.f[0] = ld32(reg(c, a0) + 80u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 12;
    { const bool t = !(c.fcr31 & kFpuCondition); c.r[s0].d[0] = c.r[a0].d[0];
        if (t) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, s0) + nodo_escenario_circular::tiempo_vuelta, c.f[0]);
            YIELD_AT(0x00342240u);
        }
    }
    li(c, v1, ld32(reg(c, s0)));
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.f[3] = ld32(reg(c, s0) + nodo_escenario_circular::tiempo_vuelta);
        c.r[v0].sd[0] = sx(0x40490000u);
        c.f[2] = ld32(reg(c, s0) + 84u);
        c.r[v1].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
        c.r[v0].sd[0] = sx(f32(2.0f));
        c.f[1] = reg(c, v1);
        c.f[0] = reg(c, v0);
        c.f[2] = fp::ee::div(c.fcr31, c.f[3], c.f[2]);
        c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[2]);
        c.f[20] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 12;
        c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]); CALL(fn::libm_cosf_0011CE70, 0x00342290u);
        c.f[12] = c.f[20];
        c.budget -= 3;
        c.f[20] = c.f[0]; CALL(fn::libm_sinf_0011D110, 0x0034229Cu);
        c.r[v0].sd[0] = sx(f32(1.0f));
        li(c, a0, sp0 + 48u);
        st32(sp0 + 240u, c.f[0]);
        st32(sp0 + 252u, reg(c, v0));
        st32(sp0 + 248u, c.f[20]);
        c.budget -= 7;
        st32(sp0 + 244u, 0u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003422B8u);
        li(c, a0, sp0 + 48u);
        c.budget -= 3;
        li(c, a1, sp0 + 240u); CALL(fn::set_vec4_48_return_object_00160E00, 0x003422C4u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 256u); CALL(fn::mat4_copy_00137CA0, 0x003422D0u);
        li(c, a0, sp0 + 112u);
        li(c, a1, sp0 + 256u);
        c.budget -= 4;
        li(c, a2, reg(c, s0) + nodo_escenario_circular::matriz_local); CALL(fn::mat4_multiply_00322740, 0x003422E0u);
        c.budget -= 2;
        li(c, a0, sp0 + 176u); CALL(fn::mat4_set_identity_00322CE0, 0x003422E8u);
        li(c, v0, sp0 + 112u);
        li(c, a2, sp0 + 176u);
        ld128(align16(reg(c, v0)), c.r[a1]);
        ld128(align16(reg(c, v0) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 32u), c.r[v1]);
        st128(align16(reg(c, a2)), c.r[a1]);
        st128(align16(reg(c, a2) + 16u), c.r[a0]);
        ld128(align16(reg(c, v0) + 48u), c.r[v0]);
        st128(align16(reg(c, a2) + 32u), c.r[v1]);
        st128(align16(reg(c, a2) + 48u), c.r[v0]);
        li(c, v1, ld32(reg(c, s0)));
        ld128(align16(sp0 + 176u), c.r[v0]);
        li(c, a0, reg(c, v1) + 288u);
        st128(align16(reg(c, v1) + 288u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        st128(align16(reg(c, v1) + 304u), c.r[v0]);
        ld128(align16(sp0 + 208u), c.r[v0]);
        st128(align16(reg(c, v1) + 320u), c.r[v0]);
        ld128(align16(sp0 + 224u), c.r[v0]);
        c.budget -= 21;
        st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0034233Cu);
        c.budget -= 2;
        YIELD_AT(0x0034224Cu);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(320);
}

// FUN_00342360: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0. Evidencia: traduccion. Confianza: baja.
bool stage_entry_randomize_fields_00342360(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 48u); sp0 = reg(c, sp);
    ld128(align16(reg(c, a2)), c.r[a3]);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    ld128(align16(reg(c, a2) + 32u), c.r[v1]);
    st32(reg(c, a0), reg(c, a1));
    c.r[s0].d[0] = c.r[a0].d[0];
    ld128(align16(reg(c, a2) + 16u), c.r[a1]);
    c.f[20] = c.f[12];
    st128(align16(reg(c, s0) + entrada_escenario_aleatoria::matriz_fila_0), c.r[a3]);
    ld128(align16(reg(c, a2) + 48u), c.r[v0]);
    st128(align16(reg(c, s0) + entrada_escenario_aleatoria::matriz_fila_1), c.r[a1]);
    st128(align16(reg(c, s0) + entrada_escenario_aleatoria::matriz_fila_2), c.r[v1]);
    st128(align16(reg(c, s0) + entrada_escenario_aleatoria::matriz_fila_3), c.r[v0]);
    c.budget -= 17;
    st32(reg(c, a0) + 84u, c.f[12]); CALL(fn::random_next_mt19937_001AF5B0, 0x003423A4u);
    c.budget -= 2;
    if (c.r[v0].sd[0] >= 0) {
        c.f[0] = reg(c, v0);
        c.budget -= 3;
        c.f[2] = fp::cvt_s_w(c.f[0]);
    } else {
        li(c, a0, reg(c, v0) >> 1);
        c.r[v1].d[0] = c.r[v0].d[0] & 1ull;
        c.r[a0].d[0] = c.r[a0].d[0] | c.r[v1].d[0];
        c.f[0] = reg(c, a0);
        c.f[2] = fp::cvt_s_w(c.f[0]);
        c.f[2] = fp::ee::add(c.fcr31, c.f[2], c.f[2]);
        c.budget -= 7;
    }
    c.r[v1].sd[0] = sx(0x4F800000u);
    c.f[0] = reg(c, v1);
    c.f[1] = 0u;
    c.f[2] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[20], c.f[1]);
    c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[1]);
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[2]);
    st32(reg(c, s0) + entrada_escenario_aleatoria::valor_sorteado, c.f[0]);
    c.r[ra].d[0] = ld64(sp0 + 32u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 14;
    RETURN_FRAME(48);
}

// FUN_00342410: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 1AF5B0, 323F00, 342840. Evidencia: traduccion. Confianza: baja.
bool stage_particles_respawn_and_update_fade_00342410(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 240u); sp0 = reg(c, sp);
    st64(sp0 + 176u, c.r[ra].d[0]);
    st128(align16(sp0 + 160u), c.r[s8]);
    st128(align16(sp0 + 144u), c.r[s7]);
    li(c, s8, sp0 + 200u);
    st128(align16(sp0 + 128u), c.r[s6]);
    li(c, s7, sp0 + 196u);
    st128(align16(sp0 + 112u), c.r[s5]);
    li(c, s6, sp0 + 236u);
    st128(align16(sp0 + 96u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 80u), c.r[s3]);
    li(c, s4, sp0 + 228u);
    st128(align16(sp0 + 64u), c.r[s2]);
    li(c, s3, sp0 + 232u);
    st128(align16(sp0 + 48u), c.r[s1]);
    li(c, s2, sp0 + 212u);
    st128(align16(sp0 + 32u), c.r[s0]);
    li(c, s1, sp0 + 216u);
    st32(sp0 + 28u, c.f[27]);
    st32(sp0 + 24u, c.f[26]);
    st32(sp0 + 20u, c.f[25]);
    st32(sp0 + 16u, c.f[24]);
    st32(sp0 + 12u, c.f[23]);
    st32(sp0 + 8u, c.f[22]);
    st32(sp0 + 4u, c.f[21]);
    st32(sp0, c.f[20]);
    c.f[0] = ld32(reg(c, a0) + particulas_con_fundido::acumulador_tiempo);
    c.f[27] = c.f[12];
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[27]);
    st32(reg(c, a0) + particulas_con_fundido::acumulador_tiempo, c.f[0]);
    c.budget -= 31;
    for (;;) {
        c.f[1] = ld32(reg(c, s5) + particulas_con_fundido::acumulador_tiempo);
        c.f[0] = ld32(reg(c, s5) + particulas_con_fundido::intervalo_aparicion);
        fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
        c.budget -= 5;
        { const bool t = !(c.fcr31 & kFpuCondition); li(c, v0, 1u);
            if (!t) {
                c.r[v0].d[0] = 0ull;
                c.budget -= 1;
            }
        }
        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
        c.budget -= 3;
        if (c.r[v0].d[0] == 0ull) {
            c.r[v0].d[0] = ld8(reg(c, s5) + particulas_con_fundido::emision_activa);
            c.budget -= 3;
            if (c.r[v0].d[0] != 0ull) {
                c.f[21] = ld32(reg(c, s5) + 688u);
                c.r[v0].sd[0] = sx(f32(2.0f));
                c.f[1] = reg(c, v0);
                c.f[0] = c.f[21] ^ fp::kSign;
                c.budget -= 6;
                c.f[26] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::random_next_mt19937_001AF5B0, 0x003424D4u);
                c.budget -= 2;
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
                c.r[v1].sd[0] = sx(0x4F800000u);
                c.r[v0].sd[0] = sx(f32(2.0f));
                c.f[1] = reg(c, v1);
                c.f[0] = reg(c, v0);
                c.f[23] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
                c.f[1] = ld32(reg(c, s5) + 688u);
                c.f[1] = c.f[1] ^ fp::kSign;
                c.budget -= 10;
                c.f[25] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::random_next_mt19937_001AF5B0, 0x0034252Cu);
                c.budget -= 2;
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
                c.r[v1].sd[0] = sx(0x4F800000u);
                c.r[v0].sd[0] = sx(f32(2.0f));
                c.f[0] = reg(c, v1);
                c.f[20] = ld32(reg(c, s5) + 688u);
                c.f[22] = fp::ee::div(c.fcr31, c.f[2], c.f[0]);
                c.f[1] = reg(c, v0);
                c.f[0] = c.f[20] ^ fp::kSign;
                c.budget -= 9;
                c.f[24] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]); CALL(fn::random_next_mt19937_001AF5B0, 0x00342580u);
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
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.f[0] = reg(c, v0);
                c.r[a1].sd[0] = sx(f32(2.0f));
                c.f[2] = 0u;
                st32(reg(c, s6), reg(c, v1));
                c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                li(c, v0, sp0 + 204u);
                st32(reg(c, v0), reg(c, v1));
                li(c, a0, sp0 + 192u);
                st32(sp0 + 192u, 0u);
                st32(reg(c, s7), 0u);
                st32(reg(c, s8), 0u);
                c.f[0] = reg(c, a1);
                c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[24]);
                c.f[1] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
                c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[24]);
                c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[3]);
                c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[21]);
                st32(sp0 + 224u, c.f[1]);
                c.f[1] = fp::ee::sub(c.fcr31, c.f[2], c.f[25]);
                c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[25]);
                c.f[1] = fp::ee::madd(c.fcr31, c.facc, c.f[1], c.f[22]);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[26]);
                c.facc = fp::ee::add(c.fcr31, c.f[2], c.f[26]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[0], c.f[23]);
                st32(reg(c, s4), c.f[1]);
                st32(reg(c, s3), c.f[0]);
                ld128(align16(sp0 + 224u), c.r[v0]);
                c.budget -= 31;
                st128(align16(sp0 + 192u), c.r[v0]); CALL(fn::vec3_normalize_00323F00, 0x0034262Cu);
                ld128(align16(sp0 + 192u), c.r[a1]);
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.r[a2].d[0] = ld16(reg(c, s5) + particulas_con_fundido::indice_entrada);
                li(c, v0, sp0 + 220u);
                st32(reg(c, v0), reg(c, v1));
                c.f[0] = ld32(reg(c, s5) + particulas_con_fundido::acumulador_tiempo);
                c.r[v0].sd[0] = sx(0x3E4C0000u);
                li(c, a0, ld32(reg(c, s5) + particulas_con_fundido::entradas));
                c.r[v0].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.2f
                st32(sp0 + 208u, 0u);
                st32(reg(c, s2), 0u);
                c.f[4] = reg(c, v0);
                st32(reg(c, s1), 0u);
                li(c, v1, 1u);
                st128(align16(sp0 + 208u), c.r[a1]);
                li(c, a1, reg(c, a2) << 1);
                ld128(align16(sp0 + 224u), c.r[v0]);
                li(c, a1, reg(c, a1) + reg(c, a2));
                li(c, a1, reg(c, a1) << 4);
                li(c, s0, reg(c, a0) + reg(c, a1));
                st8(reg(c, s0) + 40u, u8(reg(c, v1)));
                c.f[3] = ld32(sp0 + 208u);
                st32(reg(c, s0) + 36u, c.f[0]);
                c.f[2] = ld32(reg(c, s2));
                st128(align16(reg(c, s0)), c.r[v0]);
                c.f[1] = ld32(reg(c, s1));
                c.f[0] = fp::ee::mul(c.fcr31, c.f[3], c.f[4]);
                st32(sp0 + 208u, c.f[0]);
                c.f[2] = fp::ee::mul(c.fcr31, c.f[2], c.f[4]);
                c.f[0] = fp::ee::mul(c.fcr31, c.f[1], c.f[4]);
                st32(reg(c, s2), c.f[2]);
                st32(reg(c, s1), c.f[0]);
                ld128(align16(sp0 + 208u), c.r[v0]);
                c.budget -= 35;
                st128(align16(reg(c, s0) + 16u), c.r[v0]); CALL(fn::random_next_mt19937_001AF5B0, 0x003426B8u);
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
                c.r[v1].sd[0] = sx(f32(20.0f));
                c.f[0] = reg(c, v0);
                c.f[2] = reg(c, v1);
                c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
                c.r[v0].sd[0] = sx(f32(60.0f));
                c.f[1] = reg(c, v0);
                c.f[0] = 0u;
                c.facc = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[2], c.f[3]);
                st32(reg(c, s0) + 32u, c.f[0]);
                c.r[v0].d[0] = ld16(reg(c, s5) + particulas_con_fundido::indice_entrada);
                li(c, v0, reg(c, v0) + 1u);
                st16(reg(c, s5) + particulas_con_fundido::indice_entrada, u16(reg(c, v0)));
                c.r[v1].d[0] = ld16(reg(c, s5) + particulas_con_fundido::indice_entrada);
                c.r[v0].d[0] = ld16(reg(c, s5) + particulas_con_fundido::cantidad_entradas);
                c.r[at].d[0] = c.r[v1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 20;
                { const bool t = c.r[at].d[0] == 0ull;  if (t) { goto L_00342750; } }
L_00342738:;
                c.f[1] = ld32(reg(c, s5) + particulas_con_fundido::intervalo_aparicion);
                c.f[0] = ld32(reg(c, s5) + particulas_con_fundido::acumulador_tiempo);
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                c.budget -= 5;
                st32(reg(c, s5) + particulas_con_fundido::acumulador_tiempo, c.f[0]);
                YIELD_AT(0x0034248Cu); continue;
L_00342750:;
                c.budget -= 2;
                { const bool t = 0ull == 0ull; st16(reg(c, s5) + particulas_con_fundido::indice_entrada, u16(0u));  if (t) { YIELD_AT(0x00342738u); goto L_00342738; } }
            }
        }
        break;
    }
    c.r[v1].d[0] = ld8(reg(c, s5) + particulas_con_fundido::emision_activa);
    c.r[v0].d[0] = ld16(reg(c, s5) + particulas_con_fundido::cantidad_entradas);
    c.r[s1].d[0] = 0ull;
    c.r[v1].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
    c.r[v0].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 8;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s2].d[0] = c.r[v1].d[0] & 255ull;
        if (t) {
            c.r[s0].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                c.f[0] = ld32(reg(c, s5) + 688u);
                c.r[v0].sd[0] = sx(f32(2.0f));
                li(c, v1, ld32(reg(c, s5) + particulas_con_fundido::entradas));
                c.f[1] = reg(c, v0);
                li(c, a1, ld32(reg(c, s5) + particulas_con_fundido::recurso_particula));
                c.f[13] = ld32(reg(c, s5) + particulas_con_fundido::aceleracion_vertical);
                c.f[12] = c.f[27];
                c.r[a2].d[0] = c.r[s1].d[0];
                c.f[14] = fp::ee::mul(c.fcr31, c.f[1], c.f[0]);
                c.budget -= 11;
                li(c, a0, reg(c, v1) + reg(c, s0)); CALL(fn::particle_update_fade_and_transform_00342840, 0x003427B0u);
                li(c, v0, ld32(reg(c, s5) + particulas_con_fundido::entradas));
                li(c, v0, reg(c, v0) + reg(c, s0));
                c.r[v0].d[0] = ld8(reg(c, v0) + 40u);
                c.budget -= 5;
                if (c.r[v0].d[0] != 0ull) {
                    c.r[s2].d[0] = 0ull;
                    c.budget -= 1;
                }
                c.r[v0].d[0] = ld16(reg(c, s5) + particulas_con_fundido::cantidad_entradas);
                li(c, s1, reg(c, s1) + 1u);
                c.r[v0].d[0] = c.r[s1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 48u);
                if (again) { YIELD_AT(0x00342784u); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x00342778u);
        }
    }
    c.budget -= 2;
    c.r[v0].d[0] = c.r[s2].d[0];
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
    c.budget -= 20;
    RETURN_FRAME(240);
}

// FUN_00343170: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool advance_looping_phase_store_inverse_ratio_00343170(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    c.f[0] = ld32(reg(c, a0) + 68u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
    st32(reg(c, a0) + 68u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 72u);
    c.f[0] = ld32(reg(c, a0) + 68u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 9;
    if (!(c.fcr31 & kFpuCondition)) {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 3;
        st32(reg(c, a0) + 68u, c.f[0]);
        YIELD_AT(0x00343194u);
    }
    c.f[2] = ld32(reg(c, a0) + 68u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[1] = ld32(reg(c, a0) + 72u);
    st32(sp0 + 4u, 0u);
    c.f[0] = reg(c, v1);
    st32(sp0 + 8u, 0u);
    st32(sp0 + 12u, reg(c, v1));
    c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
    st32(sp0, c.f[0]);
    ld128(align16(sp0), c.r[v1]);
    c.budget -= 13;
    st128(align16(reg(c, a0) + 48u), c.r[v1]);
    c.budget -= 2;
    RETURN_FRAME(16);
}

// FUN_003431E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool advance_looping_phase_store_ratio_003431E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 16u); sp0 = reg(c, sp);
    c.f[0] = ld32(reg(c, a0) + 68u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
    st32(reg(c, a0) + 68u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 72u);
    c.f[0] = ld32(reg(c, a0) + 68u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 9;
    if (!(c.fcr31 & kFpuCondition)) {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 3;
        st32(reg(c, a0) + 68u, c.f[0]);
        YIELD_AT(0x00343204u);
    }
    c.f[1] = ld32(reg(c, a0) + 68u);
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.f[0] = ld32(reg(c, a0) + 72u);
    st32(sp0 + 4u, 0u);
    st32(sp0 + 8u, 0u);
    st32(sp0 + 12u, reg(c, v1));
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    st32(sp0, c.f[0]);
    ld128(align16(sp0), c.r[v1]);
    c.budget -= 11;
    st128(align16(reg(c, a0) + 48u), c.r[v1]);
    c.budget -= 2;
    RETURN_FRAME(16);
}

// FUN_00343250: fase += f12; si la fase llega al total (+72) le resta el total; guarda (0, fase / total, 0, 1) en +48.
// (a0 = objeto: +68 fase, +72 total). Evidencia: traduccion de 0x343250. Confianza: media en la cuenta, baja en el nombre.
bool object_advance_phase_and_store_ratio(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 16u);
    c.f[0] = ld32(reg(c, a0) + 68u);
    c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
    st32(reg(c, a0) + 68u, c.f[0]);
    c.f[1] = ld32(reg(c, a0) + 72u);
    c.f[0] = ld32(reg(c, a0) + 68u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
    c.budget -= 9;
    if (!(c.fcr31 & kFpuCondition)) {
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        c.budget -= 3;
        st32(reg(c, a0) + 68u, c.f[0]);
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x00343274u | kUnwind;
            return true;
        }
    }
    c.f[1] = ld32(reg(c, a0) + 68u);
    li(c, v1, f32(1.0f));
    c.f[0] = ld32(reg(c, a0) + 72u);
    st32(reg(c, sp), 0u);
    st32(reg(c, sp) + 8u, 0u);
    st32(reg(c, sp) + 12u, reg(c, v1));
    c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
    st32(reg(c, sp) + 4u, c.f[0]);
    ld128(align16(reg(c, sp)), c.r[v1]);
    c.budget -= 11;
    st128(align16(reg(c, a0) + 48u), c.r[v1]);
    c.budget -= 2;
    return leave(c, 16);
}

// FUN_003432C0: si el byte gp-29164 es 0 llama una vez a set_matrix_from_sixteen_floats_00322D30 (con 8 palabras en la pila, offsets 0..56) y lo pone a 1; luego
// arma con mat4_set_identity_00322CE0 una Mat4 en sp+128, la sobrescribe con 4 filas (copia) de la direccion 0x410000 - 30736 = 0x40E7F0, guarda a1 en +64 de a0,
// llama a set_word_80_on_all_child_entries_001506B0(*(a0+64), a0) y deja +68 = 0 y +72 = f12 (el original). Evidencia: traduccion. Confianza: baja.
bool object_init_once_and_store(Cpu &c, std::uint32_t depth) {
    enter(c, 192, 112);
    save(c, s1, 96);
    save(c, s0, 80);
    const std::uint32_t t = reg(c, sp);
    move(c, s1, a0);
    st32(t + 64u, c.f[20]);
    move(c, s0, a1);
    c.r[v0].sd[0] = i8(ld8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada));
    c.budget -= 10;
    const bool inited = c.r[v0].d[0] != 0ull;
    c.f[20] = c.f[12];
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
        CALL(fn::set_matrix_from_sixteen_floats_00322D30, 0x00343388u);
        li(c, v0, 1u);
        c.budget -= 3;
        st8(reg(c, gp) - gp_::bandera_matriz_estatica_iniciada, u8(reg(c, v0)));
        if (c.budget < 0 && preempt(c)) {
            c.pc = 0x003432E8u | kUnwind;
            return true;
        }
    }
    c.budget -= 2;
    li(c, a0, t + 128u);
    CALL(fn::mat4_set_identity_00322CE0, 0x003432F0u);
    li(c, v0, 0x00410000u);
    li(c, a3, t + 128u);
    li(c, v0, reg(c, v0) - 30736u);  // dato matriz_identidad_cacheada
    ld128(align16(reg(c, v0)), c.r[a2]);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a3)), c.r[a2]);
    st128(align16(reg(c, a3) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a3) + 32u), c.r[v1]);
    st128(align16(reg(c, a3) + 48u), c.r[v0]);
    st32(reg(c, s1) + 64u, reg(c, s0));
    li(c, a0, ld32(reg(c, s1) + 64u));
    c.budget -= 15;
    move(c, a1, s1);
    CALL(fn::set_word_80_on_all_child_entries_001506B0, 0x0034332Cu);
    st32(reg(c, s1) + 68u, 0u);
    c.budget -= 3;
    st32(reg(c, s1) + 72u, c.f[20]);
    restore_ra(c, 112);
    c.f[20] = ld32(t + 64u);
    restore(c, s1, 96);
    restore(c, s0, 80);
    c.budget -= 6;
    return leave(c, 192);
}

// FUN_003448A0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CE70, 342210; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_nodes_update_circular_motion_003448A0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st32(sp0, c.f[20]);
    li(c, s0, ld32(reg(c, a0) + efecto_nodos_circulares::nodo_primero));
    c.budget -= 9;
    { const bool t = c.r[s0].d[0] == 0ull; c.f[20] = c.f[12];
        if (!t) {
            c.f[0] = ld32(reg(c, s0) + 68u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
            st32(reg(c, s0) + 68u, c.f[0]);
            c.f[1] = ld32(reg(c, s0) + 72u);
            c.f[0] = ld32(reg(c, s0) + 68u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                c.budget -= 3;
                st32(reg(c, s0) + 68u, c.f[0]);
                YIELD_AT(0x003448E4u);
            }
            c.f[1] = ld32(reg(c, s0) + 68u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[0] = ld32(reg(c, s0) + 72u);
            st32(sp0 + 104u, 0u);
            st32(sp0 + 108u, reg(c, v1));
            c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            st32(sp0 + 96u, c.f[3]);
            st32(sp0 + 100u, c.f[3]);
            ld128(align16(sp0 + 96u), c.r[v1]);
            st128(align16(reg(c, s0) + 48u), c.r[v1]);
            li(c, v1, ld32(reg(c, s0) + 64u));
            c.budget -= 13;
            if (c.r[v1].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v1].sd[0] = sx(f32(2.0f));
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                c.f[1] = reg(c, v0);
                c.f[2] = reg(c, v1);
                c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
                c.r[v0].sd[0] = sx(f32(4.0f));
                c.f[1] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
                c.f[0] = reg(c, v0);
                c.budget -= 12;
                c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::libm_cosf_0011CE70, 0x00344948u);
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.r[v0].sd[0] = sx(f32(4.0f));
                c.f[2] = reg(c, v1);
                st32(sp0 + 112u, reg(c, v1));
                c.f[1] = reg(c, v0);
                st32(sp0 + 116u, reg(c, v1));
                c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                st32(sp0 + 120u, reg(c, v1));
                c.r[v0].sd[0] = sx(f32(0.5f));
                c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = reg(c, v0);
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                st32(sp0 + 124u, c.f[0]);
                li(c, a0, ld32(reg(c, s0) + 64u));
                li(c, t9, ld32(reg(c, a0) + 276u));
                li(c, t9, ld32(reg(c, t9) + 64u));
                c.budget -= 19;
                li(c, a1, sp0 + 112u); VCALL(0x00344994u);
            }
        }
    }
    li(c, s0, ld32(reg(c, s1) + 12u));
    c.budget -= 3;
    if (c.r[s0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, s0) + 68u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        st32(reg(c, s0) + 68u, c.f[0]);
        c.f[1] = ld32(reg(c, s0) + 72u);
        c.f[0] = ld32(reg(c, s0) + 68u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, s0) + 68u, c.f[0]);
            YIELD_AT(0x003449C0u);
        }
        c.f[1] = ld32(reg(c, s0) + 68u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[0] = ld32(reg(c, s0) + 72u);
        st32(sp0 + 72u, 0u);
        st32(sp0 + 76u, reg(c, v1));
        c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 64u, c.f[3]);
        st32(sp0 + 68u, c.f[3]);
        ld128(align16(sp0 + 64u), c.r[v1]);
        st128(align16(reg(c, s0) + 48u), c.r[v1]);
        li(c, v1, ld32(reg(c, s0) + 64u));
        c.budget -= 13;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v1].sd[0] = sx(f32(2.0f));
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.f[2] = reg(c, v1);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
            c.r[v0].sd[0] = sx(f32(4.0f));
            c.f[1] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = reg(c, v0);
            c.budget -= 12;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::libm_cosf_0011CE70, 0x00344A24u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.r[v0].sd[0] = sx(f32(4.0f));
            c.f[2] = reg(c, v1);
            st32(sp0 + 80u, reg(c, v1));
            c.f[1] = reg(c, v0);
            st32(sp0 + 84u, reg(c, v1));
            c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            st32(sp0 + 88u, reg(c, v1));
            c.r[v0].sd[0] = sx(f32(0.5f));
            c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = reg(c, v0);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32(sp0 + 92u, c.f[0]);
            li(c, a0, ld32(reg(c, s0) + 64u));
            li(c, t9, ld32(reg(c, a0) + 276u));
            li(c, t9, ld32(reg(c, t9) + 64u));
            c.budget -= 19;
            li(c, a1, sp0 + 80u); VCALL(0x00344A70u);
        }
    }
    c.r[s0].d[0] = 0ull;
    c.budget -= 1;
    { bool again;
    do {
        li(c, a0, ld32(reg(c, s1) + 16u));
        c.budget -= 3;
        if (c.r[a0].d[0] != 0ull) {
            c.budget -= 2;
            c.f[12] = c.f[20]; CALL(fn::stage_node_place_on_circle_multiply_00342210, 0x00344A88u);
        }
        li(c, s0, reg(c, s0) + 1u);
        c.r[v1].d[0] = c.r[s0].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v1].d[0] != 0ull; li(c, s1, reg(c, s1) + 4u);
        if (again) { YIELD_AT(0x00344A74u); }
    } while (again); }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 48u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(128);
}

// FUN_00344B60: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 322CE0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_nodes_and_sprites_00344B60(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 80u); CALL(fn::operator_new_00100590, 0x00344B8Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00344C3Cu);
            st32(reg(c, s0) + 64u, 0u);
            st32(reg(c, s0) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s0) + 72u, 0u);
            YIELD_AT(0x00344B94u);
        }
    }
    li(c, a0, 80u);
    c.budget -= 3;
    st32(reg(c, s2) + 8u, reg(c, s0)); CALL(fn::operator_new_00100590, 0x00344BA0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00344C54u);
            st32(reg(c, s0) + 64u, 0u);
            st32(reg(c, s0) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s0) + 72u, 0u);
            YIELD_AT(0x00344BA8u);
        }
    }
    li(c, a0, 288u);
    c.budget -= 3;
    st32(reg(c, s2) + 12u, reg(c, s0)); CALL(fn::operator_new_00100590, 0x00344BB4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00344C6Cu);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x00344C74u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x00344CA8u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x00344BBCu);
        }
    }
    st32(reg(c, s2) + 36u, reg(c, s0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 208u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.r[v0].sd[0] = sx(0x3F190000u);
    st32(sp0 + 212u, reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.6f
    st32(sp0 + 216u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 220u, reg(c, v0));
    li(c, a0, ld32(reg(c, s2) + 36u));
    c.budget -= 14;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x00344BF4u);
    c.r[v0].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v0].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00344CC8u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00344CD4u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x00344CE0u);
        li(c, v1, ld32(reg(c, s2) + 36u));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00344D0Cu);
        c.budget -= 2;
        c.r[s1].d[0] = 0ull;
        YIELD_AT(0x00344C04u);
    } else {
        c.r[s1].d[0] = 0ull;
        c.budget -= 1;
    }
    { bool again;
    do {
        c.budget -= 2;
        li(c, a0, 96u); CALL(fn::operator_new_00100590, 0x00344C0Cu);
        c.budget -= 2;
        { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
            if (t) {
                li(c, a0, reg(c, s0) + 16u);
                c.budget -= 3;
                st32(reg(c, s0), 0u); CALL(fn::mat4_set_identity_00322CE0, 0x00344D20u);
                st32(reg(c, s0) + 80u, 0u);
                c.budget -= 3;
                { const bool t = 0ull == 0ull; st32(reg(c, s0) + 84u, 0u);  if (t) { YIELD_AT(0x00344C18u); goto L_00344C18; } }
            }
        }
        c.budget -= 1;
L_00344C18:;
        li(c, s1, reg(c, s1) + 1u);
        st32(reg(c, s2) + 16u, reg(c, s0));
        c.r[v1].d[0] = c.r[s1].sd[0] < 5ll ? 1ull : 0ull;
        c.budget -= 5;
        again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
        if (again) { YIELD_AT(0x00344C04u); }
    } while (again); }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 7;
    RETURN_FRAME(224);
}

// FUN_00345430: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool scroll_three_offset_layers_and_update_entries_00345430(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st32(sp0, c.f[20]);
    li(c, a0, ld32(reg(c, a0) + efecto_por_entradas::matriz_desplazamiento_1));
    c.budget -= 10;
    { const bool t = c.r[a0].d[0] == 0ull; c.f[20] = c.f[12];
        if (!t) {
            c.f[0] = ld32(reg(c, a0) + 68u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
            st32(reg(c, a0) + 68u, c.f[0]);
            c.f[1] = ld32(reg(c, a0) + 72u);
            c.f[0] = ld32(reg(c, a0) + 68u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                c.budget -= 3;
                st32(reg(c, a0) + 68u, c.f[0]);
                YIELD_AT(0x00345478u);
            }
            c.f[1] = ld32(reg(c, a0) + 68u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[0] = ld32(reg(c, a0) + 72u);
            st32(sp0 + 120u, 0u);
            st32(sp0 + 124u, reg(c, v1));
            c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            st32(sp0 + 112u, c.f[0]);
            st32(sp0 + 116u, c.f[0]);
            ld128(align16(sp0 + 112u), c.r[v1]);
            st128(align16(reg(c, a0) + 48u), c.r[v1]);
            c.budget -= 10;
        }
    }
    li(c, a0, ld32(reg(c, s1) + efecto_por_entradas::matriz_desplazamiento_2));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, a0) + 68u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        st32(reg(c, a0) + 68u, c.f[0]);
        c.f[1] = ld32(reg(c, a0) + 72u);
        c.f[0] = ld32(reg(c, a0) + 68u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, a0) + 68u, c.f[0]);
            YIELD_AT(0x003454CCu);
        }
        c.f[1] = ld32(reg(c, a0) + 68u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[0] = ld32(reg(c, a0) + 72u);
        st32(sp0 + 104u, 0u);
        st32(sp0 + 108u, reg(c, v1));
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 96u, c.f[0]);
        st32(sp0 + 100u, c.f[0]);
        ld128(align16(sp0 + 96u), c.r[v1]);
        st128(align16(reg(c, a0) + 48u), c.r[v1]);
        c.budget -= 10;
    }
    li(c, a0, ld32(reg(c, s1) + efecto_por_entradas::matriz_desplazamiento_3));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, a0) + 68u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        st32(reg(c, a0) + 68u, c.f[0]);
        c.f[1] = ld32(reg(c, a0) + 72u);
        c.f[0] = ld32(reg(c, a0) + 68u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, a0) + 68u, c.f[0]);
            YIELD_AT(0x00345520u);
        }
        c.f[1] = ld32(reg(c, a0) + 68u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[0] = ld32(reg(c, a0) + 72u);
        st32(sp0 + 80u, 0u);
        st32(sp0 + 88u, 0u);
        st32(sp0 + 92u, reg(c, v1));
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 84u, c.f[0]);
        ld128(align16(sp0 + 80u), c.r[v1]);
        st128(align16(reg(c, a0) + 48u), c.r[v1]);
        c.budget -= 10;
    }
    li(c, v1, ld32(reg(c, s1) + efecto_por_entradas::cantidad_entradas));
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 4;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s0].d[0] = 0ull;
        if (t) {
            c.r[s2].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s1) + efecto_por_entradas::entradas));
                li(c, a0, reg(c, v0) + reg(c, s2));
                li(c, t9, ld32(reg(c, a0) + 16u));
                li(c, t9, ld32(reg(c, t9) + 92u));
                c.budget -= 6;
                c.f[12] = c.f[20]; VCALL(0x003455A0u);
                li(c, v1, ld32(reg(c, s1) + efecto_por_entradas::cantidad_entradas));
                li(c, s0, reg(c, s0) + 1u);
                c.r[v1].d[0] = c.r[s0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 704u);
                if (again) { YIELD_AT(0x00345588u); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x00345558u);
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(128);
}

// FUN_00345640: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100480, 100590, 1022A0, 127558, 127840, 137CA0, 137DB0, 160E00, 3189D0, 322740, 322CE0, 342C30. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_particle_entry_arrays_00345640(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 1200u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    st128(align16(sp0 + 48u), c.r[s3]);
    c.r[s4].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 32u), c.r[s2]);
    c.r[s3].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, s3));
    c.budget -= 16;
    li(c, a0, 80u); CALL(fn::operator_new_00100590, 0x00345680u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00345778u);
            st32(reg(c, s1) + 64u, 0u);
            st32(reg(c, s1) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s1) + 72u, 0u);
            YIELD_AT(0x00345688u);
        }
    }
    li(c, a0, 80u);
    c.budget -= 3;
    st32(reg(c, s4) + efecto_por_entradas::matriz_desplazamiento_1, reg(c, s1)); CALL(fn::operator_new_00100590, 0x00345694u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00345790u);
            st32(reg(c, s1) + 64u, 0u);
            st32(reg(c, s1) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s1) + 72u, 0u);
            YIELD_AT(0x0034569Cu);
        }
    }
    li(c, a0, 80u);
    c.budget -= 3;
    st32(reg(c, s4) + efecto_por_entradas::matriz_desplazamiento_2, reg(c, s1)); CALL(fn::operator_new_00100590, 0x003456A8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x003457A8u);
            st32(reg(c, s1) + 64u, 0u);
            st32(reg(c, s1) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s1) + 72u, 0u);
            YIELD_AT(0x003456B0u);
        }
    }
    c.r[a0].sd[0] = sx(0x00480000u);
    st32(reg(c, s4) + efecto_por_entradas::matriz_desplazamiento_3, reg(c, s1));
    c.budget -= 4;
    li(c, a0, reg(c, a0) - 26200u); CALL(fn::libc_strlen_00127558, 0x003456C0u);
    c.r[s7].d[0] = c.r[v0].d[0];
    st32(reg(c, s4) + efecto_por_entradas::cantidad_entradas, 0u);
    c.r[v0].d[0] = ld16(reg(c, s3) + 320u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s3) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 26200u);
                c.r[a2].d[0] = c.r[s7].d[0];
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x003456F8u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, v0, ld32(reg(c, s4) + efecto_por_entradas::cantidad_entradas));
                    li(c, v0, reg(c, v0) + 1u);
                    c.budget -= 4;
                    { const bool t = 0ull == 0ull; st32(reg(c, s4) + efecto_por_entradas::cantidad_entradas, reg(c, v0));  if (t) { YIELD_AT(0x00345700u); goto L_00345700; } }
                }
L_00345700:;
                c.r[v0].d[0] = ld16(reg(c, s3) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 112u);
                if (again) { YIELD_AT(0x003456DCu); }
            } while (again); }
            c.budget -= 1;
        }
    }
    li(c, v0, ld32(reg(c, s4) + efecto_por_entradas::cantidad_entradas));
    c.r[s2].d[0] = 0ull;
    li(c, v0, reg(c, v0) + 1u);
    st32(reg(c, s4) + efecto_por_entradas::cantidad_entradas, reg(c, v0));
    li(c, s1, ld32(reg(c, s4) + efecto_por_entradas::cantidad_entradas));
    li(c, v0, reg(c, s1) << 2);
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, v0, reg(c, v0) << 1);
    li(c, v0, reg(c, v0) + reg(c, s1));
    li(c, v0, reg(c, v0) << 6);
    c.budget -= 12;
    li(c, a0, reg(c, v0) + 16u); CALL(fn::operator_new_array_00100480, 0x00345748u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.r[a1].sd[0] = sx(0x00340000u);
            c.r[a2].sd[0] = sx(0x00340000u);
            c.r[t0].d[0] = c.r[s1].d[0];
            li(c, s2, 1u);
            c.r[a0].d[0] = c.r[s0].d[0];
            li(c, a1, reg(c, a1) + 23600u);
            li(c, a2, reg(c, a2) + 16848u);
            c.budget -= 9;
            li(c, a3, 704u); CALL(fn::construct_new_array_001022A0, 0x003457ECu);
            c.budget -= 2;
            c.r[s0].d[0] = c.r[v0].d[0];
            YIELD_AT(0x00345750u);
        }
    }
    st32(reg(c, s4) + efecto_por_entradas::entradas, reg(c, s0));
    c.r[s2].d[0] = 0ull;
    c.r[v1].d[0] = ld16(reg(c, s3) + 320u);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s1].d[0] = 0ull;
        if (!t) {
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
            c.budget -= 12;
            RETURN_FRAME(1200);
        }
    }
    c.r[s6].d[0] = 0ull;
    li(c, s8, sp0 + 1188u);
    c.budget -= 2;
L_003457FC:;
    li(c, v0, ld32(reg(c, s3) + 324u));
    c.r[a0].sd[0] = sx(0x00480000u);
    li(c, a0, reg(c, a0) - 26200u);
    c.r[a2].d[0] = c.r[s7].d[0];
    li(c, s0, reg(c, v0) + reg(c, s6));
    c.budget -= 7;
    li(c, a1, reg(c, s0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x00345818u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] == 0ull;  if (t) { goto L_0034583C; } }
L_00345820:;
    c.r[v1].d[0] = ld16(reg(c, s3) + 320u);
    li(c, s1, reg(c, s1) + 1u);
    c.r[v1].d[0] = c.r[s1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; li(c, s6, reg(c, s6) + 112u);  if (t) { YIELD_AT(0x003457FCu); goto L_003457FC; } }
    c.budget -= 2;
    YIELD_AT(0x00345768u);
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
    c.budget -= 12;
    RETURN_FRAME(1200);
L_0034583C:;
    c.r[v0].sd[0] = sx(f32(0.0078125f));
    c.r[v1].sd[0] = sx(0x3EFC0000u);
    st32(sp0 + 1184u, reg(c, v0));
    c.r[at].d[0] = c.r[s2].sd[0] < 2ll ? 1ull : 0ull;
    st32(reg(c, s8), reg(c, v0));
    li(c, v0, sp0 + 1192u);
    st32(reg(c, v0), reg(c, v1));
    li(c, v0, sp0 + 1196u);
    c.budget -= 10;
    { const bool t = c.r[at].d[0] == 0ull; st32(reg(c, v0), reg(c, v1));
        if (!t) {
            li(c, v0, reg(c, s2) << 2);
            li(c, a2, ld32(reg(c, s4) + efecto_por_entradas::entradas));
            li(c, v0, reg(c, v0) + reg(c, s2));
            c.r[a0].sd[0] = sx(f32(8.0f));
            li(c, v1, reg(c, v0) << 1);
            li(c, a1, reg(c, v1) + reg(c, s2));
            c.r[v0].sd[0] = sx(0x3C230000u);
            c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;  // = 0.01f
            li(c, s5, reg(c, a1) << 6);
            c.f[12] = reg(c, a0);
            c.r[v0].sd[0] = sx(f32(1.5f));
            c.f[13] = reg(c, v1);
            li(c, a1, 64u);
            li(c, a0, reg(c, a2) + reg(c, s5));
            c.f[14] = reg(c, v0);
            c.budget -= 17;
            li(c, a2, sp0 + 1184u); CALL(fn::particle_construct_entry_array_00342C30, 0x003458A8u);
            li(c, v0, 1u);
            c.budget -= 3;
            if (c.r[s2].d[0] != c.r[v0].d[0]) {
                c.budget -= 2;
                if (c.r[s2].d[0] != 0ull) {
                    c.budget -= 2;
                } else {
                    c.budget -= 2;
                    li(c, a0, sp0 + 352u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003458D0u);
                    c.r[a1].sd[0] = sx(0x00480000u);
                    li(c, a0, sp0 + 352u);
                    c.budget -= 4;
                    li(c, a1, reg(c, a1) - 26192u); CALL(fn::set_vec4_48_return_object_00160E00, 0x003458E0u);
                    c.r[a1].d[0] = c.r[v0].d[0];
                    c.budget -= 3;
                    li(c, a0, sp0 + 1056u); CALL(fn::mat4_copy_00137CA0, 0x003458ECu);
                    li(c, a0, sp0 + 608u);
                    c.r[a1].d[0] = c.r[s0].d[0];
                    c.budget -= 4;
                    li(c, a2, sp0 + 1056u); CALL(fn::mat4_multiply_00322740, 0x003458FCu);
                    c.budget -= 2;
                    li(c, a0, sp0 + 1120u); CALL(fn::mat4_set_identity_00322CE0, 0x00345904u);
                    li(c, v0, sp0 + 608u);
                    li(c, a2, sp0 + 1120u);
                    ld128(align16(reg(c, v0)), c.r[a1]);
                    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
                    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
                    st128(align16(reg(c, a2)), c.r[a1]);
                    st128(align16(reg(c, a2) + 16u), c.r[a0]);
                    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
                    st128(align16(reg(c, a2) + 32u), c.r[v1]);
                    st128(align16(reg(c, a2) + 48u), c.r[v0]);
                    ld128(align16(sp0 + 1120u), c.r[v0]);
                    st128(align16(reg(c, s0)), c.r[v0]);
                    li(c, v0, sp0 + 1136u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st128(align16(reg(c, s0) + 16u), c.r[v0]);
                    li(c, v0, sp0 + 1152u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st128(align16(reg(c, s0) + 32u), c.r[v0]);
                    li(c, v0, sp0 + 1168u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    c.budget -= 22;
                    st128(align16(reg(c, s0) + 48u), c.r[v0]);
                }
            } else {
                c.budget -= 2;
                li(c, a0, sp0 + 288u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00345968u);
                c.r[a1].sd[0] = sx(0x00480000u);
                li(c, a0, sp0 + 288u);
                c.budget -= 4;
                li(c, a1, reg(c, a1) - 26176u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00345978u);
                c.r[a1].d[0] = c.r[v0].d[0];
                c.budget -= 3;
                li(c, a0, sp0 + 928u); CALL(fn::mat4_copy_00137CA0, 0x00345984u);
                li(c, a0, sp0 + 544u);
                c.r[a1].d[0] = c.r[s0].d[0];
                c.budget -= 4;
                li(c, a2, sp0 + 928u); CALL(fn::mat4_multiply_00322740, 0x00345994u);
                c.budget -= 2;
                li(c, a0, sp0 + 992u); CALL(fn::mat4_set_identity_00322CE0, 0x0034599Cu);
                li(c, v0, sp0 + 544u);
                li(c, a2, sp0 + 992u);
                ld128(align16(reg(c, v0)), c.r[a1]);
                ld128(align16(reg(c, v0) + 16u), c.r[a0]);
                ld128(align16(reg(c, v0) + 32u), c.r[v1]);
                st128(align16(reg(c, a2)), c.r[a1]);
                st128(align16(reg(c, a2) + 16u), c.r[a0]);
                ld128(align16(reg(c, v0) + 48u), c.r[v0]);
                st128(align16(reg(c, a2) + 32u), c.r[v1]);
                st128(align16(reg(c, a2) + 48u), c.r[v0]);
                ld128(align16(sp0 + 992u), c.r[v0]);
                st128(align16(reg(c, s0)), c.r[v0]);
                li(c, v0, sp0 + 1008u);
                ld128(align16(reg(c, v0)), c.r[v0]);
                st128(align16(reg(c, s0) + 16u), c.r[v0]);
                li(c, v0, sp0 + 1024u);
                ld128(align16(reg(c, v0)), c.r[v0]);
                st128(align16(reg(c, s0) + 32u), c.r[v0]);
                li(c, v0, sp0 + 1040u);
                ld128(align16(reg(c, v0)), c.r[v0]);
                st128(align16(reg(c, s0) + 48u), c.r[v0]);
                c.budget -= 21;
            }
            li(c, v1, ld32(reg(c, s4) + efecto_por_entradas::entradas));
            ld128(align16(reg(c, s0)), c.r[v0]);
            li(c, v1, reg(c, v1) + reg(c, s5));
            st128(align16(reg(c, v1) + 176u), c.r[v0]);
            li(c, a0, reg(c, v1) + 176u);
            ld128(align16(reg(c, s0) + 16u), c.r[v0]);
            st128(align16(reg(c, v1) + 192u), c.r[v0]);
            ld128(align16(reg(c, s0) + 32u), c.r[v0]);
            st128(align16(reg(c, v1) + 208u), c.r[v0]);
            ld128(align16(reg(c, s0) + 48u), c.r[v0]);
            c.budget -= 12;
            st128(align16(reg(c, v1) + 224u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00345A20u);
            c.budget -= 2;
            { const bool t = 0ull == 0ull; li(c, s2, reg(c, s2) + 1u);  if (t) { YIELD_AT(0x00345820u); goto L_00345820; } }
        }
    }
    li(c, v0, reg(c, s2) << 2);
    li(c, v0, reg(c, v0) + reg(c, s2));
    li(c, a2, ld32(reg(c, s4) + efecto_por_entradas::entradas));
    li(c, v0, reg(c, v0) << 1);
    c.r[a0].sd[0] = sx(f32(8.0f));
    li(c, v1, reg(c, v0) + reg(c, s2));
    li(c, a1, 64u);
    c.r[v0].sd[0] = sx(0x3C230000u);
    li(c, s5, reg(c, v1) << 6);
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;  // = 0.01f
    c.f[12] = reg(c, a0);
    c.r[v0].sd[0] = sx(f32(2.0f));
    c.f[13] = reg(c, v1);
    li(c, a0, reg(c, a2) + reg(c, s5));
    c.f[14] = reg(c, v0);
    c.budget -= 17;
    li(c, a2, sp0 + 1184u); CALL(fn::particle_construct_entry_array_00342C30, 0x00345A6Cu);
    c.budget -= 2;
    li(c, a0, sp0 + 224u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00345A74u);
    c.r[a1].sd[0] = sx(0x00480000u);
    li(c, a0, sp0 + 224u);
    c.budget -= 4;
    li(c, a1, reg(c, a1) - 26160u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00345A84u);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 800u); CALL(fn::mat4_copy_00137CA0, 0x00345A90u);
    li(c, a0, sp0 + 480u);
    c.r[a1].d[0] = c.r[s0].d[0];
    c.budget -= 4;
    li(c, a2, sp0 + 800u); CALL(fn::mat4_multiply_00322740, 0x00345AA0u);
    c.budget -= 2;
    li(c, a0, sp0 + 864u); CALL(fn::mat4_set_identity_00322CE0, 0x00345AA8u);
    li(c, v0, sp0 + 480u);
    li(c, a2, sp0 + 864u);
    ld128(align16(reg(c, v0)), c.r[a1]);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a2)), c.r[a1]);
    st128(align16(reg(c, a2) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a2) + 32u), c.r[v1]);
    st128(align16(reg(c, a2) + 48u), c.r[v0]);
    li(c, v1, ld32(reg(c, s4) + efecto_por_entradas::entradas));
    ld128(align16(sp0 + 864u), c.r[v0]);
    li(c, v1, reg(c, v1) + reg(c, s5));
    st128(align16(reg(c, v1) + 176u), c.r[v0]);
    li(c, a0, reg(c, v1) + 176u);
    li(c, v0, sp0 + 880u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    st128(align16(reg(c, v1) + 192u), c.r[v0]);
    li(c, v0, sp0 + 896u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    st128(align16(reg(c, v1) + 208u), c.r[v0]);
    li(c, v0, sp0 + 912u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    c.budget -= 25;
    st128(align16(reg(c, v1) + 224u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00345B0Cu);
    li(c, a2, reg(c, s2) + 1u);
    c.r[v1].sd[0] = sx(f32(8.0f));
    li(c, v0, reg(c, a2) << 2);
    li(c, a0, ld32(reg(c, s4) + efecto_por_entradas::entradas));
    li(c, a1, reg(c, v0) + reg(c, a2));
    c.f[12] = reg(c, v1);
    c.r[v0].sd[0] = sx(0x3C230000u);
    li(c, v1, reg(c, a1) << 1);
    li(c, a1, reg(c, v1) + reg(c, a2));
    c.r[v1].d[0] = c.r[v0].d[0] | 55050ull;  // = 0.01f
    li(c, s5, reg(c, a1) << 6);
    c.r[v0].sd[0] = sx(f32(1.5f));
    li(c, a0, reg(c, a0) + reg(c, s5));
    c.f[13] = reg(c, v1);
    li(c, a1, 64u);
    c.f[14] = reg(c, v0);
    c.budget -= 18;
    li(c, a2, sp0 + 1184u); CALL(fn::particle_construct_entry_array_00342C30, 0x00345B54u);
    c.budget -= 2;
    li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00345B5Cu);
    c.r[a1].sd[0] = sx(0x00480000u);
    li(c, a0, sp0 + 160u);
    c.budget -= 4;
    li(c, a1, reg(c, a1) - 26144u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00345B6Cu);
    c.r[a1].d[0] = c.r[v0].d[0];
    c.budget -= 3;
    li(c, a0, sp0 + 672u); CALL(fn::mat4_copy_00137CA0, 0x00345B78u);
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a0, sp0 + 416u);
    c.budget -= 4;
    li(c, a2, sp0 + 672u); CALL(fn::mat4_multiply_00322740, 0x00345B88u);
    c.budget -= 2;
    li(c, a0, sp0 + 736u); CALL(fn::mat4_set_identity_00322CE0, 0x00345B90u);
    li(c, v0, sp0 + 416u);
    li(c, a2, sp0 + 736u);
    ld128(align16(reg(c, v0)), c.r[a1]);
    ld128(align16(reg(c, v0) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 32u), c.r[v1]);
    st128(align16(reg(c, a2)), c.r[a1]);
    st128(align16(reg(c, a2) + 16u), c.r[a0]);
    ld128(align16(reg(c, v0) + 48u), c.r[v0]);
    st128(align16(reg(c, a2) + 32u), c.r[v1]);
    st128(align16(reg(c, a2) + 48u), c.r[v0]);
    li(c, v1, ld32(reg(c, s4) + efecto_por_entradas::entradas));
    ld128(align16(sp0 + 736u), c.r[v0]);
    li(c, v1, reg(c, v1) + reg(c, s5));
    st128(align16(reg(c, v1) + 176u), c.r[v0]);
    li(c, a0, reg(c, v1) + 176u);
    li(c, v0, sp0 + 752u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    st128(align16(reg(c, v1) + 192u), c.r[v0]);
    li(c, v0, sp0 + 768u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    st128(align16(reg(c, v1) + 208u), c.r[v0]);
    li(c, v0, sp0 + 784u);
    ld128(align16(reg(c, v0)), c.r[v0]);
    c.budget -= 25;
    st128(align16(reg(c, v1) + 224u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00345BF4u);
    c.budget -= 2;
    { const bool t = 0ull == 0ull; li(c, s2, reg(c, s2) + 2u);  if (t) { YIELD_AT(0x00345820u); goto L_00345820; } }
}

// FUN_00345FB0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_eleven_sprites_b_00345FB0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x00345FDCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00346028u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x00346030u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x00346064u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x00345FE4u);
        }
    }
    st32(reg(c, s2) + efecto_once_sprites_b::grupo_sprites, reg(c, s0));
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 208u, reg(c, v1));
    st32(sp0 + 220u, reg(c, v0));
    st32(sp0 + 212u, reg(c, v1));
    st32(sp0 + 216u, reg(c, v1));
    li(c, a0, ld32(reg(c, s2) + efecto_once_sprites_b::grupo_sprites));
    c.budget -= 10;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x0034600Cu);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00346084u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00346090u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x0034609Cu);
        li(c, v1, ld32(reg(c, s2) + efecto_once_sprites_b::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x003460C8u);
        c.budget -= 2;
        YIELD_AT(0x00346018u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_003463D0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_half_scale_a_003463D0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x003463FCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00346458u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x00346460u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x00346494u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x00346404u);
        }
    }
    st32(reg(c, s2) + efecto_media_escala_a::grupo_sprites, reg(c, s0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 208u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.r[v0].sd[0] = sx(0x3F190000u);
    st32(sp0 + 212u, reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.6f
    st32(sp0 + 216u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 220u, reg(c, v0));
    li(c, a0, ld32(reg(c, s2) + efecto_media_escala_a::grupo_sprites));
    c.budget -= 14;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x0034643Cu);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003464B4u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x003464C0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x003464CCu);
        li(c, v1, ld32(reg(c, s2) + efecto_media_escala_a::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x003464F8u);
        c.budget -= 2;
        YIELD_AT(0x00346448u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_00346760: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_half_scale_b_00346760(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x0034678Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x003467E8u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x003467F0u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x00346824u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x00346794u);
        }
    }
    st32(reg(c, s2) + efecto_media_escala_b::grupo_sprites, reg(c, s0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 208u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.r[v0].sd[0] = sx(0x3F190000u);
    st32(sp0 + 212u, reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.6f
    st32(sp0 + 216u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 220u, reg(c, v0));
    li(c, a0, ld32(reg(c, s2) + efecto_media_escala_b::grupo_sprites));
    c.budget -= 14;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x003467CCu);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00346844u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00346850u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x0034685Cu);
        li(c, v1, ld32(reg(c, s2) + efecto_media_escala_b::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00346888u);
        c.budget -= 2;
        YIELD_AT(0x003467D8u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_00346B90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 340E80; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool update_four_part_effect_and_scroll_offsets_00346B90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0];
    li(c, a0, ld32(reg(c, a0) + particulas_cinco_partes::parte_primera));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 92u));
    c.budget -= 10;
    c.f[20] = c.f[12]; VCALL(0x00346BB8u);
    li(c, a0, ld32(reg(c, s0) + particulas_cinco_partes::parte_segunda));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, a0) + 68u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        st32(reg(c, a0) + 68u, c.f[0]);
        c.f[1] = ld32(reg(c, a0) + 72u);
        c.f[0] = ld32(reg(c, a0) + 68u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, a0) + 68u, c.f[0]);
            YIELD_AT(0x00346BE4u);
        }
        c.f[1] = ld32(reg(c, a0) + 68u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[0] = ld32(reg(c, a0) + 72u);
        st32(sp0 + 72u, 0u);
        st32(sp0 + 76u, reg(c, v1));
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 64u, c.f[0]);
        st32(sp0 + 68u, c.f[0]);
        ld128(align16(sp0 + 64u), c.r[v1]);
        st128(align16(reg(c, a0) + 48u), c.r[v1]);
        c.budget -= 10;
    }
    li(c, a0, ld32(reg(c, s0) + particulas_cinco_partes::parte_tercera));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, a0) + 68u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        st32(reg(c, a0) + 68u, c.f[0]);
        c.f[1] = ld32(reg(c, a0) + 72u);
        c.f[0] = ld32(reg(c, a0) + 68u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, a0) + 68u, c.f[0]);
            YIELD_AT(0x00346C38u);
        }
        c.f[1] = ld32(reg(c, a0) + 68u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[0] = ld32(reg(c, a0) + 72u);
        st32(sp0 + 56u, 0u);
        st32(sp0 + 60u, reg(c, v1));
        c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        c.f[0] = c.f[0] ^ fp::kSign;
        st32(sp0 + 48u, c.f[0]);
        st32(sp0 + 52u, c.f[0]);
        ld128(align16(sp0 + 48u), c.r[v1]);
        st128(align16(reg(c, a0) + 48u), c.r[v1]);
        c.budget -= 11;
    }
    li(c, a0, ld32(reg(c, s0) + particulas_cinco_partes::parte_cuarta));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[12] = c.f[20]; CALL(fn::stage_node_randomize_and_orient_matrix_00340E80, 0x00346C78u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 32u);
    } else {
        c.r[ra].d[0] = ld64(sp0 + 32u);
        c.budget -= 1;
    }
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(80);
}

// FUN_00346D20: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 127558, 127840, 17C680, 322CE0, 334FD0, 3414E0, 341790. Evidencia: traduccion. Confianza: baja.
bool stage_particle_parts_build_five_a_00346D20(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, s5));
    c.r[a0].sd[0] = sx(0x00480000u);
    c.budget -= 17;
    li(c, a0, reg(c, a0) - 26040u); CALL(fn::libc_strlen_00127558, 0x00346D64u);
    c.r[s4].d[0] = c.r[v0].d[0];
    c.r[s0].d[0] = 0ull;
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 26040u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x00346D9Cu);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, s0, reg(c, s0) + 1u);
                    c.budget -= 1;
                }
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 112u);
                if (again) { YIELD_AT(0x00346D80u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x3F610000u);
    st32(sp0 + 240u, reg(c, v0));
    li(c, a0, 704u);
    c.r[v0].sd[0] = sx(0x3F410000u);
    st32(sp0 + 244u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F7F0000u);
    st32(sp0 + 248u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F5F0000u);
    st32(sp0 + 252u, reg(c, v0));
    li(c, v0, 80u);
    st8(sp0 + 268u, u8(reg(c, v0)));
    li(c, v0, 112u);
    st8(sp0 + 269u, u8(reg(c, v0)));
    li(c, v0, 128u);
    st8(sp0 + 270u, u8(reg(c, v0)));
    c.budget -= 17;
    st8(sp0 + 271u, u8(reg(c, v0))); CALL(fn::operator_new_00100590, 0x00346E04u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0017C680, 0x00346ED8u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a1, 128u);
            li(c, v1, reg(c, v1) - 9424u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual, reg(c, v1));
            li(c, v0, reg(c, v0) - 9388u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_movimiento, reg(c, v0));
            li(c, v1, reg(c, v1) - 9368u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 9328u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_instancia, reg(c, v1));
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_hijo, reg(c, v0));
            li(c, a0, reg(c, s1) + objeto_escena_con_hijo::color_rgba);
            st32(reg(c, s1) + 672u, 0u);
            c.r[a2].d[0] = c.r[a1].d[0];
            st32(reg(c, s1) + 676u, 0u);
            c.r[a3].d[0] = c.r[a1].d[0];
            c.r[t0].d[0] = c.r[a1].d[0];
            c.budget -= 21;
            st16(reg(c, s1) + 680u, u16(0u)); CALL(fn::stage_set_four_bytes_return_self_00334FD0, 0x00346F2Cu);
            st8(reg(c, s1) + 688u, u8(0u));
            c.budget -= 3;
            st8(reg(c, s1) + 689u, u8(0u));
            YIELD_AT(0x00346E0Cu);
        }
    }
    st32(reg(c, s6) + particulas_cinco_partes::parte_primera, reg(c, s1));
    c.r[v0].sd[0] = sx(f32(20.0f));
    li(c, a0, ld32(reg(c, s6) + particulas_cinco_partes::parte_primera));
    c.f[12] = reg(c, v0);
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 240u);
    li(c, a3, sp0 + 268u);
    li(c, t0, 64u);
    c.budget -= 10;
    li(c, t1, 128u); CALL(fn::particle_construct_random_frame_set_00341790, 0x00346E34u);
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[s3].d[0] = 0ull;
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s0].d[0] = 0ull;
            li(c, s7, sp0 + 228u);
            li(c, s8, sp0 + 232u);
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 26040u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, s1, reg(c, v0) + reg(c, s0));
                c.budget -= 7;
                li(c, a1, reg(c, s1) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x00346E70u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    c.budget -= 2;
                    li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x00346F40u);
                    ld128(align16(reg(c, s1)), c.r[v0]);
                    li(c, a0, sp0 + 160u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.r[a1].d[0] = c.r[s3].d[0];
                    st128(align16(reg(c, a0)), c.r[v0]);
                    ld128(align16(reg(c, s1) + 16u), c.r[v0]);
                    st128(align16(reg(c, a0) + 16u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 32u), c.r[v0]);
                    st128(align16(reg(c, a0) + 32u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
                    st128(align16(reg(c, a0) + 48u), c.r[v0]);
                    li(c, v0, sp0 + 236u);
                    st32(sp0 + 224u, 0u);
                    st32(reg(c, v0), reg(c, v1));
                    li(c, v0, sp0 + 208u);
                    st32(reg(c, s7), 0u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st32(reg(c, s8), 0u);
                    st128(align16(sp0 + 224u), c.r[v0]);
                    li(c, a0, ld32(reg(c, s6) + particulas_cinco_partes::parte_primera));
                    c.budget -= 22;
                    li(c, a2, sp0 + 224u); CALL(fn::build_and_apply_003414E0, 0x00346F98u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, s3, reg(c, s3) + 1u);  if (t) { YIELD_AT(0x00346E78u); goto L_00346E78; } }
                }
L_00346E78:;
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 112u);
                if (again) { YIELD_AT(0x00346E54u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, 80u); CALL(fn::operator_new_00100590, 0x00346E98u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00346FA8u);
            st32(reg(c, s0) + 64u, 0u);
            st32(reg(c, s0) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s0) + 72u, 0u);
            YIELD_AT(0x00346EA0u);
        }
    }
    li(c, a0, 80u);
    c.budget -= 3;
    st32(reg(c, s6) + particulas_cinco_partes::parte_segunda, reg(c, s0)); CALL(fn::operator_new_00100590, 0x00346EACu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00346FC0u);
            st32(reg(c, s0) + 64u, 0u);
            st32(reg(c, s0) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s0) + 72u, 0u);
            YIELD_AT(0x00346EB4u);
        }
    }
    li(c, a0, 256u);
    c.budget -= 3;
    st32(reg(c, s6) + particulas_cinco_partes::parte_tercera, reg(c, s0)); CALL(fn::operator_new_00100590, 0x00346EC0u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            st32(reg(c, s0), 0u);
            li(c, a0, reg(c, s0) + 16u);
            c.budget -= 4;
            st32(reg(c, s0) + 4u, 0u); CALL(fn::mat4_set_identity_00322CE0, 0x00346FE0u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 80u); CALL(fn::mat4_set_identity_00322CE0, 0x00346FE8u);
            st32(reg(c, s0) + 144u, 0u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(reg(c, s0) + 148u, 0u);
            li(c, a0, reg(c, s0) + 176u);
            st32(reg(c, s0) + 152u, 0u);
            st32(reg(c, s0) + 156u, reg(c, v0));
            st32(reg(c, s0) + 160u, 0u);
            st32(reg(c, s0) + 164u, 0u);
            st32(reg(c, s0) + 168u, 0u);
            c.budget -= 11;
            st32(reg(c, s0) + 172u, reg(c, v0)); CALL(fn::mat4_set_identity_00322CE0, 0x00347014u);
            c.budget -= 2;
            YIELD_AT(0x00346EC8u);
        }
    }
    c.budget -= 2;
    st32(reg(c, s6) + particulas_cinco_partes::parte_cuarta, reg(c, s0));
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
    RETURN_FRAME(272);
}

// FUN_00347300: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CE70, 340D10; 2 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_effect_cycle_fade_with_cosine_00347300(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 96u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st32(sp0, c.f[20]);
    li(c, s0, ld32(reg(c, a0) + efecto_fundido_coseno::nodo_fundido));
    c.budget -= 9;
    { const bool t = c.r[s0].d[0] == 0ull; c.f[20] = c.f[12];
        if (!t) {
            c.f[0] = ld32(reg(c, s0) + 68u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
            st32(reg(c, s0) + 68u, c.f[0]);
            c.f[1] = ld32(reg(c, s0) + 72u);
            c.f[0] = ld32(reg(c, s0) + 68u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                c.budget -= 3;
                st32(reg(c, s0) + 68u, c.f[0]);
                YIELD_AT(0x00347344u);
            }
            c.f[1] = ld32(reg(c, s0) + 68u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[0] = ld32(reg(c, s0) + 72u);
            st32(sp0 + 72u, 0u);
            st32(sp0 + 76u, reg(c, v1));
            c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            st32(sp0 + 64u, c.f[3]);
            st32(sp0 + 68u, c.f[3]);
            ld128(align16(sp0 + 64u), c.r[v1]);
            st128(align16(reg(c, s0) + 48u), c.r[v1]);
            li(c, v1, ld32(reg(c, s0) + 64u));
            c.budget -= 13;
            if (c.r[v1].d[0] != 0ull) {
                c.r[v0].sd[0] = sx(0x40490000u);
                c.r[v1].sd[0] = sx(f32(2.0f));
                c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
                c.f[1] = reg(c, v0);
                c.f[2] = reg(c, v1);
                c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
                c.r[v0].sd[0] = sx(f32(4.0f));
                c.f[1] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
                c.f[0] = reg(c, v0);
                c.budget -= 12;
                c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::libm_cosf_0011CE70, 0x003473A8u);
                c.r[v1].sd[0] = sx(f32(1.0f));
                c.r[v0].sd[0] = sx(f32(4.0f));
                c.f[2] = reg(c, v1);
                st32(sp0 + 80u, reg(c, v1));
                c.f[1] = reg(c, v0);
                st32(sp0 + 84u, reg(c, v1));
                c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
                st32(sp0 + 88u, reg(c, v1));
                c.r[v0].sd[0] = sx(f32(0.5f));
                c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
                c.f[0] = reg(c, v0);
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
                st32(sp0 + 92u, c.f[0]);
                li(c, a0, ld32(reg(c, s0) + 64u));
                li(c, t9, ld32(reg(c, a0) + 276u));
                li(c, t9, ld32(reg(c, t9) + 64u));
                c.budget -= 19;
                li(c, a1, sp0 + 80u); VCALL(0x003473F4u);
            }
        }
    }
    li(c, a0, ld32(reg(c, s1) + efecto_fundido_coseno::particulas_sprite));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 92u));
        c.budget -= 4;
        c.f[12] = c.f[20]; VCALL(0x00347410u);
    }
    li(c, a0, ld32(reg(c, s1) + efecto_fundido_coseno::temporizador_ciclo));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[12] = c.f[20]; CALL(fn::effect_cycle_timer_and_fade_value_00340D10, 0x00347424u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 48u);
    } else {
        c.r[ra].d[0] = ld64(sp0 + 48u);
        c.budget -= 1;
    }
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(96);
}

// FUN_00347E00: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 322CE0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_node_and_sprites_00347E00(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 80u); CALL(fn::operator_new_00100590, 0x00347E2Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00347E9Cu);
            st32(reg(c, s0) + 64u, 0u);
            st32(reg(c, s0) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s0) + 72u, 0u);
            YIELD_AT(0x00347E34u);
        }
    }
    li(c, a0, 288u);
    c.budget -= 3;
    st32(reg(c, s2) + efecto_nodo_y_sprites::nodo_matriz, reg(c, s0)); CALL(fn::operator_new_00100590, 0x00347E40u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00347EB4u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x00347EBCu);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x00347EF0u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x00347E48u);
        }
    }
    st32(reg(c, s2) + efecto_nodo_y_sprites::grupo_sprites, reg(c, s0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 208u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.r[v0].sd[0] = sx(0x3F190000u);
    st32(sp0 + 212u, reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.6f
    st32(sp0 + 216u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 220u, reg(c, v0));
    li(c, a0, ld32(reg(c, s2) + efecto_nodo_y_sprites::grupo_sprites));
    c.budget -= 14;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x00347E80u);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00347F10u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00347F1Cu);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x00347F28u);
        li(c, v1, ld32(reg(c, s2) + efecto_nodo_y_sprites::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00347F54u);
        c.budget -= 2;
        YIELD_AT(0x00347E8Cu);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_00348220: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 11CE70, 340E80; 3 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_node_oscillate_cosine_and_orient_00348220(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 128u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st32(sp0, c.f[20]);
    li(c, a0, ld32(reg(c, a0) + particulas_escenario::parte_primera));
    li(c, t9, ld32(reg(c, a0) + 16u));
    li(c, t9, ld32(reg(c, t9) + 92u));
    c.budget -= 11;
    c.f[20] = c.f[12]; VCALL(0x0034824Cu);
    li(c, s0, ld32(reg(c, s1) + particulas_escenario::parte_segunda));
    c.budget -= 3;
    if (c.r[s0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, s0) + 68u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        st32(reg(c, s0) + 68u, c.f[0]);
        c.f[1] = ld32(reg(c, s0) + 72u);
        c.f[0] = ld32(reg(c, s0) + 68u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, s0) + 68u, c.f[0]);
            YIELD_AT(0x00348278u);
        }
        c.f[1] = ld32(reg(c, s0) + 68u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[0] = ld32(reg(c, s0) + 72u);
        st32(sp0 + 104u, 0u);
        st32(sp0 + 108u, reg(c, v1));
        c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 96u, c.f[3]);
        st32(sp0 + 100u, c.f[3]);
        ld128(align16(sp0 + 96u), c.r[v1]);
        st128(align16(reg(c, s0) + 48u), c.r[v1]);
        li(c, v1, ld32(reg(c, s0) + 64u));
        c.budget -= 13;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v1].sd[0] = sx(f32(2.0f));
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.f[2] = reg(c, v1);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
            c.r[v0].sd[0] = sx(f32(4.0f));
            c.f[1] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = reg(c, v0);
            c.budget -= 12;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::libm_cosf_0011CE70, 0x003482DCu);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.r[v0].sd[0] = sx(f32(4.0f));
            c.f[2] = reg(c, v1);
            st32(sp0 + 112u, reg(c, v1));
            c.f[1] = reg(c, v0);
            st32(sp0 + 116u, reg(c, v1));
            c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            st32(sp0 + 120u, reg(c, v1));
            c.r[v0].sd[0] = sx(f32(0.5f));
            c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = reg(c, v0);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32(sp0 + 124u, c.f[0]);
            li(c, a0, ld32(reg(c, s0) + 64u));
            li(c, t9, ld32(reg(c, a0) + 276u));
            li(c, t9, ld32(reg(c, t9) + 64u));
            c.budget -= 19;
            li(c, a1, sp0 + 112u); VCALL(0x00348328u);
        }
    }
    li(c, s0, ld32(reg(c, s1) + particulas_escenario::parte_tercera));
    c.budget -= 3;
    if (c.r[s0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, s0) + 68u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        st32(reg(c, s0) + 68u, c.f[0]);
        c.f[1] = ld32(reg(c, s0) + 72u);
        c.f[0] = ld32(reg(c, s0) + 68u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, s0) + 68u, c.f[0]);
            YIELD_AT(0x00348354u);
        }
        c.f[1] = ld32(reg(c, s0) + 68u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[0] = ld32(reg(c, s0) + 72u);
        st32(sp0 + 72u, 0u);
        st32(sp0 + 76u, reg(c, v1));
        c.f[3] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
        st32(sp0 + 64u, c.f[3]);
        st32(sp0 + 68u, c.f[3]);
        ld128(align16(sp0 + 64u), c.r[v1]);
        st128(align16(reg(c, s0) + 48u), c.r[v1]);
        li(c, v1, ld32(reg(c, s0) + 64u));
        c.budget -= 13;
        if (c.r[v1].d[0] != 0ull) {
            c.r[v0].sd[0] = sx(0x40490000u);
            c.r[v1].sd[0] = sx(f32(2.0f));
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
            c.f[1] = reg(c, v0);
            c.f[2] = reg(c, v1);
            c.f[1] = fp::ee::mul(c.fcr31, c.f[1], c.f[3]);
            c.r[v0].sd[0] = sx(f32(4.0f));
            c.f[1] = fp::ee::mul(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = reg(c, v0);
            c.budget -= 12;
            c.f[12] = fp::ee::mul(c.fcr31, c.f[0], c.f[1]); CALL(fn::libm_cosf_0011CE70, 0x003483B8u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.r[v0].sd[0] = sx(f32(4.0f));
            c.f[2] = reg(c, v1);
            st32(sp0 + 80u, reg(c, v1));
            c.f[1] = reg(c, v0);
            st32(sp0 + 84u, reg(c, v1));
            c.f[0] = fp::ee::add(c.fcr31, c.f[2], c.f[0]);
            st32(sp0 + 88u, reg(c, v1));
            c.r[v0].sd[0] = sx(f32(0.5f));
            c.f[1] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
            c.f[0] = reg(c, v0);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[1]);
            st32(sp0 + 92u, c.f[0]);
            li(c, a0, ld32(reg(c, s0) + 64u));
            li(c, t9, ld32(reg(c, a0) + 276u));
            li(c, t9, ld32(reg(c, t9) + 64u));
            c.budget -= 19;
            li(c, a1, sp0 + 80u); VCALL(0x00348404u);
        }
    }
    li(c, a0, ld32(reg(c, s1) + particulas_escenario::parte_cuarta));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[12] = c.f[20]; CALL(fn::stage_node_randomize_and_orient_matrix_00340E80, 0x00348418u);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 48u);
    } else {
        c.r[ra].d[0] = ld64(sp0 + 48u);
        c.budget -= 1;
    }
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(128);
}

// FUN_003484C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 127558, 127840, 17C680, 322CE0, 334FD0, 3414E0, 341790. Evidencia: traduccion. Confianza: baja.
bool stage_particle_parts_build_five_b_003484C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, s5));
    c.r[a0].sd[0] = sx(0x00480000u);
    c.budget -= 17;
    li(c, a0, reg(c, a0) - 25904u); CALL(fn::libc_strlen_00127558, 0x00348504u);
    c.r[s4].d[0] = c.r[v0].d[0];
    c.r[s0].d[0] = 0ull;
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 25904u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x0034853Cu);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, s0, reg(c, s0) + 1u);
                    c.budget -= 1;
                }
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 112u);
                if (again) { YIELD_AT(0x00348520u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x3F410000u);
    st32(sp0 + 240u, reg(c, v0));
    c.r[v1].sd[0] = sx(0x3F5F0000u);
    st32(sp0 + 244u, reg(c, v0));
    li(c, a0, 704u);
    li(c, v0, 80u);
    st32(sp0 + 248u, reg(c, v1));
    st8(sp0 + 268u, u8(reg(c, v0)));
    li(c, v0, 112u);
    st32(sp0 + 252u, reg(c, v1));
    st8(sp0 + 269u, u8(reg(c, v0)));
    li(c, v0, 128u);
    st8(sp0 + 270u, u8(reg(c, v0)));
    c.budget -= 15;
    st8(sp0 + 271u, u8(reg(c, v0))); CALL(fn::operator_new_00100590, 0x0034859Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0017C680, 0x00348670u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a1, 128u);
            li(c, v1, reg(c, v1) - 9424u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual, reg(c, v1));
            li(c, v0, reg(c, v0) - 9388u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_movimiento, reg(c, v0));
            li(c, v1, reg(c, v1) - 9368u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 9328u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_instancia, reg(c, v1));
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_hijo, reg(c, v0));
            li(c, a0, reg(c, s1) + objeto_escena_con_hijo::color_rgba);
            st32(reg(c, s1) + 672u, 0u);
            c.r[a2].d[0] = c.r[a1].d[0];
            st32(reg(c, s1) + 676u, 0u);
            c.r[a3].d[0] = c.r[a1].d[0];
            c.r[t0].d[0] = c.r[a1].d[0];
            c.budget -= 21;
            st16(reg(c, s1) + 680u, u16(0u)); CALL(fn::stage_set_four_bytes_return_self_00334FD0, 0x003486C4u);
            st8(reg(c, s1) + 688u, u8(0u));
            c.budget -= 3;
            st8(reg(c, s1) + 689u, u8(0u));
            YIELD_AT(0x003485A4u);
        }
    }
    st32(reg(c, s6) + particulas_escenario::parte_primera, reg(c, s1));
    c.r[v0].sd[0] = sx(f32(20.0f));
    li(c, a0, ld32(reg(c, s6) + particulas_escenario::parte_primera));
    c.f[12] = reg(c, v0);
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 240u);
    li(c, a3, sp0 + 268u);
    li(c, t0, 64u);
    c.budget -= 10;
    li(c, t1, 128u); CALL(fn::particle_construct_random_frame_set_00341790, 0x003485CCu);
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[s3].d[0] = 0ull;
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s0].d[0] = 0ull;
            li(c, s7, sp0 + 228u);
            li(c, s8, sp0 + 232u);
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 25904u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, s1, reg(c, v0) + reg(c, s0));
                c.budget -= 7;
                li(c, a1, reg(c, s1) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x00348608u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    c.budget -= 2;
                    li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x003486D8u);
                    ld128(align16(reg(c, s1)), c.r[v0]);
                    li(c, a0, sp0 + 160u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.r[a1].d[0] = c.r[s3].d[0];
                    st128(align16(reg(c, a0)), c.r[v0]);
                    ld128(align16(reg(c, s1) + 16u), c.r[v0]);
                    st128(align16(reg(c, a0) + 16u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 32u), c.r[v0]);
                    st128(align16(reg(c, a0) + 32u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
                    st128(align16(reg(c, a0) + 48u), c.r[v0]);
                    li(c, v0, sp0 + 236u);
                    st32(sp0 + 224u, 0u);
                    st32(reg(c, v0), reg(c, v1));
                    li(c, v0, sp0 + 208u);
                    st32(reg(c, s7), 0u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st32(reg(c, s8), 0u);
                    st128(align16(sp0 + 224u), c.r[v0]);
                    li(c, a0, ld32(reg(c, s6) + particulas_escenario::parte_primera));
                    c.budget -= 22;
                    li(c, a2, sp0 + 224u); CALL(fn::build_and_apply_003414E0, 0x00348730u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, s3, reg(c, s3) + 1u);  if (t) { YIELD_AT(0x00348610u); goto L_00348610; } }
                }
L_00348610:;
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 112u);
                if (again) { YIELD_AT(0x003485ECu); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, 80u); CALL(fn::operator_new_00100590, 0x00348630u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00348740u);
            st32(reg(c, s0) + 64u, 0u);
            st32(reg(c, s0) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s0) + 72u, 0u);
            YIELD_AT(0x00348638u);
        }
    }
    li(c, a0, 80u);
    c.budget -= 3;
    st32(reg(c, s6) + particulas_escenario::parte_segunda, reg(c, s0)); CALL(fn::operator_new_00100590, 0x00348644u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::mat4_set_identity_00322CE0, 0x00348758u);
            st32(reg(c, s0) + 64u, 0u);
            st32(reg(c, s0) + 68u, 0u);
            c.budget -= 4;
            st32(reg(c, s0) + 72u, 0u);
            YIELD_AT(0x0034864Cu);
        }
    }
    li(c, a0, 256u);
    c.budget -= 3;
    st32(reg(c, s6) + particulas_escenario::parte_tercera, reg(c, s0)); CALL(fn::operator_new_00100590, 0x00348658u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            st32(reg(c, s0), 0u);
            li(c, a0, reg(c, s0) + 16u);
            c.budget -= 4;
            st32(reg(c, s0) + 4u, 0u); CALL(fn::mat4_set_identity_00322CE0, 0x00348778u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 80u); CALL(fn::mat4_set_identity_00322CE0, 0x00348780u);
            st32(reg(c, s0) + 144u, 0u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(reg(c, s0) + 148u, 0u);
            li(c, a0, reg(c, s0) + 176u);
            st32(reg(c, s0) + 152u, 0u);
            st32(reg(c, s0) + 156u, reg(c, v0));
            st32(reg(c, s0) + 160u, 0u);
            st32(reg(c, s0) + 164u, 0u);
            st32(reg(c, s0) + 168u, 0u);
            c.budget -= 11;
            st32(reg(c, s0) + 172u, reg(c, v0)); CALL(fn::mat4_set_identity_00322CE0, 0x003487ACu);
            c.budget -= 2;
            YIELD_AT(0x00348660u);
        }
    }
    c.budget -= 2;
    st32(reg(c, s6) + particulas_escenario::parte_cuarta, reg(c, s0));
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
    RETURN_FRAME(272);
}

// FUN_003488E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 160E00, 3189D0, 322740, 322CE0. Evidencia: traduccion. Confianza: baja.
bool stage_node_compose_rotated_offset_matrix_003488E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 960u); sp0 = reg(c, sp);
    st64(sp0 + 80u, c.r[ra].d[0]);
    st128(align16(sp0 + 64u), c.r[s3]);
    st128(align16(sp0 + 48u), c.r[s2]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    li(c, v1, ld32(reg(c, a0) + 32u));
    c.budget -= 10;
    { const bool t = c.r[v1].d[0] == 0ull; c.r[s3].d[0] = c.r[a0].d[0];
        if (!t) {
            c.f[1] = ld32(reg(c, s3) + nodo_escenario_giratorio::tiempo_ciclo_giro);
            c.r[v0].sd[0] = sx(f32(14400.0f));
            c.f[0] = reg(c, v0);
            c.f[1] = fp::ee::add(c.fcr31, c.f[1], c.f[12]);
            fpu_compare(c, fp::key(c.f[1]) < fp::key(c.f[0]));
            c.budget -= 8;
            { const bool t = (c.fcr31 & kFpuCondition) != 0; st32(reg(c, s3) + nodo_escenario_giratorio::tiempo_ciclo_giro, c.f[1]);
                if (!t) {
                    c.f[0] = fp::ee::sub(c.fcr31, c.f[1], c.f[0]);
                    st32(reg(c, s3) + nodo_escenario_giratorio::tiempo_ciclo_giro, c.f[0]);
                    c.budget -= 2;
                }
            }
            c.f[0] = ld32(reg(c, s3) + nodo_escenario_giratorio::tiempo_ciclo_giro);
            c.r[v0].sd[0] = sx(f32(14400.0f));
            c.f[1] = reg(c, v0);
            li(c, a0, sp0 + 880u);
            c.f[20] = fp::ee::div(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 9;
            CALL(fn::mat4_set_identity_00322CE0, 0x00348954u);
            c.budget -= 2;
            li(c, a0, sp0 + 880u); CALL(fn::mat4_set_identity_00322CE0, 0x0034895Cu);
            c.r[v1].sd[0] = sx(0x00480000u);
            c.r[v0].sd[0] = sx(0x00480000u);
            c.f[3] = ld32(reg(c, v1) - 25808u);
            li(c, a0, sp0 + 224u);
            c.f[2] = ld32(reg(c, v0) - 25804u);
            c.r[v1].sd[0] = sx(0x00480000u);
            c.r[v0].sd[0] = sx(0x00480000u);
            c.f[1] = ld32(reg(c, v1) - 25800u);
            c.f[0] = ld32(reg(c, v0) - 25796u);
            c.f[3] = c.f[3] ^ fp::kSign;
            c.f[2] = c.f[2] ^ fp::kSign;
            st32(sp0 + 736u, c.f[3]);
            st32(sp0 + 740u, c.f[2]);
            c.f[1] = c.f[1] ^ fp::kSign;
            st32(sp0 + 744u, c.f[1]);
            c.budget -= 17;
            st32(sp0 + 748u, c.f[0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003489A0u);
            li(c, a0, sp0 + 224u);
            c.budget -= 3;
            li(c, a1, sp0 + 736u); CALL(fn::set_vec4_48_return_object_00160E00, 0x003489ACu);
            c.r[a1].d[0] = c.r[v0].d[0];
            c.budget -= 3;
            li(c, a0, sp0 + 752u); CALL(fn::mat4_copy_00137CA0, 0x003489B8u);
            li(c, a0, sp0 + 416u);
            li(c, a1, sp0 + 880u);
            c.budget -= 4;
            li(c, a2, sp0 + 752u); CALL(fn::mat4_multiply_00322740, 0x003489C8u);
            c.budget -= 2;
            li(c, a0, sp0 + 816u); CALL(fn::mat4_set_identity_00322CE0, 0x003489D0u);
            li(c, v0, sp0 + 416u);
            li(c, t0, sp0 + 816u);
            ld128(align16(reg(c, v0)), c.r[a3]);
            li(c, s2, sp0 + 896u);
            ld128(align16(reg(c, v0) + 16u), c.r[a2]);
            li(c, s1, sp0 + 912u);
            ld128(align16(reg(c, v0) + 32u), c.r[a1]);
            li(c, s0, sp0 + 928u);
            ld128(align16(reg(c, v0) + 48u), c.r[v1]);
            li(c, a0, sp0 + 160u);
            st128(align16(reg(c, t0)), c.r[a3]);
            st128(align16(reg(c, t0) + 16u), c.r[a2]);
            st128(align16(reg(c, t0) + 32u), c.r[a1]);
            c.r[v0].sd[0] = sx(0x40C90000u);
            st128(align16(reg(c, t0) + 48u), c.r[v1]);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            ld128(align16(sp0 + 816u), c.r[a2]);
            c.f[0] = reg(c, v0);
            ld128(align16(sp0 + 832u), c.r[a1]);
            ld128(align16(sp0 + 848u), c.r[v1]);
            ld128(align16(sp0 + 864u), c.r[v0]);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
            st128(align16(sp0 + 880u), c.r[a2]);
            st128(align16(reg(c, s2)), c.r[a1]);
            st32(sp0 + 956u, c.f[0]);
            st128(align16(reg(c, s1)), c.r[v1]);
            c.budget -= 28;
            st128(align16(reg(c, s0)), c.r[v0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00348A40u);
            li(c, a0, sp0 + 160u);
            c.budget -= 3;
            li(c, a1, sp0 + 956u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x00348A4Cu);
            c.r[a1].d[0] = c.r[v0].d[0];
            c.budget -= 3;
            li(c, a0, sp0 + 608u); CALL(fn::mat4_copy_00137CA0, 0x00348A58u);
            li(c, a0, sp0 + 352u);
            li(c, a1, sp0 + 880u);
            c.budget -= 4;
            li(c, a2, sp0 + 608u); CALL(fn::mat4_multiply_00322740, 0x00348A68u);
            c.budget -= 2;
            li(c, a0, sp0 + 672u); CALL(fn::mat4_set_identity_00322CE0, 0x00348A70u);
            li(c, v0, sp0 + 352u);
            li(c, a3, sp0 + 672u);
            ld128(align16(reg(c, v0)), c.r[a2]);
            li(c, a0, sp0 + 96u);
            ld128(align16(reg(c, v0) + 16u), c.r[a1]);
            ld128(align16(reg(c, v0) + 32u), c.r[v1]);
            st128(align16(reg(c, a3)), c.r[a2]);
            st128(align16(reg(c, a3) + 16u), c.r[a1]);
            ld128(align16(reg(c, v0) + 48u), c.r[v0]);
            st128(align16(reg(c, a3) + 32u), c.r[v1]);
            ld128(align16(sp0 + 672u), c.r[a2]);
            ld128(align16(sp0 + 688u), c.r[a1]);
            ld128(align16(sp0 + 704u), c.r[v1]);
            st128(align16(reg(c, a3) + 48u), c.r[v0]);
            ld128(align16(sp0 + 720u), c.r[v0]);
            st128(align16(sp0 + 880u), c.r[a2]);
            st128(align16(reg(c, s2)), c.r[a1]);
            st128(align16(reg(c, s1)), c.r[v1]);
            c.budget -= 20;
            st128(align16(reg(c, s0)), c.r[v0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00348AC0u);
            c.r[a1].sd[0] = sx(0x00480000u);
            li(c, a0, sp0 + 96u);
            c.budget -= 4;
            li(c, a1, reg(c, a1) - 25808u); CALL(fn::set_vec4_48_return_object_00160E00, 0x00348AD0u);
            c.r[a1].d[0] = c.r[v0].d[0];
            c.budget -= 3;
            li(c, a0, sp0 + 480u); CALL(fn::mat4_copy_00137CA0, 0x00348ADCu);
            li(c, a0, sp0 + 288u);
            li(c, a1, sp0 + 880u);
            c.budget -= 4;
            li(c, a2, sp0 + 480u); CALL(fn::mat4_multiply_00322740, 0x00348AECu);
            c.budget -= 2;
            li(c, a0, sp0 + 544u); CALL(fn::mat4_set_identity_00322CE0, 0x00348AF4u);
            li(c, v0, sp0 + 288u);
            li(c, a2, sp0 + 544u);
            ld128(align16(reg(c, v0)), c.r[a1]);
            ld128(align16(reg(c, v0) + 16u), c.r[a0]);
            ld128(align16(reg(c, v0) + 32u), c.r[v1]);
            st128(align16(reg(c, a2)), c.r[a1]);
            st128(align16(reg(c, a2) + 16u), c.r[a0]);
            ld128(align16(reg(c, v0) + 48u), c.r[v0]);
            st128(align16(reg(c, a2) + 32u), c.r[v1]);
            ld128(align16(sp0 + 544u), c.r[a1]);
            ld128(align16(sp0 + 560u), c.r[a0]);
            ld128(align16(sp0 + 576u), c.r[v1]);
            st128(align16(reg(c, a2) + 48u), c.r[v0]);
            ld128(align16(sp0 + 592u), c.r[v0]);
            st128(align16(sp0 + 880u), c.r[a1]);
            st128(align16(reg(c, s2)), c.r[a0]);
            st128(align16(reg(c, s1)), c.r[v1]);
            st128(align16(reg(c, s0)), c.r[v0]);
            li(c, v1, ld32(reg(c, s3) + nodo_escenario_giratorio::objeto_destino));
            ld128(align16(sp0 + 880u), c.r[v0]);
            li(c, a0, ld32(reg(c, v1) + 4u));
            st128(align16(reg(c, a0)), c.r[v0]);
            ld128(align16(sp0 + 896u), c.r[v0]);
            st128(align16(reg(c, a0) + 16u), c.r[v0]);
            ld128(align16(sp0 + 912u), c.r[v0]);
            st128(align16(reg(c, a0) + 32u), c.r[v0]);
            ld128(align16(sp0 + 928u), c.r[v0]);
            c.budget -= 29;
            st128(align16(reg(c, a0) + 48u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00348B68u);
        }
    }
    c.r[ra].d[0] = ld64(sp0 + 80u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 64u), c.r[s3]);
    ld128(align16(sp0 + 48u), c.r[s2]);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 8;
    RETURN_FRAME(960);
}

// FUN_00348B90: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: ninguna. Evidencia: traduccion. Confianza: baja.
bool init_float_vector_pointer_record_00348B90(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    const std::uint32_t sp0 = reg(c, sp);
    ld128(align16(reg(c, a2)), c.r[v1]);
    st32(reg(c, a0), c.f[12]);
    st128(align16(reg(c, a0) + 16u), c.r[v1]);
    st32(reg(c, a0) + 32u, reg(c, a1));
    c.budget -= 6;
    { const std::uint32_t to = reg(c, ra); st32(reg(c, a0) + 36u, 0u);  c.pc = to; return true; }
}

// FUN_00348BE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 127840, 1B95B0, 3432C0; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_sprite_groups_set_mode_once_00348BE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 112u); sp0 = reg(c, sp);
    c.r[v1].sd[0] = sx(f32(14400.0f));
    st64(sp0 + 96u, c.r[ra].d[0]);
    c.r[v0].sd[0] = sx(0x00480000u);
    st128(align16(sp0 + 80u), c.r[s5]);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    li(c, a2, ld32(reg(c, a0)));
    li(c, a1, ld32(reg(c, a0) + 8u));
    li(c, a2, ld32(reg(c, a2) + 360u));
    st32(reg(c, a1), reg(c, v1));
    ld128(align16(reg(c, v0) - 25808u), c.r[v0]);
    st128(align16(reg(c, a1) + 16u), c.r[v0]);
    st32(reg(c, a1) + 32u, reg(c, a2));
    st32(reg(c, a1) + 36u, 0u);
    li(c, v0, ld32(reg(c, a0)));
    c.budget -= 22;
    li(c, a0, ld32(reg(c, v0) + 364u)); CALL(fn::fill_three_part_batches_once_001B95B0, 0x00348C38u);
    li(c, a1, ld32(reg(c, s5)));
    c.r[v1].d[0] = ld16(reg(c, a1) + 320u);
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s4].d[0] = 0ull;
        if (t) {
            c.r[s3].d[0] = 0ull;
            c.r[s2].d[0] = 0ull;
            c.r[s1].d[0] = c.r[s5].d[0];
            c.budget -= 3;
            { bool again;
            do {
                li(c, v1, ld32(reg(c, a1) + 328u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, v0, ld32(reg(c, a1) + 324u));
                li(c, a0, reg(c, a0) - 25792u);
                li(c, a2, 6u);
                li(c, v1, reg(c, v1) + reg(c, s2));
                li(c, s0, ld32(reg(c, v1)));
                li(c, v0, reg(c, v0) + reg(c, s3));
                c.budget -= 10;
                li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x00348C88u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, a0, ld32(reg(c, s1) + 12u));
                    c.r[v0].sd[0] = sx(f32(1200.0f));
                    c.f[12] = reg(c, v0);
                    c.budget -= 5;
                    c.r[a1].d[0] = c.r[s0].d[0]; CALL(fn::object_init_once_and_store_003432C0, 0x00348CC8u);
                    li(c, t9, ld32(reg(c, s0) + 276u));
                    c.r[a0].d[0] = c.r[s0].d[0];
                    li(c, t9, ld32(reg(c, t9) + 52u));
                    c.budget -= 5;
                    c.r[a1].d[0] = 0ull | 32770ull; VCALL(0x00348CDCu);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, s1, reg(c, s1) + 4u);  if (t) { YIELD_AT(0x00348C90u); goto L_00348C90; } }
                }
L_00348C90:;
                li(c, a1, ld32(reg(c, s5)));
                li(c, s4, reg(c, s4) + 1u);
                li(c, s3, reg(c, s3) + 112u);
                c.r[v1].d[0] = ld16(reg(c, a1) + 320u);
                c.r[v1].d[0] = c.r[s4].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 7;
                again = c.r[v1].d[0] != 0ull; li(c, s2, reg(c, s2) + 4u);
                if (again) { YIELD_AT(0x00348C60u); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x00348C4Cu);
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 96u);
    ld128(align16(sp0 + 80u), c.r[s5]);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 9;
    RETURN_FRAME(112);
}

// FUN_00348D10: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 3488E0. Evidencia: traduccion. Confianza: baja.
bool rotate_offset_node_and_scroll_eleven_layers_00348D10(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 64u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0];
    li(c, a0, ld32(reg(c, a0) + 8u));
    c.budget -= 8;
    { const bool t = c.r[a0].d[0] == 0ull; c.f[20] = c.f[12];
        if (!t) {
            c.budget -= 2;
            CALL(fn::stage_node_compose_rotated_offset_matrix_003488E0, 0x00348D38u);
        }
    }
    c.r[t1].d[0] = 0ull;
    li(c, t0, sp0 + 52u);
    li(c, a3, sp0 + 56u);
    li(c, a2, sp0 + 60u);
    c.r[a0].sd[0] = sx(f32(1.0f));
    c.budget -= 5;
    { bool again;
    do {
        li(c, a1, ld32(reg(c, s0) + 12u));
        c.budget -= 3;
        if (c.r[a1].d[0] != 0ull) {
            c.f[0] = ld32(reg(c, a1) + 68u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
            st32(reg(c, a1) + 68u, c.f[0]);
            c.f[1] = ld32(reg(c, a1) + 72u);
            c.f[0] = ld32(reg(c, a1) + 68u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                c.budget -= 3;
                { const bool t = 0ull == 0ull; st32(reg(c, a1) + 68u, c.f[0]);  if (t) { YIELD_AT(0x00348D78u); goto L_00348D78; } }
            }
L_00348D78:;
            st32(reg(c, t0), 0u);
            c.f[1] = ld32(reg(c, a1) + 68u);
            st32(reg(c, a3), 0u);
            c.f[0] = ld32(reg(c, a1) + 72u);
            st32(reg(c, a2), reg(c, a0));
            c.f[0] = fp::ee::div(c.fcr31, c.f[1], c.f[0]);
            c.f[0] = c.f[0] ^ fp::kSign;
            st32(sp0 + 48u, c.f[0]);
            ld128(align16(sp0 + 48u), c.r[v1]);
            st128(align16(reg(c, a1) + 48u), c.r[v1]);
            c.budget -= 10;
        }
        li(c, t1, reg(c, t1) + 1u);
        c.r[v1].d[0] = c.r[t1].sd[0] < 11ll ? 1ull : 0ull;
        c.budget -= 4;
        again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 4u);
        if (again) { YIELD_AT(0x00348D4Cu); }
    } while (again); }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 32u);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.f[20] = ld32(sp0);
    c.budget -= 5;
    RETURN_FRAME(64);
}

// FUN_003495F0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_eleven_sprites_c_003495F0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x0034961Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x00349668u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x00349670u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x003496A4u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x00349624u);
        }
    }
    st32(reg(c, s2) + efecto_once_sprites_c::grupo_sprites, reg(c, s0));
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 208u, reg(c, v1));
    st32(sp0 + 220u, reg(c, v0));
    st32(sp0 + 212u, reg(c, v1));
    st32(sp0 + 216u, reg(c, v1));
    li(c, a0, ld32(reg(c, s2) + efecto_once_sprites_c::grupo_sprites));
    c.budget -= 10;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x0034964Cu);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003496C4u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x003496D0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x003496DCu);
        li(c, v1, ld32(reg(c, s2) + efecto_once_sprites_c::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x00349708u);
        c.budget -= 2;
        YIELD_AT(0x00349658u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_003497C0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 137CA0, 137D00, 137DB0, 3189D0, 322CE0. Evidencia: traduccion. Confianza: baja.
bool stage_node_rotate_axis_mark_dirty_003497C0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 288u); sp0 = reg(c, sp);
    st64(sp0 + 48u, c.r[ra].d[0]);
    st128(align16(sp0 + 32u), c.r[s1]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    li(c, v1, ld32(reg(c, a0)));
    c.budget -= 8;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s1].d[0] = c.r[a0].d[0];
        if (t) {
            c.f[0] = ld32(reg(c, s1) + 4u);
            li(c, a0, sp0 + 128u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[12]);
            c.f[20] = fp::ee::div(c.fcr31, c.f[0], c.f[12]);
            st32(reg(c, s1) + 4u, c.f[0]);
            li(c, v0, ld32(reg(c, s1)));
            c.budget -= 8;
            li(c, s0, reg(c, v0) + 288u); CALL(fn::mat4_set_identity_00322CE0, 0x00349808u);
            ld128(align16(reg(c, s0)), c.r[v1]);
            c.r[v0].sd[0] = sx(0x40C90000u);
            c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 6.2831855f
            li(c, a1, sp0 + 128u);
            c.f[0] = reg(c, v0);
            li(c, a0, sp0 + 64u);
            c.f[0] = fp::ee::mul(c.fcr31, c.f[0], c.f[20]);
            st128(align16(reg(c, a1)), c.r[v1]);
            ld128(align16(reg(c, s0) + 16u), c.r[v0]);
            st128(align16(reg(c, a1) + 16u), c.r[v0]);
            ld128(align16(reg(c, s0) + 32u), c.r[v0]);
            st128(align16(reg(c, a1) + 32u), c.r[v0]);
            ld128(align16(reg(c, s0) + 48u), c.r[v0]);
            st128(align16(reg(c, a1) + 48u), c.r[v0]);
            st32(sp0 + 284u, c.f[0]);
            ld128(align16(sp0 + 176u), c.r[v0]);
            c.budget -= 18;
            st128(align16(sp0 + 256u), c.r[v0]); CALL(fn::mat4_set_identity_cached_00137DB0, 0x00349850u);
            li(c, a0, sp0 + 64u);
            c.budget -= 3;
            li(c, a1, sp0 + 284u); CALL(fn::mat4_pre_rotate_a_00137D00, 0x0034985Cu);
            c.r[a1].d[0] = c.r[v0].d[0];
            c.budget -= 3;
            li(c, a0, sp0 + 192u); CALL(fn::mat4_copy_00137CA0, 0x00349868u);
            ld128(align16(sp0 + 256u), c.r[v1]);
            ld128(align16(sp0 + 192u), c.r[v0]);
            st128(align16(sp0 + 240u), c.r[v1]);
            li(c, v1, ld32(reg(c, s1)));
            st128(align16(reg(c, v1) + 288u), c.r[v0]);
            li(c, a0, reg(c, v1) + 288u);
            ld128(align16(sp0 + 208u), c.r[v0]);
            st128(align16(reg(c, v1) + 304u), c.r[v0]);
            ld128(align16(sp0 + 224u), c.r[v0]);
            st128(align16(reg(c, v1) + 320u), c.r[v0]);
            ld128(align16(sp0 + 240u), c.r[v0]);
            c.budget -= 13;
            st128(align16(reg(c, v1) + 336u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0034989Cu);
            c.budget -= 2;
            YIELD_AT(0x003497E0u);
        }
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 48u);
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 32u), c.r[s1]);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 5;
    RETURN_FRAME(288);
}

// FUN_00349DF0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 340D10; 1 llamada(s) indirecta(s) por t9. Evidencia: traduccion. Confianza: baja.
bool stage_effect_cycle_fade_update_fields_00349DF0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 80u); sp0 = reg(c, sp);
    st64(sp0 + 32u, c.r[ra].d[0]);
    st128(align16(sp0 + 16u), c.r[s0]);
    st32(sp0, c.f[20]);
    c.r[s0].d[0] = c.r[a0].d[0];
    li(c, a0, ld32(reg(c, a0) + efecto_fundido_distancias::fundido_primero));
    c.budget -= 8;
    { const bool t = c.r[a0].d[0] == 0ull; c.f[20] = c.f[12];
        if (!t) {
            c.f[0] = ld32(reg(c, a0) + 68u);
            c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
            st32(reg(c, a0) + 68u, c.f[0]);
            c.f[1] = ld32(reg(c, a0) + 72u);
            c.f[0] = ld32(reg(c, a0) + 68u);
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            c.budget -= 8;
            if (!(c.fcr31 & kFpuCondition)) {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                c.budget -= 3;
                st32(reg(c, a0) + 68u, c.f[0]);
                YIELD_AT(0x00349E30u);
            }
            c.f[2] = ld32(reg(c, a0) + 68u);
            c.r[v1].sd[0] = sx(f32(1.0f));
            c.f[1] = ld32(reg(c, a0) + 72u);
            st32(sp0 + 72u, 0u);
            c.f[0] = reg(c, v1);
            st32(sp0 + 76u, reg(c, v1));
            c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            st32(sp0 + 64u, c.f[0]);
            st32(sp0 + 68u, c.f[0]);
            ld128(align16(sp0 + 64u), c.r[v1]);
            st128(align16(reg(c, a0) + 48u), c.r[v1]);
            c.budget -= 12;
        }
    }
    li(c, a0, ld32(reg(c, s0) + efecto_fundido_distancias::fundido_segundo));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.f[0] = ld32(reg(c, a0) + 68u);
        c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[20]);
        st32(reg(c, a0) + 68u, c.f[0]);
        c.f[1] = ld32(reg(c, a0) + 72u);
        c.f[0] = ld32(reg(c, a0) + 68u);
        fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
        c.budget -= 8;
        if (!(c.fcr31 & kFpuCondition)) {
            c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
            c.budget -= 3;
            st32(reg(c, a0) + 68u, c.f[0]);
            YIELD_AT(0x00349E8Cu);
        }
        c.f[2] = ld32(reg(c, a0) + 68u);
        c.r[v1].sd[0] = sx(f32(1.0f));
        c.f[1] = ld32(reg(c, a0) + 72u);
        st32(sp0 + 56u, 0u);
        c.f[0] = reg(c, v1);
        st32(sp0 + 60u, reg(c, v1));
        c.f[1] = fp::ee::div(c.fcr31, c.f[2], c.f[1]);
        c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
        st32(sp0 + 48u, c.f[0]);
        st32(sp0 + 52u, c.f[0]);
        ld128(align16(sp0 + 48u), c.r[v1]);
        st128(align16(reg(c, a0) + 48u), c.r[v1]);
        c.budget -= 12;
    }
    li(c, a0, ld32(reg(c, s0) + efecto_fundido_distancias::particulas));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        li(c, t9, ld32(reg(c, a0) + 16u));
        li(c, t9, ld32(reg(c, t9) + 92u));
        c.budget -= 4;
        c.f[12] = c.f[20]; VCALL(0x00349ED8u);
    }
    li(c, a0, ld32(reg(c, s0) + efecto_fundido_distancias::temporizador_fundido));
    c.budget -= 3;
    if (c.r[a0].d[0] != 0ull) {
        c.budget -= 2;
        c.f[12] = c.f[20]; CALL(fn::effect_cycle_timer_and_fade_value_00340D10, 0x00349EECu);
        c.budget -= 2;
        c.r[ra].d[0] = ld64(sp0 + 32u);
    } else {
        c.r[ra].d[0] = ld64(sp0 + 32u);
        c.budget -= 1;
    }
    c.f[20] = ld32(sp0);
    ld128(align16(sp0 + 16u), c.r[s0]);
    c.budget -= 4;
    RETURN_FRAME(80);
}

// FUN_0034A500: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_half_scale_c_0034A500(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x0034A52Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0034A588u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x0034A590u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x0034A5C4u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x0034A534u);
        }
    }
    st32(reg(c, s2) + efecto_media_escala_c::grupo_sprites, reg(c, s0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 208u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.r[v0].sd[0] = sx(0x3F190000u);
    st32(sp0 + 212u, reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.6f
    st32(sp0 + 216u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 220u, reg(c, v0));
    li(c, a0, ld32(reg(c, s2) + efecto_media_escala_c::grupo_sprites));
    c.budget -= 14;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x0034A56Cu);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x0034A5E4u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x0034A5F0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x0034A5FCu);
        li(c, v1, ld32(reg(c, s2) + efecto_media_escala_c::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0034A628u);
        c.budget -= 2;
        YIELD_AT(0x0034A578u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_0034A890: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_half_scale_d_0034A890(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x0034A8BCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x0034A918u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x0034A920u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x0034A954u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x0034A8C4u);
        }
    }
    st32(reg(c, s2) + efecto_media_escala_d::grupo_sprites, reg(c, s0));
    c.r[v0].sd[0] = sx(f32(1.0f));
    st32(sp0 + 208u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F4C0000u);
    c.r[v1].d[0] = c.r[v0].d[0] | 52429ull;  // = 0.8f
    c.r[v0].sd[0] = sx(0x3F190000u);
    st32(sp0 + 212u, reg(c, v1));
    c.r[v0].d[0] = c.r[v0].d[0] | 39322ull;  // = 0.6f
    st32(sp0 + 216u, reg(c, v0));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 220u, reg(c, v0));
    li(c, a0, ld32(reg(c, s2) + efecto_media_escala_d::grupo_sprites));
    c.budget -= 14;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x0034A8FCu);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x0034A974u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x0034A980u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x0034A98Cu);
        li(c, v1, ld32(reg(c, s2) + efecto_media_escala_d::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x0034A9B8u);
        c.budget -= 2;
        YIELD_AT(0x0034A908u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_0034ACE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 127558, 127840, 17C680, 322CE0, 334FD0, 3414E0, 341790. Evidencia: traduccion. Confianza: baja.
bool stage_particle_parts_build_two_a_0034ACE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, s5));
    c.r[a0].sd[0] = sx(0x00480000u);
    c.budget -= 17;
    li(c, a0, reg(c, a0) - 25648u); CALL(fn::libc_strlen_00127558, 0x0034AD24u);
    c.r[s4].d[0] = c.r[v0].d[0];
    c.r[s0].d[0] = 0ull;
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 25648u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x0034AD5Cu);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, s0, reg(c, s0) + 1u);
                    c.budget -= 1;
                }
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 112u);
                if (again) { YIELD_AT(0x0034AD40u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x3F610000u);
    st32(sp0 + 240u, reg(c, v0));
    li(c, a0, 704u);
    c.r[v0].sd[0] = sx(0x3F410000u);
    st32(sp0 + 244u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F7F0000u);
    st32(sp0 + 248u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F5F0000u);
    st32(sp0 + 252u, reg(c, v0));
    li(c, v0, 80u);
    st8(sp0 + 268u, u8(reg(c, v0)));
    li(c, v0, 112u);
    st8(sp0 + 269u, u8(reg(c, v0)));
    li(c, v0, 128u);
    st8(sp0 + 270u, u8(reg(c, v0)));
    c.budget -= 17;
    st8(sp0 + 271u, u8(reg(c, v0))); CALL(fn::operator_new_00100590, 0x0034ADC4u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0017C680, 0x0034AE70u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a1, 128u);
            li(c, v1, reg(c, v1) - 9424u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual, reg(c, v1));
            li(c, v0, reg(c, v0) - 9388u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_movimiento, reg(c, v0));
            li(c, v1, reg(c, v1) - 9368u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 9328u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_instancia, reg(c, v1));
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_hijo, reg(c, v0));
            li(c, a0, reg(c, s1) + objeto_escena_con_hijo::color_rgba);
            st32(reg(c, s1) + 672u, 0u);
            c.r[a2].d[0] = c.r[a1].d[0];
            st32(reg(c, s1) + 676u, 0u);
            c.r[a3].d[0] = c.r[a1].d[0];
            c.r[t0].d[0] = c.r[a1].d[0];
            c.budget -= 21;
            st16(reg(c, s1) + 680u, u16(0u)); CALL(fn::stage_set_four_bytes_return_self_00334FD0, 0x0034AEC4u);
            st8(reg(c, s1) + 688u, u8(0u));
            c.budget -= 3;
            st8(reg(c, s1) + 689u, u8(0u));
            YIELD_AT(0x0034ADCCu);
        }
    }
    st32(reg(c, s6) + particulas_dos_partes_a::conjunto_particulas, reg(c, s1));
    c.r[v0].sd[0] = sx(f32(20.0f));
    li(c, a0, ld32(reg(c, s6) + particulas_dos_partes_a::conjunto_particulas));
    c.f[12] = reg(c, v0);
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 240u);
    li(c, a3, sp0 + 268u);
    li(c, t0, 64u);
    c.budget -= 10;
    li(c, t1, 128u); CALL(fn::particle_construct_random_frame_set_00341790, 0x0034ADF4u);
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[s3].d[0] = 0ull;
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s0].d[0] = 0ull;
            li(c, s7, sp0 + 228u);
            li(c, s8, sp0 + 232u);
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) - 25648u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, s1, reg(c, v0) + reg(c, s0));
                c.budget -= 7;
                li(c, a1, reg(c, s1) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x0034AE30u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    c.budget -= 2;
                    li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x0034AED8u);
                    ld128(align16(reg(c, s1)), c.r[v0]);
                    li(c, a0, sp0 + 160u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.r[a1].d[0] = c.r[s3].d[0];
                    st128(align16(reg(c, a0)), c.r[v0]);
                    ld128(align16(reg(c, s1) + 16u), c.r[v0]);
                    st128(align16(reg(c, a0) + 16u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 32u), c.r[v0]);
                    st128(align16(reg(c, a0) + 32u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
                    st128(align16(reg(c, a0) + 48u), c.r[v0]);
                    li(c, v0, sp0 + 236u);
                    st32(sp0 + 224u, 0u);
                    st32(reg(c, v0), reg(c, v1));
                    li(c, v0, sp0 + 208u);
                    st32(reg(c, s7), 0u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st32(reg(c, s8), 0u);
                    st128(align16(sp0 + 224u), c.r[v0]);
                    li(c, a0, ld32(reg(c, s6) + particulas_dos_partes_a::conjunto_particulas));
                    c.budget -= 22;
                    li(c, a2, sp0 + 224u); CALL(fn::build_and_apply_003414E0, 0x0034AF30u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, s3, reg(c, s3) + 1u);  if (t) { YIELD_AT(0x0034AE38u); goto L_0034AE38; } }
                }
L_0034AE38:;
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 112u);
                if (again) { YIELD_AT(0x0034AE14u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, 256u); CALL(fn::operator_new_00100590, 0x0034AE58u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            st32(reg(c, s0), 0u);
            li(c, a0, reg(c, s0) + 16u);
            c.budget -= 4;
            st32(reg(c, s0) + 4u, 0u); CALL(fn::mat4_set_identity_00322CE0, 0x0034AF48u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 80u); CALL(fn::mat4_set_identity_00322CE0, 0x0034AF50u);
            st32(reg(c, s0) + 144u, 0u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(reg(c, s0) + 148u, 0u);
            li(c, a0, reg(c, s0) + 176u);
            st32(reg(c, s0) + 152u, 0u);
            st32(reg(c, s0) + 156u, reg(c, v0));
            st32(reg(c, s0) + 160u, 0u);
            st32(reg(c, s0) + 164u, 0u);
            st32(reg(c, s0) + 168u, 0u);
            c.budget -= 11;
            st32(reg(c, s0) + 172u, reg(c, v0)); CALL(fn::mat4_set_identity_00322CE0, 0x0034AF7Cu);
            c.budget -= 2;
            YIELD_AT(0x0034AE60u);
        }
    }
    c.budget -= 2;
    st32(reg(c, s6) + particulas_dos_partes_a::bloque_matrices, reg(c, s0));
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
    RETURN_FRAME(272);
}

// FUN_003BA0E0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 16AF20, 2B4CC0, 2B4CF0. Evidencia: traduccion. Confianza: baja.
bool init_effect_part_scale_and_attack_data_003BA0E0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 208u); sp0 = reg(c, sp);
    c.r[a3].d[0] = ld16(reg(c, a1));
    st64(sp0 + 80u, c.r[ra].d[0]);
    c.f[0] = ld32(reg(c, a1) + 8u);
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[v0].sd[0] = sx(f32(1.0f));
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a0].d[0];
    st16(reg(c, a0) + 496u, u16(reg(c, a3)));
    c.r[s0].d[0] = c.r[a1].d[0];
    c.r[a2].d[0] = ld16(reg(c, a1) + 2u);
    c.r[v1].d[0] = ld16(reg(c, a1) + 4u);
    st16(reg(c, a0) + 508u, u16(0u));
    st16(reg(c, a0) + 498u, u16(reg(c, a2)));
    st16(reg(c, a0) + 500u, u16(reg(c, v1)));
    li(c, a1, sp0 + 96u);
    st32(sp0 + 108u, reg(c, v0));
    st32(sp0 + 96u, c.f[0]);
    st32(sp0 + 100u, c.f[0]);
    c.budget -= 24;
    st32(sp0 + 104u, c.f[0]); CALL(fn::object_store_middle_float_and_call_0016AF20, 0x003BA140u);
    c.r[a2].sd[0] = sx(0x00470000u);
    c.r[a3].sd[0] = sx(f32(1.0f));
    c.r[a2].d[0] = ld16(reg(c, a2) - 2048u);
    li(c, a1, sp0 + 132u);
    li(c, a0, sp0 + 136u);
    li(c, v1, sp0 + 140u);
    st32(sp0 + 112u, 0u);
    li(c, v0, sp0 + 144u);
    st32(sp0 + 116u, 0u);
    st32(sp0 + 120u, 0u);
    st32(sp0 + 124u, reg(c, a3));
    st32(sp0 + 128u, 0u);
    st32(reg(c, a1), reg(c, a3));
    st32(reg(c, a0), reg(c, a3));
    c.budget -= 16;
    st32(reg(c, v1), reg(c, a3));
    c.f[0] = ld32(reg(c, s0) + 12u);
    c.r[a2].sd[0] = sx(f32(1.0f));
    c.f[5] = ld32(reg(c, s0) + 16u);
    st32(sp0 + 172u, reg(c, a2));
    c.f[4] = ld32(reg(c, s0) + 20u);
    li(c, t6, sp0 + 160u);
    c.f[3] = ld32(reg(c, s0) + 24u);
    li(c, s4, sp0 + 196u);
    c.f[2] = ld32(reg(c, s0) + 28u);
    li(c, s3, sp0 + 198u);
    li(c, s2, sp0 + 199u);
    li(c, a2, 1u);
    st8(reg(c, s2), u8(reg(c, a2)));
    st32(sp0 + 128u, c.f[0]);
    st32(reg(c, a1), c.f[5]);
    c.r[t2].d[0] = ld16(reg(c, s0) + 32u);
    c.r[t1].d[0] = ld16(reg(c, s0) + 34u);
    c.f[1] = ld32(reg(c, s0) + 64u);
    c.r[t0].d[0] = ld16(reg(c, s0) + 36u);
    c.f[0] = ld32(reg(c, s0) + 68u);
    ld128(align16(reg(c, s0) + 48u), c.r[a3]);
    li(c, t9, sp0 + 148u);
    c.r[a2].d[0] = ld16(reg(c, s0) + 72u);
    li(c, t8, sp0 + 150u);
    li(c, t7, sp0 + 152u);
    li(c, t5, sp0 + 176u);
    li(c, t4, sp0 + 180u);
    li(c, t3, sp0 + 184u);
    st32(reg(c, a0), c.f[4]);
    c.r[a1].d[0] = ld16(reg(c, s0) + 74u);
    st32(sp0 + 164u, 0u);
    st32(reg(c, v1), c.f[3]);
    st32(sp0 + 168u, 0u);
    st32(reg(c, v0), c.f[2]);
    st32(reg(c, t6), 0u);
    st32(reg(c, t5), c.f[1]);
    st16(reg(c, t9), u16(reg(c, t2)));
    li(c, a0, sp0 + 128u);
    st16(reg(c, t8), u16(reg(c, t1)));
    st32(reg(c, t4), c.f[0]);
    st16(reg(c, t7), u16(reg(c, t0)));
    st128(align16(reg(c, t6)), c.r[a3]);
    st16(reg(c, t3), u16(reg(c, a2)));
    st16(sp0 + 186u, u16(0u));
    st16(reg(c, s4), u16(0u));
    c.budget -= 47;
    st8(reg(c, s3), u8(0u)); CALL(fn::set_halfword_at_58_002B4CF0, 0x003BA23Cu);
    c.r[a1].d[0] = ld16(reg(c, s0) + 76u);
    c.f[12] = ld32(reg(c, s0) + 80u);
    c.budget -= 4;
    li(c, a0, sp0 + 128u); CALL(fn::fighter_status_set_attack_ailment_002B4CC0, 0x003BA24Cu);
    c.r[a1].d[0] = ld16(reg(c, s0) + 84u);
    c.f[0] = ld32(sp0 + 128u);
    c.r[a0].d[0] = ld8(reg(c, s0) + 86u);
    c.r[v1].d[0] = ld8(reg(c, s0) + 87u);
    st16(reg(c, s4), u16(reg(c, a1)));
    st8(reg(c, s3), u8(reg(c, a0)));
    st8(reg(c, s2), u8(reg(c, v1)));
    st32(reg(c, s1) + 368u, c.f[0]);
    c.f[0] = ld32(sp0 + 132u);
    st32(reg(c, s1) + 372u, c.f[0]);
    c.f[0] = ld32(sp0 + 136u);
    st32(reg(c, s1) + 376u, c.f[0]);
    c.f[0] = ld32(sp0 + 140u);
    st32(reg(c, s1) + 380u, c.f[0]);
    c.f[0] = ld32(sp0 + 144u);
    st32(reg(c, s1) + 384u, c.f[0]);
    c.r[v1].d[0] = ld16(sp0 + 148u);
    st16(reg(c, s1) + 388u, u16(reg(c, v1)));
    c.r[v1].d[0] = ld16(sp0 + 150u);
    st16(reg(c, s1) + 390u, u16(reg(c, v1)));
    c.r[v1].d[0] = ld16(sp0 + 152u);
    st16(reg(c, s1) + 392u, u16(reg(c, v1)));
    ld128(align16(sp0 + 160u), c.r[v1]);
    st128(align16(reg(c, s1) + 400u), c.r[v1]);
    c.f[0] = ld32(sp0 + 176u);
    st32(reg(c, s1) + 416u, c.f[0]);
    c.f[0] = ld32(sp0 + 180u);
    st32(reg(c, s1) + 420u, c.f[0]);
    c.r[v1].d[0] = ld16(sp0 + 184u);
    st16(reg(c, s1) + 424u, u16(reg(c, v1)));
    c.r[v1].d[0] = ld16(sp0 + 186u);
    st16(reg(c, s1) + 426u, u16(reg(c, v1)));
    c.r[v1].d[0] = ld16(sp0 + 188u);
    st16(reg(c, s1) + 428u, u16(reg(c, v1)));
    c.f[0] = ld32(sp0 + 192u);
    st32(reg(c, s1) + 432u, c.f[0]);
    c.r[v1].d[0] = ld16(sp0 + 196u);
    st16(reg(c, s1) + 436u, u16(reg(c, v1)));
    c.r[v1].d[0] = ld8(sp0 + 198u);
    st8(reg(c, s1) + 438u, u8(reg(c, v1)));
    c.r[v1].d[0] = ld8(sp0 + 199u);
    st8(reg(c, s1) + 439u, u8(reg(c, v1)));
    c.r[ra].d[0] = ld64(sp0 + 80u);
    ld128(align16(sp0 + 64u), c.r[s4]);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 50;
    RETURN_FRAME(208);
}

// FUN_003BA410: como fighter_status_reset_attack_002B4D00 con otro desplazamiento (+28 en lugar de +16) y mas campos (+72 = 1, +87 = 1);
// el float sale del u16 de 0x470000 - 2048. Evidencia: traduccion. Confianza: baja.
bool object_init_with_converted_u16_b(Cpu &c, std::uint32_t) {
    li(c, sp, reg(c, sp) - 16u);
    li(c, a1, 1u);
    st16(reg(c, a0), u16(reg(c, a1)));
    c.r[v1].sd[0] = i32(0x00470000u);
    st16(reg(c, a0) + 2u, 0);
    st16(reg(c, a0) + 4u, u16(reg(c, a1)));
    st32(reg(c, a0) + 8u, 0u);
    st32(reg(c, a0) + 12u, 0u);
    st32(reg(c, a0) + 16u, 0u);
    st32(reg(c, a0) + 20u, 0u);
    c.r[v1].d[0] = ld16(reg(c, v1) - 2048u);  // dato ataque_tambaleo_de_fabrica
    c.budget -= 13;
    st32(reg(c, a0) + 24u, 0u);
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
    li(c, v1, f32(1.0f));
    st32(t, 0u);
    st32(t + 12u, reg(c, v1));
    st32(reg(c, a0) + 28u, c.f[0]);
    st32(t + 4u, 0u);
    li(c, v1, 1u);
    st32(t + 8u, 0u);
    ld128(t & ~15u, c.r[a1]);
    st16(reg(c, a0) + 32u, 0);
    st16(reg(c, a0) + 34u, 0);
    st16(reg(c, a0) + 36u, 0);
    st128(align16(reg(c, a0) + 48u), c.r[a1]);
    st32(reg(c, a0) + 64u, 0u);
    st32(reg(c, a0) + 68u, 0u);
    st16(reg(c, a0) + 72u, u16(reg(c, v1)));
    st16(reg(c, a0) + 74u, 0);
    st16(reg(c, a0) + 76u, 0);
    st32(reg(c, a0) + 80u, 0u);
    st16(reg(c, a0) + 84u, 0);
    st8(reg(c, a0) + 86u, 0);
    st8(reg(c, a0) + 87u, u8(reg(c, v1)));
    c.budget -= 23;
    const std::uint32_t back = reg(c, ra);
    li(c, sp, reg(c, sp) + 16u);
    c.pc = back;
    return true;
}

// FUN_003BA710: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 137CA0, 137DB0, 13EF40, 160E00, 2B7680, 3189D0, 327F40, 343D70. Evidencia: traduccion. Confianza: baja.
bool stage_effect_create_eleven_sprites_d_003BA710(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 224u); sp0 = reg(c, sp);
    st64(sp0 + 64u, c.r[ra].d[0]);
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    c.r[s2].d[0] = c.r[a0].d[0];
    st128(align16(sp0), c.r[s0]);
    c.r[s1].d[0] = c.r[a1].d[0];
    st32(reg(c, a0), reg(c, s1));
    c.budget -= 11;
    li(c, a0, 288u); CALL(fn::operator_new_00100590, 0x003BA73Cu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s0].d[0]; CALL(fn::construct_object_clear_fields_set_table_0013EF40, 0x003BA788u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + objeto_base_desmontable::nodo_incrustado); CALL(fn::construct_002B7680, 0x003BA790u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v1, reg(c, v1) - 8848u);
            li(c, s3, reg(c, s0) + objeto_base_desmontable::paquete_registro_fijo);
            li(c, v0, reg(c, v0) - 8812u);
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual, reg(c, v1));
            st32(reg(c, s0) + objeto_base_desmontable::tabla_virtual_secundaria, reg(c, v0));
            c.r[a0].d[0] = c.r[s3].d[0];
            st32(reg(c, s0) + 192u, 0u);
            st32(reg(c, s0) + 204u, 0u);
            st32(reg(c, s0) + 208u, 0u);
            c.budget -= 13;
            st32(reg(c, s0) + 212u, 0u); CALL(fn::object_init_constants_00327F40, 0x003BA7C4u);
            c.r[v0].sd[0] = sx(0x004C0000u);
            li(c, v0, reg(c, v0) - 22544u);
            st32(reg(c, s3) + paquete_registro_fijo::tabla_virtual, reg(c, v0));
            st32(reg(c, s0) + 272u, 0u);
            c.budget -= 6;
            st32(reg(c, s0) + 280u, 0u);
            YIELD_AT(0x003BA744u);
        }
    }
    st32(reg(c, s2) + efecto_once_sprites_d::grupo_sprites, reg(c, s0));
    c.r[v1].sd[0] = sx(f32(1.0f));
    c.r[v0].sd[0] = sx(f32(0.5f));
    st32(sp0 + 208u, reg(c, v1));
    st32(sp0 + 220u, reg(c, v0));
    st32(sp0 + 212u, reg(c, v1));
    st32(sp0 + 216u, reg(c, v1));
    li(c, a0, ld32(reg(c, s2) + efecto_once_sprites_d::grupo_sprites));
    c.budget -= 10;
    li(c, a1, sp0 + 208u); CALL(fn::stage_init_eleven_sprite_elements_00343D70, 0x003BA76Cu);
    c.r[v1].d[0] = ld16(reg(c, s1) + 352u);
    c.budget -= 3;
    if (c.r[v1].d[0] != 0ull) {
        c.budget -= 2;
        li(c, a0, sp0 + 80u); CALL(fn::mat4_set_identity_cached_00137DB0, 0x003BA7E4u);
        li(c, a1, ld32(reg(c, s1) + 356u));
        c.budget -= 3;
        li(c, a0, sp0 + 80u); CALL(fn::set_vec4_48_return_object_00160E00, 0x003BA7F0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        c.budget -= 3;
        li(c, a0, sp0 + 144u); CALL(fn::mat4_copy_00137CA0, 0x003BA7FCu);
        li(c, v1, ld32(reg(c, s2) + efecto_once_sprites_d::grupo_sprites));
        ld128(align16(sp0 + 144u), c.r[v0]);
        li(c, a0, reg(c, v1) + 32u);
        st128(align16(reg(c, v1) + 32u), c.r[v0]);
        ld128(align16(sp0 + 160u), c.r[v0]);
        st128(align16(reg(c, v1) + 48u), c.r[v0]);
        ld128(align16(sp0 + 176u), c.r[v0]);
        st128(align16(reg(c, v1) + 64u), c.r[v0]);
        ld128(align16(sp0 + 192u), c.r[v0]);
        c.budget -= 11;
        st128(align16(reg(c, v1) + 80u), c.r[v0]); CALL(fn::node_tree_mark_dirty_bit_recursive_003189D0, 0x003BA828u);
        c.budget -= 2;
        YIELD_AT(0x003BA778u);
    }
    c.budget -= 2;
    c.r[ra].d[0] = ld64(sp0 + 64u);
    ld128(align16(sp0 + 48u), c.r[s3]);
    ld128(align16(sp0 + 32u), c.r[s2]);
    ld128(align16(sp0 + 16u), c.r[s1]);
    ld128(align16(sp0), c.r[s0]);
    c.budget -= 6;
    RETURN_FRAME(224);
}

// FUN_003BAEE0: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 127558, 127840, 17C680, 322CE0, 334FD0, 3414E0, 341790. Evidencia: traduccion. Confianza: baja.
bool stage_particle_parts_build_single_set_003BAEE0(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, s5));
    c.r[a0].sd[0] = sx(0x00480000u);
    c.budget -= 17;
    li(c, a0, reg(c, a0) + 2464u); CALL(fn::libc_strlen_00127558, 0x003BAF24u);
    c.r[s4].d[0] = c.r[v0].d[0];
    c.r[s0].d[0] = 0ull;
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) + 2464u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x003BAF5Cu);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, s0, reg(c, s0) + 1u);
                    c.budget -= 1;
                }
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 112u);
                if (again) { YIELD_AT(0x003BAF40u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x3B800000u);
    st32(sp0 + 240u, reg(c, v0));
    c.r[v1].sd[0] = sx(0x3F7F0000u);
    st32(sp0 + 244u, reg(c, v0));
    li(c, a0, 704u);
    li(c, v0, 80u);
    st32(sp0 + 248u, reg(c, v1));
    st8(sp0 + 268u, u8(reg(c, v0)));
    li(c, v0, 112u);
    st32(sp0 + 252u, reg(c, v1));
    st8(sp0 + 269u, u8(reg(c, v0)));
    li(c, v0, 128u);
    st8(sp0 + 270u, u8(reg(c, v0)));
    c.budget -= 15;
    st8(sp0 + 271u, u8(reg(c, v0))); CALL(fn::operator_new_00100590, 0x003BAFBCu);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0017C680, 0x003BB010u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a1, 128u);
            li(c, v1, reg(c, v1) - 9424u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual, reg(c, v1));
            li(c, v0, reg(c, v0) - 9388u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_movimiento, reg(c, v0));
            li(c, v1, reg(c, v1) - 9368u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 9328u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_instancia, reg(c, v1));
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_hijo, reg(c, v0));
            li(c, a0, reg(c, s1) + objeto_escena_con_hijo::color_rgba);
            st32(reg(c, s1) + 672u, 0u);
            c.r[a2].d[0] = c.r[a1].d[0];
            st32(reg(c, s1) + 676u, 0u);
            c.r[a3].d[0] = c.r[a1].d[0];
            c.r[t0].d[0] = c.r[a1].d[0];
            c.budget -= 21;
            st16(reg(c, s1) + 680u, u16(0u)); CALL(fn::stage_set_four_bytes_return_self_00334FD0, 0x003BB064u);
            st8(reg(c, s1) + 688u, u8(0u));
            c.budget -= 3;
            st8(reg(c, s1) + 689u, u8(0u));
            YIELD_AT(0x003BAFC4u);
        }
    }
    st32(reg(c, s6) + particulas_grupo_unico::conjunto_particulas, reg(c, s1));
    c.r[v0].sd[0] = sx(f32(20.0f));
    li(c, a0, ld32(reg(c, s6) + particulas_grupo_unico::conjunto_particulas));
    c.f[12] = reg(c, v0);
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 240u);
    li(c, a3, sp0 + 268u);
    li(c, t0, 64u);
    c.budget -= 10;
    li(c, t1, 128u); CALL(fn::particle_construct_random_frame_set_00341790, 0x003BAFECu);
    c.r[v1].d[0] = ld16(reg(c, s5) + 320u);
    c.r[s3].d[0] = 0ull;
    c.r[v1].d[0] = 0ll < c.r[v1].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[v1].d[0] != 0ull; c.r[s2].d[0] = 0ull;
        if (t) {
            c.r[s0].d[0] = 0ull;
            li(c, s7, sp0 + 228u);
            li(c, s8, sp0 + 232u);
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00480000u);
                li(c, a0, reg(c, a0) + 2464u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, s1, reg(c, v0) + reg(c, s0));
                c.budget -= 7;
                li(c, a1, reg(c, s1) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x003BB098u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    c.budget -= 2;
                    li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x003BB0C4u);
                    ld128(align16(reg(c, s1)), c.r[v0]);
                    li(c, a0, sp0 + 160u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.r[a1].d[0] = c.r[s3].d[0];
                    st128(align16(reg(c, a0)), c.r[v0]);
                    ld128(align16(reg(c, s1) + 16u), c.r[v0]);
                    st128(align16(reg(c, a0) + 16u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 32u), c.r[v0]);
                    st128(align16(reg(c, a0) + 32u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
                    st128(align16(reg(c, a0) + 48u), c.r[v0]);
                    li(c, v0, sp0 + 236u);
                    st32(sp0 + 224u, 0u);
                    st32(reg(c, v0), reg(c, v1));
                    li(c, v0, sp0 + 208u);
                    st32(reg(c, s7), 0u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st32(reg(c, s8), 0u);
                    st128(align16(sp0 + 224u), c.r[v0]);
                    li(c, a0, ld32(reg(c, s6) + particulas_grupo_unico::conjunto_particulas));
                    c.budget -= 22;
                    li(c, a2, sp0 + 224u); CALL(fn::build_and_apply_003414E0, 0x003BB11Cu);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, s3, reg(c, s3) + 1u);  if (t) { YIELD_AT(0x003BB0A0u); goto L_003BB0A0; } }
                }
L_003BB0A0:;
                c.r[v1].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v1].d[0] = c.r[s2].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v1].d[0] != 0ull; li(c, s0, reg(c, s0) + 112u);
                if (again) { YIELD_AT(0x003BB07Cu); }
            } while (again); }
            c.budget -= 2;
            YIELD_AT(0x003BB000u);
        }
    }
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
    c.budget -= 12;
    RETURN_FRAME(272);
}

// FUN_003C3460: traduccion mecanica (etiquetas, saltos, delay slots y presupuesto de ciclos como en la traduccion). Llama a: 100590, 127558, 127840, 17C680, 322CE0, 334FD0, 3414E0, 341790. Evidencia: traduccion. Confianza: baja.
bool stage_particle_parts_build_two_b_003C3460(Cpu &c, std::uint32_t depth) {
    [[maybe_unused]] auto sx = [](std::uint32_t v) { return i64(i32(v)); };
    std::uint32_t sp0 = 0;
    li(c, sp, reg(c, sp) - 272u); sp0 = reg(c, sp);
    st64(sp0 + 144u, c.r[ra].d[0]);
    st128(align16(sp0 + 128u), c.r[s8]);
    st128(align16(sp0 + 112u), c.r[s7]);
    st128(align16(sp0 + 96u), c.r[s6]);
    st128(align16(sp0 + 80u), c.r[s5]);
    c.r[s6].d[0] = c.r[a0].d[0];
    st128(align16(sp0 + 64u), c.r[s4]);
    c.r[s5].d[0] = c.r[a1].d[0];
    st128(align16(sp0 + 48u), c.r[s3]);
    st128(align16(sp0 + 32u), c.r[s2]);
    st128(align16(sp0 + 16u), c.r[s1]);
    st128(align16(sp0), c.r[s0]);
    st32(reg(c, a0), reg(c, s5));
    c.r[a0].sd[0] = sx(0x00490000u);
    c.budget -= 17;
    li(c, a0, reg(c, a0) - 23936u); CALL(fn::libc_strlen_00127558, 0x003C34A4u);
    c.r[s4].d[0] = c.r[v0].d[0];
    c.r[s0].d[0] = 0ull;
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 6;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s1].d[0] = 0ull;
            c.budget -= 1;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00490000u);
                li(c, a0, reg(c, a0) - 23936u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, v0, reg(c, v0) + reg(c, s1));
                c.budget -= 7;
                li(c, a1, reg(c, v0) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x003C34DCu);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    li(c, s0, reg(c, s0) + 1u);
                    c.budget -= 1;
                }
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s1, reg(c, s1) + 112u);
                if (again) { YIELD_AT(0x003C34C0u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.r[v0].sd[0] = sx(0x3F610000u);
    st32(sp0 + 240u, reg(c, v0));
    li(c, a0, 704u);
    c.r[v0].sd[0] = sx(0x3F410000u);
    st32(sp0 + 244u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F7F0000u);
    st32(sp0 + 248u, reg(c, v0));
    c.r[v0].sd[0] = sx(0x3F5F0000u);
    st32(sp0 + 252u, reg(c, v0));
    li(c, v0, 80u);
    st8(sp0 + 268u, u8(reg(c, v0)));
    li(c, v0, 112u);
    st8(sp0 + 269u, u8(reg(c, v0)));
    li(c, v0, 128u);
    st8(sp0 + 270u, u8(reg(c, v0)));
    c.budget -= 17;
    st8(sp0 + 271u, u8(reg(c, v0))); CALL(fn::operator_new_00100590, 0x003C3544u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s1].d[0] = c.r[v0].d[0];
        if (t) {
            c.budget -= 2;
            c.r[a0].d[0] = c.r[s1].d[0]; CALL(fn::construct_0017C680, 0x003C35F0u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            li(c, a1, 128u);
            li(c, v1, reg(c, v1) - 9424u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual, reg(c, v1));
            li(c, v0, reg(c, v0) - 9388u);
            c.r[v1].sd[0] = sx(0x004D0000u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_movimiento, reg(c, v0));
            li(c, v1, reg(c, v1) - 9368u);
            c.r[v0].sd[0] = sx(0x004D0000u);
            li(c, v0, reg(c, v0) - 9328u);
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_instancia, reg(c, v1));
            st32(reg(c, s1) + objeto_escena_con_hijo::tabla_virtual_hijo, reg(c, v0));
            li(c, a0, reg(c, s1) + objeto_escena_con_hijo::color_rgba);
            st32(reg(c, s1) + 672u, 0u);
            c.r[a2].d[0] = c.r[a1].d[0];
            st32(reg(c, s1) + 676u, 0u);
            c.r[a3].d[0] = c.r[a1].d[0];
            c.r[t0].d[0] = c.r[a1].d[0];
            c.budget -= 21;
            st16(reg(c, s1) + 680u, u16(0u)); CALL(fn::stage_set_four_bytes_return_self_00334FD0, 0x003C3644u);
            st8(reg(c, s1) + 688u, u8(0u));
            c.budget -= 3;
            st8(reg(c, s1) + 689u, u8(0u));
            YIELD_AT(0x003C354Cu);
        }
    }
    st32(reg(c, s6) + particulas_dos_partes_b::conjunto_particulas, reg(c, s1));
    c.r[v0].sd[0] = sx(f32(20.0f));
    li(c, a0, ld32(reg(c, s6) + particulas_dos_partes_b::conjunto_particulas));
    c.f[12] = reg(c, v0);
    c.r[a1].d[0] = c.r[s0].d[0];
    li(c, a2, sp0 + 240u);
    li(c, a3, sp0 + 268u);
    li(c, t0, 64u);
    c.budget -= 10;
    li(c, t1, 128u); CALL(fn::particle_construct_random_frame_set_00341790, 0x003C3574u);
    c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
    c.r[s3].d[0] = 0ull;
    c.r[at].d[0] = 0ll < c.r[v0].sd[0] ? 1ull : 0ull;
    c.budget -= 5;
    { const bool t = c.r[at].d[0] == 0ull; c.r[s2].d[0] = 0ull;
        if (!t) {
            c.r[s0].d[0] = 0ull;
            li(c, s7, sp0 + 228u);
            li(c, s8, sp0 + 232u);
            c.budget -= 3;
            { bool again;
            do {
                li(c, v0, ld32(reg(c, s5) + 324u));
                c.r[a0].sd[0] = sx(0x00490000u);
                li(c, a0, reg(c, a0) - 23936u);
                c.r[a2].d[0] = c.r[s4].d[0];
                li(c, s1, reg(c, v0) + reg(c, s0));
                c.budget -= 7;
                li(c, a1, reg(c, s1) + 64u); CALL(fn::string_compare_n_characters_00127840, 0x003C35B0u);
                c.budget -= 2;
                if (c.r[v0].d[0] == 0ull) {
                    c.budget -= 2;
                    li(c, a0, sp0 + 160u); CALL(fn::mat4_set_identity_00322CE0, 0x003C3658u);
                    ld128(align16(reg(c, s1)), c.r[v0]);
                    li(c, a0, sp0 + 160u);
                    c.r[v1].sd[0] = sx(f32(1.0f));
                    c.r[a1].d[0] = c.r[s3].d[0];
                    st128(align16(reg(c, a0)), c.r[v0]);
                    ld128(align16(reg(c, s1) + 16u), c.r[v0]);
                    st128(align16(reg(c, a0) + 16u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 32u), c.r[v0]);
                    st128(align16(reg(c, a0) + 32u), c.r[v0]);
                    ld128(align16(reg(c, s1) + 48u), c.r[v0]);
                    st128(align16(reg(c, a0) + 48u), c.r[v0]);
                    li(c, v0, sp0 + 236u);
                    st32(sp0 + 224u, 0u);
                    st32(reg(c, v0), reg(c, v1));
                    li(c, v0, sp0 + 208u);
                    st32(reg(c, s7), 0u);
                    ld128(align16(reg(c, v0)), c.r[v0]);
                    st32(reg(c, s8), 0u);
                    st128(align16(sp0 + 224u), c.r[v0]);
                    li(c, a0, ld32(reg(c, s6) + particulas_dos_partes_b::conjunto_particulas));
                    c.budget -= 22;
                    li(c, a2, sp0 + 224u); CALL(fn::build_and_apply_003414E0, 0x003C36B0u);
                    c.budget -= 2;
                    { const bool t = 0ull == 0ull; li(c, s3, reg(c, s3) + 1u);  if (t) { YIELD_AT(0x003C35B8u); goto L_003C35B8; } }
                }
L_003C35B8:;
                c.r[v0].d[0] = ld16(reg(c, s5) + 320u);
                li(c, s2, reg(c, s2) + 1u);
                c.r[v0].d[0] = c.r[s2].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                c.budget -= 5;
                again = c.r[v0].d[0] != 0ull; li(c, s0, reg(c, s0) + 112u);
                if (again) { YIELD_AT(0x003C3594u); }
            } while (again); }
            c.budget -= 1;
        }
    }
    c.budget -= 2;
    li(c, a0, 256u); CALL(fn::operator_new_00100590, 0x003C35D8u);
    c.budget -= 2;
    { const bool t = c.r[v0].d[0] != 0ull; c.r[s0].d[0] = c.r[v0].d[0];
        if (t) {
            st32(reg(c, s0), 0u);
            li(c, a0, reg(c, s0) + 16u);
            c.budget -= 4;
            st32(reg(c, s0) + 4u, 0u); CALL(fn::mat4_set_identity_00322CE0, 0x003C36C8u);
            c.budget -= 2;
            li(c, a0, reg(c, s0) + 80u); CALL(fn::mat4_set_identity_00322CE0, 0x003C36D0u);
            st32(reg(c, s0) + 144u, 0u);
            c.r[v0].sd[0] = sx(f32(1.0f));
            st32(reg(c, s0) + 148u, 0u);
            li(c, a0, reg(c, s0) + 176u);
            st32(reg(c, s0) + 152u, 0u);
            st32(reg(c, s0) + 156u, reg(c, v0));
            st32(reg(c, s0) + 160u, 0u);
            st32(reg(c, s0) + 164u, 0u);
            st32(reg(c, s0) + 168u, 0u);
            c.budget -= 11;
            st32(reg(c, s0) + 172u, reg(c, v0)); CALL(fn::mat4_set_identity_00322CE0, 0x003C36FCu);
            c.budget -= 2;
            YIELD_AT(0x003C35E0u);
        }
    }
    c.budget -= 2;
    st32(reg(c, s6) + particulas_dos_partes_b::bloque_matrices, reg(c, s0));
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
    RETURN_FRAME(272);
}
