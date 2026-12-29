// math3d: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de
// core_engine_tasks.cpp). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los
// retornos en kCleanReturns estan alla. Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el
// original pone antes de llamar se ponen igual; los que no toca quedan como los dejo la llamada anterior (o quien
// llamo). Los destinos sin nombre van por su direccion.
// l59-l80 (2026-12-15, pc2).

namespace {

// identity_return_self_001599B0 y FUN_00198E70: mat4_set_identity_00322CE0 sobre a0; devuelven a0.
Task identity_return_self(Guest &g, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    co_await g.invoke(fn::mat4_set_identity_00322CE0, back);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

Task identity_return_self_001599B0(Guest &g) { return identity_return_self(g, 0x001599C4u); }

Task identity_return_self_198e70(Guest &g) { return identity_return_self(g, 0x00198E84u); }

// rotation_matrix_about_{z,y,x}: escriben en la matriz a0 el seno y el coseno del angulo f12 (libm_sinf_0011D110
// y libm_cosf_0011CE70) en las cuatro celdas de su eje: cos en cos_a y cos_b, sin en sin_pos y -sin en sin_neg.
// Devuelven a0; f0 queda con -sin.
Task rotation_matrix_axis(Guest &g, std::uint32_t cos_a, std::uint32_t cos_b, std::uint32_t sin_pos,
                          std::uint32_t sin_neg, std::uint32_t back_sin, std::uint32_t back_cos) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t matrix = u32(self);
    const std::uint32_t angle = c.f[12];
    g.cycles(7);
    co_await g.invoke(fn::libm_sinf_0011D110, back_sin);
    c.f[12] = angle;
    const std::uint32_t sine = c.f[0];
    g.cycles(3);
    co_await g.invoke(fn::libm_cosf_0011CE70, back_cos);
    g.write32(matrix + cos_a, c.f[0]);
    c.r[v0].d[0] = self;
    g.write32(matrix + cos_b, c.f[0]);
    c.f[0] = sine ^ 0x80000000u;
    g.write32(matrix + sin_pos, sine);
    g.write32(matrix + sin_neg, c.f[0]);
    g.cycles(11);
    co_return c.r[v0].d[0];
}
Task rotation_matrix_about_z_00322B90(Guest &g) { return rotation_matrix_axis(g, 0u, 20u, 4u, 16u, 0x00322BACu, 0x00322BB8u); }
Task rotation_matrix_about_y_00322BF0(Guest &g) { return rotation_matrix_axis(g, 0u, 40u, 32u, 8u, 0x00322C0Cu, 0x00322C18u); }
Task rotation_matrix_about_x_00322C50(Guest &g) { return rotation_matrix_axis(g, 20u, 40u, 24u, 36u, 0x00322C6Cu, 0x00322C78u); }

// table_then_delete_00322DA0 y table_then_delete_00323F50 (destructores): si a0 no es nulo ponen table en +offset y, si la media palabra a1 es
// positiva, liberan a0 con operator_delete_00100400. Devuelven a0.
Task table_then_delete(Guest &g, std::uint32_t table, std::uint32_t offset, std::uint32_t back) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(6);
    if (self != 0ull) {
        li(c, v1, table);
        c.r[v0].d[0] = u64(i64(i16(g.arg(1))));
        g.cycles(6);
        g.write32(u32(self) + offset, table);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, back);
        }
        g.cycles(1);
    }
    c.r[v0].d[0] = self;
    g.cycles(4);
    co_return c.r[v0].d[0];
}
// FUN_00322DA0: tabla 0x004CC6A0 en +0.
Task table_then_delete_00322DA0(Guest &g) { return table_then_delete(g, 0x004CC6A0u, 0u, 0x00322DD8u); }
// FUN_00323F50: tabla 0x004CC6B0 en +8.
Task table_then_delete_00323F50(Guest &g) { return table_then_delete(g, 0x004CC6B0u, 8u, 0x00323F88u); }

// FUN_001467C0: si math_test_sphere_against_triangle_00146840 (registros como llegaron) devuelve no cero devuelve 1; si no arma en el marco
// (+80) con build_box_frame_00147380(marco + 80, a0) y devuelve math_test_sphere_against_triangle_00146840(marco + 80, a1, a2) con f12 como llego.
Task test_or_transform_1467c0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t second = g.arg(1);
    const std::uint64_t third = g.arg(2);
    const std::uint32_t scale = c.f[12];
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(11);
    co_await g.invoke(fn::math_test_sphere_against_triangle_00146840, 0x001467ECu);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        li(c, v0, 1u);
    } else {
        g.cycles(3);
        co_await g.invoke(fn::build_box_frame_00147380, 0x00146808u, frame + 80u, self);
        c.f[12] = scale;
        g.cycles(5);
        co_await g.invoke(fn::math_test_sphere_against_triangle_00146840, 0x0014681Cu, frame + 80u, second, third);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00146E10: prueba math_test_segment_against_triangle_00146EA0 con los cinco argumentos como llegan; si da distinto de cero devuelve 1, si no
// transforma a0 con build_box_frame_00147380(sp+96, a0) y repite math_test_segment_against_triangle_00146EA0 sobre sp+96 con a1, a2, a3 y t0 originales.
Task test_or_transform_146e10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t arg0 = g.arg(0);
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    const std::uint64_t arg3 = c.r[a3].d[0];
    const std::uint64_t arg4 = c.r[t0].d[0];
    const std::uint32_t frame = c.r[sp].w[0];
    g.cycles(13);
    co_await g.invoke(fn::math_test_segment_against_triangle_00146EA0, 0x00146E44u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        li(c, v0, 1u);
    } else {
        c.r[a1].d[0] = arg0;
        g.cycles(3);
        li(c, a0, frame + 96u);
        co_await g.invoke(fn::build_box_frame_00147380, 0x00146E60u);
        c.r[a1].d[0] = arg1;
        c.r[a2].d[0] = arg2;
        c.r[a3].d[0] = arg3;
        c.r[t0].d[0] = arg4;
        g.cycles(6);
        li(c, a0, frame + 96u);
        co_await g.invoke(fn::math_test_segment_against_triangle_00146EA0, 0x00146E78u);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// array_holder_destruct_00147FE0 (destructor): si a0 no es nulo libera el arreglo de +12 (bloque en +12 menos 16) con
// operator_delete_array_00100380, borra +12, +0, +4, +8 y el byte +16 y, si la media palabra a1 es positiva, libera
// a0 con operator_delete_00100400. Devuelve a0.
Task array_holder_destruct_147fe0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = u32(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, g.read32(object + 12u));
        g.cycles(3);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            li(c, a0, c.r[v0].w[0] - 16u);
            co_await g.invoke(fn::operator_delete_array_00100380, 0x00148010u);
        }
        g.write32(object + 12u, 0u);
        g.write32(object, 0u);
        g.write32(object + 4u, 0u);
        g.write32(object + 8u, 0u);
        g.write8(object + 16u, 0u);
        c.r[v0].d[0] = u64(i64(i16(flags)));
        g.cycles(8);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x00148038u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00137E70: lleva el angulo f12 al rango [-pi, pi] con fmodf_0011D2A0(f12 +- pi, 2 pi) -+ pi y lo guarda en
// *a0. f1 es local (no se devuelve).
Task wrap_angle_137e70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t out = u32(g.arg(0));
    std::uint32_t pi = 0x40490FDBu;
    li(c, v1, 0x40490FDBu);
    fpu_compare(c, fp::key(c.f[12]) <= fp::key(pi));
    g.cycles(9);
    if (!(c.fcr31 & kFpuCondition)) {
        li(c, v0, 0x40C90FDBu);
        c.f[13] = f32(6.2831855f);
        g.cycles(5);
        c.f[12] = fp::ee::add(c.fcr31, pi, c.f[12]);
        co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00137ECCu);
        li(c, v1, 0x40490FDBu);
        pi = 0x40490FDBu;
        g.cycles(5);
        c.f[12] = fp::ee::sub(c.fcr31, c.f[0], pi);
        co_await g.loop(0x00137EB0u);
    } else {
        li(c, v1, 0xC0490FDBu);
        c.f[0] = f32(-3.1415927f);
        fpu_compare(c, fp::key(c.f[12]) < fp::key(c.f[0]));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            li(c, v0, 0x40C90FDBu);
            c.f[13] = f32(6.2831855f);
            g.cycles(5);
            c.f[12] = fp::ee::sub(c.fcr31, c.f[12], pi);
            co_await g.invoke(fn::forward_to_fmodf_0011D2A0, 0x00137EF4u);
            li(c, v1, 0x40490FDBu);
            pi = 0x40490FDBu;
            g.cycles(5);
            c.f[12] = fp::ee::add(c.fcr31, pi, c.f[0]);
            co_await g.loop(0x00137EB0u);
        }
    }
    g.cycles(2);
    g.write32(out, c.f[12]);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00147F20: rehace el arreglo de a0 con a1 elementos de 64 bytes: libera el bloque anterior (+12 - 16) con
// operator_delete_array_00100380, borra la cabecera, guarda a1 en +4, pide (a1 << 6) + 16 bytes con operator_new_array_00100480 y, si los obtuvo,
// los inicializa con construct_new_array_001022A0(bloque, 0x00147EE0, 0, 64, a1). Guarda el resultado en +12.
Task array_realloc_147f20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = u32(g.arg(0));
    const std::uint32_t count = u32(g.arg(1));
    li(c, v0, g.read32(object + 12u));
    g.cycles(10);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00147F50u, word(c.r[v0].w[0] - 16u));
    }
    g.write32(object + 12u, 0u);
    g.write32(object, 0u);
    g.write32(object + 4u, 0u);
    g.write32(object + 8u, 0u);
    g.write8(object + 16u, 0u);
    g.write32(object, 0u);
    g.write32(object + 4u, count);
    const std::uint64_t stored = word(g.read32(object + 4u));
    li(c, v0, u32(stored) << 6);
    g.cycles(12);
    co_await g.invoke(fn::operator_new_array_00100480, 0x00147F80u, word(c.r[v0].w[0] + 16u));
    g.cycles(2);
    std::uint64_t block = c.r[v0].d[0];
    if (block != 0ull) {
        c.r[t0].d[0] = stored;
        g.cycles(8);
        co_await g.invoke(fn::construct_new_array_001022A0, 0x00147FB0u, block, 0x00147EE0u, 0u, 64u);
        g.cycles(2);
        block = c.r[v0].d[0];
        co_await g.loop(0x00147F88u);
    }
    g.cycles(2);
    g.write32(object + 12u, u32(block));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_003235B0: si a0 es menor que a1 enlaza a0 en a1 + 4 y devuelve a1; si no, avanza por los enlaces +4 de a0
// mientras a1 sea menor que el siguiente, llama a linked_list_insert_after_node_recursive_003222F0(nodo, a1) y devuelve el a0 original.
Task link_insert_3235b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t other = g.arg(1);
    c.r[v0].d[0] = self < other ? 1ull : 0ull;
    g.cycles(7);
    if (c.r[v0].d[0] != 0ull) {
        g.write32(u32(other) + 4u, u32(self));
        g.cycles(3);
        c.r[v0].d[0] = other;
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, v0, g.read32(u32(self) + 4u));
    g.cycles(4);
    if (other < c.r[v0].d[0]) {
        for (;;) {
            li(c, a0, g.read32(c.r[a0].w[0] + 4u));
            li(c, v0, g.read32(c.r[a0].w[0] + 4u));
            g.cycles(7);
            if (!(other < c.r[v0].d[0])) break;
            co_await g.loop(0x003235DCu);
        }
        g.cycles(2);
    }
    g.cycles(2);
    co_await g.invoke(fn::linked_list_insert_after_node_recursive_003222F0, 0x00323614u);
    c.r[v0].d[0] = self;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00145150: cuaternion de rotacion: con la longitud del eje a1 (vec3_length_00323E30) en 0 escribe (0, 0, 0, 1) en a0;
// si no, con el angulo f12 calcula w = coseno y s = seno / longitud (libm_floorf_0011CF70, libm_sinf_0011D110, libm_cosf_0011CE70) y
// escribe (eje * s, w).
Task axis_angle_quat_145150(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t out = c.r[a0].w[0];
    const std::uint64_t axis = c.r[a1].d[0];
    const std::uint32_t source = c.r[a1].w[0];
    std::uint32_t fp21 = c.f[12];
    c.r[a0].d[0] = axis;
    g.cycles(11);
    co_await g.invoke(fn::vec3_length_00323E30, 0x0014517Cu);
    std::uint32_t fp20 = c.f[0];
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(fp20));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.write32(out, c.f[0]);
        li(c, v1, f32(1.0f));
        g.write32(out + 4u, c.f[0]);
        g.write32(out + 8u, c.f[0]);
        g.cycles(6);
        g.write32(out + 12u, f32(1.0f));
    } else {
        li(c, v0, 0x40490FDBu);
        c.f[0] = f32(3.1415927f);
        c.f[12] = fp::ee::div(c.fcr31, fp21, c.f[0]);
        g.cycles(9);
        co_await g.invoke(fn::libm_floorf_0011CF70, 0x001451D0u);
        li(c, v1, 0x40490FDBu);
        li(c, v0, f32(0.5f));
        const std::uint32_t fp2 = 0u;
        const std::uint32_t fp3 = 0x40490FDBu;
        c.facc = fp::ee::add(c.fcr31, fp2, fp21);
        const std::uint32_t fp1 = 0x3F000000u;
        c.f[0] = fp::ee::msub(c.fcr31, c.facc, fp3, c.f[0]);
        fp21 = fp::ee::mul(c.fcr31, fp1, c.f[0]);
        g.cycles(13);
        c.f[12] = fp21;
        co_await g.invoke(fn::libm_sinf_0011D110, 0x00145204u);
        fp20 = fp::ee::div(c.fcr31, c.f[0], fp20);
        g.cycles(7);
        c.f[12] = fp21;
        co_await g.invoke(fn::libm_cosf_0011CE70, 0x00145220u);
        const std::uint32_t x = fp::ee::mul(c.fcr31, fp20, g.read32(source));
        const std::uint32_t y = fp::ee::mul(c.fcr31, fp20, g.read32(source + 4u));
        g.write32(out, x);
        const std::uint32_t z = fp::ee::mul(c.fcr31, fp20, g.read32(source + 8u));
        g.write32(out + 4u, y);
        g.write32(out + 8u, z);
        g.write32(out + 12u, c.f[0]);
        g.cycles(10);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00145DE0: arma en la pila el vector a0 - a1 (w = 1.0) y mide su largo con vec3_length_00323E30; si es menor que
// f12 + f13 lo empuja con vec4_scale_00323B10(pila + 96, a2, f12 = solape) sumando el resultado a a0, y devuelve 1 si el
// solape supera 0.01 (0 en otro caso).
Task push_apart_145de0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v0, f32(1.0f));
    std::uint32_t fp4 = g.read32(c.r[a1].w[0] + 8u);
    std::uint32_t fp2 = g.read32(c.r[a1].w[0] + 4u);
    c.f[0] = g.read32(c.r[a1].w[0]);
    const std::uint64_t other = c.r[a2].d[0];
    const std::uint32_t target = c.r[a0].w[0];
    const std::uint32_t fp5 = g.read32(c.r[a0].w[0] + 8u);
    std::uint64_t result = 0ull;
    std::uint32_t fp3 = g.read32(c.r[a0].w[0] + 4u);
    std::uint32_t fp1 = g.read32(c.r[a0].w[0]);
    std::uint32_t overlap = fp::ee::add(c.fcr31, c.f[12], c.f[13]);
    fp4 = fp::ee::sub(c.fcr31, fp5, fp4);
    g.write32(frame + 92u, c.r[v0].w[0]);
    li(c, a0, frame + 80u);
    fp2 = fp::ee::sub(c.fcr31, fp3, fp2);
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    g.write32(frame + 88u, fp4);
    g.write32(frame + 84u, fp2);
    g.cycles(26);
    g.write32(frame + 80u, c.f[0]);
    co_await g.invoke(fn::vec3_length_00323E30, 0x00145E48u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(overlap));
    g.cycles(3);
    if ((c.fcr31 & kFpuCondition) != 0) {
        overlap = fp::ee::sub(c.fcr31, overlap, c.f[0]);
        c.r[a1].d[0] = other;
        li(c, a0, frame + 96u);
        g.cycles(5);
        c.f[12] = overlap;
        co_await g.invoke(fn::vec4_scale_00323B10, 0x00145E70u);
        li(c, v0, f32(1.0f));
        g.write32(frame + 112u, 0u);
        g.write32(frame + 124u, c.r[v0].w[0]);
        fp3 = g.read32(target);
        li(c, v0, 0x3C230000u);
        g.write32(frame + 116u, 0u);
        c.r[v0].d[0] = c.r[v0].d[0] | 55050ull;  // = 0.01f
        g.write32(frame + 120u, 0u);
        c.f[0] = c.r[v0].w[0];
        ld128(align16(frame + 96u), c.r[v0]);
        fpu_compare(c, fp::key(overlap) <= fp::key(c.f[0]));
        st128(align16(frame + 112u), c.r[v0]);
        fp2 = g.read32(frame + 112u);
        fp1 = g.read32(frame + 116u);
        c.f[0] = g.read32(frame + 120u);
        fp2 = fp::ee::add(c.fcr31, fp3, fp2);
        g.write32(target, fp2);
        fp2 = g.read32(target + 4u);
        fp1 = fp::ee::add(c.fcr31, fp2, fp1);
        g.write32(target + 4u, fp1);
        fp1 = g.read32(target + 8u);
        c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
        g.cycles(24);
        const bool small = (c.fcr31 & kFpuCondition) != 0;
        g.write32(target + 8u, c.f[0]);
        if (!small) {
            g.cycles(2);
            result = 1ull;
        }
        co_await g.loop(0x00145E54u);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00323FC0: si el valor cacheado +4 es negativo consulta el tipo con el metodo +12 de la tabla +8: 1 crea el
// objeto con operator_new_00100590(12) + file_read_object_construct_from_source_00314530, 0 con operator_new_00100590(12) + construct_wrapper_cache_source_value_003149D0 (otro valor usa un objeto nulo);
// guarda en +4 el resultado del metodo +20 del objeto y lo destruye con su metodo +8 (a1 = 1). Devuelve +4.
Task cached_value_323fc0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + valor_en_cache::valor_cacheado));
    g.cycles(7);
    const std::uint64_t self = c.r[a0].d[0];
    if (c.r[v0].sd[0] < 0) {
        std::uint32_t method = g.read32(c.r[a0].w[0] + valor_en_cache::tabla_virtual);
        method = g.read32(method + 12u);
        g.cycles(4);
        std::uint64_t object = 0ull;
        co_await g.invoke(method, 0x00323FF4u);
        li(c, v1, 1u);
        g.cycles(3);
        const bool is_one = c.r[v0].d[0] == c.r[v1].d[0];
        li(c, a0, 12u);
        bool direct = false;
        if (!is_one) {
            g.cycles(2);
            const bool is_zero = c.r[v0].d[0] == 0ull;
            li(c, a0, 12u);
            if (!is_zero) {
                g.cycles(2);
                method = g.read32(u32(object));
                direct = true;
            } else {
                g.cycles(2);
                co_await g.invoke(fn::operator_new_00100590, 0x00324018u);
                g.cycles(2);
                object = c.r[v0].d[0];
                if (c.r[v0].d[0] != 0ull) {
                    c.r[a0].d[0] = c.r[v0].d[0];
                    g.cycles(3);
                    c.r[a1].d[0] = self;
                    co_await g.invoke(fn::construct_wrapper_cache_source_value_003149D0, 0x0032402Cu);
                    object = c.r[v0].d[0];
                    g.cycles(1);
                }
                g.cycles(2);
            }
        } else {
            g.cycles(2);
            co_await g.invoke(fn::operator_new_00100590, 0x00324040u);
            g.cycles(2);
            object = c.r[v0].d[0];
            if (c.r[v0].d[0] != 0ull) {
                c.r[a0].d[0] = c.r[v0].d[0];
                g.cycles(3);
                c.r[a1].d[0] = self;
                co_await g.invoke(fn::file_read_object_construct_from_source_00314530, 0x00324054u);
                object = c.r[v0].d[0];
                g.cycles(1);
            }
        }
        if (!direct) {
            method = g.read32(u32(object));
            g.cycles(1);
        }
        method = g.read32(method + 20u);
        g.cycles(3);
        c.r[a0].d[0] = object;
        co_await g.invoke(method, 0x00324068u);
        g.cycles(2);
        g.write32(u32(self) + valor_en_cache::valor_cacheado, c.r[v0].w[0]);
        if (object != 0ull) {
            method = g.read32(u32(object));
            c.r[a0].d[0] = object;
            method = g.read32(method + 8u);
            g.cycles(5);
            li(c, a1, 1u);
            co_await g.invoke(method, 0x00324084u);
            g.cycles(2);
        }
        co_await g.loop(0x00323FDCu);
    }
    g.cycles(2);
    li(c, v0, g.read32(u32(self) + valor_en_cache::valor_cacheado));
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00322E10: ordena a2 punteros en a1 con el comparador a3 (guardado en *a0): con 7 o mas delega en math3d_quicksort_pointer_table_00322F00
// (a2 = ultimo elemento); con menos hace burbuja intercambiando pares cuando el comparador devuelve positivo.
// Devuelve a0.
Task sort_pointers_322e10(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint64_t first = c.r[a1].d[0];
    g.cycles(10);
    const bool empty = c.r[a2].sd[0] <= 0;
    g.write32(c.r[a0].w[0], c.r[a3].w[0]);
    if (!empty) {
        const bool small = c.r[a2].sd[0] < 7ll;
        g.cycles(3);
        li(c, v0, c.r[a2].w[0] << 2);
        if (small) {
            li(c, v0, c.r[a2].w[0] << 2);
            li(c, v0, u32(first) + c.r[v0].w[0]);
            std::uint64_t last = word(c.r[v0].w[0] - 4u);
            bool more = first < last;
            g.cycles(6);
            c.r[v0].d[0] = self;
            if (!more) {
                g.cycles(9);
                co_return c.r[v0].d[0];
            }
            bool again;
            do {
                c.r[v0].d[0] = first < last ? 1ull : 0ull;
                g.cycles(3);
                const bool pass = c.r[v0].d[0] != 0ull;
                std::uint64_t cursor = first;
                if (pass) {
                    bool inner;
                    do {
                        li(c, a1, g.read32(u32(cursor) + 4u));
                        li(c, v0, g.read32(u32(self)));
                        g.cycles(4);
                        const std::uint32_t compare = c.r[v0].w[0];
                        li(c, a0, g.read32(u32(cursor)));
                        co_await g.invoke(compare, 0x00322EA8u);
                        g.cycles(2);
                        if (c.r[v0].sd[0] > 0) {
                            li(c, v1, g.read32(u32(cursor) + 4u));
                            li(c, v0, g.read32(u32(cursor)));
                            g.write32(u32(cursor) + 4u, c.r[v0].w[0]);
                            g.write32(u32(cursor), c.r[v1].w[0]);
                            g.cycles(4);
                        }
                        cursor = word(u32(cursor) + 4u);
                        c.r[v0].d[0] = cursor < last ? 1ull : 0ull;
                        g.cycles(4);
                        inner = c.r[v0].d[0] != 0ull;
                        if (inner) {
                            co_await g.loop(0x00322E98u);
                        }
                    } while (inner);
                    g.cycles(2);
                    co_await g.loop(0x00322E68u);
                }
                last = word(u32(last) - 4u);
                more = first < last;
                g.cycles(4);
                again = more;
                if (again) {
                    co_await g.loop(0x00322E5Cu);
                }
            } while (again);
            g.cycles(2);
        } else {
            li(c, v0, u32(first) + c.r[v0].w[0]);
            g.cycles(3);
            li(c, a2, c.r[v0].w[0] - 4u);
            co_await g.invoke(fn::math3d_quicksort_pointer_table_00322F00, 0x00322E8Cu);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00147380: a partir de la caja de a1 (minimos +0..+8, maximos +16..+24, otro punto +32..+40) arma en la pila el
// vector de diferencias (+32 - +16) y llama a vec4_scale_00323B10 con f12 = 0.5f, calcula el centro y el punto opuesto, aplica
// init_zero_vector_with_unit_w_001474F0 a las tres filas de 16 bytes de a0, copia con vec4_assign_001474E0 el punto +32 a +0, el maximo a +16 y el
// punto calculado a +32, y termina con math_build_box_frame_from_cross_00147510(a0).
Task build_box_frame_147380(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v0, f32(1.0f));
    std::uint32_t fp5 = g.read32(c.r[a1].w[0] + 40u);
    std::uint32_t fp4 = g.read32(c.r[a1].w[0] + 24u);
    std::uint32_t fp3 = g.read32(c.r[a1].w[0] + 36u);
    std::uint32_t fp2 = g.read32(c.r[a1].w[0] + 20u);
    std::uint32_t fp1 = g.read32(c.r[a1].w[0] + 32u);
    c.f[0] = g.read32(c.r[a1].w[0] + 16u);
    g.write32(frame + 108u, c.r[v0].w[0]);
    li(c, v0, f32(0.5f));
    const std::uint64_t self = c.r[a0].d[0];
    fp4 = fp::ee::sub(c.fcr31, fp5, fp4);
    const std::uint64_t box = c.r[a1].d[0];
    li(c, a0, frame + 112u);
    fp2 = fp::ee::sub(c.fcr31, fp3, fp2);
    li(c, a1, frame + 96u);
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    c.f[12] = c.r[v0].w[0];
    g.write32(frame + 104u, fp4);
    g.write32(frame + 100u, fp2);
    g.cycles(27);
    g.write32(frame + 96u, c.f[0]);
    co_await g.invoke(fn::vec4_scale_00323B10, 0x001473ECu);
    const std::uint32_t box_base = u32(box);
    li(c, v0, f32(1.0f));
    g.write32(frame + 128u, 0u);
    g.write32(frame + 140u, c.r[v0].w[0]);
    const std::uint32_t fp8 = g.read32(box_base + 24u);
    g.write32(frame + 92u, c.r[v0].w[0]);
    c.f[0] = g.read32(box_base + 8u);
    ld128(align16(frame + 112u), c.r[v0]);
    const std::uint32_t fp6 = g.read32(box_base + 20u);
    g.write32(frame + 132u, 0u);
    fp2 = g.read32(box_base + 4u);
    g.write32(frame + 136u, 0u);
    fp4 = g.read32(box_base + 16u);
    fp1 = g.read32(box_base);
    const std::uint64_t upper = word(box_base + 16u);
    const std::uint64_t point = word(box_base + 32u);
    st128(align16(frame + 128u), c.r[v0]);
    std::uint32_t fp7 = g.read32(frame + 136u);
    fp5 = g.read32(frame + 132u);
    fp3 = g.read32(frame + 128u);
    std::uint64_t row = self;
    fp7 = fp::ee::add(c.fcr31, fp8, fp7);
    c.f[0] = fp::ee::sub(c.fcr31, c.f[0], fp7);
    c.f[0] = fp::ee::sub(c.fcr31, fp7, c.f[0]);
    fp5 = fp::ee::add(c.fcr31, fp6, fp5);
    g.write32(frame + 88u, c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, fp2, fp5);
    c.f[0] = fp::ee::sub(c.fcr31, fp5, c.f[0]);
    fp3 = fp::ee::add(c.fcr31, fp4, fp3);
    g.write32(frame + 84u, c.f[0]);
    c.f[0] = fp::ee::sub(c.fcr31, fp1, fp3);
    c.f[0] = fp::ee::sub(c.fcr31, fp3, c.f[0]);
    g.write32(frame + 80u, c.f[0]);
    g.cycles(32);
    bool again;
    do {
        g.cycles(2);
        c.r[a0].d[0] = row;
        co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x00147474u);
        row = word(u32(row) + 16u);
        li(c, a0, u32(self) + 48u);
        c.r[v0].d[0] = row < c.r[a0].d[0] ? 1ull : 0ull;
        g.cycles(5);
        again = c.r[v0].d[0] != 0ull;
        if (again) {
            co_await g.loop(0x0014746Cu);
        }
    } while (again);
    g.cycles(2);
    co_await g.invoke(fn::init_zero_vector_with_unit_w_001474F0, 0x00147490u);
    c.r[a1].d[0] = point;
    g.cycles(3);
    c.r[a0].d[0] = self;
    co_await g.invoke(fn::vec4_assign_001474E0, 0x0014749Cu);
    c.r[a1].d[0] = upper;
    g.cycles(3);
    li(c, a0, u32(self) + 16u);
    co_await g.invoke(fn::vec4_assign_001474E0, 0x001474A8u);
    li(c, a0, u32(self) + 32u);
    g.cycles(3);
    li(c, a1, c.r[sp].w[0] + 80u);
    co_await g.invoke(fn::vec4_assign_001474E0, 0x001474B4u);
    g.cycles(2);
    c.r[a0].d[0] = self;
    co_await g.invoke(fn::math_build_box_frame_from_cross_00147510, 0x001474BCu);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_00145AE0: calcula el angulo entre los puntos a1 y a2 (X y Z): si son iguales usa 0; si no arma la direccion
// (op_set_vec4_components_from_floats_0013B800, vec4_normalized_copy_0013B7A0, call_vec3_dot_0013B780, float_clamp_pointed_value_to_range_0013B740), saca el arco coseno (maybe_forward_angle_double_math_call_0011D270) y, si el resultado es
// valido (convert_float_to_double_0011F118 y double_is_nan_0011CB60 dan cero), le pone el signo segun X. Luego pone la tabla 0x004B97A0 en self+4
// y llama a su metodo +12 con f12 = pi + angulo.
Task set_heading_145ae0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t fp1 = g.read32(c.r[a1].w[0]);
    c.f[0] = g.read32(c.r[a2].w[0]);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t fp3 = g.read32(c.r[a1].w[0] + 8u);
    const std::uint32_t fp2 = g.read32(c.r[a2].w[0] + 8u);
    const std::uint32_t fp23 = fp1 ^ fp::kSign;
    const std::uint32_t fp22 = c.f[0] ^ fp::kSign;
    fpu_compare(c, fp::key(fp23) == fp::key(fp22));
    std::uint32_t fp21 = 0u;
    g.cycles(17);
    bool same = (c.fcr31 & kFpuCondition) != 0;
    if (same) {
        fpu_compare(c, fp::key(fp3) == fp::key(fp2));
        g.cycles(3);
        same = (c.fcr31 & kFpuCondition) != 0;
    }
    if (!same) {
        c.f[13] = fp::ee::sub(c.fcr31, fp2, fp3);
        li(c, v0, f32(1.0f));
        li(c, a0, c.r[sp].w[0] + 64u);
        c.f[15] = c.r[v0].w[0];
        c.f[14] = 0u;
        g.cycles(7);
        c.f[12] = fp::ee::sub(c.fcr31, fp22, fp23);
        co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x00145B80u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[sp].w[0] + 80u);
        co_await g.invoke(fn::vec4_normalized_copy_0013B7A0, 0x00145B8Cu);
        li(c, v0, f32(-1.0f));
        li(c, a0, c.r[sp].w[0] + 48u);
        c.f[13] = c.r[v0].w[0];
        c.f[12] = 0u;
        li(c, v0, f32(1.0f));
        c.f[15] = c.r[v0].w[0];
        g.cycles(8);
        c.f[14] = c.f[12];
        co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x00145BACu);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[sp].w[0] + 80u);
        co_await g.invoke(fn::call_vec3_dot_0013B780, 0x00145BB8u);
        g.write32(c.r[sp].w[0] + 108u, c.f[0]);
        li(c, a0, c.r[sp].w[0] + 108u);
        li(c, a1, c.r[gp].w[0] - 32652u);
        g.cycles(5);
        li(c, a2, c.r[gp].w[0] - 32656u);
        co_await g.invoke(fn::float_clamp_pointed_value_to_range_0013B740, 0x00145BCCu);
        g.write32(c.r[sp].w[0] + 108u, c.f[0]);
        g.cycles(3);
        c.f[12] = c.f[0];
        co_await g.invoke(fn::maybe_forward_angle_double_math_call_0011D270, 0x00145BD8u);
        std::uint32_t fp20 = c.f[0];
        g.cycles(3);
        c.f[12] = fp20;
        co_await g.invoke(fn::convert_float_to_double_0011F118, 0x00145BE4u);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::double_is_nan_0011CB60, 0x00145BECu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            fpu_compare(c, fp::key(fp22) < fp::key(fp23));
            g.cycles(3);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                fp21 = fp20;
            } else {
                fp20 = fp20 ^ fp::kSign;
                fp21 = fp20;
                g.cycles(2);
            }
            g.cycles(2);
        }
        co_await g.loop(0x00145B30u);
    }
    li(c, v1, 0x004C0000u - 26720u);
    li(c, v0, 0x40490FDBu);
    g.write32(u32(self) + 4u, c.r[v1].w[0]);
    c.f[0] = c.r[v0].w[0];
    std::uint32_t method = g.read32(u32(self) + 4u);
    c.r[a0].d[0] = self;
    method = g.read32(method + 12u);
    g.cycles(11);
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], fp21);
    co_await g.invoke(method, 0x00145B5Cu);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00145F00: separa dos puntos (a0 y a1) si su distancia (vec3_length_00323E30 sobre a0 - a1) es menor que f12 + f13:
// escala la direccion con la mitad del solapamiento (vec4_scale_00323B10 hacia a2 y hacia a3) y suma cada vector a su punto.
// Devuelve 1 si el solapamiento era mayor que 0.01 y 0 en otro caso.
Task push_apart_145f00(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, f32(1.0f));
    const std::uint64_t out_a = c.r[a2].d[0];
    const std::uint64_t out_b = c.r[a3].d[0];
    const std::uint32_t pa = c.r[a0].w[0];
    const std::uint32_t pb = c.r[a1].w[0];
    std::uint64_t result = 0ull;
    std::uint32_t fp5 = g.read32(pa + 8u);
    std::uint32_t fp4 = g.read32(pb + 8u);
    std::uint32_t fp3 = g.read32(pa + 4u);
    std::uint32_t fp2 = g.read32(pb + 4u);
    std::uint32_t fp1 = g.read32(pa);
    c.f[0] = g.read32(pb);
    std::uint32_t fp20 = fp::ee::add(c.fcr31, c.f[12], c.f[13]);
    fp4 = fp::ee::sub(c.fcr31, fp5, fp4);
    li(c, a0, c.r[sp].w[0] + 112u);
    g.write32(c.r[sp].w[0] + 124u, c.r[v0].w[0]);
    fp2 = fp::ee::sub(c.fcr31, fp3, fp2);
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    g.write32(c.r[sp].w[0] + 120u, fp4);
    g.write32(c.r[sp].w[0] + 116u, fp2);
    g.cycles(31);
    g.write32(c.r[sp].w[0] + 112u, c.f[0]);
    co_await g.invoke(fn::vec3_length_00323E30, 0x00145F7Cu);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(fp20));
    g.cycles(3);
    if ((c.fcr31 & kFpuCondition) != 0) {
        fp20 = fp::ee::sub(c.fcr31, fp20, c.f[0]);
        li(c, v0, f32(0.5f));
        c.r[a1].d[0] = out_a;
        li(c, a0, c.r[sp].w[0] + 160u);
        c.f[0] = c.r[v0].w[0];
        const std::uint32_t fp21 = fp::ee::mul(c.fcr31, c.f[0], fp20);
        g.cycles(9);
        c.f[12] = fp21;
        co_await g.invoke(fn::vec4_scale_00323B10, 0x00145FB4u);
        li(c, v0, f32(1.0f));
        g.write32(c.r[sp].w[0] + 176u, 0u);
        g.write32(c.r[sp].w[0] + 188u, c.r[v0].w[0]);
        fp3 = g.read32(pa);
        ld128(align16(c.r[sp].w[0] + 160u), c.r[v0]);
        c.r[a1].d[0] = out_b;
        g.write32(c.r[sp].w[0] + 180u, 0u);
        c.f[12] = fp21;
        g.write32(c.r[sp].w[0] + 184u, 0u);
        li(c, a0, c.r[sp].w[0] + 128u);
        st128(align16(c.r[sp].w[0] + 176u), c.r[v0]);
        fp2 = g.read32(c.r[sp].w[0] + 176u);
        fp1 = g.read32(c.r[sp].w[0] + 180u);
        c.f[0] = g.read32(c.r[sp].w[0] + 184u);
        fp2 = fp::ee::add(c.fcr31, fp3, fp2);
        g.write32(pa, fp2);
        fp2 = g.read32(pa + 4u);
        fp1 = fp::ee::add(c.fcr31, fp2, fp1);
        g.write32(pa + 4u, fp1);
        fp1 = g.read32(pa + 8u);
        c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
        g.cycles(23);
        g.write32(pa + 8u, c.f[0]);
        co_await g.invoke(fn::vec4_scale_00323B10, 0x00146010u);
        li(c, v0, f32(1.0f));
        g.write32(c.r[sp].w[0] + 144u, 0u);
        g.write32(c.r[sp].w[0] + 156u, c.r[v0].w[0]);
        fp3 = g.read32(pb);
        li(c, v0, f32(0.01f));
        g.write32(c.r[sp].w[0] + 148u, 0u);
        g.write32(c.r[sp].w[0] + 152u, 0u);
        c.f[0] = c.r[v0].w[0];
        ld128(align16(c.r[sp].w[0] + 128u), c.r[v0]);
        fpu_compare(c, fp::key(fp20) <= fp::key(c.f[0]));
        st128(align16(c.r[sp].w[0] + 144u), c.r[v0]);
        fp2 = g.read32(c.r[sp].w[0] + 144u);
        fp1 = g.read32(c.r[sp].w[0] + 148u);
        c.f[0] = g.read32(c.r[sp].w[0] + 152u);
        fp2 = fp::ee::add(c.fcr31, fp3, fp2);
        g.write32(pb, fp2);
        fp2 = g.read32(pb + 4u);
        fp1 = fp::ee::add(c.fcr31, fp2, fp1);
        g.write32(pb + 4u, fp1);
        fp1 = g.read32(pb + 8u);
        c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
        g.cycles(24);
        const bool small = (c.fcr31 & kFpuCondition) != 0;
        g.write32(pb + 8u, c.f[0]);
        if (!small) {
            g.cycles(2);
            result = 1ull;
        }
        co_await g.loop(0x00145F88u);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_00145270: igual que set_heading_00145AE0 pero con el vector que llena math_rotate_vec3_by_built_matrix_00145470 (X en sp+96, Z en sp+104) contra
// el punto global en gp-32688/gp-32684: calcula el angulo, pone la tabla 0x004B97A0 en self+4 y llama a su metodo
// +12 con f12 = pi + angulo.
Task set_heading_145270(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    li(c, a0, c.r[sp].w[0] + 96u);
    g.cycles(9);
    co_await g.invoke(fn::math_rotate_vec3_by_built_matrix_00145470, 0x00145294u);
    std::uint32_t fp1 = g.read32(c.r[sp].w[0] + 96u);
    c.f[0] = g.read32(c.r[gp].w[0] - 32688u);
    std::uint32_t fp21 = 0u;
    const std::uint32_t fp22 = fp1 ^ fp::kSign;
    fpu_compare(c, fp::key(c.f[0]) == fp::key(fp22));
    g.cycles(7);
    const std::uint32_t fp2 = g.read32(c.r[sp].w[0] + 104u);
    bool same = (c.fcr31 & kFpuCondition) != 0;
    if (same) {
        c.f[0] = g.read32(c.r[gp].w[0] - 32684u);
        fpu_compare(c, fp::key(c.f[0]) == fp::key(fp2));
        g.cycles(4);
        same = (c.fcr31 & kFpuCondition) != 0;
    }
    if (!same) {
        fp1 = g.read32(c.r[gp].w[0] - 32688u);
        li(c, v0, f32(1.0f));
        c.f[0] = g.read32(c.r[gp].w[0] - 32684u);
        li(c, a0, c.r[sp].w[0] + 64u);
        c.f[15] = c.r[v0].w[0];
        c.f[14] = 0u;
        c.f[12] = fp::ee::sub(c.fcr31, fp22, fp1);
        g.cycles(9);
        c.f[13] = fp::ee::sub(c.fcr31, fp2, c.f[0]);
        co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x00145318u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[sp].w[0] + 80u);
        co_await g.invoke(fn::vec4_normalized_copy_0013B7A0, 0x00145324u);
        li(c, v0, f32(-1.0f));
        li(c, a0, c.r[sp].w[0] + 48u);
        c.f[13] = c.r[v0].w[0];
        c.f[12] = 0u;
        li(c, v0, f32(1.0f));
        c.f[15] = c.r[v0].w[0];
        g.cycles(8);
        c.f[14] = c.f[12];
        co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x00145344u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[sp].w[0] + 80u);
        co_await g.invoke(fn::call_vec3_dot_0013B780, 0x00145350u);
        g.write32(c.r[sp].w[0] + 124u, c.f[0]);
        li(c, a0, c.r[sp].w[0] + 124u);
        li(c, a1, c.r[gp].w[0] - 32676u);
        g.cycles(5);
        li(c, a2, c.r[gp].w[0] - 32680u);
        co_await g.invoke(fn::float_clamp_pointed_value_to_range_0013B740, 0x00145364u);
        g.write32(c.r[sp].w[0] + 124u, c.f[0]);
        g.cycles(3);
        c.f[12] = c.f[0];
        co_await g.invoke(fn::maybe_forward_angle_double_math_call_0011D270, 0x00145370u);
        std::uint32_t fp20 = c.f[0];
        g.cycles(3);
        c.f[12] = fp20;
        co_await g.invoke(fn::convert_float_to_double_0011F118, 0x0014537Cu);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::double_is_nan_0011CB60, 0x00145384u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            c.f[0] = g.read32(c.r[gp].w[0] - 32688u);
            fpu_compare(c, fp::key(fp22) < fp::key(c.f[0]));
            g.cycles(4);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                fp21 = fp20;
            } else {
                fp20 = fp20 ^ fp::kSign;
                fp21 = fp20;
                g.cycles(2);
            }
            g.cycles(2);
        }
        co_await g.loop(0x001452C0u);
    }
    li(c, v1, 0x004C0000u - 26720u);
    li(c, v0, 0x40490FDBu);
    g.write32(u32(self) + 4u, c.r[v1].w[0]);
    c.f[0] = c.r[v0].w[0];
    std::uint32_t method = g.read32(u32(self) + 4u);
    c.r[a0].d[0] = self;
    method = g.read32(method + 12u);
    g.cycles(11);
    c.f[12] = fp::ee::add(c.fcr31, c.f[0], fp21);
    co_await g.invoke(method, 0x001452ECu);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_00146250: separa el punto a0 del punto a1 cuando la distancia (vec3_length_00323E30 sobre la diferencia) es menor
// que f12 + f13. Si los dos puntos no coinciden en x y z calcula el angulo en el plano con op_set_vec4_components_from_floats_0013B800,
// vec4_normalized_copy_0013B7A0, call_vec3_dot_0013B780, float_clamp_pointed_value_to_range_0013B740 y maybe_forward_angle_double_math_call_0011D270 (signo segun el orden en x). Arma una rotacion con
// mat4_set_identity_cached_00137DB0, mat4_pre_rotate_a_00137D00 y mat4_copy_00137CA0, rota {0, 0, faltante} con vec4_transform_mat4_003239D0 y suma el resultado a a0.
// Devuelve 1 si hubo empuje y 0 si no.
Task push_apart_00146250(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    std::uint32_t fp1 = c.f[1];
    std::uint32_t fp2 = c.f[2];
    std::uint32_t fp3 = c.f[3];
    std::uint32_t fp4 = c.f[4];
    std::uint32_t fp5 = c.f[5];
    std::uint32_t fp20 = c.f[20];
    std::uint32_t fp21 = c.f[21];
    std::uint32_t fp22 = c.f[22];
    std::uint32_t fp23 = c.f[23];
    std::uint32_t fp24 = c.f[24];
    c.r[v0].sd[0] = i32(f32(1.0f));
    fp4 = g.read32(c.r[a1].w[0] + 8u);
    fp2 = g.read32(c.r[a1].w[0] + 4u);
    c.f[0] = g.read32(c.r[a1].w[0]);
    const std::uint32_t pa = c.r[a0].w[0];
    const std::uint32_t pb = c.r[a1].w[0];
    std::uint64_t result = 0ull;
    fp5 = g.read32(c.r[a0].w[0] + 8u);
    fp3 = g.read32(c.r[a0].w[0] + 4u);
    fp1 = g.read32(c.r[a0].w[0]);
    fp20 = fp::ee::add(c.fcr31, c.f[12], c.f[13]);
    fp4 = fp::ee::sub(c.fcr31, fp5, fp4);
    g.write32(c.r[sp].w[0] + 220u, c.r[v0].w[0]);
    li(c, a0, c.r[sp].w[0] + 208u);
    fp2 = fp::ee::sub(c.fcr31, fp3, fp2);
    c.f[0] = fp::ee::sub(c.fcr31, fp1, c.f[0]);
    g.write32(c.r[sp].w[0] + 216u, fp4);
    g.write32(c.r[sp].w[0] + 212u, fp2);
    g.cycles(30);
    g.write32(c.r[sp].w[0] + 208u, c.f[0]);
    co_await g.invoke(fn::vec3_length_00323E30, 0x001462C8u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(fp20));
    g.cycles(3);
    if (!(c.fcr31 & kFpuCondition)) {
        g.cycles(2);
        c.r[v0].d[0] = result;
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    fp24 = fp::ee::sub(c.fcr31, fp20, c.f[0]);
    fp1 = g.read32(pa);
    c.f[0] = g.read32(pb);
    fp3 = g.read32(pa + 8u);
    fp2 = g.read32(pb + 8u);
    fp21 = 0u;
    fp23 = fp1 ^ fp::kSign;
    fp22 = c.f[0] ^ fp::kSign;
    fpu_compare(c, fp::key(fp23) == fp::key(fp22));
    g.cycles(11);
    bool angle = !(c.fcr31 & kFpuCondition);
    result = 1ull;
    if (!angle) {
        fpu_compare(c, fp::key(fp3) == fp::key(fp2));
        g.cycles(3);
        angle = !(c.fcr31 & kFpuCondition);
    }
    if (angle) {
        c.f[13] = fp::ee::sub(c.fcr31, fp2, fp3);
        c.r[v0].sd[0] = i32(f32(1.0f));
        li(c, a0, c.r[sp].w[0] + 176u);
        c.f[15] = c.r[v0].w[0];
        c.f[14] = 0u;
        g.cycles(7);
        c.f[12] = fp::ee::sub(c.fcr31, fp22, fp23);
        co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x001463E0u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[sp].w[0] + 192u);
        co_await g.invoke(fn::vec4_normalized_copy_0013B7A0, 0x001463ECu);
        c.r[v0].sd[0] = i32(f32(-1.0f));
        li(c, a0, c.r[sp].w[0] + 160u);
        c.f[13] = c.r[v0].w[0];
        c.f[12] = 0u;
        c.r[v0].sd[0] = i32(f32(1.0f));
        c.f[15] = c.r[v0].w[0];
        g.cycles(8);
        c.f[14] = c.f[12];
        co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x0014640Cu);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, c.r[sp].w[0] + 192u);
        co_await g.invoke(fn::call_vec3_dot_0013B780, 0x00146418u);
        g.write32(c.r[sp].w[0] + 348u, c.f[0]);
        li(c, a0, c.r[sp].w[0] + 348u);
        li(c, a1, c.r[gp].w[0] - 32652u);
        g.cycles(5);
        li(c, a2, c.r[gp].w[0] - 32656u);
        co_await g.invoke(fn::float_clamp_pointed_value_to_range_0013B740, 0x0014642Cu);
        g.write32(c.r[sp].w[0] + 348u, c.f[0]);
        g.cycles(3);
        c.f[12] = c.f[0];
        co_await g.invoke(fn::maybe_forward_angle_double_math_call_0011D270, 0x00146438u);
        fp20 = c.f[0];
        g.cycles(3);
        c.f[12] = fp20;
        co_await g.invoke(fn::convert_float_to_double_0011F118, 0x00146444u);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::double_is_nan_0011CB60, 0x0014644Cu);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            fpu_compare(c, fp::key(fp22) < fp::key(fp23));
            g.cycles(3);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                fp21 = fp20;
            } else {
                fp20 = fp20 ^ fp::kSign;
                fp21 = fp20;
                g.cycles(2);
            }
            g.cycles(2);
        }
        co_await g.loop(0x0014630Cu);
    }
    c.r[v0].sd[0] = i32(0x004C0000u);
    li(c, a0, c.r[sp].w[0] + 336u);
    li(c, v0, c.r[v0].w[0] - 26720u);  // dato tv_angulo
    g.write32(c.r[sp].w[0] + 340u, c.r[v0].w[0]);
    target = g.read32(c.r[a0].w[0] + 4u);
    target = g.read32(target + 12u);
    g.cycles(8);
    c.f[12] = fp21;
    co_await g.invoke(target, 0x0014632Cu);
    g.cycles(2);
    li(c, a0, c.r[sp].w[0] + 96u);
    co_await g.invoke(fn::mat4_set_identity_cached_00137DB0, 0x00146334u);
    li(c, a0, c.r[sp].w[0] + 96u);
    g.cycles(3);
    li(c, a1, c.r[sp].w[0] + 336u);
    co_await g.invoke(fn::mat4_pre_rotate_a_00137D00, 0x00146340u);
    c.r[a1].d[0] = c.r[v0].d[0];
    g.cycles(3);
    li(c, a0, c.r[sp].w[0] + 224u);
    co_await g.invoke(fn::mat4_copy_00137CA0, 0x0014634Cu);
    c.r[v0].sd[0] = i32(f32(1.0f));
    li(c, a0, c.r[sp].w[0] + 304u);
    g.write32(c.r[sp].w[0] + 300u, c.r[v0].w[0]);
    li(c, a1, c.r[sp].w[0] + 288u);
    li(c, a2, c.r[sp].w[0] + 224u);
    g.write32(c.r[sp].w[0] + 288u, 0u);
    g.write32(c.r[sp].w[0] + 296u, fp24);
    g.cycles(9);
    g.write32(c.r[sp].w[0] + 292u, 0u);
    co_await g.invoke(fn::vec4_transform_mat4_003239D0, 0x00146370u);
    c.r[v0].sd[0] = i32(f32(1.0f));
    g.write32(c.r[sp].w[0] + 320u, 0u);
    g.write32(c.r[sp].w[0] + 332u, c.r[v0].w[0]);
    fp3 = g.read32(pa);
    ld128(align16(c.r[sp].w[0] + 304u), c.r[v0]);
    g.write32(c.r[sp].w[0] + 324u, 0u);
    g.write32(c.r[sp].w[0] + 328u, 0u);
    st128(align16(c.r[sp].w[0] + 320u), c.r[v0]);
    fp2 = g.read32(c.r[sp].w[0] + 320u);
    fp1 = g.read32(c.r[sp].w[0] + 324u);
    c.f[0] = g.read32(c.r[sp].w[0] + 328u);
    fp2 = fp::ee::add(c.fcr31, fp3, fp2);
    g.write32(pa, fp2);
    fp2 = g.read32(pa + 4u);
    fp1 = fp::ee::add(c.fcr31, fp2, fp1);
    g.write32(pa + 4u, fp1);
    fp1 = g.read32(pa + 8u);
    c.f[0] = fp::ee::add(c.fcr31, fp1, c.f[0]);
    g.write32(pa + 8u, c.f[0]);
    g.cycles(21);
    c.r[v0].d[0] = result;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// FUN_001464B0: separa dos esferas a0 y a1 de radios f12 y f13. Si la distancia (vec3_length_00323E30) es menor que
// la suma, calcula media penetracion; si no estan alineadas en x/z saca el angulo con op_set_vec4_components_from_floats_0013B800,
// vec4_normalized_copy_0013B7A0, call_vec3_dot_0013B780, float_clamp_pointed_value_to_range_0013B740, maybe_forward_angle_double_math_call_0011D270, convert_float_to_double_0011F118 y double_is_nan_0011CB60. Arma dos rotaciones
// (metodo +12 de las tablas 0x004B97A0 con el angulo y el angulo + pi), las aplica con vec4_transform_mat4_003239D0 y suma
// los desplazamientos a a0 y a1. Devuelve 1 si hubo choque.
Task separate_spheres_1464b0(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t target = 0u;
    const std::uint32_t pa = c.r[a0].w[0];
    const std::uint32_t pb = c.r[a1].w[0];
    const std::uint32_t sp0 = c.r[sp].w[0];
    std::uint64_t result = 0ull;
    li(c, v0, f32(1.0f));
    std::uint32_t az = g.read32(pa + 8u);
    std::uint32_t bz = g.read32(pb + 8u);
    std::uint32_t ay = g.read32(pa + 4u);
    std::uint32_t by = g.read32(pb + 4u);
    std::uint32_t ax = g.read32(pa);
    c.f[0] = g.read32(pb);
    const std::uint32_t radius = fp::ee::add(c.fcr31, c.f[12], c.f[13]);
    const std::uint32_t dz = fp::ee::sub(c.fcr31, az, bz);
    li(c, a0, sp0 + 272u);
    g.write32(sp0 + 284u, c.r[v0].w[0]);
    const std::uint32_t dy = fp::ee::sub(c.fcr31, ay, by);
    c.f[0] = fp::ee::sub(c.fcr31, ax, c.f[0]);
    g.write32(sp0 + 280u, dz);
    g.write32(sp0 + 276u, dy);
    g.cycles(30);
    g.write32(sp0 + 272u, c.f[0]);
    co_await g.invoke(fn::vec3_length_00323E30, 0x00146528u);
    fpu_compare(c, fp::key(c.f[0]) < fp::key(radius));
    g.cycles(3);
    if (!(c.fcr31 & kFpuCondition)) {
        g.cycles(2);
        c.r[v0].d[0] = result;
        g.cycles(11);
        co_return c.r[v0].d[0];
    }
    std::uint32_t gap = fp::ee::sub(c.fcr31, radius, c.f[0]);
    li(c, v0, f32(0.5f));
    c.f[0] = g.read32(pa);
    std::uint32_t angle = 0u;
    const std::uint32_t push = fp::ee::mul(c.fcr31, c.r[v0].w[0], gap);
    const std::uint32_t nax = c.f[0] ^ fp::kSign;
    c.f[0] = g.read32(pb);
    const std::uint32_t za = g.read32(pa + 8u);
    const std::uint32_t zb = g.read32(pb + 8u);
    const std::uint32_t nbx = c.f[0] ^ fp::kSign;
    fpu_compare(c, fp::key(nax) == fp::key(nbx));
    g.cycles(14);
    result = 1ull;
    bool aligned = (c.fcr31 & kFpuCondition) != 0u;
    if (aligned) {
        fpu_compare(c, fp::key(za) == fp::key(zb));
        g.cycles(3);
        aligned = (c.fcr31 & kFpuCondition) != 0u;
    }
    if (!aligned) {
        c.f[13] = fp::ee::sub(c.fcr31, zb, za);
        li(c, v0, f32(1.0f));
        li(c, a0, sp0 + 240u);
        c.f[15] = c.r[v0].w[0];
        c.f[14] = 0u;
        g.cycles(7);
        c.f[12] = fp::ee::sub(c.fcr31, nbx, nax);
        co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x001466F8u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, sp0 + 256u);
        co_await g.invoke(fn::vec4_normalized_copy_0013B7A0, 0x00146704u);
        li(c, v0, f32(-1.0f));
        li(c, a0, sp0 + 224u);
        c.f[13] = c.r[v0].w[0];
        c.f[12] = 0u;
        li(c, v0, f32(1.0f));
        c.f[15] = c.r[v0].w[0];
        g.cycles(8);
        c.f[14] = c.f[12];
        co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x00146724u);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, sp0 + 256u);
        co_await g.invoke(fn::call_vec3_dot_0013B780, 0x00146730u);
        g.write32(sp0 + 540u, c.f[0]);
        li(c, a0, sp0 + 540u);
        li(c, a1, c.r[gp].w[0] - 32652u);
        g.cycles(5);
        li(c, a2, c.r[gp].w[0] - 32656u);
        co_await g.invoke(fn::float_clamp_pointed_value_to_range_0013B740, 0x00146744u);
        g.write32(sp0 + 540u, c.f[0]);
        g.cycles(3);
        c.f[12] = c.f[0];
        co_await g.invoke(fn::maybe_forward_angle_double_math_call_0011D270, 0x00146750u);
        std::uint32_t a = c.f[0];
        g.cycles(3);
        c.f[12] = a;
        co_await g.invoke(fn::convert_float_to_double_0011F118, 0x0014675Cu);
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(fn::double_is_nan_0011CB60, 0x00146764u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            fpu_compare(c, fp::key(nbx) < fp::key(nax));
            g.cycles(3);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                angle = a;
            } else {
                angle = a ^ fp::kSign;
                g.cycles(2);
            }
            g.cycles(2);
        }
        co_await g.loop(0x00146578u);
    }
    // L_00146578
    li(c, v0, 0x004C0000u - 26720u);
    li(c, a0, sp0 + 528u);
    g.write32(sp0 + 532u, c.r[v0].w[0]);
    target = g.read32(c.r[a0].w[0] + 4u);
    target = g.read32(target + 12u);
    g.cycles(8);
    c.f[12] = angle;
    co_await g.invoke(target, 0x00146598u);
    li(c, v1, 0x004C0000u - 26720u);
    c.r[v0].sd[0] = i32(0x40490000u);
    c.r[v0].d[0] = c.r[v0].d[0] | 4059ull;  // = 3.1415927f
    g.write32(sp0 + 524u, c.r[v1].w[0]);
    li(c, a0, sp0 + 520u);
    target = g.read32(c.r[a0].w[0] + 4u);
    c.f[0] = g.read32(sp0 + 528u);
    target = g.read32(target + 12u);
    g.cycles(12);
    c.f[12] = fp::ee::add(c.fcr31, c.r[v0].w[0], c.f[0]);
    co_await g.invoke(target, 0x001465C8u);
    // dos rotaciones: matriz, angulo, salida, vector, backs
    struct Rot {
        std::uint32_t mat;
        std::uint32_t ang;
        std::uint32_t out;
        std::uint32_t vec;
        std::uint32_t pushAt;
        std::uint32_t b1;
        std::uint32_t b2;
        std::uint32_t b3;
        std::uint32_t b4;
    };
    static constexpr Rot kRots[2] = {
        {160u, 528u, 384u, 448u, 456u, 0x001465D0u, 0x001465DCu, 0x001465E8u, 0x0014660Cu},
        {96u, 520u, 288u, 352u, 360u, 0x0014661Cu, 0x00146628u, 0x00146634u, 0x00146658u},
    };
    for (int k = 0; k < 2; ++k) {
        const Rot &r = kRots[k];
        if (k == 1) {
            ld128(align16(sp0 + 464u), c.r[v0]);
            li(c, a0, sp0 + r.mat);
            g.cycles(4);
            st128(align16(sp0 + 496u), c.r[v0]);
        } else {
            g.cycles(2);
            li(c, a0, sp0 + r.mat);
        }
        co_await g.invoke(fn::mat4_set_identity_cached_00137DB0, r.b1);
        li(c, a0, sp0 + r.mat);
        g.cycles(3);
        li(c, a1, sp0 + r.ang);
        co_await g.invoke(fn::mat4_pre_rotate_a_00137D00, r.b2);
        c.r[a1].d[0] = c.r[v0].d[0];
        g.cycles(3);
        li(c, a0, sp0 + r.out);
        co_await g.invoke(fn::mat4_copy_00137CA0, r.b3);
        li(c, v0, f32(1.0f));
        li(c, a0, sp0 + r.vec + 16u);
        g.write32(sp0 + r.vec + 12u, c.r[v0].w[0]);
        li(c, a1, sp0 + r.vec);
        li(c, a2, sp0 + r.out);
        g.write32(sp0 + r.vec, 0u);
        g.write32(sp0 + r.vec + 4u, 0u);
        g.write32(sp0 + r.vec + 8u, 0u);
        g.cycles(9);
        g.write32(sp0 + r.pushAt, push);
        co_await g.invoke(fn::vec4_transform_mat4_003239D0, r.b4);
    }
    std::uint32_t x = g.read32(pa);
    li(c, v0, f32(1.0f));
    c.f[0] = g.read32(sp0 + 496u);
    g.write32(sp0 + 492u, c.r[v0].w[0]);
    ld128(align16(sp0 + 368u), c.r[v0]);
    const std::uint32_t oy = g.read32(sp0 + 500u);
    const std::uint32_t oz = g.read32(sp0 + 504u);
    g.write32(sp0 + 480u, 0u);
    g.write32(sp0 + 484u, 0u);
    g.write32(sp0 + 488u, 0u);
    std::uint32_t sum = fp::ee::add(c.fcr31, x, c.f[0]);
    st128(align16(sp0 + 480u), c.r[v0]);
    g.write32(pa, sum);
    sum = fp::ee::add(c.fcr31, g.read32(pa + 4u), oy);
    const std::uint32_t qx = g.read32(sp0 + 480u);
    const std::uint32_t qy = g.read32(sp0 + 484u);
    c.f[0] = g.read32(sp0 + 488u);
    g.write32(pa + 4u, sum);
    sum = fp::ee::add(c.fcr31, g.read32(pa + 8u), oz);
    g.write32(pa + 8u, sum);
    sum = fp::ee::add(c.fcr31, g.read32(pb), qx);
    g.write32(pb, sum);
    sum = fp::ee::add(c.fcr31, g.read32(pb + 4u), qy);
    g.write32(pb + 4u, sum);
    c.f[0] = fp::ee::add(c.fcr31, g.read32(pb + 8u), c.f[0]);
    g.write32(pb + 8u, c.f[0]);
    g.cycles(31 + 2);
    c.r[v0].d[0] = result;
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// math3d_quicksort_pointer_table_00322F00: ordena por quicksort la tabla de punteros [a1, a2] (ambos extremos incluidos) con la funcion de
// comparacion [a0] (recibe dos elementos y devuelve > 0 si el primero va despues). El pivote es la mediana de
// tres entre el primero, el del medio y el ultimo, que quedan ordenados en su lugar. Los tramos de hasta 7
// elementos se ordenan por burbuja; los mas largos se parten y cada mitad se ordena llamandose a si misma.
Task math3d_quicksort_pointer_table_00322F00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t cmp = c.r[a0].d[0];
    std::uint64_t ini = c.r[a1].d[0];
    std::uint64_t fin = c.r[a2].d[0];
    bool menor = false;
    // compara dos elementos con la funcion de [cmp]
    auto comparar = [&](std::uint64_t x, std::uint64_t y, std::uint32_t back) {
        li(c, v0, g.read32(u32(cmp)));
        return g.invoke(c.r[v0].w[0], back, x, y);
    };
    // indice del medio: (fin - ini) / 4 / 2 con redondeo hacia cero
    li(c, v0, u32(fin) - u32(ini));
    g.cycles(17);
    li(c, v1, u32(i32(c.r[v0].w[0]) >> 2));
    if (c.r[v0].sd[0] < 0) {
        li(c, v0, c.r[v0].w[0] + 3u);
        li(c, v1, u32(i32(c.r[v0].w[0]) >> 2));
        g.cycles(2);
    }
    g.cycles(2);
    li(c, v0, u32(i32(c.r[v1].w[0]) >> 1));
    if (c.r[v1].sd[0] < 0) {
        li(c, v0, c.r[v1].w[0] + 1u);
        li(c, v0, u32(i32(c.r[v0].w[0]) >> 1));
        g.cycles(2);
    }
    li(c, v0, c.r[v0].w[0] << 2);
    const std::uint64_t primero = word(g.read32(u32(ini)));
    const std::uint32_t medio = u32(ini) + c.r[v0].w[0];
    const std::uint64_t ultimo = word(g.read32(u32(fin)));
    std::uint64_t pivote = word(g.read32(medio));
    std::uint64_t i = word(u32(ini) + 4u);
    std::uint64_t j = word(u32(fin) - 4u);
    g.cycles(11);
    // mediana de tres
    co_await comparar(primero, pivote, 0x00322F88u);
    g.cycles(2);
    if (c.r[v0].sd[0] > 0) {
        g.cycles(4);
        co_await comparar(pivote, ultimo, 0x00322FA0u);
        g.cycles(2);
        if (c.r[v0].sd[0] > 0) {
            // primero > medio > ultimo: intercambia los extremos
            g.write32(u32(ini), u32(ultimo));
            g.write32(u32(fin), u32(primero));
            g.cycles(2);
            goto avanza_i;
        }
        // el comparador se lee antes de escribir la tabla, como el original
        li(c, v0, g.read32(u32(cmp)));
        g.write32(u32(ini), u32(pivote));
        g.cycles(5);
        co_await g.invoke(c.r[v0].w[0], 0x00323044u, primero, ultimo);
        g.cycles(2);
        if (c.r[v0].sd[0] > 0) {
            g.write32(medio, u32(ultimo));
            pivote = ultimo;
            g.cycles(4);
            g.write32(u32(fin), u32(primero));
        } else {
            g.write32(medio, u32(primero));
            g.cycles(3);
            pivote = primero;
        }
        co_await g.loop(0x00322FB0u);
        goto avanza_i;
    }
    g.cycles(4);
    co_await comparar(pivote, ultimo, 0x00322FF0u);
    g.cycles(2);
    {
        const bool no_mayor = c.r[v0].sd[0] <= 0;
        c.r[v1].d[0] = i < fin ? 1ull : 0ull;
        if (no_mayor) {
            co_await g.loop(0x00322FB4u);
            goto prueba_i;
        }
    }
    // el comparador se lee antes de escribir la tabla, como el original
    li(c, v0, g.read32(u32(cmp)));
    g.write32(u32(fin), u32(pivote));
    g.cycles(5);
    co_await g.invoke(c.r[v0].w[0], 0x0032300Cu, primero, ultimo);
    g.cycles(2);
    if (c.r[v0].sd[0] > 0) {
        g.write32(medio, u32(primero));
        pivote = primero;
        g.cycles(4);
        g.write32(u32(ini), u32(ultimo));
    } else {
        g.write32(medio, u32(ultimo));
        g.cycles(3);
        pivote = ultimo;
    }
    co_await g.loop(0x00322FB0u);
avanza_i:
    // avanza i mientras el elemento no vaya despues del pivote
    c.r[v1].d[0] = i < fin ? 1ull : 0ull;
    g.cycles(1);
prueba_i:
    c.r[v1].d[0] ^= 1ull;
    g.cycles(3);
    {
        const bool fuera = c.r[v1].d[0] != 0ull;
        c.r[v1].d[0] = ini < j ? 1ull : 0ull;
        if (fuera) goto prueba_j;
    }
    g.cycles(4);
    co_await comparar(word(g.read32(u32(i))), pivote, 0x00322FD0u);
    g.cycles(2);
    if (c.r[v0].sd[0] > 0) goto retrocede_j;
    g.cycles(2);
    i = word(u32(i) + 4u);
    co_await g.loop(0x00322FB0u);
    goto avanza_i;
retrocede_j:
    // retrocede j mientras el elemento no vaya antes del pivote
    c.r[v1].d[0] = ini < j ? 1ull : 0ull;
    g.cycles(1);
prueba_j:
    c.r[v1].d[0] ^= 1ull;
    g.cycles(3);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(4);
        co_await comparar(pivote, word(g.read32(u32(j))), 0x00323088u);
        g.cycles(2);
        if (c.r[v0].sd[0] <= 0) {
            g.cycles(2);
            j = word(u32(j) - 4u);
            co_await g.loop(0x00323068u);
            goto retrocede_j;
        }
    }
    c.r[v1].d[0] = i < j ? 1ull : 0ull;
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) goto intercambia;
    menor = ini < j;
    g.cycles(1);
tramo_izq:
    // tramo izquierdo [ini, j]
    g.cycles(2);
    {
        const bool hay = menor;
        menor = i < fin;
        if (!hay) goto tramo_der_prueba;
    }
    li(c, v1, u32(ini) + 24u);
    c.r[v1].d[0] = c.r[v1].d[0] < j ? 1ull : 0ull;
    g.cycles(4);
    if (c.r[v1].d[0] != 0ull) {
        // mas de 7 elementos: se llama a si misma
        g.cycles(4);
        c.r[a1].d[0] = ini;
        c.r[a2].d[0] = j;
        c.r[a0].d[0] = cmp;
        co_await g.invoke(fn::math3d_quicksort_pointer_table_00322F00, 0x003231A0u);
        goto tramo_der;
    }
    menor = ini < j;
    g.cycles(3);
    if (!menor) goto tramo_der;
    // burbuja sobre [ini, j]
    for (;;) {
        c.r[v1].d[0] = ini < j ? 1ull : 0ull;
        g.cycles(3);
        std::uint64_t k = ini;
        if (c.r[v1].d[0] != 0ull) {
            for (;;) {
                li(c, a1, g.read32(u32(k) + 4u));
                li(c, v0, g.read32(u32(cmp)));
                g.cycles(4);
                li(c, a0, g.read32(u32(k)));
                co_await g.invoke(c.r[v0].w[0], 0x00323200u);
                g.cycles(2);
                if (c.r[v0].sd[0] > 0) {
                    li(c, a0, g.read32(u32(k) + 4u));
                    li(c, v1, g.read32(u32(k)));
                    g.write32(u32(k) + 4u, c.r[v1].w[0]);
                    g.write32(u32(k), c.r[a0].w[0]);
                    g.cycles(4);
                }
                k = word(u32(k) + 4u);
                c.r[v1].d[0] = k < j ? 1ull : 0ull;
                g.cycles(4);
                if (c.r[v1].d[0] == 0ull) break;
                co_await g.loop(0x003231F0u);
            }
            g.cycles(2);
            co_await g.loop(0x003230D8u);
        }
        j = word(u32(j) - 4u);
        menor = ini < j;
        g.cycles(4);
        if (!menor) break;
        co_await g.loop(0x003230CCu);
    }
    g.cycles(2);
    goto tramo_der;
intercambia:
    // intercambia [i] y [j] y sigue la particion
    {
        li(c, v1, g.read32(u32(j)));
        li(c, v0, g.read32(u32(i)));
        g.write32(u32(j), c.r[v0].w[0]);
        g.write32(u32(i), c.r[v1].w[0]);
        i = word(u32(i) + 4u);
        g.cycles(5);
    }
    for (;;) {
        g.cycles(4);
        co_await comparar(word(g.read32(u32(i))), pivote, 0x00323114u);
        g.cycles(2);
        if (c.r[v0].sd[0] <= 0) {
            g.cycles(2);
            i = word(u32(i) + 4u);
            co_await g.loop(0x00323104u);
            continue;
        }
        g.cycles(4);
        co_await comparar(pivote, word(g.read32(u32(j))), 0x0032312Cu);
        g.cycles(2);
        if (c.r[v0].sd[0] <= 0) {
            for (;;) {
                j = word(u32(j) - 4u);
                g.cycles(5);
                co_await comparar(pivote, word(g.read32(u32(j))), 0x0032317Cu);
                g.cycles(2);
                if (c.r[v0].sd[0] > 0) break;
                co_await g.loop(0x00323168u);
            }
            g.cycles(2);
            co_await g.loop(0x00323138u);
        } else {
            g.cycles(1);
        }
        g.cycles(3);
        if (!(i < j)) {
            menor = ini < j;
            co_await g.loop(0x003230A8u);
            goto tramo_izq;
        }
        li(c, v1, g.read32(u32(j)));
        li(c, v0, g.read32(u32(i)));
        g.write32(u32(j), c.r[v0].w[0]);
        g.write32(u32(i), c.r[v1].w[0]);
        g.cycles(6);
        i = word(u32(i) + 4u);
        co_await g.loop(0x00323104u);
    }
tramo_der:
    menor = i < fin;
    g.cycles(1);
tramo_der_prueba:
    // tramo derecho [i, fin]
    g.cycles(2);
    if (menor) {
        li(c, v1, u32(i) + 24u);
        c.r[v1].d[0] = c.r[v1].d[0] < fin ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v1].d[0] == 0ull) {
            g.cycles(3);
            if (!(i < fin)) {
                g.cycles(12);
                co_return c.r[v0].d[0];
            }
            // burbuja sobre [i, fin]
            for (;;) {
                c.r[v1].d[0] = i < fin ? 1ull : 0ull;
                g.cycles(3);
                std::uint64_t k = i;
                if (c.r[v1].d[0] != 0ull) {
                    for (;;) {
                        li(c, a1, g.read32(u32(k) + 4u));
                        li(c, v0, g.read32(u32(cmp)));
                        g.cycles(4);
                        li(c, a0, g.read32(u32(k)));
                        co_await g.invoke(c.r[v0].w[0], 0x00323258u);
                        g.cycles(2);
                        if (c.r[v0].sd[0] > 0) {
                            li(c, a0, g.read32(u32(k) + 4u));
                            li(c, v1, g.read32(u32(k)));
                            g.write32(u32(k) + 4u, c.r[v1].w[0]);
                            g.write32(u32(k), c.r[a0].w[0]);
                            g.cycles(4);
                        }
                        k = word(u32(k) + 4u);
                        c.r[v1].d[0] = k < fin ? 1ull : 0ull;
                        g.cycles(4);
                        if (c.r[v1].d[0] == 0ull) break;
                        co_await g.loop(0x00323248u);
                    }
                    g.cycles(2);
                    co_await g.loop(0x003231D8u);
                } else {
                    g.cycles(1);
                }
                fin = word(u32(fin) - 4u);
                g.cycles(4);
                if (!(i < fin)) break;
                co_await g.loop(0x003231C8u);
            }
            g.cycles(2);
        } else {
            // mas de 7 elementos: se llama a si misma
            c.r[a0].d[0] = cmp;
            c.r[a1].d[0] = i;
            g.cycles(4);
            c.r[a2].d[0] = fin;
            co_await g.invoke(fn::math3d_quicksort_pointer_table_00322F00, 0x00323240u);
        }
        g.cycles(2);
    }
    g.cycles(12);
    co_return c.r[v0].d[0];
}

}  // namespace
