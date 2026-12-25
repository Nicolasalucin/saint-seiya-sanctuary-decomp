// camera: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de
// core_engine_tasks.cpp). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los
// retornos en kCleanReturns estan alla. Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el
// original pone antes de llamar se ponen igual; los que no toca quedan como los dejo la llamada anterior (o quien
// llamo). Los destinos sin nombre van por su direccion.
// l88 (2026-12-15, pc2).

namespace {

// camera_rig_construct_00159760: +0 = el campo +8 de lo que devuelve get_game_001363C0; ojo, objetivo y origen quedan en
// (0, 0, 0, 1), la animacion y sus claves en 0 y la tabla 0x004BA880 en +124. Devuelve a0.
Task camera_rig_construct_00159760(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const auto punto = [&](std::uint32_t campo) {
        g.write32(self + campo, 0u);
        g.write32(self + campo + 4u, 0u);
        g.write32(self + campo + 8u, 0u);
        g.write32(self + campo + 12u, 0x3F800000u);
    };
    g.cycles(5);
    co_await g.invoke(0x001363C0u, 0x00159774u);
    const std::uint32_t camara = g.read32(c.r[v0].w[0] + 8u);
    punto(controlador_camara::ojo);
    punto(controlador_camara::objetivo);
    g.write32(self + controlador_camara::camara, camara);
    g.write32(self + 124u, 0x004BA880u);
    g.write32(self + controlador_camara::animacion, 0u);
    g.write32(self + controlador_camara::claves_ojo, 0u);
    g.write32(self + controlador_camara::claves_objetivo, 0u);
    g.write32(self + controlador_camara::claves_giro, 0u);
    g.write32(self + controlador_camara::claves_fov, 0u);
    punto(controlador_camara::origen);
    g.write8(self + controlador_camara::retenido, 0u);
    li(c, v1, 0x004BA880u);
    g.cycles(29);
    co_return saved;
}

// destruct_0015BBE0: si a0 no es 0, pone la tabla 0x004BAA50 en +4, llama a destruct_00148A00(a0 + 64, -1) y a
// FUN_00317490(a0, 0) y, si a1 (16 bits con signo) es mayor que 0, a operator_delete_00100400. Devuelve a0.
Task destruct_0015BBE0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const bool borra = static_cast<std::int16_t>(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.cycles(5);
        g.write32(self + 4u, 0x004BAA50u);
        if (self + 64u != 0) {
            g.cycles(2);
            co_await g.invoke(0x00148A00u, 0x0015BC18u, self + 64u, -1);
        }
        g.cycles(3);
        co_await g.invoke(0x00317490u, 0x0015BC24u, saved, 0u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0015BC3Cu, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// FUN_0015E1E0: si a0 no es 0, llama a destruct_00148A00(a0, -1) y, si a1 (16 bits con signo) es mayor que 0, a
// operator_delete_00100400. Devuelve a0.
Task FUN_0015E1E0(Guest &g) {
    const std::uint64_t self = g.arg(0);
    const bool borra = static_cast<std::int16_t>(g.arg(1)) > 0;
    g.cycles(7);
    if (self != 0) {
        g.cycles(2);
        co_await g.invoke(0x00148A00u, 0x0015E204u, self, -1);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0015E21Cu, self);
        }
    }
    g.cycles(6);
    co_return self;
}

// FUN_0015E780: llama al metodo +12 de la tabla de +736 con a0 + 672; si +912 no es 0, llama con el a FUN_00327EE0 (en
// +128 y +80), FUN_0031E2A0 y operator_delete_00100400. Deja +912 en 0.
Task FUN_0015E780(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t metodo = g.read32(g.read32(self + 736u) + 12u);
    g.cycles(9);
    co_await g.invoke(metodo, 0x0015E7A4u, self + 672u);
    const std::uint32_t obj = g.read32(self + 912u);
    g.cycles(3);
    if (obj != 0) {
        g.cycles(3);
        co_await g.invoke(0x00327EE0u, 0x0015E7BCu, obj + 128u, -1);
        g.cycles(3);
        co_await g.invoke(0x00327EE0u, 0x0015E7C8u, obj + 80u, -1);
        g.cycles(3);
        co_await g.invoke(0x0031E2A0u, 0x0015E7D4u, obj, -1);
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0015E7DCu, obj);
    }
    g.write32(self + 912u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0015E850: con los tres objetos que empiezan en +912 (+128, +0 y +80) llama a FUN_00321C40(lista, objeto,
// [lista + 16]) si a1 no es 0, o a FUN_00321AA0(lista, objeto) si es 0. La lista es el campo +8 de a0 + 192 (o de 0).
Task FUN_0015E850(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const bool agrega = g.arg(1) != 0;
    const std::uint32_t base = saved != 0 ? self + 192u : 0u;
    g.cycles(5);
    g.cycles(saved != 0 ? 3 : 2);
    const std::uint32_t obj = g.read32(self + 912u);
    std::uint32_t lista = g.read32(base + 8u);
    if (agrega) {
        std::uint32_t en_16 = g.read32(lista + 16u);
        g.cycles(5);
        co_await g.invoke(0x00321C40u, 0x0015E884u, lista, obj + 128u, en_16);
        lista = g.read32(base + 8u);
        en_16 = g.read32(lista + 16u);
        g.cycles(4);
        co_await g.invoke(0x00321C40u, 0x0015E894u, lista, obj, en_16);
        lista = g.read32(base + 8u);
        en_16 = g.read32(lista + 16u);
        g.cycles(4);
        co_await g.invoke(0x00321C40u, 0x0015E8A4u, lista, obj + 80u, en_16);
        g.cycles(2);
    } else {
        g.cycles(4);
        co_await g.invoke(0x00321AA0u, 0x0015E8C8u, lista, obj + 128u);
        lista = g.read32(base + 8u);
        g.cycles(3);
        co_await g.invoke(0x00321AA0u, 0x0015E8D4u, lista, obj);
        lista = g.read32(base + 8u);
        g.cycles(3);
        co_await g.invoke(0x00321AA0u, 0x0015E8E0u, lista, obj + 80u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// camera_construct_0015E9E0: FUN_00317D80 con a0, FUN_00148B00(a0 + 672, 1), tablas en +176 y +196,
// camera_rig_construct_00159760 en el controlador, +912 = 0 y medio_fov = 0x3EB2B8C3. Devuelve a0.
Task camera_construct_0015E9E0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    g.cycles(5);
    co_await g.invoke(0x00317D80u, 0x0015E9F4u);
    g.cycles(3);
    co_await g.invoke(0x00148B00u, 0x0015EA00u, self + 672u, 1u);
    g.write32(self + 176u, 0x004BAC10u);
    g.cycles(8);
    g.write32(self + 196u, 0x004BAC20u);
    co_await g.invoke(0x00159760u, 0x0015EA20u, self + camara::controlador);
    g.write32(self + 912u, 0u);
    g.write32(self + camara::controlador, self);
    g.write32(self + camara::medio_fov, 0x3EB2B8C3u);
    g.cycles(10);
    co_return saved;
}

// FUN_0015EA90: metodo +16 de la tabla de +4, FUN_00317330(a0, a1), el byte +324 de [+44] = 0, +36 = 1,
// FUN_00148980(a0 + 64) y FUN_00321C40([+8], [+64], [[+8] + 16]).
Task FUN_0015EA90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const std::uint32_t metodo = g.read32(g.read32(self + 4u) + 16u);
    g.cycles(9);
    co_await g.invoke(metodo, 0x0015EAB4u);
    g.cycles(3);
    co_await g.invoke(0x00317330u, 0x0015EAC0u, saved, segundo);
    const std::uint32_t en_44 = g.read32(self + 44u);
    g.write8(en_44 + 324u, 0u);
    g.cycles(6);
    g.write8(self + 36u, 1u);
    co_await g.invoke(0x00148980u, 0x0015EAD8u, self + 64u);
    std::uint32_t en_64 = self + 64u;
    g.cycles(3);
    if (en_64 != 0) {
        en_64 = g.read32(en_64);
        g.cycles(1);
    }
    const std::uint32_t lista = g.read32(self + 8u);
    const std::uint32_t en_16 = g.read32(lista + 16u);
    g.cycles(3);
    co_await g.invoke(0x00321C40u, 0x0015EAF4u, lista, en_64, en_16);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// construct_002753E0: camera_construct_0015E9E0, tablas en +176 y +196, FUN_00327D50 en +928, FUN_00328560 en +1024,
// +1036 = 0, FUN_0031E310 en +1040 con un vector de ceros y 4 bytes en 128, FUN_00327F40 en +1120 y +1168 y
// mat4_set_identity_00322CE0 en +1216 y +1280. Devuelve a0.
Task construct_002753E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const std::uint32_t marco = c.r[sp].w[0];
    g.cycles(6);
    co_await g.invoke(0x0015E9E0u, 0x002753F8u);
    g.write32(self + 176u, 0x004CAE20u);
    g.cycles(8);
    g.write32(self + 196u, 0x004CAE30u);
    co_await g.invoke(0x00327D50u, 0x00275418u, self + 928u);
    g.cycles(2);
    co_await g.invoke(0x00328560u, 0x00275420u, self + 1024u);
    g.write32(self + 1036u, 0u);
    const std::uint32_t obj = self + 1040u;
    for (std::uint32_t i = 0; i < 4; ++i) {
        g.write8(marco + 76u + i, 128u);
    }
    for (std::uint32_t i = 0; i < 4; ++i) {
        g.write32(marco + 48u + i * 4u, 0u);
    }
    g.cycles(16);
    co_await g.invoke(0x0031E310u, 0x00275460u, obj, marco + 48u, marco + 76u, 0u);
    g.cycles(2);
    co_await g.invoke(0x00327F40u, 0x00275468u, obj + 80u);
    g.cycles(2);
    co_await g.invoke(0x00327F40u, 0x00275470u, obj + 128u);
    g.cycles(2);
    co_await g.invoke(0x00322CE0u, 0x00275478u, self + 1216u);
    g.cycles(2);
    co_await g.invoke(0x00322CE0u, 0x00275480u, self + 1280u);
    g.cycles(6);
    co_return saved;
}

// FUN_002754A0: si a0 no es 0, FUN_00327EE0 en +128 y +80, FUN_0031E2A0(a0, -1) y, si a1 (16 bits con signo) es
// mayor que 0, operator_delete_00100400. Devuelve a0.
Task FUN_002754A0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const bool borra = static_cast<std::int16_t>(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.cycles(3);
        co_await g.invoke(0x00327EE0u, 0x002754C8u, self + 128u, -1);
        g.cycles(3);
        co_await g.invoke(0x00327EE0u, 0x002754D4u, self + 80u, -1);
        g.cycles(3);
        co_await g.invoke(0x0031E2A0u, 0x002754E0u, saved, -1);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x002754F8u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// Parte comun de los cambios de modo de la camara de pelea, antes de la llamada: en el objeto comun (el de
// [gp - 28968]) pone +104 y +100 en 0, el byte +96 en 0 y +84 en 1.0; en la camara, modo = el parametro y animacion = 0xFFFF.
// Devuelve el campo +256 de [[[gp - 28968] + 132]], que es el a0 de la llamada.
std::uint32_t camara_pelea_cambia_modo(Guest &g, std::uint32_t self, std::uint32_t comun, std::uint32_t modo) {
    g.write32(comun + 104u, 0u);
    g.write32(comun + 100u, 0u);
    g.write8(comun + 96u, 0u);
    g.write32(comun + 84u, 0x3F800000u);
    g.write16(self + camara_pelea::modo, static_cast<std::uint16_t>(modo));
    g.write16(self + camara_pelea::animacion, 0xFFFFu);
    return g.read32(g.read32(g.read32(g.read32(g.c->r[gp].w[0] - 28968u) + 132u)) + 256u);
}

// Parte comun despues de la llamada: +288 = 0, +136 = 1, +0 y +4 = 0 (v1 queda en 1).
void camara_pelea_reinicia(Guest &g, std::uint32_t self) {
    g.write8(self + 288u, 0u);
    li(*g.c, v1, 1u);
    g.write8(self + 136u, 1u);
    g.write32(self, 0u);
    g.write32(self + 4u, 0u);
}

// fight_camera_start_mode_10_00284E50: si el modo no es 10, lo pone y reinicia la camara; luchador = a1.
Task fight_camera_start_mode_10_00284E50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0)), luchador = static_cast<std::uint32_t>(g.arg(1));
    li(c, a2, 10u);
    li(c, v1, g.read16(self + camara_pelea::modo));
    g.cycles(9);
    if (c.r[v1].w[0] != modo_camara::plano_fijo_espalda) {
        const std::uint32_t obj = camara_pelea_cambia_modo(g, self, g.read32(c.r[gp].w[0] - 28968u), 10u);
        const std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 28u);
        g.cycles(17);
        co_await g.invoke(metodo, 0x00284EC0u, obj, 1u);
        camara_pelea_reinicia(g, self);
        g.cycles(6);
        co_await g.loop(0x00284E74u);
    }
    g.cycles(2);
    g.write32(self + camara_pelea::luchador, luchador);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fight_camera_start_mode_02_00288A80: si el modo no es 2, lo pone y reinicia la camara; +68 = 0 y luchador = a1.
Task fight_camera_start_mode_02_00288A80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0)), luchador = static_cast<std::uint32_t>(g.arg(1));
    li(c, a2, 2u);
    li(c, v1, g.read16(self + camara_pelea::modo));
    g.cycles(9);
    if (c.r[v1].w[0] != 2) {
        const std::uint32_t obj = camara_pelea_cambia_modo(g, self, g.read32(c.r[gp].w[0] - 28968u), 2u);
        const std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 28u);
        g.cycles(17);
        co_await g.invoke(metodo, 0x00288AF4u, obj, 1u);
        camara_pelea_reinicia(g, self);
        g.cycles(6);
        co_await g.loop(0x00288AA4u);
    }
    g.write32(self + 68u, 0u);
    g.cycles(3);
    g.write32(self + camara_pelea::luchador, luchador);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fight_camera_reset_00288B20: modo 0, reinicia la camara y luchador = 0.
Task fight_camera_reset_00288B20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0));
    li(c, a2, g.read32(c.r[gp].w[0] - 28968u));
    const std::uint32_t obj = camara_pelea_cambia_modo(g, self, c.r[a2].w[0], 0u);
    const std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 28u);
    g.cycles(21);
    co_await g.invoke(metodo, 0x00288B74u, obj, 1u);
    camara_pelea_reinicia(g, self);
    g.write32(self + camara_pelea::luchador, 0u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// fight_camera_return_to_follow_00288BA0: FUN_00287B50 si el byte sin_entrada de [gp - 28968] y el campo +96 de a1 no son
// 0; si no, FUN_002883E0. Los argumentos van como llegaron.
Task fight_camera_return_to_follow_00288BA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t segundo = static_cast<std::uint32_t>(g.arg(1));
    const bool sin_entrada = g.read8(g.read32(c.r[gp].w[0] - 28968u) + combate::sin_entrada) != 0;
    g.cycles(6);
    if (!sin_entrada) {
        g.cycles(2);
        co_await g.invoke(0x002883E0u, 0x00288BECu);
        g.cycles(2);
        co_await g.loop(0x00288BDCu);
    } else {
        const bool hay_96 = g.read32(segundo + 96u) != 0;
        g.cycles(3);
        if (hay_96) {
            g.cycles(2);
            co_await g.invoke(0x00287B50u, 0x00288BCCu);
            g.cycles(2);
        } else {
            g.cycles(2);
            co_await g.invoke(0x002883E0u, 0x00288BDCu);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fight_camera_set_mode_002897F0: modo = a1 (16 bits) y reinicia la camara.
Task fight_camera_set_mode_002897F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0)), modo = static_cast<std::uint32_t>(g.arg(1));
    li(c, a2, g.read32(c.r[gp].w[0] - 28968u));
    const std::uint32_t obj = camara_pelea_cambia_modo(g, self, c.r[a2].w[0], modo);
    const std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 28u);
    g.cycles(21);
    co_await g.invoke(metodo, 0x00289844u, obj, 1u);
    camara_pelea_reinicia(g, self);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_00317D80: FUN_0031A5D0 con los registros como llegaron, FUN_00317520(a0 + 192, a1, a2), tablas en +176 y +196,
// FUN_00316740 en vista_presentada, +560 = a0 + 564, FUN_00321E50(a0 + 564, 16, 0) y FUN_00318D40 en +592.
// Devuelve a0.
Task FUN_00317D80(Guest &g) {
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1), tercero = g.arg(2);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    g.cycles(9);
    co_await g.invoke(0x0031A5D0u, 0x00317DA4u);
    g.cycles(4);
    co_await g.invoke(0x00317520u, 0x00317DB4u, self + 192u, segundo, tercero);
    g.write32(self + 176u, 0x004CBF20u);
    g.cycles(8);
    g.write32(self + 196u, 0x004CBF30u);
    co_await g.invoke(0x00316740u, 0x00317DD4u, self + camara::vista_presentada);
    g.cycles(6);
    g.write32(self + 560u, self + 564u);
    co_await g.invoke(0x00321E50u, 0x00317DECu, self + 564u, 16u, 0u);
    g.cycles(2);
    co_await g.invoke(0x00318D40u, 0x00317DF4u, self + 592u);
    g.cycles(7);
    co_return saved;
}

// FUN_0031A580: si a0 no es 0, pone la tabla 0x004CC050 en +176 y, si a1 (16 bits con signo) es mayor que 0, llama a
// operator_delete_00100400. Devuelve a0.
Task FUN_0031A580(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const bool borra = static_cast<std::int16_t>(g.arg(1)) > 0;
    g.cycles(6);
    if (self != 0) {
        li(c, v1, 0x004CC050u);
        g.cycles(6);
        g.write32(static_cast<std::uint32_t>(self) + 176u, 0x004CC050u);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0031A5B8u);
        }
        g.cycles(1);
    }
    g.cycles(4);
    co_return self;
}

// FUN_0031A5D0: tabla 0x004CC050 en +176, mat4_set_identity_00322CE0 en vista y proyeccion, y ojo, angulos y direccion
// en (0, 0, 0, 1). Devuelve a0.
Task FUN_0031A5D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    g.cycles(8);
    g.write32(self + 176u, 0x004CC050u);
    co_await g.invoke(0x00322CE0u, 0x0031A5F0u);
    g.cycles(2);
    co_await g.invoke(0x00322CE0u, 0x0031A5F8u, self + camara::proyeccion);
    for (const std::uint32_t campo : {camara::ojo, camara::angulos, camara::direccion}) {
        g.write32(self + campo, 0u);
        g.write32(self + campo + 4u, 0u);
        g.write32(self + campo + 8u, 0u);
        g.write32(self + campo + 12u, 0x3F800000u);
    }
    li(c, v1, 0x3F800000u);
    g.cycles(18);
    co_return saved;
}

// fight_camera_mode_01_wait_003C09A0: si FUN_002B0C30(luchador) no devuelve 0, su media palabra +16818 no es la de
// [gp - 29220] y +0 no es menor que 5.0, llama a fight_camera_return_to_follow_00288BA0(a0, luchador).
Task fight_camera_mode_01_wait_003C09A0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const std::uint32_t luchador = g.read32(self + camara_pelea::luchador);
    bool vuelve = false;
    g.cycles(8);
    co_await g.invoke(0x002B0C30u, 0x003C09C0u, luchador);
    g.cycles(2);
    if (c.r[v0].d[0] != 0) {
        const std::uint32_t en_gp = g.read16(c.r[gp].w[0] - 29220u);
        li(c, v1, g.read16(c.r[v0].w[0] + 16818u));
        g.cycles(4);
        if (en_gp != c.r[v1].w[0]) {
            const std::uint32_t tiempo = g.read32(self);
            li(c, v1, 0x40A00000u);
            c.f[0] = 0x40A00000u;
            fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
            g.cycles(7);
            if ((c.fcr31 & kFpuCondition) == 0) {
                vuelve = true;
                g.cycles(1);
            }
        }
    }
    g.cycles(2);
    if (vuelve) {
        const std::uint32_t otra_vez = g.read32(self + camara_pelea::luchador);
        g.cycles(3);
        co_await g.invoke(0x00288BA0u, 0x003C0A14u, saved, otra_vez);
        g.cycles(2);
        co_await g.loop(0x003C0A00u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// fight_camera_request_closeup_003C1AD0: si el byte +289 no es 0, llama a fight_camera_start_closeup_003C1280 con los
// registros como llegaron y a time_scale_start_0013EF70([gp - 28968] + 64) con f12 = f15 y f13 = f14 de la entrada.
Task fight_camera_request_closeup_003C1AD0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t en_f14 = c.f[14], en_f15 = c.f[15];
    li(c, v1, g.read8(static_cast<std::uint32_t>(g.arg(0)) + 289u));
    g.cycles(8);
    if (c.r[v1].d[0] != 0) {
        g.cycles(2);
        co_await g.invoke(0x003C1280u, 0x003C1B00u);
        const std::uint32_t comun = g.read32(c.r[gp].w[0] - 28968u);
        c.f[12] = en_f15;
        c.f[13] = en_f14;
        g.cycles(5);
        co_await g.invoke(0x0013EF70u, 0x003C1B14u, comun + 64u);
        g.cycles(2);
        co_await g.loop(0x003C1AF0u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// camera_rig_advance_animation_001588C0: avanza tiempo con [a1] / 2.0 si es menor que [animacion + 4]. Busca en
// claves_objetivo y en claves_ojo la primera clave (16 bytes, su tiempo en +12) que pasa de tiempo; la marca de cada una es el
// campo +14 de la clave, o 0 si tiempo + 1.0 no llega a ella. Con el bit 1 en alguna marca, o el bit 0 en las dos, suma
// [a1] a tiempo_retenido, pone retenido = 1 y devuelve 0.0. Si no, llama a FUN_00158CA0 y devuelve [a1] + tiempo_retenido, que
// queda en 0. Con animacion en 0 o ya terminada devuelve [a1]. El resultado va en f0.
Task camera_rig_advance_animation_001588C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    li(c, v0, g.read32(self + controlador_camara::animacion));
    std::uint32_t paso = g.read32(g.arg(1));
    g.cycles(8);
    if (c.r[v0].w[0] != 0) {
        c.f[0] = g.read32(c.r[v0].w[0] + 4u);
        const std::uint32_t antes = g.read32(self + controlador_camara::tiempo);
        fpu_compare(c, fp::key(antes) < fp::key(c.f[0]));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) != 0) {
            c.f[0] = fp::ee::div(c.fcr31, paso, 0x40000000u);
            c.f[0] = fp::ee::add(c.fcr31, antes, c.f[0]);
            g.write32(self + controlador_camara::tiempo, c.f[0]);
            std::uint32_t clave = g.read32(self + controlador_camara::claves_objetivo);
            const std::uint32_t tiempo = g.read32(self + controlador_camara::tiempo);
            const std::uint32_t anim = g.read32(self + controlador_camara::animacion);
            std::uint32_t en_clave = g.read16(clave + 12u);
            std::uint32_t cuantas = g.read16(anim + 10u);
            std::uint32_t i = 0;
            g.cycles(13);
            c.f[0] = fp::cvt_s_w(en_clave);
            g.cycles(3);
            fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
            g.cycles(3);
            while ((c.fcr31 & kFpuCondition) == 0) {
                if (i != 0) co_await g.loop(0x0015895Cu);
                ++i;
                g.cycles(4);
                if (i >= cuantas) break;
                clave += 16u;
                en_clave = g.read16(clave + 12u);
                g.cycles(4);
                c.f[0] = fp::cvt_s_w(en_clave);
                g.cycles(3);
                fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
                g.cycles(3);
            }
            const std::uint32_t siguiente = fp::ee::add(c.fcr31, 0x3F800000u, tiempo);
            g.cycles(4);
            c.f[0] = fp::cvt_s_w(en_clave);
            g.cycles(3);
            fpu_compare(c, fp::key(siguiente) < fp::key(c.f[0]));
            g.cycles(3);
            std::uint32_t marca_objetivo = 0;
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                marca_objetivo = g.read16(clave + 14u);
            } else {
                g.cycles(1);
            }
            cuantas = g.read16(anim + 8u);
            clave = g.read32(self + controlador_camara::claves_ojo);
            en_clave = g.read16(clave + 12u);
            i = 0;
            g.cycles(6);
            c.f[0] = fp::cvt_s_w(en_clave);
            g.cycles(3);
            fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
            g.cycles(3);
            while ((c.fcr31 & kFpuCondition) == 0) {
                if (i != 0) co_await g.loop(0x00158A4Cu);
                ++i;
                g.cycles(4);
                if (i >= cuantas) break;
                clave += 16u;
                en_clave = g.read16(clave + 12u);
                g.cycles(4);
                c.f[0] = fp::cvt_s_w(en_clave);
                g.cycles(3);
                fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
                g.cycles(3);
            }
            g.cycles(2);
            c.f[0] = fp::cvt_s_w(en_clave);
            g.cycles(3);
            fpu_compare(c, fp::key(siguiente) < fp::key(c.f[0]));
            g.cycles(3);
            std::uint32_t marca_ojo = 0;
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                marca_ojo = g.read16(clave + 14u);
            } else {
                g.cycles(1);
            }
            g.cycles(6);
            bool retiene = true;
            if (((marca_objetivo | marca_ojo) & 2u) != 0) {
                g.cycles(1);
            } else {
                g.cycles(3);
                if ((marca_objetivo & 1u) == 0) {
                    retiene = false;
                } else {
                    g.cycles(3);
                    if ((marca_ojo & 1u) == 0) retiene = false;
                }
                g.cycles(2);
            }
            if (retiene) {
                c.f[0] = fp::ee::add(c.fcr31, g.read32(self + controlador_camara::tiempo_retenido), paso);
                g.write32(self + controlador_camara::tiempo_retenido, c.f[0]);
                paso = 0;
                g.cycles(6);
                g.write8(self + controlador_camara::retenido, 1u);
                co_await g.loop(0x00158B20u);
                li(c, v0, 1u);
                li(c, v1, marca_objetivo);
            } else {
                co_await g.invoke(0x00158CA0u, 0x00158B4Cu, saved, marca_objetivo, en_clave, i, clave);
                c.f[0] = g.read32(self + controlador_camara::tiempo_retenido);
                paso = fp::ee::add(c.fcr31, paso, c.f[0]);
                g.write32(self + controlador_camara::tiempo_retenido, 0u);
                g.cycles(5);
                g.write8(self + controlador_camara::retenido, 0u);
                const std::uint64_t devuelto = c.r[v0].d[0], en_v1 = c.r[v1].d[0];
                co_await g.loop(0x00158B20u);
                c.r[v0].d[0] = devuelto;
                c.r[v1].d[0] = en_v1;
            }
        }
    }
    g.cycles(2);
    c.f[0] = paso;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// camera_rig_set_animation_00158BA0: animacion = a1. Si no es 0, llama a FUN_00127840(animacion, 0x0045C188, 3), ubica
// claves_ojo (animacion + 32), claves_objetivo, claves_giro y claves_fov con las cantidades de +8, +10 y +12 (las dos ultimas
// en 0 si +12 o +14 son 0), llama a camera_set_half_fov_0015E490 con [animacion + 16] / 2.0 si hay camara, pone tiempo y
// tiempo_retenido en 0 y llama a FUN_00158CA0.
Task camera_rig_set_animation_00158BA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const bool hay = g.arg(1) != 0;
    g.write32(self + controlador_camara::animacion, static_cast<std::uint32_t>(g.arg(1)));
    g.cycles(6);
    if (hay) {
        std::uint32_t anim = g.read32(self + controlador_camara::animacion);
        g.cycles(5);
        co_await g.invoke(0x00127840u, 0x00158BCCu, anim, 0x0045C188u, 3u);
        anim = g.read32(self + controlador_camara::animacion);
        g.write32(self + controlador_camara::claves_ojo, anim + 32u);
        anim = g.read32(self + controlador_camara::animacion);
        std::uint32_t claves = g.read32(self + controlador_camara::claves_ojo);
        g.write32(self + controlador_camara::claves_objetivo, claves + (g.read16(anim + 8u) << 4));
        anim = g.read32(self + controlador_camara::animacion);
        g.cycles(13);
        if (g.read16(anim + 12u) == 0) {
            g.cycles(2);
            g.write32(self + controlador_camara::claves_giro, 0u);
            co_await g.loop(0x00158C14u);
        } else {
            const std::uint32_t cuantas = g.read16(anim + 10u);
            claves = g.read32(self + controlador_camara::claves_objetivo);
            g.write32(self + controlador_camara::claves_giro, claves + (cuantas << 4));
            g.cycles(5);
        }
        anim = g.read32(self + controlador_camara::animacion);
        g.cycles(4);
        if (g.read16(anim + 14u) == 0) {
            g.cycles(2);
            g.write32(self + controlador_camara::claves_fov, 0u);
            co_await g.loop(0x00158C38u);
        } else {
            const std::uint32_t cuantas = g.read16(anim + 12u);
            claves = g.read32(self + controlador_camara::claves_giro);
            g.write32(self + controlador_camara::claves_fov, claves + (cuantas << 3));
            g.cycles(5);
        }
        const std::uint32_t camara = g.read32(self + controlador_camara::camara);
        g.cycles(3);
        if (camara != 0) {
            anim = g.read32(self + controlador_camara::animacion);
            c.f[0] = g.read32(anim + 16u);
            c.f[12] = fp::ee::div(c.fcr31, c.f[0], 0x40000000u);
            g.cycles(9);
            co_await g.invoke(0x0015E490u, 0x00158C68u, camara);
        }
        g.write32(self + controlador_camara::tiempo, 0u);
        g.cycles(4);
        g.write32(self + controlador_camara::tiempo_retenido, 0u);
        co_await g.invoke(0x00158CA0u, 0x00158C78u, saved);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_00159620: busca desde a1 la primera clave (16 bytes, su tiempo en +12) que pasa de [a3], entre [a2] claves. Si es la
// primera, copia sus tres decimales a a0 con 1.0 al final; si no, llama a FUN_00159460 con a2 = la clave anterior.
Task FUN_00159620(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t destino = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t tiempo = g.read32(g.arg(3));
    std::uint32_t clave = static_cast<std::uint32_t>(g.arg(1));
    std::uint32_t en_clave = g.read16(clave + 12u);
    std::uint32_t i = 0;
    li(c, t1, 0u);
    g.cycles(6);
    c.f[0] = fp::cvt_s_w(en_clave);
    g.cycles(3);
    fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
    g.cycles(3);
    if ((c.fcr31 & kFpuCondition) == 0) {
        const std::int32_t cuantas = static_cast<std::int32_t>(g.read32(g.arg(2)));
        g.cycles(1);
        for (;;) {
            ++i;
            g.cycles(4);
            if (static_cast<std::int32_t>(i) >= cuantas) break;
            clave += 16u;
            en_clave = g.read16(clave + 12u);
            g.cycles(4);
            c.f[0] = fp::cvt_s_w(en_clave);
            g.cycles(3);
            fpu_compare(c, fp::key(tiempo) < fp::key(c.f[0]));
            g.cycles(3);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.cycles(1);
                break;
            }
            co_await g.loop(0x00159670u);
        }
        li(c, t0, static_cast<std::uint32_t>(cuantas));
        li(c, t1, i);
        if (clave != c.r[a1].w[0]) li(c, a1, clave);
    }
    g.cycles(2);
    if (i == 0) {
        const std::uint32_t z = g.read32(clave + 8u);
        const std::uint32_t y = g.read32(clave + 4u);
        c.f[0] = g.read32(clave);
        g.write32(destino, c.f[0]);
        g.write32(destino + 4u, y);
        g.write32(destino + 8u, z);
        g.cycles(9);
        li(c, v1, 0x3F800000u);
        g.write32(destino + 12u, 0x3F800000u);
    } else {
        g.cycles(2);
        li(c, a2, clave - 16u);
        co_await g.invoke(0x00159460u, 0x001596FCu);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// camera_destroy_0015DE70: si a0 no es 0, saca la camara de sus listas (FUN_00321A30 y FUN_00316EE0), libera las partes de
// +1200, +1172 y +928, llama al metodo +12 de la tabla de +736, libera el objeto de +912 y las partes de +784 y +672, llama a
// destruct_00317CE0(a0, 0) y, si a1 (16 bits con signo) es mayor que 0, a operator_delete_00100400. Devuelve a0.
Task camera_destroy_0015DE70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const bool borra = static_cast<std::int16_t>(g.arg(1)) > 0;
    g.cycles(8);
    if (saved == 0) {
        g.cycles(8);
        co_return saved;
    }
    g.write32(self + 176u, 0x004BABC0u);
    g.write32(self + 196u, 0x004BABD0u);
    g.write32(self + 1072u, 0x004BABF8u);
    const std::uint32_t en_200 = g.read32(self + 200u);
    g.cycles(11);
    co_await g.invoke(0x00321A30u, 0x0015DEBCu, en_200);
    g.write8(self + 228u, 0u);
    const std::uint32_t en_560 = g.read32(self + 560u);
    g.cycles(3);
    co_await g.invoke(0x00321A30u, 0x0015DEC8u, en_560);
    std::uint32_t en_gp = g.read32(c.r[gp].w[0] - 28672u);
    g.cycles(5);
    co_await g.invoke(0x00316EE0u, 0x0015DEDCu, en_gp, self + 192u);
    en_gp = g.read32(c.r[gp].w[0] - 28672u);
    g.cycles(5);
    co_await g.invoke(0x00316EE0u, 0x0015DEF0u, en_gp, self + 192u);
    g.cycles(3);
    if (self + 928u != 0) {
        g.cycles(5);
        g.write32(self + 1072u, 0x004B9650u);
        if (self + 1168u != 0) {
            g.cycles(3);
            co_await g.invoke(0x0031C500u, 0x0015DFD4u, self + 1200u, -1);
            g.cycles(3);
            if (self + 1168u != 0) {
                g.cycles(3);
                co_await g.invoke(0x00321DF0u, 0x0015DFECu, self + 1172u, 0u);
            }
        }
        g.cycles(3);
        co_await g.invoke(0x0031A1B0u, 0x0015DFF8u, self + 928u, 0u);
        g.cycles(2);
        co_await g.loop(0x0015DEFCu);
    }
    g.cycles(2);
    g.write32(self + 176u, 0x004BAC10u);
    g.write32(self + 196u, 0x004BAC20u);
    const std::uint32_t metodo = g.read32(g.read32(self + 736u) + 12u);
    g.cycles(10);
    co_await g.invoke(metodo, 0x0015DF2Cu, self + 672u);
    const std::uint32_t obj = g.read32(self + 912u);
    g.cycles(3);
    if (obj != 0) {
        g.cycles(3);
        co_await g.invoke(0x00327EE0u, 0x0015DF44u, obj + 128u, -1);
        g.cycles(3);
        co_await g.invoke(0x00327EE0u, 0x0015DF50u, obj + 80u, -1);
        g.cycles(3);
        co_await g.invoke(0x0031E2A0u, 0x0015DF5Cu, obj, -1);
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0015DF64u, obj);
    }
    g.cycles(4);
    g.write32(self + 912u, 0u);
    co_await g.invoke(0x00159710u, 0x0015DF74u, self + camara::controlador, -1);
    g.cycles(3);
    if (self + 672u != 0) {
        g.cycles(2);
        co_await g.invoke(0x00148A00u, 0x0015DF88u, self + 672u, -1);
    }
    g.cycles(3);
    co_await g.invoke(0x00317CE0u, 0x0015DF94u, saved, 0u);
    g.cycles(4);
    if (borra) {
        g.cycles(2);
        co_await g.invoke(0x00100400u, 0x0015DFACu, saved);
    }
    g.cycles(8);
    co_return saved;
}

// FUN_0015E020: arma la camara: FUN_00317D80(a0, [gp - 28672], a1), FUN_00148B00, camera_rig_construct_00159760,
// FUN_0031A290(a0 + 928, a2, a3, t0, los tres de 16 bits), las partes de +1168 y +1200 y las tablas; FUN_0015E640 con un
// rectangulo en el marco (0, 0, FUN_003526F0, FUN_003526C0) y FUN_00321C40 con cada parte. Devuelve a0.
Task FUN_0015E020(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1);
    const std::uint32_t self = static_cast<std::uint32_t>(saved), marco = c.r[sp].w[0];
    const std::uint32_t tercero = static_cast<std::uint16_t>(g.arg(2)), cuarto = static_cast<std::uint16_t>(g.arg(3)),
                        quinto = static_cast<std::uint16_t>(g.arg(4));
    const std::uint32_t en_gp = g.read32(c.r[gp].w[0] - 28672u);
    g.cycles(13);
    co_await g.invoke(0x00317D80u, 0x0015E054u, saved, en_gp, segundo);
    g.cycles(3);
    co_await g.invoke(0x00148B00u, 0x0015E060u, self + 672u, 1u);
    g.write32(self + 176u, 0x004BAC10u);
    g.cycles(8);
    g.write32(self + 196u, 0x004BAC20u);
    co_await g.invoke(0x00159760u, 0x0015E080u, self + camara::controlador);
    g.write32(self + 912u, 0u);
    g.write32(self + camara::controlador, self);
    g.write32(self + camara::medio_fov, 0x3EB2B8C3u);
    g.cycles(11);
    co_await g.invoke(0x0031A290u, 0x0015E0ACu, self + 928u, tercero, cuarto, quinto);
    g.cycles(6);
    g.write32(self + 1168u, self + 1172u);
    co_await g.invoke(0x00321E50u, 0x0015E0C4u, self + 1172u, 16u, 0u);
    g.cycles(2);
    co_await g.invoke(0x0031C550u, 0x0015E0CCu, self + 1200u);
    g.write32(self + 1408u, self + 1168u);
    g.write32(self + 1072u, 0x004B9650u);
    g.cycles(7);
    co_await g.invoke(0x0031A180u, 0x0015E0E8u, self + 928u, self + 1200u);
    g.write32(self + 176u, 0x004BABC0u);
    g.write32(self + 196u, 0x004BABD0u);
    g.cycles(10);
    g.write32(self + 1072u, 0x004BABF8u);
    co_await g.invoke(0x003526C0u, 0x0015E110u);
    const std::uint32_t primero = fp::cvt_w_s(c.f[0]);
    g.cycles(4);
    co_await g.invoke(0x003526F0u, 0x0015E120u);
    g.write32(marco + 92u, primero);
    g.write32(marco + 80u, 0u);
    g.write32(marco + 84u, 0u);
    g.cycles(9);
    g.write32(marco + 88u, fp::cvt_w_s(c.f[0]));
    co_await g.invoke(0x0015E640u, 0x0015E144u, saved, marco + 80u);
    const std::uint32_t en_236 = g.read32(self + 236u);
    g.cycles(4);
    g.write8(en_236 + 324u, 0u);
    std::uint32_t base = 0;
    if (saved != 0) {
        base = self + 192u;
        g.cycles(1);
    }
    std::uint32_t lista = g.read32(base + 8u);
    const std::uint32_t obj = g.read32(self + 912u);
    std::uint32_t en_16 = g.read32(lista + 16u);
    g.cycles(5);
    co_await g.invoke(0x00321C40u, 0x0015E16Cu, lista, obj + 128u, en_16);
    lista = g.read32(base + 8u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(0x00321C40u, 0x0015E17Cu, lista, obj, en_16);
    lista = g.read32(base + 8u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(0x00321C40u, 0x0015E18Cu, lista, obj + 80u, en_16);
    g.write8(self + 228u, 0u);
    g.write32(self + camara::medio_fov, 0x3EB2B8C3u);
    const std::uint32_t metodo = g.read32(g.read32(self + 176u) + 52u);
    g.cycles(8);
    co_await g.invoke(metodo, 0x0015E1ACu, saved);
    lista = g.read32(self + 560u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(0x00321C40u, 0x0015E1BCu, lista, self + 928u, en_16);
    g.cycles(8);
    co_return saved;
}

// FUN_0015E640: metodo +16 de la tabla de +196, FUN_0015E4C0(a0, a1, 1) y, con la memoria que da FUN_00100590(176), arma en
// +912 el objeto con FUN_0031E310 (color 80 80 80 80) y FUN_00327F40 (en +80 y +128). Despues FUN_0015E900([+912], a0 + 240),
// FUN_00148980(a0 + 672), FUN_00321C40 con esa parte y con las tres de +912, el byte +324 de [+236] = 0 y +228 = 1.
Task FUN_0015E640(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1);
    const std::uint32_t self = static_cast<std::uint32_t>(saved), marco = c.r[sp].w[0];
    const std::uint32_t metodo = g.read32(g.read32(self + 196u) + 16u);
    g.cycles(11);
    co_await g.invoke(metodo, 0x0015E66Cu, self + 192u);
    g.cycles(4);
    co_await g.invoke(0x0015E4C0u, 0x0015E67Cu, saved, segundo, 1u);
    const std::uint32_t en_236 = g.read32(self + 236u);
    g.cycles(4);
    g.write8(en_236 + 324u, 0u);
    const std::uint64_t memoria = co_await g.invoke(0x00100590u, 0x0015E68Cu, 176u);
    const std::uint32_t nuevo = static_cast<std::uint32_t>(memoria);
    g.cycles(2);
    if (memoria != 0) {
        for (std::uint32_t i = 0; i < 4; ++i) g.write8(marco + 92u + i, 128u);
        for (std::uint32_t i = 0; i < 4; ++i) g.write32(marco + 64u + i * 4u, 0u);
        g.cycles(14);
        co_await g.invoke(0x0031E310u, 0x0015E74Cu, memoria, marco + 64u, marco + 92u, 0u);
        g.cycles(2);
        co_await g.invoke(0x00327F40u, 0x0015E754u, nuevo + 80u);
        g.cycles(2);
        co_await g.invoke(0x00327F40u, 0x0015E75Cu, nuevo + 128u);
        g.cycles(2);
        g.write32(self + 912u, nuevo);
        co_await g.loop(0x0015E698u);
    } else {
        g.write32(self + 912u, 0u);
        g.cycles(1);
    }
    const std::uint32_t creado = g.read32(self + 912u);
    g.cycles(3);
    co_await g.invoke(0x0015E900u, 0x0015E6A4u, creado, self + 240u);
    g.cycles(2);
    co_await g.invoke(0x00148980u, 0x0015E6ACu, self + 672u);
    std::uint32_t parte = self + 672u;
    g.cycles(3);
    if (parte != 0) {
        parte = g.read32(parte);
        g.cycles(1);
    }
    std::uint32_t lista = g.read32(self + 200u);
    std::uint32_t en_16 = g.read32(lista + 16u);
    g.cycles(3);
    co_await g.invoke(0x00321C40u, 0x0015E6C8u, lista, parte, en_16);
    std::uint32_t base = 0;
    g.cycles(2);
    if (saved != 0) {
        base = self + 192u;
        g.cycles(1);
    }
    lista = g.read32(base + 8u);
    const std::uint32_t obj = g.read32(self + 912u);
    en_16 = g.read32(lista + 16u);
    g.cycles(5);
    co_await g.invoke(0x00321C40u, 0x0015E6E8u, lista, obj + 128u, en_16);
    lista = g.read32(base + 8u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(0x00321C40u, 0x0015E6F8u, lista, obj, en_16);
    lista = g.read32(base + 8u);
    en_16 = g.read32(lista + 16u);
    g.cycles(4);
    co_await g.invoke(0x00321C40u, 0x0015E708u, lista, obj + 80u, en_16);
    li(c, v1, 1u);
    g.cycles(9);
    g.write8(self + 228u, 1u);
    co_return c.r[v0].d[0];
}

// FUN_0015E900: FUN_0031E220(a0, color 00 00 00 80), copia 16 bytes de a1 a +64, FUN_0031E1C0(a0, 0) y, con las partes de +80
// y +128, FUN_00327E60, FUN_00327E20 y FUN_00327DF0.
Task FUN_0015E900(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved), origen = static_cast<std::uint32_t>(g.arg(1));
    const std::uint32_t color = c.r[sp].w[0] + 60u;
    g.write8(color + 3u, 128u);
    g.write8(color, 0u);
    g.write8(color + 1u, 0u);
    g.cycles(13);
    g.write8(color + 2u, 0u);
    co_await g.invoke(0x0031E220u, 0x0015E934u, saved, color);
    const std::uint64_t bajos = ld64(origen), altos = ld64(origen + 8u);
    st64(self + 64u, bajos);
    g.cycles(7);
    st64(self + 72u, altos);
    co_await g.invoke(0x0031E1C0u, 0x0015E950u, saved, 0u);
    g.cycles(6);
    co_await g.invoke(0x00327E60u, 0x0015E968u, self + 80u, 1u, 0u, 128u, 2u);
    g.cycles(4);
    co_await g.invoke(0x00327E20u, 0x0015E978u, self + 80u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00327DF0u, 0x0015E988u, self + 80u, 1u, 1u);
    g.cycles(6);
    co_await g.invoke(0x00327E60u, 0x0015E9A0u, self + 128u, 1u, 7u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00327E20u, 0x0015E9B0u, self + 128u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00327DF0u, 0x0015E9C0u, self + 128u, 1u, 2u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// destruct_00274DE0: si a0 no es 0, pone sus tablas en +176 y +196, llama al metodo +60 de la de +176, libera las partes de +1168,
// +1120, +1040, +1024 y +928, pone las tablas 0x004BAC10 y 0x004BAC20 en +176 y +196, llama a FUN_0015E780, libera las partes de
// +784 y +672, llama a destruct_00317CE0(a0, 0) y, si a1 (16 bits con signo) es mayor que 0, a operator_delete_00100400. Devuelve a0.
Task destruct_00274DE0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved);
    const bool borra = static_cast<std::int16_t>(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + 176u, 0x004CAE20u);
        g.write32(self + 196u, 0x004CAE30u);
        const std::uint32_t metodo = g.read32(g.read32(self + 176u) + 60u);
        g.cycles(10);
        co_await g.invoke(metodo, 0x00274E24u);
        g.cycles(3);
        if (self + 1040u != 0) {
            g.cycles(3);
            co_await g.invoke(0x00327EE0u, 0x00274E3Cu, self + 1168u, -1);
            g.cycles(3);
            co_await g.invoke(0x00327EE0u, 0x00274E48u, self + 1120u, -1);
            g.cycles(3);
            co_await g.invoke(0x0031E2A0u, 0x00274E54u, self + 1040u, -1);
        }
        g.cycles(3);
        co_await g.invoke(0x00328500u, 0x00274E60u, self + 1024u, -1);
        g.cycles(3);
        co_await g.invoke(0x00327CF0u, 0x00274E6Cu, self + 928u, -1);
        g.cycles(2);
        g.write32(self + 176u, 0x004BAC10u);
        g.cycles(8);
        g.write32(self + 196u, 0x004BAC20u);
        co_await g.invoke(0x0015E780u, 0x00274E94u, saved);
        g.cycles(3);
        co_await g.invoke(0x00159710u, 0x00274EA0u, self + camara::controlador, -1);
        g.cycles(3);
        if (self + 672u != 0) {
            g.cycles(2);
            co_await g.invoke(0x00148A00u, 0x00274EB4u, self + 672u, -1);
        }
        g.cycles(3);
        co_await g.invoke(0x00317CE0u, 0x00274EC0u, saved, 0u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00274ED8u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// FUN_002752C0: FUN_0015E640 con los registros como llegaron, FUN_0031E220(a0 + 1040, color 00 00 00 00), copia 16 bytes de
// a1 a +1104, FUN_0031E1C0(a0 + 1040, 0) y, con las partes de +1120 y +1168, FUN_00327E60, FUN_00327E20 y FUN_00327DF0; el
// metodo +12 de las tablas de +1048, +1128 y +1176, y +1036 = a2.
Task FUN_002752C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0)), origen = static_cast<std::uint32_t>(g.arg(1)),
                        tercero = static_cast<std::uint32_t>(g.arg(2));
    const std::uint32_t color = c.r[sp].w[0] + 76u;
    g.cycles(9);
    co_await g.invoke(0x0015E640u, 0x002752E4u);
    for (std::uint32_t i = 0; i < 4; ++i) g.write8(color + i, 0u);
    g.cycles(7);
    co_await g.invoke(0x0031E220u, 0x00275300u, self + 1040u, color);
    const std::uint64_t bajos = ld64(origen), altos = ld64(origen + 8u);
    st64(self + 1104u, bajos);
    g.cycles(7);
    st64(self + 1112u, altos);
    co_await g.invoke(0x0031E1C0u, 0x0027531Cu, self + 1040u, 0u);
    g.cycles(6);
    co_await g.invoke(0x00327E60u, 0x00275334u, self + 1120u, 0u, 1u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00327E20u, 0x00275344u, self + 1120u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00327DF0u, 0x00275354u, self + 1120u, 1u, 1u);
    g.cycles(6);
    co_await g.invoke(0x00327E60u, 0x0027536Cu, self + 1168u, 1u, 7u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00327E20u, 0x0027537Cu, self + 1168u, 0u, 0u);
    g.cycles(4);
    co_await g.invoke(0x00327DF0u, 0x0027538Cu, self + 1168u, 1u, 2u);
    std::uint32_t metodo = g.read32(g.read32(self + 1048u) + 12u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x0027539Cu, self + 1040u);
    metodo = g.read32(g.read32(self + 1128u) + 12u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x002753ACu, self + 1120u);
    metodo = g.read32(g.read32(self + 1176u) + 12u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x002753BCu, self + 1168u);
    g.write32(self + 1036u, tercero);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// fight_camera_start_bba_00285FE0: si el modo no es 6, lo pone y reinicia la camara; luchador = a1, +12 (16 bits) = 0 y copia
// los tres decimales de ojo a +16 y los de objetivo a +28.
Task fight_camera_start_bba_00285FE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0)), luchador = static_cast<std::uint32_t>(g.arg(1));
    li(c, a2, 6u);
    li(c, v1, g.read16(self + camara_pelea::modo));
    g.cycles(9);
    if (c.r[v1].w[0] != modo_camara::big_bang_attack) {
        const std::uint32_t obj = camara_pelea_cambia_modo(g, self, g.read32(c.r[gp].w[0] - 28968u), 6u);
        const std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 28u);
        g.cycles(17);
        co_await g.invoke(metodo, 0x00286084u, obj, 1u);
        camara_pelea_reinicia(g, self);
        const std::uint64_t devuelto = c.r[v0].d[0];
        g.cycles(6);
        co_await g.loop(0x00286004u);
        c.r[v0].d[0] = devuelto;
        li(c, v1, 1u);
    }
    g.write32(self + camara_pelea::luchador, luchador);
    g.write16(self + 12u, 0u);
    for (std::uint32_t i = 0; i < 3; ++i) {
        c.f[0] = g.read32(self + camara_pelea::ojo + i * 4u);
        g.write32(self + 16u + i * 4u, c.f[0]);
    }
    for (std::uint32_t i = 0; i < 3; ++i) {
        c.f[0] = g.read32(self + camara_pelea::objetivo + i * 4u);
        g.write32(self + 28u + i * 4u, c.f[0]);
    }
    g.cycles(20);
    co_return c.r[v0].d[0];
}

// FUN_00286760: si luchador no es 0, pide dos puntos con FUN_002873A0 (en el marco, +192 y +176) y acerca ojo al primero con
// la razon f12 y objetivo al segundo con la razon f13: con 1.0 o mas lo copia con FUN_001474E0, entre 0.0 y 1.0 suma la
// diferencia por la razon (FUN_00285FA0, FUN_00323B10, FUN_001FD0B0 y FUN_00285F60), con 0.0 o menos no cambia.
Task FUN_00286760(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = static_cast<std::uint32_t>(g.arg(0)), marco = c.r[sp].w[0];
    const std::uint32_t razon_ojo = c.f[12], razon_objetivo = c.f[13];
    li(c, v1, g.read32(self + camara_pelea::luchador));
    g.cycles(10);
    if (c.r[v1].w[0] != 0) {
        g.write32(marco + 204u, 0x3F800000u);
        g.write32(marco + 188u, 0x3F800000u);
        for (std::uint32_t i = 0; i < 3; ++i) g.write32(marco + 192u + i * 4u, 0u);
        for (std::uint32_t i = 0; i < 3; ++i) g.write32(marco + 176u + i * 4u, 0u);
        g.cycles(14);
        co_await g.invoke(0x002873A0u, 0x002867C0u, g.arg(0), marco + 192u, marco + 176u, 0u, 0u);
        c.f[0] = 0u;
        fpu_compare(c, fp::key(razon_ojo) <= fp::key(0u));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0) {
            fpu_compare(c, fp::key(razon_ojo) < fp::key(0x3F800000u));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.cycles(4);
                co_await g.invoke(0x00285FA0u, 0x002867FCu, marco + 160u, marco + 192u, self + camara_pelea::ojo);
                c.f[12] = razon_ojo;
                g.cycles(4);
                co_await g.invoke(0x00323B10u, 0x0028680Cu, marco + 128u, marco + 160u);
                g.cycles(3);
                co_await g.invoke(0x001FD0B0u, 0x00286818u, marco + 144u, marco + 128u);
                g.cycles(4);
                co_await g.invoke(0x00285F60u, 0x00286828u, marco + 112u, self + camara_pelea::ojo, marco + 144u);
                g.cycles(3);
                co_await g.invoke(0x001474E0u, 0x00286834u, self + camara_pelea::ojo, marco + 112u);
                g.cycles(2);
            } else {
                g.cycles(3);
                co_await g.invoke(0x001474E0u, 0x00286848u, self + camara_pelea::ojo, marco + 192u);
            }
        }
        c.f[0] = 0u;
        fpu_compare(c, fp::key(razon_objetivo) <= fp::key(0u));
        g.cycles(5);
        if ((c.fcr31 & kFpuCondition) == 0) {
            fpu_compare(c, fp::key(razon_objetivo) < fp::key(0x3F800000u));
            g.cycles(6);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.cycles(4);
                co_await g.invoke(0x00285FA0u, 0x00286884u, marco + 96u, marco + 176u, self + camara_pelea::objetivo);
                c.f[12] = razon_objetivo;
                g.cycles(4);
                co_await g.invoke(0x00323B10u, 0x00286894u, marco + 64u, marco + 96u);
                g.cycles(3);
                co_await g.invoke(0x001FD0B0u, 0x002868A0u, marco + 80u, marco + 64u);
                g.cycles(4);
                co_await g.invoke(0x00285F60u, 0x002868B0u, marco + 48u, self + camara_pelea::objetivo, marco + 80u);
                g.cycles(3);
                co_await g.invoke(0x001474E0u, 0x002868BCu, self + camara_pelea::objetivo, marco + 48u);
                g.cycles(7);
                co_return c.r[v0].d[0];
            }
            g.cycles(3);
            co_await g.invoke(0x001474E0u, 0x002868D0u, self + camara_pelea::objetivo, marco + 176u);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// fight_camera_mode_03_single_00287D60: sin luchador, pone el modo 0 y reinicia la camara. Con luchador, llama al metodo +60 de
// la tabla de +12 del luchador, pide dos puntos con FUN_00288000 (en el marco, +208 y +192) y acerca ojo al primero y
// objetivo al segundo con las razones 0.05 y 0.2 (0.04 y 0.18 si el campo +16818 de lo que da FUN_002B0C30 es 257 o 258) por
// +88 y por dt; termina con FUN_00146250(ojo, los 16 bytes de +272 del marco, 19.0, 19.0).
Task fight_camera_mode_03_single_00287D60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = static_cast<std::uint32_t>(saved), marco = c.r[sp].w[0];
    std::uint32_t luchador = g.read32(self + camara_pelea::luchador);
    g.cycles(8);
    if (luchador == 0) {
        const std::uint32_t obj = camara_pelea_cambia_modo(g, self, g.read32(c.r[gp].w[0] - 28968u), 0u);
        const std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 28u);
        g.cycles(17);
        co_await g.invoke(metodo, 0x00287EF4u, obj, 1u);
        camara_pelea_reinicia(g, self);
        g.cycles(7);
        g.write32(self + camara_pelea::luchador, 0u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t metodo = g.read32(g.read32(luchador + 12u) + 60u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x00287D90u, marco + 224u, luchador);
    g.write32(marco + 220u, 0x3F800000u);
    g.write32(marco + 204u, 0x3F800000u);
    for (std::uint32_t i = 0; i < 3; ++i) g.write32(marco + 208u + i * 4u, 0u);
    for (std::uint32_t i = 0; i < 3; ++i) g.write32(marco + 192u + i * 4u, 0u);
    g.cycles(13);
    co_await g.invoke(0x00288000u, 0x00287DC4u, saved, marco + 208u, marco + 192u);
    std::uint32_t razon_ojo = 0x3D4CCCCDu, razon_objetivo = 0x3E4CCCCDu;
    luchador = g.read32(self + camara_pelea::luchador);
    g.cycles(8);
    const std::uint64_t hallado = co_await g.invoke(0x002B0C30u, 0x00287DE4u, luchador);
    g.cycles(2);
    bool especial = false;
    if (hallado != 0) {
        const std::uint32_t estado = g.read16(static_cast<std::uint32_t>(hallado) + 16818u);
        g.cycles(4);
        especial = estado == 258;
        if (!especial) {
            g.cycles(3);
            especial = estado == 257;
            if (!especial) g.cycles(2);
        }
        if (especial) {
            razon_ojo = 0x3D23D70Au;
            razon_objetivo = 0x3E3851ECu;
            g.cycles(6);
        }
    }
    std::uint32_t en_88 = g.read32(self + 88u);
    if (hallado == 0 || especial) g.cycles(1);
    std::uint32_t dt = g.read32(self + camara_pelea::dt);
    std::uint32_t razon = fp::ee::mul(c.fcr31, razon_ojo, en_88);
    razon = fp::ee::mul(c.fcr31, dt, razon);
    fpu_compare(c, fp::key(razon) <= fp::key(0u));
    g.cycles(7);
    bool mezcla = false;
    if ((c.fcr31 & kFpuCondition) == 0) {
        fpu_compare(c, fp::key(razon) < fp::key(0x3F800000u));
        g.cycles(6);
        mezcla = (c.fcr31 & kFpuCondition) != 0;
        if (mezcla) {
            g.cycles(4);
            co_await g.invoke(0x00285FA0u, 0x00287E70u, marco + 160u, marco + 208u, self + camara_pelea::ojo);
            c.f[12] = razon;
            g.cycles(4);
            co_await g.invoke(0x00323B10u, 0x00287E80u, marco + 128u, marco + 160u);
            g.cycles(3);
            co_await g.invoke(0x001FD0B0u, 0x00287E8Cu, marco + 144u, marco + 128u);
            g.cycles(4);
            co_await g.invoke(0x00285F60u, 0x00287E9Cu, marco + 112u, self + camara_pelea::ojo, marco + 144u);
            g.cycles(3);
            co_await g.invoke(0x001474E0u, 0x00287EA8u, self + camara_pelea::ojo, marco + 112u);
            g.cycles(2);
        } else {
            g.cycles(3);
            co_await g.invoke(0x001474E0u, 0x00287F1Cu, self + camara_pelea::ojo, marco + 208u);
        }
    }
    en_88 = g.read32(self + 88u);
    if (!mezcla) g.cycles(1);
    dt = g.read32(self + camara_pelea::dt);
    razon = fp::ee::mul(c.fcr31, razon_objetivo, en_88);
    razon = fp::ee::mul(c.fcr31, dt, razon);
    fpu_compare(c, fp::key(razon) <= fp::key(0u));
    g.cycles(7);
    mezcla = false;
    if ((c.fcr31 & kFpuCondition) == 0) {
        fpu_compare(c, fp::key(razon) < fp::key(0x3F800000u));
        g.cycles(6);
        mezcla = (c.fcr31 & kFpuCondition) != 0;
        if (mezcla) {
            g.cycles(4);
            co_await g.invoke(0x00285FA0u, 0x00287F64u, marco + 96u, marco + 192u, self + camara_pelea::objetivo);
            c.f[12] = razon;
            g.cycles(4);
            co_await g.invoke(0x00323B10u, 0x00287F74u, marco + 64u, marco + 96u);
            g.cycles(3);
            co_await g.invoke(0x001FD0B0u, 0x00287F80u, marco + 80u, marco + 64u);
            g.cycles(4);
            co_await g.invoke(0x00285F60u, 0x00287F90u, marco + 48u, self + camara_pelea::objetivo, marco + 80u);
            g.cycles(3);
            co_await g.invoke(0x001474E0u, 0x00287F9Cu, self + camara_pelea::objetivo, marco + 48u);
            g.cycles(2);
        } else {
            g.cycles(3);
            co_await g.invoke(0x001474E0u, 0x00287FB0u, self + camara_pelea::objetivo, marco + 192u);
        }
    }
    if (!mezcla) g.cycles(1);
    g.write32(marco + 176u, 0u);
    g.write32(marco + 188u, 0x3F800000u);
    g.write32(marco + 180u, 0u);
    g.write32(marco + 184u, 0u);
    c.f[12] = 0x41980000u;
    c.f[13] = 0x41980000u;
    g.cycles(12);
    g.copy128(marco + 272u, marco + 176u, v0);
    co_await g.invoke(0x00146250u, 0x00287FE4u, self + camara_pelea::ojo, marco + 176u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// lote l149.

// FUN_00159710: a0 = objeto. Si a0 es distinto de 0 guarda 0x004BA880 en la palabra en objeto+124 y, si a1 con signo
// de 16 bits es mayor que 0, llama operator_delete_00100400. Retorna a0.
Task FUN_00159710(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(6);
    if (objeto != 0ull) {
        c.r[v0].sd[0] = static_cast<std::int16_t>(c.r[a1].w[0]);
        li(c, v1, 0x004BA880u);
        g.cycles(6);
        const bool no_mayor_que_0 = c.r[v0].sd[0] <= 0;
        g.write32(static_cast<std::uint32_t>(objeto) + 124u, c.r[v1].w[0]);
        if (!no_mayor_que_0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x00159748u);
        }
    }
    c.r[v0].d[0] = objeto;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0015E800: a0 = objeto. Llama FUN_00321A30 con la palabra en objeto+200, pone a 0 el byte en objeto+228 y llama
// FUN_00321A30 con la palabra en objeto+560. Si objeto es distinto de 0, a1 = objeto+192 (direccion, no se lee); si es 0,
// a1 = objeto (0); llama FUN_00316EE0 con a0 = palabra en gp-28672. Retorna v0 de la ultima llamada.
Task FUN_0015E800(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(6);
    { li(c, a0, g.read32(c.r[a0].w[0] + 200u)); co_await g.invoke(0x00321A30u, 0x0015E818u); }
    g.write8(static_cast<std::uint32_t>(objeto) + 228u, 0u);
    g.cycles(3);
    { li(c, a0, g.read32(static_cast<std::uint32_t>(objeto) + 560u)); co_await g.invoke(0x00321A30u, 0x0015E824u); }
    g.cycles(2);
    if (objeto != 0ull) {
        objeto = word(static_cast<std::uint32_t>(objeto) + 192u);
        g.cycles(1);
    }
    li(c, a0, g.read32(c.r[gp].w[0] - 28672u));
    g.cycles(3);
    { c.r[a1].d[0] = objeto; co_await g.invoke(0x00316EE0u, 0x0015E83Cu); }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

}  // namespace
