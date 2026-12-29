// hud: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de
// core_engine_tasks.cpp). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los
// retornos en kCleanReturns estan alla. Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el
// original pone antes de llamar se ponen igual; los que no toca quedan como los dejo la llamada anterior (o quien
// llamo). Los destinos sin nombre van por su direccion.
// l90 (2026-12-15, pc2).

namespace {

// destruct_001C5E60: si a0 no es 0, pone la tabla 0x004BF6C0 en +16 y llama a su metodo +48, despues la 0x004BA650, clear_fields_then_154ca0_00154110 y
// file_request_destruct_00154CD0(a0, 0); si a1 (16 bits con signo) es mayor que 0 llama a operator_delete_00100400. Devuelve a0.
Task destruct_001C5E60(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + archivo_textura_hud::tabla_virtual, dato::tv_archivo_textura_hud);
        const std::uint32_t metodo = g.read32(g.read32(self + archivo_textura_hud::tabla_virtual) + 48u);
        g.cycles(7);
        co_await g.invoke(metodo, 0x001C5E98u);
        g.cycles(7);
        g.write32(self + archivo_textura_hud::tabla_virtual, dato::tv_peticion_archivo);
        co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x001C5EB4u, saved);
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x001C5EC0u, saved, 0u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001C5ED8u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// hud_create_task_child_object_001C5F50: llama al metodo +52 de [a0], crea en +8 un objeto de 116 bytes (task_construct_00136ED0 con 1536, tablas en +20, +36, +56 y
// +72, los demas campos en 0) y llama al metodo +92 de su tabla de +56 con lo que devuelven los metodos +52 de [a0] y de
// [a0] + 80. Devuelve el objeto.
Task hud_create_task_child_object_001C5F50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    std::uint32_t base = g.read32(self);
    std::uint32_t metodo = g.read32(g.read32(base + 16u) + 52u);
    g.cycles(12);
    co_await g.invoke(metodo, 0x001C5F80u, base);
    g.cycles(2);
    const std::uint64_t creado = co_await g.invoke(fn::operator_new_00100590, 0x001C5F88u, 116u);
    const std::uint32_t nuevo = u32(creado);
    g.cycles(2);
    if (creado != 0) {
        g.cycles(3);
        co_await g.invoke(fn::task_construct_00136ED0, 0x001C5FFCu, creado, 1536u);
        g.write32(nuevo + 72u, 0x004BF6F8u);
        g.write32(nuevo + 60u, 0u);
        g.write16(nuevo + 66u, 0u);
        g.write32(nuevo + 68u, 0u);
        g.write32(nuevo + 56u, 0x004BF770u);
        g.write32(nuevo + 20u, 0x004BF778u);
        g.write32(nuevo + 36u, dato::tv_tarea_secuencia_voces);
        g.write32(nuevo + 72u, 0x004BF7C0u);
        for (std::uint32_t en = 76u; en <= 92u; en += 4u) g.write32(nuevo + en, 0u);
        g.cycles(24);
        li(c, a1, 0x004BF770u);
        co_await g.loop(0x001C5F90u);
    }
    g.write32(self + 8u, nuevo);
    base = g.read32(self);
    metodo = g.read32(g.read32(base + 16u) + 52u);
    g.cycles(7);
    const std::uint64_t primero = co_await g.invoke(metodo, 0x001C5FACu, base);
    metodo = g.read32(g.read32(base + 80u + 16u) + 52u);
    g.cycles(5);
    const std::uint64_t segundo = co_await g.invoke(metodo, 0x001C5FC0u, base + 80u);
    const std::uint32_t obj = g.read32(self + 8u);
    const std::uint32_t en_4 = g.read32(self + 4u);
    const std::uint32_t en_12 = g.read16(self + 12u);
    metodo = g.read32(g.read32(obj + 56u) + 92u);
    g.cycles(10);
    co_await g.invoke(metodo, 0x001C5FE8u, obj, primero, base, segundo, base + 80u, en_4, en_12);
    g.cycles(2);
    li(c, v0, g.read32(self + 8u));
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// hud_create_clock_001C6080: crea un objeto de 92 bytes (task_construct_00136ED0 con 1536, tablas en +20, +36, +56 y +72; +60, +66, +68 y
// +76 = 0), lo arma con
// hud_clock_construct_001C6E30 y lo que devuelve el metodo +52 de [a0]; si [a1] es 0.0 o menos llama a
// hud_clock_place_hidden_001C6D50, si no lo pone en segundos. Devuelve el objeto.
Task hud_create_clock_001C6080(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t origen = u32(g.arg(0)), tiempo = u32(g.arg(1));
    g.cycles(9);
    const std::uint64_t creado = co_await g.invoke(fn::operator_new_00100590, 0x001C60A4u, 92u);
    const std::uint32_t nuevo = u32(creado);
    g.cycles(2);
    if (creado != 0) {
        g.cycles(3);
        co_await g.invoke(fn::task_construct_00136ED0, 0x001C60FCu, creado, 1536u);
        g.write32(nuevo + 72u, 0x004BF6F8u);
        g.write32(nuevo + 60u, 0u);
        g.write16(nuevo + reloj_combate::banderas, 0u);
        g.write32(nuevo + 68u, 0u);
        g.write32(nuevo + 56u, 0x004BF710u);
        g.write32(nuevo + 20u, 0x004BF718u);
        g.write32(nuevo + 36u, dato::tv_tarea_arreglo_hud);
        g.write32(nuevo + 72u, 0x004BF760u);
        g.cycles(20);
        g.write32(nuevo + 76u, 0u);
        li(c, a1, 0x004BF710u);
        co_await g.loop(0x001C60ACu);
    }
    const std::uint32_t base = g.read32(origen);
    const std::uint32_t metodo = g.read32(g.read32(base + 16u) + 52u);
    g.cycles(5);
    const std::uint64_t datos = co_await g.invoke(metodo, 0x001C60C0u, base);
    g.cycles(3);
    co_await g.invoke(fn::hud_clock_construct_001C6E30, 0x001C60CCu, creado, datos);
    const std::uint32_t segundos = g.read32(tiempo);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(segundos) <= fp::key(0u));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        co_await g.invoke(fn::hud_clock_place_hidden_001C6D50, 0x001C6154u, creado);
        g.cycles(2);
        co_await g.loop(0x001C60E8u);
    } else {
        g.write32(nuevo + reloj_combate::segundos, segundos);
        g.cycles(1);
    }
    g.cycles(8);
    co_return creado;
}

// hud_create_life_bar_001C6180: crea un objeto de 124 bytes (task_construct_00136ED0 con 1536, tablas en +20, +36, +56 y +72, los demas
// campos en 0), +64 = [a2] (16 bits), +68 = [a1], y llama al metodo +92 de su tabla de +56 con lo que devuelven los metodos +52
// de [a0] y de [a0] + 40. Devuelve el objeto.
Task hud_create_life_bar_001C6180(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t origen = u32(g.arg(0)), segundo = u32(g.arg(1)),
                        tercero = u32(g.arg(2));
    g.cycles(11);
    const std::uint64_t creado = co_await g.invoke(fn::operator_new_00100590, 0x001C61ACu, 124u);
    const std::uint32_t nuevo = u32(creado);
    g.cycles(2);
    if (creado != 0) {
        g.cycles(3);
        co_await g.invoke(fn::task_construct_00136ED0, 0x001C621Cu, creado, 1536u);
        g.write32(nuevo + 72u, 0x004BF6F8u);
        g.write32(nuevo + 60u, 0u);
        g.write16(nuevo + 66u, 0u);
        g.write32(nuevo + 68u, 0u);
        g.write32(nuevo + 56u, 0x004BF7D0u);
        g.write32(nuevo + 20u, 0x004BF7D8u);
        g.write32(nuevo + 36u, dato::tv_barra_vida_hud_2);
        g.write32(nuevo + 72u, 0x004BF820u);
        for (std::uint32_t en = 76u; en <= 96u; en += 4u) g.write32(nuevo + en, 0u);
        g.write16(nuevo + 116u, 0u);
        g.write16(nuevo + 118u, 0u);
        g.cycles(28);
        g.write8(nuevo + 120u, 0u);
        li(c, a1, 0x004BF7D0u);
        co_await g.loop(0x001C61B4u);
    }
    const std::uint32_t en_tercero = g.read32(tercero);
    const std::uint32_t en_segundo = g.read32(segundo);
    g.write16(nuevo + 64u, u16(en_tercero));
    g.write32(nuevo + 68u, en_segundo);
    std::uint32_t base = g.read32(origen);
    std::uint32_t metodo = g.read32(g.read32(base + 16u) + 52u);
    g.cycles(9);
    const std::uint64_t primero = co_await g.invoke(metodo, 0x001C61D8u, base);
    base = g.read32(origen);
    metodo = g.read32(g.read32(base + 56u) + 52u);
    g.cycles(6);
    const std::uint64_t otro = co_await g.invoke(metodo, 0x001C61F0u, base + 40u);
    metodo = g.read32(g.read32(nuevo + 56u) + 92u);
    g.cycles(6);
    co_await g.invoke(metodo, 0x001C6208u, creado, primero, otro);
    g.cycles(9);
    co_return creado;
}

// hud_unpack_if_compressed_001C6410: file_request_size_00154790 y file_request_release_001547D0(a0); si los datos de +8 empiezan con "CMPS", pide [datos + 8] bytes y los descomprime ahi con
// decompress_then_10f6e0_001892C0; si no, pide lo que dio file_request_size_00154790 y los copia con libc_memcpy_00124C08. El bloque nuevo queda en +8 y libera el
// anterior con operator_delete_array_00100380.
Task hud_unpack_if_compressed_001C6410(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    g.cycles(7);
    const std::uint64_t bytes = co_await g.invoke(fn::file_request_size_00154790, 0x001C642Cu);
    const std::uint32_t datos = g.read32(self + archivo_textura_hud::datos_archivo);
    g.cycles(4);
    co_await g.invoke(fn::file_request_release_001547D0, 0x001C643Cu, saved);
    constexpr std::uint8_t marca[] = {67u, 77u, 80u, 83u};
    bool comprimido = true;
    for (std::uint32_t i = 0; i < 4 && comprimido; ++i) {
        const std::uint8_t letra = g.read8(datos + i);
        g.cycles(4);
        comprimido = letra == marca[i];
    }
    if (comprimido) {
        g.cycles(1);
    } else {
        g.cycles(2);
        co_await g.loop(0x001C6480u);
    }
    g.cycles(2);
    if (comprimido) {
        g.cycles(2);
        const std::uint64_t bloque = co_await g.invoke(fn::operator_new_array_00100480, 0x001C6490u, g.read32(datos + 8u));
        g.write32(self + archivo_textura_hud::datos_archivo, u32(bloque));
        const std::uint32_t destino = g.read32(self + archivo_textura_hud::datos_archivo);
        g.cycles(4);
        co_await g.invoke(fn::decompress_then_10f6e0_001892C0, 0x001C64A0u, datos, destino);
        g.cycles(2);
    } else {
        g.cycles(2);
        const std::uint64_t bloque = co_await g.invoke(fn::operator_new_array_00100480, 0x001C64B0u, bytes);
        g.write32(self + archivo_textura_hud::datos_archivo, u32(bloque));
        const std::uint32_t destino = g.read32(self + archivo_textura_hud::datos_archivo);
        g.cycles(5);
        co_await g.invoke(fn::libc_memcpy_00124C08, 0x001C64C4u, destino, datos, bytes);
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::operator_delete_array_00100380, 0x001C64D0u, datos);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// hud_files_are_loading_001C6550: recorre los 3 elementos de 40 bytes de [a0]; en los que tienen el byte +0 distinto de 0 llama
// al metodo +24 de su tabla (+16): si da algo distinto de 0 devuelve 1, si no llama al metodo +28. Devuelve 0 al terminar.
Task hud_files_are_loading_001C6550(Guest &g) {
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(8);
    for (std::uint32_t i = 0;;) {
        std::uint32_t elemento = g.read32(self) + i * 40u;
        const std::uint8_t activo = g.read8(elemento);
        g.cycles(5);
        if (activo != 0) {
            std::uint32_t metodo = g.read32(g.read32(elemento + 16u) + 24u);
            g.cycles(4);
            const std::uint64_t cargando = co_await g.invoke(metodo, 0x001C65B0u, elemento);
            g.cycles(2);
            if (cargando != 0) {
                g.cycles(7);
                co_return 1u;
            }
            elemento = g.read32(self) + i * 40u;
            metodo = g.read32(g.read32(elemento + 16u) + 28u);
            g.cycles(6);
            co_await g.invoke(metodo, 0x001C65D0u, elemento);
            g.cycles(2);
            co_await g.loop(0x001C6588u);
        } else {
            g.cycles(1);
        }
        ++i;
        g.cycles(4);
        if (i >= 3) break;
        co_await g.loop(0x001C6570u);
    }
    g.cycles(8);
    co_return 0u;
}

// hud_allocate_file_requests_001C66C0: pide 136 bytes y, si los hay, arma con construct_new_array_001022A0 3 elementos de 40 bytes (constructor
// hud_file_request_construct_001C6730, destructor destruct_001C5E60); deja en [a0] lo que devuelve.
Task hud_allocate_file_requests_001C66C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(7);
    std::uint64_t lista = co_await g.invoke(fn::operator_new_array_00100480, 0x001C66DCu, 136u);
    g.cycles(2);
    if (lista != 0) {
        g.cycles(8);
        lista = co_await g.invoke(fn::construct_new_array_001022A0, 0x001C670Cu, lista, 0x001C6730u, 0x001C5E60u, 40u, 3u);
        g.cycles(2);
        co_await g.loop(0x001C66E4u);
        c.r[v0].d[0] = lista;
    }
    g.cycles(2);
    g.write32(self, u32(lista));
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// hud_file_request_construct_001C6730: file_request_construct_00154D40, la tabla 0x004BA650 en +16, los campos +20 a +36 en 0 y la tabla 0x004BF6C0 en +16. Devuelve a0.
Task hud_file_request_construct_001C6730(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    g.cycles(5);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x001C6744u);
    li(c, v1, dato::tv_archivo_textura_hud);
    g.write32(self + archivo_textura_hud::tabla_virtual, dato::tv_peticion_archivo);
    g.write32(self + 20u, 0u);
    g.write32(self + 24u, 0u);
    g.write32(self + 28u, 0u);
    g.write16(self + 32u, 0u);
    g.write16(self + archivo_textura_hud::media_palabra_secundaria, 0u);
    g.write32(self + archivo_textura_hud::tabla_virtual, dato::tv_archivo_textura_hud);
    g.write32(self + archivo_textura_hud::objeto_hijo, 0u);
    g.cycles(17);
    co_return saved;
}

// hud_elements_check_all_ready_001C6B60: llama al metodo +24 de la tabla (+16) del objeto que esta en +12 de cada uno de los 3 elementos de 384 bytes de
// +76. Devuelve 0 en cuanto uno da 0, y 1 si ninguno lo da.
Task hud_elements_check_all_ready_001C6B60(Guest &g) {
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(8);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t obj = g.read32(g.read32(self + 76u) + i * 384u + 12u);
        const std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 24u);
        g.cycles(7);
        const std::uint64_t dado = co_await g.invoke(metodo, 0x001C6B9Cu, obj);
        g.cycles(2);
        if (dado == 0) {
            g.cycles(8);
            co_return 0u;
        }
        ++i;
        g.cycles(4);
        if (i >= 3) break;
        co_await g.loop(0x001C6B80u);
    }
    g.cycles(7);
    co_return 1u;
}

// hud_elements_call_method_44_001C6BE0: llama al metodo +44 de la tabla (+8) de cada uno de los 3 elementos de 384 bytes de +76.
Task hud_elements_call_method_44_001C6BE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.cycles(8);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t elemento = g.read32(self + 76u) + i * 384u;
        const std::uint32_t metodo = g.read32(g.read32(elemento + 8u) + 44u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C6C18u, elemento);
        ++i;
        g.cycles(4);
        if (i >= 3) break;
        co_await g.loop(0x001C6C00u);
    }
    li(c, v1, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// hud_create_tutorial_message_object_001C7350: si a1 no es -1, crea en +88 un objeto de 104 bytes (construct_0025E240), clear_fields_32_34_and_first_target_0025E010, set_word_at_8_0025D9E0 con [+92] + 12,
// menu_create_typed_node_coroutine_0025DD90 con la entrada a1 + 1 de la lista de [+100], menu_init_node_list_entries_0025DAF0 y task_add_child_00137320 con [objeto]; +0 = 1 (16 bits).
Task hud_create_tutorial_message_object_001C7350(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0), indice = g.arg(1);
    const std::uint32_t self = u32(saved);
    c.r[v1].sd[0] = -1;
    g.cycles(9);
    if (indice == c.r[v1].d[0]) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint64_t creado = co_await g.invoke(fn::operator_new_00100590, 0x001C7384u, 104u);
    g.cycles(2);
    if (creado != 0) {
        g.cycles(3);
        co_await g.invoke(fn::construct_0025E240, 0x001C7398u, creado, 1u);
    }
    g.write32(self + 88u, u32(creado));
    g.cycles(3);
    co_await g.invoke(fn::clear_fields_32_34_and_first_target_0025E010, 0x001C73A4u, g.read32(self + 88u));
    const std::uint32_t en_92 = g.read32(self + 92u);
    std::uint32_t obj = g.read32(self + 88u);
    g.cycles(4);
    co_await g.invoke(fn::set_word_at_8_0025D9E0, 0x001C73B4u, obj, en_92 + 12u);
    const std::uint32_t datos = g.read32(self + 100u);
    obj = g.read32(self + 88u);
    const std::uint32_t tabla = g.read32(datos + 20u);
    const std::uint32_t base = g.read32(datos + 24u);
    const std::uint32_t desplazamiento = g.read32(tabla + ((u32(indice) + 1u) << 2));
    g.cycles(10);
    co_await g.invoke(fn::menu_create_typed_node_coroutine_0025DD90, 0x001C73DCu, obj, base + desplazamiento, datos);
    g.cycles(2);
    co_await g.invoke(fn::menu_init_node_list_entries_0025DAF0, 0x001C73E4u, g.read32(self + 88u));
    obj = g.read32(self + 88u);
    g.cycles(3);
    if (obj != 0) {
        obj = g.read32(obj);
        g.cycles(1);
    }
    g.cycles(2);
    const std::uint64_t dado = co_await g.invoke(fn::task_add_child_00137320, 0x001C73FCu, saved, obj);
    g.cycles(3);
    g.write16(self, 1u);
    co_await g.loop(0x001C7374u);
    li(c, v1, 1u);
    g.cycles(7);
    co_return dado;
}

// hud_set_visible_pip_count_001C8F20: +116 = [a1] & 3 (16 bits) y, si +76 no es 0, para los elementos 2 a 5 (384 bytes cada uno) llama al metodo +28 de la
// tabla (+16) de su objeto de +12 con a1 = 0 en los primeros +116 y 1 en los demas.
Task hud_set_visible_pip_count_001C8F20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint16_t valor = g.read16(u32(g.arg(1)));
    g.write16(self + 116u, u16(valor & 3u));
    const std::uint32_t elementos = g.read32(self + 76u);
    g.cycles(11);
    if (elementos != 0) {
        g.cycles(2);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t obj = g.read32(elementos + (i + 2u) * 384u + 12u);
            const std::uint32_t cuantos = g.read16(self + 116u);
            const std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 28u);
            g.cycles(7);
            co_await g.invoke(metodo, 0x001C8F70u, obj, i < cuantos ? 0u : 1u);
            ++i;
            g.cycles(4);
            if (i >= 4) break;
            co_await g.loop(0x001C8F54u);
        }
    }
    li(c, v1, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// hud_bars_set_fill_values_001CA1F0: +20 = [a1] / 200.0 entre 0.0 y 1.0, +42 = [a2] (16 bits) y hud_bars_draw_two_fill_widths_001CA260.
Task hud_bars_set_fill_values_001CA1F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), tercero = u32(g.arg(2));
    const std::uint32_t razon = fp::ee::div(c.fcr31, g.read32(u32(g.arg(1))), 0x43480000u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(razon) < fp::key(0u));
    g.cycles(12);
    g.write32(self + 20u, razon);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(self + 20u, 0u);
        co_await g.loop(0x001CA23Cu);
    } else {
        c.f[0] = f32(1.0f);
        fpu_compare(c, fp::key(razon) <= fp::key(0x3F800000u));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.write32(self + 20u, f32(1.0f));
            g.cycles(1);
        }
    }
    const std::uint32_t valor = g.read32(tercero);
    g.cycles(3);
    g.write16(self + 42u, u16(valor));
    co_await g.invoke(fn::hud_bars_draw_two_fill_widths_001CA260, 0x001CA248u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// destruct_001CB690: si a0 no es 0, pone sus tablas en +56, +20, +36 y +72, destroy_new_array_00101F90([+76], sprite_destruct_0014C0B0), +76 = 0,
// task_destruct_00136DC0(a0, 0) y, si a1 (16 bits con signo) es mayor que 0, operator_delete_00100400. Devuelve a0.
Task destruct_001CB690(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + tarea_arreglo_hud::tabla_virtual_tercera, 0x004BF710u);
        g.write32(self + tarea_arreglo_hud::tabla_virtual_secundaria, 0x004BF718u);
        g.write32(self + tarea_arreglo_hud::tabla_virtual, dato::tv_tarea_arreglo_hud);
        g.write32(self + tarea_arreglo_hud::tabla_virtual_cuarta, 0x004BF760u);
        const std::uint32_t elementos = g.read32(self + tarea_arreglo_hud::arreglo_sprites);
        g.cycles(16);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x001CB6ECu, elementos, 0x0014C0B0u);
        g.cycles(4);
        g.write32(self + tarea_arreglo_hud::arreglo_sprites, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x001CB6FCu, saved, 0u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001CB714u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// destruct_001CB750: si a0 no es 0, pone sus tablas en +56, +20, +36 y +72, llama al metodo +8 de la tabla (+36) del objeto de +88 si lo
// hay, destroy_new_array_00101F90([+92], clear_and_delete_001C76A0), pone en 0 +88, +92, +96 y +100, task_destruct_00136DC0(a0, 0) y, si a1 (16 bits con signo) es
// mayor que 0, operator_delete_00100400. Devuelve a0.
Task destruct_001CB750(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + tarea_secuencia_voces::tabla_virtual_tercera, 0x004BF770u);
        g.write32(self + tarea_secuencia_voces::tabla_virtual_secundaria, 0x004BF778u);
        g.write32(self + tarea_secuencia_voces::tabla_virtual, dato::tv_tarea_secuencia_voces);
        g.write32(self + tarea_secuencia_voces::tabla_virtual_cuarta, 0x004BF7C0u);
        const std::uint32_t obj = g.read32(self + tarea_secuencia_voces::nodo_mensaje);
        g.cycles(15);
        if (obj != 0) {
            const std::uint32_t metodo = g.read32(g.read32(obj + 36u) + 8u);
            g.cycles(4);
            co_await g.invoke(metodo, 0x001CB7B8u, obj, 1u);
        }
        g.write32(self + tarea_secuencia_voces::nodo_mensaje, 0u);
        const std::uint32_t elementos = g.read32(self + tarea_secuencia_voces::entradas_mensaje);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x001CB7CCu, elementos, 0x001C76A0u);
        g.write32(self + tarea_secuencia_voces::entradas_mensaje, 0u);
        g.write32(self + 100u, 0u);
        g.cycles(6);
        g.write32(self + 96u, 0u);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x001CB7E4u, saved, 0u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001CB7FCu, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// destruct_001CB970: si a0 no es 0, pone la tabla 0x004BF840 en +12, llama a su metodo +20 y, si a1 (16 bits con signo) es mayor que 0, a
// operator_delete_00100400. Devuelve a0.
Task destruct_001CB970(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + 12u, 0x004BF840u);
        const std::uint32_t metodo = g.read32(g.read32(self + 12u) + 20u);
        g.cycles(7);
        co_await g.invoke(metodo, 0x001CB9A8u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001CB9C0u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// destruct_001CBA20: si a0 no es 0, pone la tabla 0x004BF860 en +12, llama a su metodo +20 y, si a1 (16 bits con signo) es mayor que 0, a
// operator_delete_00100400. Devuelve a0.
Task destruct_001CBA20(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + 12u, 0x004BF860u);
        const std::uint32_t metodo = g.read32(g.read32(self + 12u) + 20u);
        g.cycles(7);
        co_await g.invoke(metodo, 0x001CBA58u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001CBA70u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// destruct_001CBAD0: si a0 no es 0, pone la tabla 0x004BF880 en +12, llama a su metodo +20 y, si a1 (16 bits con signo) es mayor que 0, a
// operator_delete_00100400. Devuelve a0.
Task destruct_001CBAD0(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + 12u, 0x004BF880u);
        const std::uint32_t metodo = g.read32(g.read32(self + 12u) + 20u);
        g.cycles(7);
        co_await g.invoke(metodo, 0x001CBB08u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001CBB20u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// destruct_001CBB80: si a0 no es 0, pone la tabla 0x004BF8A0 en +12, llama a su metodo +20 y, si a1 (16 bits con signo) es mayor que 0, a
// operator_delete_00100400. Devuelve a0.
Task destruct_001CBB80(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + 12u, 0x004BF8A0u);
        const std::uint32_t metodo = g.read32(g.read32(self + 12u) + 20u);
        g.cycles(7);
        co_await g.invoke(metodo, 0x001CBBB8u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001CBBD0u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// hud_load_texture_001C62B0: si +8 no es 0, crea en +36 un objeto de 24 bytes (construct_zeroed_loader_with_vtable_002242F0) y carga la textura: si los datos
// empiezan con "TIM" llama a texture_alloc_and_copy_entry_table_00223FD0; si no, a request_bind_header_00153FE0(a0, 0) y a entries_dispatch_002240F0 con los datos de +8, o con la primera entrada de la lista de
// +20 si member8_matches_prefix_40d738_001540A0 y matches_prefix_40d738_001540E0 no dan 0.
Task hud_load_texture_001C62B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0), segundo = g.arg(1);
    const std::uint32_t self = u32(saved), global = c.r[gp].w[0];
    li(c, v1, g.read32(self + 8u));
    g.cycles(9);
    if (c.r[v1].w[0] == 0) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint64_t creado = co_await g.invoke(fn::operator_new_00100590, 0x001C62E4u, 24u);
    g.cycles(2);
    if (creado != 0) {
        g.cycles(2);
        co_await g.invoke(fn::construct_zeroed_loader_with_vtable_002242F0, 0x001C63A0u, creado);
        g.cycles(2);
        g.write32(self + 36u, u32(creado));
        co_await g.loop(0x001C62F0u);
    } else {
        g.write32(self + 36u, 0u);
        g.cycles(1);
    }
    const std::uint32_t datos = g.read32(self + 8u);
    li(c, a1, datos);
    constexpr std::uint8_t marca[] = {84u, 73u, 77u};
    bool es_tim = true;
    g.cycles(1);
    for (std::uint32_t i = 0; i < 3 && es_tim; ++i) {
        g.cycles(4);
        es_tim = g.read8(datos + i) == marca[i];
    }
    if (es_tim) {
        g.cycles(1);
    } else {
        g.cycles(2);
        co_await g.loop(0x001C6328u);
    }
    g.cycles(2);
    if (es_tim) {
        const std::uint32_t textura = g.read32(self + 36u);
        g.cycles(6);
        co_await g.invoke(fn::texture_alloc_and_copy_entry_table_00223FD0, 0x001C63C8u, textura, datos, segundo, global - 32208u, global - 32204u, 0u);
        g.cycles(2);
        co_await g.loop(0x001C62D4u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x001C633Cu, saved, 0u);
    g.cycles(2);
    std::uint64_t dado = co_await g.invoke(fn::member8_matches_prefix_40d738_001540A0, 0x001C6344u, saved);
    g.cycles(2);
    if (dado != 0) {
        const std::uint32_t lista = g.read32(self + 20u);
        const std::uint32_t base = g.read32(self + 24u);
        const std::uint32_t desplazamiento = g.read32(lista);
        g.cycles(5);
        dado = co_await g.invoke(fn::matches_prefix_40d738_001540E0, 0x001C6360u, base + desplazamiento);
        g.cycles(2);
    }
    if (dado == 0) {
        const std::uint32_t textura = g.read32(self + 36u);
        const std::uint32_t entero = g.read32(self + 8u);
        g.cycles(7);
        co_await g.invoke(fn::entries_dispatch_002240F0, 0x001C63ECu, textura, entero, segundo, global - 32216u, global - 32212u, 0u);
    } else {
        const std::uint32_t lista = g.read32(self + 20u);
        const std::uint32_t base = g.read32(self + 24u);
        const std::uint32_t textura = g.read32(self + 36u);
        const std::uint32_t desplazamiento = g.read32(lista);
        g.cycles(10);
        co_await g.invoke(fn::entries_dispatch_002240F0, 0x001C6390u, textura, base + desplazamiento, segundo, global - 32216u, global - 32212u, 0u);
    }
    g.cycles(2);
    co_await g.loop(0x001C62D4u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// hud_message_construct_entry_lists_001C76F0: crea en +92 dos elementos de 12 bytes (constructor hud_message_clear_three_words_001C7880, destructor clear_and_delete_001C76A0) con [a1] y [a3] en +0 y
// t1 en +4; +60 = a1, +96 = a2, +100 = t0; pasa a relocate_entry_table_offsets_to_pointers_0025D510 las entradas de la lista de +96 y de la de +100 desde la 1;
// +104 = -1, +112 = t2 (16 bits) y +84 = [0x003DFEE0], o [0x003DFF04] si la marca de gp - 28964 no es 0.
Task hud_message_construct_entry_lists_001C76F0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), primero = u32(g.arg(1)),
                        datos_1 = u32(g.arg(2)), segundo = u32(g.arg(3)),
                        datos_2 = u32(g.arg(4)), en_4 = u32(g.arg(5)),
                        marca = u32(g.arg(6));
    g.cycles(20);
    std::uint64_t lista = co_await g.invoke(fn::operator_new_array_00100480, 0x001C7740u, 40u);
    g.cycles(2);
    if (lista != 0) {
        g.cycles(8);
        lista = co_await g.invoke(fn::construct_new_array_001022A0, 0x001C780Cu, lista, 0x001C7880u, 0x001C76A0u, 12u, 2u);
        g.cycles(2);
        co_await g.loop(0x001C7748u);
    }
    g.write32(self + 92u, u32(lista));
    std::uint32_t valor = g.read32(primero);
    g.write32(g.read32(self + 92u), valor);
    g.write32(g.read32(self + 92u) + 4u, en_4);
    valor = g.read32(segundo);
    g.write32(g.read32(self + 92u) + 12u, valor);
    g.write32(g.read32(self + 92u) + 16u, en_4);
    g.write32(self + 60u, primero);
    g.write32(self + 96u, datos_1);
    g.write32(self + 100u, datos_2);
    g.cycles(16);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t campo = self + 96u + i * 4u;
        std::uint32_t datos = g.read32(campo);
        std::uint32_t cuantos = g.read16(datos + 32u);
        g.cycles(5);
        if (cuantos >= 2) {
            g.cycles(1);
            for (std::uint32_t j = 1;;) {
                const std::uint32_t tabla = g.read32(datos + 20u);
                const std::uint32_t base = g.read32(datos + 24u);
                const std::uint32_t desplazamiento = g.read32(tabla + j * 4u);
                g.cycles(6);
                co_await g.invoke(fn::relocate_entry_table_offsets_to_pointers_0025D510, 0x001C7830u, base + desplazamiento);
                datos = g.read32(campo);
                ++j;
                cuantos = g.read16(datos + 32u);
                g.cycles(6);
                if (j >= cuantos) break;
                co_await g.loop(0x001C7818u);
            }
            g.cycles(2);
            co_await g.loop(0x001C77A0u);
        } else {
            g.cycles(1);
        }
        ++i;
        g.cycles(4);
        if (i >= 2) break;
        co_await g.loop(0x001C7788u);
    }
    g.write32(self + 104u, 0xFFFFFFFFu);
    g.write16(self + 112u, u16(marca));
    const std::uint16_t otra = g.read16(c.r[gp].w[0] - gp_::idioma_voces);
    g.cycles(6);
    if (otra == 0) {
        li(c, v1, g.read32(0x003DFEE0u));
        g.cycles(4);
    } else {
        li(c, v1, g.read32(0x003DFF04u));
        g.cycles(3);
    }
    g.write32(self + 84u, c.r[v1].w[0]);
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// hud_set_two_digit_counter_value_001C8DB0: +118 = [a1] (16 bits, hasta 99) y, si +76 no es 0, llama al metodo +28 del objeto de +12 de los elementos 6, 7 y 8 (384
// bytes cada uno) con a1 = 1 si +118 es 0 y 0 si no; en los dos ultimos pone +172 = 16.0 + 10 * cifra (decenas y unidades) y
// +180 = +172 + +164, y llama a su metodo +36.
Task hud_set_two_digit_counter_value_001C8DB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    g.write16(self + 118u, g.read16(u32(g.arg(1))));
    const std::uint16_t valor = g.read16(self + 118u);
    g.cycles(11);
    if (valor >= 100) {
        g.cycles(3);
        g.write16(self + 118u, 99u);
        co_await g.loop(0x001C8DDCu);
    }
    const std::uint32_t elementos = g.read32(self + 76u);
    g.cycles(3);
    if (elementos != 0) {
        std::uint32_t obj = g.read32(elementos + 2316u);
        std::uint32_t cuantos = g.read16(self + 118u);
        std::uint32_t metodo = g.read32(g.read32(obj + 16u) + 28u);
        g.cycles(8);
        co_await g.invoke(metodo, 0x001C8E08u, obj, cuantos == 0 ? 1u : 0u);
        g.cycles(2);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t elemento = elementos + 2688u + i * 384u;
            obj = g.read32(elemento + 12u);
            cuantos = g.read16(self + 118u);
            metodo = g.read32(g.read32(obj + 16u) + 28u);
            g.cycles(7);
            co_await g.invoke(metodo, 0x001C8E2Cu, obj, cuantos == 0 ? 1u : 0u);
            g.cycles(2);
            cuantos = g.read16(self + 118u);
            std::uint32_t cifra;
            if (i == 0) {
                mmi::mult(c, 0, 0x66666667u, cuantos);
                cifra = cuantos / 10u;
                g.cycles(20);
            } else {
                mmi::div(c, 0, cuantos, 10u);
                cifra = cuantos % 10u;
                g.cycles(14);
            }
            c.f[0] = fp::ee::add(c.fcr31, 0x41800000u, fp::cvt_s_w(cifra * 10u));
            g.write32(elemento + 172u, c.f[0]);
            const std::uint32_t izquierda = g.read32(elemento + 172u);
            c.f[0] = g.read32(elemento + 164u);
            c.f[0] = fp::ee::add(c.fcr31, izquierda, c.f[0]);
            g.write32(elemento + 180u, c.f[0]);
            metodo = g.read32(g.read32(elemento + 8u) + 36u);
            g.cycles(8);
            co_await g.invoke(metodo, 0x001C8EE0u, elemento);
            ++i;
            g.cycles(4);
            if (i >= 2) break;
            co_await g.loop(0x001C8E10u);
        }
    }
    li(c, v1, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// hud_construct_single_sprite_element_001CB0D0: [a0] = a1, crea en +16 un elemento de 448 bytes (sprite_textured_construct_default_uv_0014B7E0), llama a su metodo +20, lo lleva a la posicion de
// 0x004680D0 (0x004680E0 si +8 no es 1), le da el tamano de la textura [gp - 32200] de [a1 + 12] y la textura, member_48_mode_0_2_0014C710 y su
// metodo +36; +28 = 1.0 y +32 = 0 (16 bits).
Task hud_construct_single_sprite_element_001CB0D0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), origen = u32(g.arg(1));
    g.write32(self, origen);
    const std::uint32_t indice = g.read32(c.r[gp].w[0] - 32200u);
    const std::uint32_t textura = g.read32(origen + 12u) + (indice << 6);
    g.cycles(13);
    const std::uint64_t creado = co_await g.invoke(fn::operator_new_00100590, 0x001CB104u, 448u);
    const std::uint32_t elemento = u32(creado);
    g.cycles(2);
    if (creado != 0) {
        g.cycles(3);
        co_await g.invoke(fn::sprite_textured_construct_default_uv_0014B7E0, 0x001CB118u, creado, 1u);
    }
    g.write32(self + 16u, elemento);
    std::uint32_t metodo = g.read32(g.read32(elemento + 8u) + 20u);
    g.cycles(5);
    co_await g.invoke(metodo, 0x001CB12Cu, creado);
    const std::uint32_t lado = g.read32(self + 8u);
    g.cycles(9);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x001CB150u, creado, lado == 1 ? dato::posiciones_elemento_hud_por_lado : 0x004680E0u);
    g.write32(elemento + 164u, fp::cvt_s_w(g.read16(textura + 52u)));
    g.write32(elemento + 168u, fp::cvt_s_w(g.read16(textura + 54u)));
    g.write32(elemento + 180u, fp::cvt_s_w(g.read16(textura + 52u)));
    g.write32(elemento + 184u, fp::cvt_s_w(g.read16(textura + 54u)));
    g.cycles(31);
    g.write32(elemento + 160u, textura);
    co_await g.invoke(fn::member_48_mode_0_2_0014C710, 0x001CB23Cu, creado);
    metodo = g.read32(g.read32(elemento + 8u) + 36u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x001CB24Cu, creado);
    li(c, v1, f32(1.0f));
    g.write32(self + 28u, f32(1.0f));
    g.write16(self + 32u, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// sprite_set_quad_texture_with_flip_001CB420: pone en el elemento a0 la textura a1: los cuatro vertices de +160 con su ancho y alto, las coordenadas de +188 (en
// espejo horizontal si a2 no es 0, desde ancho - 1.0, y en espejo vertical si a3 no es 0), +184 = a1 y llama a su metodo +36.
Task sprite_set_quad_texture_with_flip_001CB420(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t elemento = u32(g.arg(0)), textura = u32(g.arg(1));
    const bool espejo_x = g.arg(2) != 0, espejo_y = g.arg(3) != 0;
    const std::uint32_t ancho = fp::cvt_s_w(g.read16(textura + 52u));
    const std::uint32_t alto = fp::cvt_s_w(g.read16(textura + 54u));
    g.cycles(32);
    const std::uint32_t esquinas[] = {0u, 0u, ancho, 0u, 0u, alto, ancho, alto};
    for (std::uint32_t i = 0; i < 8; ++i) g.write32(g.read32(elemento + 160u) + i * 4u, esquinas[i]);
    std::uint32_t izquierda = 0u, derecha = ancho;
    if (espejo_x) {
        izquierda = fp::ee::sub(c.fcr31, ancho, 0x3F800000u);
        derecha = 0u;
        g.cycles(13);
    } else {
        g.cycles(8);
    }
    const std::uint32_t horizontales[] = {izquierda, derecha, izquierda, derecha};
    for (std::uint32_t i = 0; i < 4; ++i) g.write32(g.read32(elemento + 188u) + i * 8u, horizontales[i]);
    g.cycles(2);
    const std::uint32_t arriba = espejo_y ? alto : 0u, abajo = espejo_y ? 0u : alto;
    const std::uint32_t verticales[] = {arriba, arriba, abajo, abajo};
    for (std::uint32_t i = 0; i < 4; ++i) g.write32(g.read32(elemento + 188u) + 4u + i * 8u, verticales[i]);
    g.cycles(espejo_y ? 9 : 8);
    g.write32(elemento + 184u, textura);
    const std::uint32_t metodo = g.read32(g.read32(elemento + 8u) + 36u);
    g.cycles(5);
    co_await g.invoke(metodo, 0x001CB58Cu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// destruct_001CB840: si a0 no es 0, pone sus tablas en +56, +20, +36 y +72, destroy_new_array_00101F90 con +80 (destruct_0014A220) y +76 (sprite_destruct_0014C0B0),
// llama al metodo +12 de la tabla (+12) de los objetos de +92, +84, +88 y +96 que haya, los pone en 0, task_destruct_00136DC0(a0, 0) y, si
// a1 (16 bits con signo) es mayor que 0, operator_delete_00100400. Devuelve a0.
Task destruct_001CB840(Guest &g) {
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const bool borra = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (saved != 0) {
        g.write32(self + barra_vida_hud_2::tabla_virtual_tercera, 0x004BF7D0u);
        g.write32(self + barra_vida_hud_2::tabla_virtual_secundaria, 0x004BF7D8u);
        g.write32(self + barra_vida_hud_2::tabla_virtual, dato::tv_barra_vida_hud_2);
        g.write32(self + barra_vida_hud_2::tabla_virtual_cuarta, 0x004BF820u);
        std::uint32_t obj = g.read32(self + barra_vida_hud_2::arreglo_tramos_vida);
        g.cycles(16);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x001CB89Cu, obj, 0x0014A220u);
        g.write32(self + barra_vida_hud_2::arreglo_tramos_vida, 0u);
        obj = g.read32(self + barra_vida_hud_2::arreglo_partes_a);
        g.cycles(5);
        co_await g.invoke(fn::destroy_new_array_00101F90, 0x001CB8B0u, obj, 0x0014C0B0u);
        g.write32(self + barra_vida_hud_2::arreglo_partes_a, 0u);
        constexpr std::uint32_t campos[] = {92u, 84u, 88u, 96u}, vueltas[] = {0x001CB8D0u, 0x001CB8F0u, 0x001CB910u, 0x001CB930u};
        for (std::uint32_t i = 0; i < 4; ++i) {
            obj = g.read32(self + campos[i]);
            g.cycles(4);
            if (obj != 0) {
                const std::uint32_t metodo = g.read32(g.read32(obj + 12u) + 12u);
                g.cycles(4);
                co_await g.invoke(metodo, vueltas[i], obj, 1u);
            }
            g.write32(self + campos[i], 0u);
        }
        g.cycles(4);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x001CB940u, saved, 0u);
        g.cycles(4);
        if (borra) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x001CB958u, saved);
        }
    }
    g.cycles(6);
    co_return saved;
}

// hud_metodo: devuelve el puntero de funcion que hay en desp dentro de la tabla a la que apunta obj + tabla.
inline std::uint32_t hud_metodo(Guest &g, std::uint32_t obj, std::uint32_t tabla, std::uint32_t desp) { return g.read32(g.read32(obj + tabla) + desp); }

// hud_apaga_bits: apaga en el numero de 16 bits de dir los bits del numero de 16 bits de mascara.
inline void hud_apaga_bits(Guest &g, std::uint32_t mascara, std::uint32_t dir) {
    const std::uint16_t bits = g.read16(mascara);
    const std::uint16_t valor = g.read16(dir);
    g.write16(dir, u16(valor & ~bits));
}

// sprite_set_texture_with_flip_flags_001CB270: pone en el elemento a0 la textura a1 (+160): +168 y +164 = su alto y su ancho; +172 y +180 = 0 y ancho, o ancho - 1.0 y 0
// si a2 no es 0; +176 y +184 = 0 y alto, o alto y 0 si a3 no es 0. Despues llama a su metodo +36.
Task sprite_set_texture_with_flip_flags_001CB270(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t elemento = u32(g.arg(0)), textura = u32(g.arg(1));
    const bool espejo_x = g.arg(2) != 0, espejo_y = g.arg(3) != 0;
    g.write32(elemento + 168u, fp::cvt_s_w(g.read16(textura + 54u)));
    g.write32(elemento + 164u, fp::cvt_s_w(g.read16(textura + 52u)));
    g.cycles(17);
    if (espejo_x) {
        g.write32(elemento + 180u, 0u);
        const std::uint32_t ancho = fp::cvt_s_w(g.read16(textura + 52u));
        g.write32(elemento + 172u, fp::ee::sub(c.fcr31, ancho, f32(1.0f)));
        g.cycles(13);
    } else {
        g.write32(elemento + 172u, 0u);
        g.write32(elemento + 180u, fp::cvt_s_w(g.read16(textura + 52u)));
        g.cycles(8);
    }
    g.cycles(2);
    if (espejo_y) {
        g.write32(elemento + 176u, fp::cvt_s_w(g.read16(textura + 54u)));
        g.write32(elemento + 184u, 0u);
        g.cycles(9);
    } else {
        g.write32(elemento + 176u, 0u);
        g.write32(elemento + 184u, fp::cvt_s_w(g.read16(textura + 54u)));
        g.cycles(8);
    }
    g.write32(elemento + 160u, textura);
    const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
    g.cycles(5);
    co_await g.invoke(metodo, 0x001CB410u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// hud_set_portrait_texture_by_index_001C8170: +64 = a1 (16 bits). Con 255 llama al metodo +96 de la tabla de +56 con gp - 32092 y gp - 32088 y al metodo +28 del objeto de
// +12 del segundo elemento de +76 con a1 = 1. Si no, le pone a ese elemento con sprite_set_texture_with_flip_flags_001CB270 una textura de la lista de +60: la numero
// map_variant_character_id_to_base_001D8740(a1) si a1 es menor que 29, o a1 - 5 (como mucho la ultima); +32 = 24.0 si +68 es 1 o 488.0 - ancho si no, +36 = 48.0.
// MOD-HOOK: retrato del HUD: a1 = personaje (255 = ninguno) elige la textura; posicion x = 24.0 (lado 1) o 488.0 - ancho, y = 48.0.
// MOD-HOOK: el 4099.0 es la profundidad del sprite.
Task hud_set_portrait_texture_by_index_001C8170(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const std::uint32_t primero = g.read32(self + 76u), elemento = primero + 384u;
    g.write16(self + 64u, u16(g.arg(1)));
    const std::uint32_t numero = g.read16(self + 64u);
    std::uint32_t textura = 0;
    g.cycles(13);
    if (numero == 255u) {
        const std::uint32_t metodo = hud_metodo(g, self, 56u, 96u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001C82ECu, saved, c.r[gp].w[0] - 32092u, c.r[gp].w[0] - 32088u);
        const std::uint32_t obj = g.read32(elemento + 12u);
        const std::uint32_t otro = hud_metodo(g, obj, 16u, 28u);
        g.cycles(5);
        co_await g.invoke(otro, 0x001C8300u, obj, 1u);
        g.cycles(2);
        co_await g.loop(0x001C820Cu);
    } else {
        g.cycles(3);
        std::uint32_t indice;
        if (numero < 29u) {
            g.cycles(2);
            co_await g.loop(0x001C81C8u);
            g.cycles(5);
            li(c, a2, primero);
            indice = u16(co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x001C81DCu, numero, numero));
            g.cycles(2);
        } else {
            g.cycles(numero < 38u ? 9 : 8);
            indice = numero - 5u;
        }
        const std::uint32_t lista = g.read32(self + 60u);
        const std::uint32_t cuantas = g.read16(lista + 16u);
        g.cycles(5);
        if (i32(indice) >= i32(cuantas)) {
            indice = cuantas - 1u;
            g.cycles(1);
        }
        li(c, v1, g.read32(lista + 12u));
        textura = c.r[v1].w[0] + (indice << 6);
        g.cycles(3);
    }
    g.cycles(2);
    if (textura != 0) {
        g.cycles(5);
        co_await g.invoke(fn::sprite_set_texture_with_flip_flags_001CB270, 0x001C8228u, elemento, textura, 0u, 0u);
        const std::uint32_t lado = g.read32(self + 68u);
        g.cycles(4);
        if (lado == 1u) {
            g.write32(elemento + 32u, f32(24.0f));
            g.cycles(3);
        } else {
            const std::uint32_t ancho = fp::cvt_s_w(g.read16(g.read32(elemento + 160u) + 52u));
            g.write32(elemento + 32u, fp::ee::sub(c.fcr31, 0x43F40000u, ancho));
            g.cycles(12);
        }
        g.write32(elemento + 36u, f32(48.0f));
        c.f[12] = f32(4099.0f);
        g.cycles(7);
        co_await g.invoke(fn::sprite_set_depth_0014C5F0, 0x001C82ACu, elemento);
        const std::uint32_t obj = g.read32(elemento + 12u);
        std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001C82C0u, obj, 0u);
        metodo = hud_metodo(g, elemento, 8u, 36u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001C82D0u, elemento);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// hud_number_show_two_digits_001C96B0: muestra el numero [a1] con los tres elementos de 384 bytes de +16. Con 0 llama en los tres al metodo +28 del objeto de +12
// con a1 = 1. Si no, +20 = [a1] (hasta 99) y los dos primeros son las decenas y las unidades: +32 = x (0 o 376.0 segun +8 sea 1 o no; 12.0
// mas si hay una sola cifra y 24.0 mas para la segunda), +172 = 32 * cifra, +180 = +172 + +164; la decena en 0 no se muestra.
Task hud_number_show_two_digits_001C96B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t numero = g.read32(u32(g.arg(1)));
    g.cycles(13);
    if (numero == 0) {
        g.cycles(2);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t obj = g.read32(g.read32(self + 16u) + i * 384u + 12u);
            const std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
            g.cycles(7);
            co_await g.invoke(metodo, 0x001C984Cu, obj, 1u);
            ++i;
            g.cycles(4);
            if (i >= 3) break;
            co_await g.loop(0x001C9830u);
        }
        li(c, v1, 0u);
        g.cycles(2);
        co_await g.loop(0x001C9820u);
        g.cycles(12);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t lado = g.read32(self + 8u);
    std::uint32_t x = lado == 1u ? 0u : 0x43BC0000u, suma = 0u;
    g.write32(self + 20u, numero);
    const std::int32_t puesto = i32(g.read32(self + 20u));
    g.cycles(12);
    if (puesto >= 100) {
        g.cycles(3);
        g.write32(self + 20u, 99u);
        co_await g.loop(0x001C971Cu);
    }
    std::uint32_t elemento = g.read32(self + 16u), resto = g.read32(self + 20u), divisor = 10u;
    bool hay_cifra = false;
    g.cycles(5);
    for (std::uint32_t i = 0;;) {
        g.cycles(3);
        bool oculta = false;
        if (i32(resto) < i32(divisor)) {
            g.cycles(2);
            oculta = !hay_cifra;
        }
        if (oculta) {
            const std::uint32_t obj = g.read32(elemento + 12u);
            const std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
            g.cycles(5);
            co_await g.invoke(metodo, 0x001C9758u, obj, 1u);
            g.cycles(2);
        } else {
            g.cycles(2);
            if (!hay_cifra) {
                g.cycles(7);
                if (i == 1) {
                    x = fp::ee::add(c.fcr31, x, 0x41400000u);
                } else {
                    hay_cifra = true;
                    suma = 0x41C00000u;
                }
            }
            mmi::div(c, 0, resto, divisor);
            g.write32(elemento + 32u, x);
            const std::uint32_t cifra = c.lo.w[0];
            const std::uint32_t izquierda = fp::cvt_s_w(cifra << 5);
            g.write32(elemento + 172u, izquierda);
            const std::uint32_t ancho = g.read32(elemento + 164u);
            g.write32(elemento + 180u, fp::ee::add(c.fcr31, izquierda, ancho));
            const std::uint32_t obj = g.read32(elemento + 12u);
            std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
            g.cycles(17);
            co_await g.invoke(metodo, 0x001C97DCu, obj, 0u);
            metodo = hud_metodo(g, elemento, 8u, 36u);
            g.cycles(4);
            co_await g.invoke(metodo, 0x001C97ECu, elemento);
            mmi::mult(c, 0, cifra, divisor);
            x = fp::ee::add(c.fcr31, x, suma);
            resto -= c.lo.w[0];
            g.cycles(3);
        }
        ++i;
        divisor = 1u;
        elemento += 384u;
        g.cycles(5);
        if (i >= 2) break;
        co_await g.loop(0x001C9730u);
    }
    const std::uint32_t obj = g.read32(elemento + 12u);
    const std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
    g.cycles(5);
    co_await g.invoke(metodo, 0x001C9820u, obj, 0u);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// hud_elements_hide_all_001C8950: apaga en +66 los bits de gp - 32096 y llama al metodo +44 de los elementos de +92, +84 (10), +88, +96 (3), +76 (9) y +80 (4,
// de 224 bytes); tambien apaga en el +6 de +92, +88 y +96 los bits de gp - 32192, gp - 32152 y gp - 32128. Sin +84 se saltea +84, +88 y +96.
Task hud_elements_hide_all_001C8950(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), global = c.r[gp].w[0];
    hud_apaga_bits(g, global - 32096u, self + 66u);
    std::uint32_t parte = g.read32(self + 92u);
    g.cycles(15);
    if (parte != 0) {
        const std::uint32_t elemento = g.read32(parte + 16u);
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 44u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001C89A0u, elemento);
        hud_apaga_bits(g, global - 32192u, parte + 6u);
        g.write16(parte + 32u, 0u);
        g.cycles(7);
    }
    parte = g.read32(self + 84u);
    g.cycles(3);
    if (parte != 0) {
        g.cycles(2);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t elemento = g.read32(parte + 16u) + i * 384u;
            const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 44u);
            g.cycles(6);
            co_await g.invoke(metodo, 0x001C89E8u, elemento);
            ++i;
            g.cycles(4);
            if (i >= 10) break;
            co_await g.loop(0x001C89D0u);
        }
        parte = g.read32(self + 88u);
        g.write32(parte + 24u, 0u);
        g.write32(parte + 20u, 0u);
        std::uint32_t obj = g.read32(g.read32(parte + 16u) + 12u);
        std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(9);
        co_await g.invoke(metodo, 0x001C8A1Cu, obj, 1u);
        const std::uint32_t unico = g.read32(parte + 16u);
        metodo = hud_metodo(g, unico, 8u, 44u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001C8A30u, unico);
        obj = g.read32(g.read32(parte + 16u) + 12u);
        metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C8A48u, obj, 1u);
        hud_apaga_bits(g, global - 32152u, parte + 6u);
        parte = g.read32(self + 96u);
        hud_apaga_bits(g, global - 32128u, parte + 6u);
        g.cycles(15);
        for (std::uint32_t i = 0;;) {
            const std::uint32_t elemento = g.read32(parte + 16u) + i * 384u;
            metodo = hud_metodo(g, elemento, 8u, 44u);
            g.cycles(6);
            co_await g.invoke(metodo, 0x001C8A9Cu, elemento);
            ++i;
            g.cycles(4);
            if (i >= 3) break;
            co_await g.loop(0x001C8A84u);
        }
        g.cycles(1);
    }
    g.cycles(2);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t elemento = g.read32(self + 76u) + i * 384u;
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 44u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C8AD0u, elemento);
        ++i;
        g.cycles(4);
        if (i >= 9) break;
        co_await g.loop(0x001C8AB8u);
    }
    g.cycles(2);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t elemento = g.read32(self + 80u) + i * 224u;
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 44u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C8B00u, elemento);
        ++i;
        g.cycles(4);
        if (i >= 4) break;
        co_await g.loop(0x001C8AE8u);
    }
    li(c, v1, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// hud_animate_gauge_growth_and_scale_001C9AC0: si +6 tiene el bit 1 y no el 2, acerca +24 a +20 (en (+20 - +24) / 10.0 por [0x00511710]; si eso no es mayor que 0,
// +24 = +20). Con +24 / 120.0 mayor que 0, el elemento de +16 toma ancho y alto de su textura / 2.0 por (1.0 + +24 / 120.0, hasta 2.0),
// su +416 crece y llama al metodo +28 del objeto de +12 con a1 = 0 y a su metodo +36; si no, solo al metodo +28 con a1 = 1.
Task hud_animate_gauge_growth_and_scale_001C9AC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    constexpr std::uint32_t paso = dato::paso_tiempo_combate;
    const std::uint16_t banderas = g.read16(self + 6u);
    g.cycles(12);
    if ((banderas & 2u) != 0) g.cycles((banderas & 4u) == 0 ? 6 : 5);
    g.cycles(2);
    if ((banderas & 6u) != 2u) {
        li(c, v1, 0u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    const std::uint32_t textura = g.read32(g.read32(self + 16u) + 160u);
    const std::uint32_t ancho = fp::cvt_s_w(g.read16(textura + 52u));
    const std::uint32_t alto = fp::cvt_s_w(g.read16(textura + 54u));
    const std::uint32_t medio_ancho = fp::ee::div(c.fcr31, ancho, 0x40000000u);
    const std::uint32_t meta = g.read32(self + 20u);
    const std::uint32_t medio_alto = fp::ee::div(c.fcr31, alto, 0x40000000u);
    const std::uint32_t falta = fp::ee::sub(c.fcr31, meta, g.read32(self + 24u));
    const std::uint32_t velocidad = fp::ee::div(c.fcr31, falta, 0x41200000u);
    fpu_compare(c, fp::key(velocidad) <= fp::key(0u));
    g.cycles(35);
    if ((c.fcr31 & kFpuCondition) != 0) {
        g.cycles(2);
        g.write32(self + 24u, meta);
        co_await g.loop(0x001C9BECu);
    } else {
        const std::uint32_t previo = g.read32(self + 24u);
        const std::uint32_t avance = g.read32(paso);
        c.facc = fp::ee::add(c.fcr31, 0u, previo);
        g.write32(self + 24u, fp::ee::madd(c.fcr31, c.facc, velocidad, avance));
        g.cycles(6);
    }
    const std::uint32_t valor = g.read32(self + 24u);
    const std::uint32_t avance = g.read32(paso);
    const std::uint32_t razon = fp::ee::div(c.fcr31, valor, 0x42F00000u);
    const std::uint32_t giro = fp::ee::mul(c.fcr31, 0x3B8EFA35u, avance);
    fpu_compare(c, fp::key(razon) <= fp::key(0u));
    g.cycles(16);
    if ((c.fcr31 & kFpuCondition) != 0) {
        const std::uint32_t obj = g.read32(g.read32(self + 16u) + 12u);
        const std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C9CD0u, obj, 1u);
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    std::uint32_t escala = fp::ee::add(c.fcr31, razon, 0x3F800000u);
    fpu_compare(c, fp::key(escala) <= fp::key(0x40000000u));
    g.cycles(9);
    if ((c.fcr31 & kFpuCondition) == 0) {
        escala = 0x40000000u;
        g.cycles(1);
    }
    const std::uint32_t obj = g.read32(g.read32(self + 16u) + 12u);
    std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
    g.cycles(6);
    co_await g.invoke(metodo, 0x001C9C6Cu, obj, 0u);
    std::uint32_t elemento = g.read32(self + 16u);
    const std::uint32_t nuevo_ancho = fp::ee::mul(c.fcr31, medio_ancho, escala);
    const std::uint32_t nuevo_alto = fp::ee::mul(c.fcr31, medio_alto, escala);
    g.write32(elemento + 164u, nuevo_ancho);
    elemento = g.read32(self + 16u);
    g.write32(elemento + 168u, nuevo_alto);
    elemento = g.read32(self + 16u);
    g.write32(elemento + 416u, fp::ee::add(c.fcr31, giro, g.read32(elemento + 416u)));
    elemento = g.read32(self + 16u);
    metodo = hud_metodo(g, elemento, 8u, 36u);
    g.cycles(15);
    co_await g.invoke(metodo, 0x001C9CA8u, elemento);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// hud_elements_set_value_redraw_all_001C7C60: pasa f12 a set_float_at_12_0015F010 para todos los elementos y llama a su metodo +36: los 9 de +76, los 4 de +80 (224 bytes, con +168
// entradas de 16 bytes en +164) y, si +84 no es 0, los 10 de +84 (+32 = f12; desde el tercero por +28), el de +88, los 3 de +96 y el de
// +92 (+28 = f12).
Task hud_elements_set_value_redraw_all_001C7C60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), valor = c.f[12];
    std::uint32_t elemento = g.read32(self + 76u), grupo = g.read32(self + 80u);
    g.cycles(12);
    for (std::uint32_t i = 0;;) {
        g.cycles(3);
        c.f[12] = valor;
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C7C9Cu, elemento + 192u);
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001C7CACu, elemento);
        ++i;
        elemento += 384u;
        g.cycles(4);
        if (i >= 9) break;
        co_await g.loop(0x001C7C90u);
    }
    g.cycles(1);
    for (std::uint32_t i = 0;;) {
        const std::uint16_t entradas = g.read16(grupo + 168u);
        g.cycles(4);
        if (entradas != 0) {
            for (std::uint32_t j = 0;;) {
                const std::uint32_t lista = g.read32(grupo + 164u);
                c.f[12] = valor;
                g.cycles(6);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C7CE8u, lista + ((j & 0xFFFFu) << 4));
                const std::uint32_t cuantas = g.read16(grupo + 168u);
                ++j;
                g.cycles(5);
                if (j >= cuantas) break;
                co_await g.loop(0x001C7CD0u);
            }
            g.cycles(1);
        }
        const std::uint32_t metodo = hud_metodo(g, grupo, 8u, 36u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001C7D10u, grupo);
        ++i;
        grupo += 224u;
        g.cycles(4);
        if (i >= 4) break;
        co_await g.loop(0x001C7CC0u);
    }
    li(c, v1, 0u);
    std::uint32_t parte = g.read32(self + 84u);
    g.cycles(3);
    if (parte != 0) {
        g.write32(parte + 32u, valor);
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            g.cycles(3);
            const std::uint32_t lista = g.read32(parte + 16u);
            const std::uint32_t propio = g.read32(parte + 32u);
            if (i < 2) {
                c.f[12] = propio;
                g.cycles(5);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C7D58u, lista + i * 384u + 192u);
                g.cycles(2);
            } else {
                c.f[12] = fp::ee::mul(c.fcr31, propio, g.read32(parte + 28u));
                g.cycles(7);
                co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C7D7Cu, lista + i * 384u + 192u);
                g.cycles(1);
            }
            elemento = g.read32(parte + 16u) + i * 384u;
            const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
            g.cycles(6);
            co_await g.invoke(metodo, 0x001C7D98u, elemento);
            ++i;
            g.cycles(4);
            if (i >= 10) break;
            co_await g.loop(0x001C7D38u);
        }
        parte = g.read32(self + 88u);
        c.f[12] = valor;
        elemento = g.read32(parte + 16u);
        g.cycles(5);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C7DBCu, elemento + 192u);
        elemento = g.read32(parte + 16u);
        std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001C7DD0u, elemento);
        parte = g.read32(self + 96u);
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            elemento = g.read32(parte + 16u) + i * 384u;
            c.f[12] = valor;
            g.cycles(5);
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C7DF0u, elemento + 192u);
            elemento = g.read32(parte + 16u) + i * 384u;
            metodo = hud_metodo(g, elemento, 8u, 36u);
            g.cycles(6);
            co_await g.invoke(metodo, 0x001C7E08u, elemento);
            ++i;
            g.cycles(4);
            if (i >= 3) break;
            co_await g.loop(0x001C7DDCu);
        }
        parte = g.read32(self + 92u);
        g.write32(parte + 28u, valor);
        elemento = g.read32(parte + 16u);
        c.f[12] = g.read32(parte + 28u);
        g.cycles(6);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C7E30u, elemento + 192u);
        elemento = g.read32(parte + 16u);
        metodo = hud_metodo(g, elemento, 8u, 36u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001C7E44u, elemento);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// hud_all_elements_check_ready_001C8770: devuelve 1 si el metodo +24 de los objetos de +12 de todos los elementos no da 0: los 9 de +76 y los 4 de +80 (224 bytes);
// si +84 no es 0, antes mira el de +92, el de +88, los 10 de +84 y los 3 de +96. Con el primero que da 0 devuelve 0.
Task hud_all_elements_check_ready_001C8770(Guest &g) {
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t con_mas = g.read32(self + 84u);
    g.cycles(9);
    if (con_mas != 0) {
        std::uint32_t obj = g.read32(g.read32(g.read32(self + 92u) + 16u) + 12u);
        std::uint32_t metodo = hud_metodo(g, obj, 16u, 24u);
        g.cycles(7);
        std::uint64_t dado = co_await g.invoke(metodo, 0x001C8840u, obj);
        g.cycles(2);
        if (dado == 0) {
            g.cycles(9);
            co_return 0u;
        }
        obj = g.read32(g.read32(g.read32(self + 88u) + 16u) + 12u);
        metodo = hud_metodo(g, obj, 16u, 24u);
        g.cycles(7);
        dado = co_await g.invoke(metodo, 0x001C886Cu, obj);
        g.cycles(2);
        if (dado == 0) {
            g.cycles(9);
            co_return 0u;
        }
        std::uint32_t parte = g.read32(self + 84u);
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            obj = g.read32(g.read32(parte + 16u) + i * 384u + 12u);
            metodo = hud_metodo(g, obj, 16u, 24u);
            g.cycles(7);
            dado = co_await g.invoke(metodo, 0x001C88A4u, obj);
            g.cycles(2);
            if (dado == 0) {
                g.cycles(13);
                co_return 0u;
            }
            ++i;
            g.cycles(4);
            if (i >= 10) break;
            co_await g.loop(0x001C8888u);
        }
        g.cycles(3);
        parte = g.read32(self + 96u);
        g.cycles(3);
        for (std::uint32_t i = 0;;) {
            obj = g.read32(g.read32(parte + 16u) + i * 384u + 12u);
            metodo = hud_metodo(g, obj, 16u, 24u);
            g.cycles(7);
            dado = co_await g.invoke(metodo, 0x001C8900u, obj);
            g.cycles(2);
            if (dado == 0) {
                g.cycles(12);
                co_return 0u;
            }
            ++i;
            g.cycles(4);
            if (i >= 3) break;
            co_await g.loop(0x001C88E4u);
        }
        g.cycles(3);
        co_await g.loop(0x001C8794u);
    }
    g.cycles(2);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t obj = g.read32(g.read32(self + 76u) + i * 384u + 12u);
        const std::uint32_t metodo = hud_metodo(g, obj, 16u, 24u);
        g.cycles(7);
        const std::uint64_t dado = co_await g.invoke(metodo, 0x001C87B8u, obj);
        g.cycles(2);
        if (dado == 0) {
            g.cycles(9);
            co_return 0u;
        }
        ++i;
        g.cycles(4);
        if (i >= 9) break;
        co_await g.loop(0x001C879Cu);
    }
    g.cycles(2);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t obj = g.read32(g.read32(self + 80u) + i * 224u + 12u);
        const std::uint32_t metodo = hud_metodo(g, obj, 16u, 24u);
        g.cycles(7);
        const std::uint64_t dado = co_await g.invoke(metodo, 0x001C87FCu, obj);
        g.cycles(2);
        if (dado == 0) {
            g.cycles(9);
            co_return 0u;
        }
        ++i;
        g.cycles(4);
        if (i >= 4) break;
        co_await g.loop(0x001C87E0u);
    }
    g.cycles(9);
    co_return 1u;
}

// hud_prende_bits: prende en el numero de 16 bits de dir los bits del numero de 16 bits de mascara y devuelve el resultado.
inline std::uint16_t hud_prende_bits(Guest &g, std::uint32_t mascara, std::uint32_t dir) {
    const std::uint16_t bits = g.read16(mascara);
    const std::uint16_t valor = u16(g.read16(dir) | bits);
    g.write16(dir, valor);
    return valor;
}

// hud_life_bar_update_001C7A30: si +66 tiene el bit 1 y no el 2, actualiza los objetos de +88, +84 y +92 si no son 0; si +66 tiene los bits
// de gp - 32084, +112 baja hasta 0 y lo pasa a hud_elements_set_value_redraw_all_001C7C60 (en 0 apaga los de gp - 32080); si tiene los de gp - 32076, sube hasta 1.0
// (al llegar apaga los de gp - 32072); +104 baja hacia +100 a la velocidad de +108 si +120 no es 0. Al final llama a hud_update_hp_bar_001C8330.
// MOD-HOOK: estela de dano: +104 baja hasta +100 a velocidad +108 = diferencia/60.0 (0x42700000) por paso de tiempo; bajar el 60 la acelera.
// MOD-HOOK: 0x3D088889 (1/30) es la velocidad del fundido de la barra (+112).
Task hud_life_bar_update_001C7A30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    constexpr std::uint32_t paso = dato::paso_tiempo_combate;
    const std::uint16_t banderas = g.read16(self + barra_vida_hud_2::banderas);
    g.cycles(8);
    if ((banderas & 2u) != 0) g.cycles((banderas & 4u) == 0 ? 6 : 5);
    g.cycles(2);
    if ((banderas & 6u) != 2u) {
        li(c, v1, 0u);
        g.cycles(4);
        co_return c.r[v0].d[0];
    }
    li(c, a1, 1u);
    std::uint32_t parte = g.read32(self + barra_vida_hud_2::medidor_creciente);
    g.cycles(3);
    if (parte != 0) {
        g.cycles(2);
        co_await g.invoke(fn::hud_animate_gauge_growth_and_scale_001C9AC0, 0x001C7A84u, parte);
    }
    parte = g.read32(self + barra_vida_hud_2::medidor_pulso);
    g.cycles(3);
    if (parte != 0) {
        g.cycles(2);
        co_await g.invoke(fn::hud_life_bar_animate_fade_pulse_001C9EE0, 0x001C7A98u, parte);
    }
    parte = g.read32(self + barra_vida_hud_2::mensaje_con_zoom);
    g.cycles(3);
    if (parte != 0) {
        g.cycles(2);
        co_await g.invoke(fn::hud_message_animate_zoom_phases_001CAEE0, 0x001C7AACu, parte);
    }
    std::uint16_t bits = g.read16(self + barra_vida_hud_2::banderas);
    std::uint16_t mascara = g.read16(c.r[gp].w[0] - 32084u);
    g.cycles(5);
    if ((bits & mascara) != 0) {
        const std::uint32_t previo = g.read32(self + barra_vida_hud_2::progreso_aparicion);
        const std::uint32_t avance = g.read32(paso);
        c.facc = fp::ee::add(c.fcr31, 0u, previo);
        const std::uint32_t valor = fp::ee::msub(c.fcr31, c.facc, 0x3D088889u, avance);
        fpu_compare(c, fp::key(valor) <= fp::key(0u));
        g.cycles(12);
        g.write32(self + barra_vida_hud_2::progreso_aparicion, valor);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.write32(self + barra_vida_hud_2::progreso_aparicion, 0u);
            g.cycles(8);
            hud_apaga_bits(g, c.r[gp].w[0] - 32080u, self + barra_vida_hud_2::banderas);
            co_await g.loop(0x001C7B9Cu);
        }
        c.f[12] = g.read32(self + barra_vida_hud_2::progreso_aparicion);
        g.cycles(3);
        co_await g.invoke(fn::hud_elements_set_value_redraw_all_001C7C60, 0x001C7BA8u, saved);
        g.cycles(2);
        bits = g.read16(self + barra_vida_hud_2::banderas);
        co_await g.loop(0x001C7AC4u);
    } else {
        bits = g.read16(self + barra_vida_hud_2::banderas);
        g.cycles(1);
    }
    mascara = g.read16(c.r[gp].w[0] - 32076u);
    g.cycles(4);
    std::uint32_t meta;
    if ((bits & mascara) != 0) {
        const std::uint32_t previo = g.read32(self + barra_vida_hud_2::progreso_aparicion);
        const std::uint32_t avance = g.read32(paso);
        c.facc = fp::ee::add(c.fcr31, 0u, previo);
        const std::uint32_t valor = fp::ee::madd(c.fcr31, c.facc, 0x3D088889u, avance);
        fpu_compare(c, fp::key(valor) < fp::key(0x3F800000u));
        g.cycles(15);
        g.write32(self + barra_vida_hud_2::progreso_aparicion, valor);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.write32(self + barra_vida_hud_2::progreso_aparicion, f32(1.0f));
            g.cycles(8);
            hud_apaga_bits(g, c.r[gp].w[0] - 32072u, self + barra_vida_hud_2::banderas);
            co_await g.loop(0x001C7C0Cu);
        }
        c.f[12] = g.read32(self + barra_vida_hud_2::progreso_aparicion);
        g.cycles(3);
        co_await g.invoke(fn::hud_elements_set_value_redraw_all_001C7C60, 0x001C7C18u, saved);
        g.cycles(2);
        meta = g.read32(self + barra_vida_hud_2::vida_objetivo);
        co_await g.loop(0x001C7AD8u);
    } else {
        meta = g.read32(self + barra_vida_hud_2::vida_objetivo);
        g.cycles(1);
    }
    std::uint32_t vida = g.read32(self + barra_vida_hud_2::vida_mostrada);
    fpu_compare(c, fp::key(vida) == fp::key(meta));
    g.cycles(4);
    if ((c.fcr31 & kFpuCondition) == 0) {
        const std::uint8_t baja = g.read8(self + barra_vida_hud_2::bajada_activa);
        g.cycles(3);
        if (baja != 0) {
            const std::uint32_t falta = fp::ee::sub(c.fcr31, vida, meta);
            const std::uint32_t velocidad = g.read32(self + barra_vida_hud_2::velocidad_bajada);
            const std::uint32_t nueva = fp::ee::div(c.fcr31, falta, 0x42700000u);
            fpu_compare(c, fp::key(velocidad) < fp::key(nueva));
            g.cycles(10);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.cycles(2);
                g.write32(self + barra_vida_hud_2::velocidad_bajada, nueva);
                co_await g.loop(0x001C7B1Cu);
            }
            vida = g.read32(self + barra_vida_hud_2::vida_mostrada);
            const std::uint32_t resta = g.read32(self + barra_vida_hud_2::velocidad_bajada);
            const std::uint32_t avance = g.read32(paso);
            c.facc = fp::ee::add(c.fcr31, 0u, vida);
            g.write32(self + barra_vida_hud_2::vida_mostrada, fp::ee::msub(c.fcr31, c.facc, resta, avance));
            meta = g.read32(self + barra_vida_hud_2::vida_objetivo);
            vida = g.read32(self + barra_vida_hud_2::vida_mostrada);
            fpu_compare(c, fp::key(vida) < fp::key(meta));
            g.cycles(14);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.write32(self + barra_vida_hud_2::vida_mostrada, meta);
                g.write32(self + barra_vida_hud_2::velocidad_bajada, 0u);
                g.cycles(2);
            }
        }
    }
    g.cycles(2);
    co_await g.invoke(fn::hud_update_hp_bar_001C8330, 0x001C7B64u, saved);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// hud_barra_ancho: le pone al elemento el ancho parte * [entero] (+164) y lo alinea: con el lado 1, +172 = [entero] - ancho y
// +32 = x + [entero] - ancho; con otro, +180 = [entero] - ancho y +32 = x.
inline void hud_barra_ancho(Guest &g, std::uint32_t self, std::uint32_t elemento, std::uint32_t parte, std::uint32_t entero, std::uint32_t x) {
    Cpu &c = *g.c;
    g.write32(elemento + 164u, fp::ee::mul(c.fcr31, parte, g.read32(entero)));
    const std::uint32_t lado = g.read32(self + 8u);
    g.cycles(7);
    std::uint32_t ancho = g.read32(elemento + 164u);
    std::uint32_t total = g.read32(entero);
    const std::uint32_t resto = fp::ee::sub(c.fcr31, total, ancho);
    if (lado == 1u) {
        g.write32(elemento + 172u, resto);
        ancho = g.read32(elemento + 164u);
        total = g.read32(entero);
        total = fp::ee::sub(c.fcr31, total, ancho);
        total = fp::ee::add(c.fcr31, x, total);
        g.cycles(10);
        g.write32(elemento + 32u, total);
    } else {
        g.write32(elemento + 180u, resto);
        g.write32(elemento + 32u, x);
        g.cycles(5);
    }
}

// hud_bars_draw_two_fill_widths_001CA260: dibuja las dos barras de +16: el elemento 1 con el ancho +20 * [gp - 32168] desde x 20.0 (o 293.0 si +8 no es 1) y el 3 con
// +24 * [gp - 32164] desde x 72.0 (o 297.0). La que no es mayor que 0 llama al metodo +28 del objeto de +12 con a1 = 1; la otra a su
// metodo +36 y al +28 con a1 = 0. Si +20 es menor que 1.0, pasa +32 a set_float_at_12_0015F010 con la direccion [+16] + 576.
Task hud_bars_draw_two_fill_widths_001CA260(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    std::uint32_t lado = g.read32(self + 8u), x = 0x41A00000u;
    g.cycles(9);
    if (lado != 1u) {
        x = 0x43928000u;
        g.cycles(3);
    }
    std::uint32_t parte = g.read32(self + 20u);
    std::uint32_t elemento = g.read32(self + 16u) + 384u;
    fpu_compare(c, fp::key(parte) <= fp::key(0u));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) != 0) {
        const std::uint32_t obj = g.read32(elemento + 12u);
        const std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001CA40Cu, obj, 1u);
        g.cycles(2);
        co_await g.loop(0x001CA318u);
        g.cycles(2);
        lado = g.read32(self + 8u);
        g.cycles(1);
    } else {
        hud_barra_ancho(g, self, elemento, parte, c.r[gp].w[0] - 32168u, x);
        std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001CA314u, elemento);
        g.cycles(3);
        const std::uint32_t obj = g.read32(g.read32(self + 16u) + 396u);
        metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001CA42Cu, obj, 0u);
        g.cycles(2);
        lado = g.read32(self + 8u);
        co_await g.loop(0x001CA324u);
    }
    x = 0x42900000u;
    g.cycles(5);
    if (lado != 1u) {
        x = 0x43948000u;
        g.cycles(3);
    }
    parte = g.read32(self + 24u);
    elemento = g.read32(self + 16u) + 1152u;
    fpu_compare(c, fp::key(parte) <= fp::key(0u));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) != 0) {
        const std::uint32_t obj = g.read32(elemento + 12u);
        const std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001CA448u, obj, 1u);
        g.cycles(2);
        co_await g.loop(0x001CA3CCu);
        g.cycles(2);
        parte = g.read32(self + 20u);
        g.cycles(1);
    } else {
        hud_barra_ancho(g, self, elemento, parte, c.r[gp].w[0] - 32164u, x);
        std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001CA3C8u, elemento);
        g.cycles(3);
        const std::uint32_t obj = g.read32(g.read32(self + 16u) + 1164u);
        metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001CA468u, obj, 0u);
        g.cycles(2);
        parte = g.read32(self + 20u);
        co_await g.loop(0x001CA3D8u);
    }
    li(c, v1, f32(1.0f));
    c.f[0] = f32(1.0f);
    fpu_compare(c, fp::key(parte) < fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) != 0) {
        elemento = g.read32(self + 16u) + 576u;
        c.f[12] = g.read32(self + 32u);
        g.cycles(4);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001CA480u, elemento);
        g.cycles(2);
        co_await g.loop(0x001CA3F0u);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// hud_clock_posicion: escribe en dir el vector de 0x00468530 con x sumado a su primer valor, 28.0 al segundo y 1.0 al tercero; el cuarto es 1.0.
inline void hud_clock_posicion(Guest &g, std::uint32_t dir, std::uint32_t x) {
    Cpu &c = *g.c;
    const std::uint32_t origen_x = g.read32(dato::posicion_reloj_hud);
    const std::uint32_t origen_y = g.read32(0x00468534u);
    g.write32(dir + 12u, f32(1.0f));
    const std::uint32_t suma_x = fp::ee::add(c.fcr31, origen_x, x);
    const std::uint32_t origen_z = g.read32(0x00468538u);
    const std::uint32_t suma_y = fp::ee::add(c.fcr31, origen_y, 0x41E00000u);
    g.write32(dir, suma_x);
    const std::uint32_t suma_z = fp::ee::add(c.fcr31, origen_z, 0x3F800000u);
    g.write32(dir + 4u, suma_y);
    g.cycles(22);
    g.write32(dir + 8u, suma_z);
}

// hud_clock_construct_001C6E30: pide 1168 bytes y construye los tres elementos de 384 bytes de +76, con +60 = a1; el primero toma la textura
// [gp - 32052] y su tamano, y los otros dos la [gp - 32048] con 32.0 por 56.0. Escribe una sola vez el vector de 0x00468530 (152.0, -10.0,
// 4088.0, 1.0), ubica los elementos con sprite_set_position_0014C5C0 (los otros dos corridos en x 99.0 y 77.0) y pone +84 y +88 = 0.
Task hud_clock_construct_001C6E30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), lista = u32(g.arg(1));
    const std::uint32_t marco = c.r[sp].w[0];
    g.cycles(9);
    std::uint64_t memoria = co_await g.invoke(fn::operator_new_array_00100480, 0x001C6E54u, 1168u);
    g.cycles(2);
    if (memoria != 0) {
        g.cycles(8);
        memoria = co_await g.invoke(fn::construct_new_array_001022A0, 0x001C6E7Cu, memoria, 0x0014C240u, 0x0014C0B0u, 384u, 3u);
        g.cycles(1);
    }
    g.write32(self + 76u, u32(memoria));
    g.write32(self + 60u, lista);
    std::uint32_t elemento = g.read32(self + 76u);
    g.cycles(4);
    for (std::uint32_t i = 0;;) {
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 20u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001C6EA0u, elemento);
        g.write32(elemento + 172u, 0u);
        g.cycles(3);
        g.write32(elemento + 176u, 0u);
        const std::uint32_t texturas = g.read32(self + 60u);
        const std::uint32_t indice = g.read32(c.r[gp].w[0] - (i == 0 ? 32052u : 32048u));
        const std::uint32_t textura = g.read32(texturas + 12u) + (indice << 6);
        if (i == 0) {
            const std::uint32_t ancho = fp::cvt_s_w(g.read16(textura + 52u));
            g.cycles(11);
            g.write32(elemento + 164u, ancho);
            const std::uint32_t alto = fp::cvt_s_w(g.read16(textura + 54u));
            g.cycles(9);
            g.write32(elemento + 168u, alto);
        } else {
            li(c, a1, indice << 6);
            g.write32(elemento + 164u, f32(32.0f));
            g.write32(elemento + 168u, f32(56.0f));
            g.cycles(10);
        }
        ++i;
        std::uint32_t inicio = g.read32(elemento + 172u);
        std::uint32_t largo = g.read32(elemento + 164u);
        g.write32(elemento + 180u, fp::ee::add(c.fcr31, inicio, largo));
        inicio = g.read32(elemento + 176u);
        largo = g.read32(elemento + 168u);
        g.write32(elemento + 184u, fp::ee::add(c.fcr31, inicio, largo));
        g.write32(elemento + 160u, textura);
        g.cycles(13);
        elemento += 384u;
        if (i >= 3) break;
        co_await g.loop(0x001C6E90u);
    }
    const std::uint8_t hecho = g.read8(c.r[gp].w[0] - 29048u);
    g.cycles(3);
    if (hecho == 0) {
        g.write32(dato::posicion_reloj_hud, f32(152.0f));
        g.write32(0x00468534u, f32(-10.0f));
        g.write32(0x00468538u, f32(4088.0f));
        g.write32(0x0046853Cu, f32(1.0f));
        g.cycles(16);
        g.write8(c.r[gp].w[0] - 29048u, 1u);
        co_await g.loop(0x001C6FA0u);
    }
    elemento = g.read32(self + 76u);
    g.cycles(5);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x001C6FB4u, elemento, dato::posicion_reloj_hud);
    std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x001C6FC4u, elemento);
    hud_clock_posicion(g, marco + 80u, 0x42C60000u);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x001C701Cu, elemento + 384u, marco + 80u);
    metodo = hud_metodo(g, elemento, 392u, 36u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x001C702Cu, elemento + 384u);
    hud_clock_posicion(g, marco + 64u, 0x429A0000u);
    co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x001C7084u, elemento + 768u, marco + 64u);
    metodo = hud_metodo(g, elemento, 776u, 36u);
    g.cycles(4);
    co_await g.invoke(metodo, 0x001C7094u, elemento + 768u);
    g.write32(self + 84u, 0u);
    g.cycles(3);
    g.write32(self + 88u, 0u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// hud_elements_show_all_001C8B30: prende en +66 los bits de gp - 32100 y pasa a1 + 672 (0 si a1 es 0) al metodo +112 de los elementos de +84 (+40 mas 7),
// +88, +96 (3), +76 (9) y +92, y al metodo +48 de los 4 de +80 (224 bytes). Llama al metodo +28 del objeto de +12 con a1 = 1 en los de +88,
// +96, +92 y los de +76 desde el tercero, y prende en el +6 de +88, +96 y +92 los bits de gp - 32156, gp - 32132 y gp - 32196.
Task hud_elements_show_all_001C8B30(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0)), global = c.r[gp].w[0];
    const bool hay_origen = g.arg(1) != 0;
    const std::uint32_t origen = hay_origen ? u32(g.arg(1)) + 672u : 0u;
    const int corto = hay_origen ? 1 : 0, largo = hay_origen ? 4 : 2;
    hud_prende_bits(g, global - 32100u, self + 66u);
    std::uint32_t parte = g.read32(self + 84u);
    g.cycles(15);
    if (parte != 0) {
        std::int32_t cuantos = g.read16(parte + 40u) + 7;
        g.cycles(6);
        for (std::int32_t i = 0;;) {
            g.cycles(2 + corto);
            const std::uint32_t elemento = g.read32(parte + 16u) + u32(i) * 384u;
            const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 112u);
            g.cycles(6);
            co_await g.invoke(metodo, 0x001C8BA8u, elemento, origen);
            cuantos = g.read16(parte + 40u) + 7;
            ++i;
            g.cycles(6);
            if (i >= cuantos) break;
            co_await g.loop(0x001C8B84u);
        }
        parte = g.read32(self + 88u);
        g.cycles(3 + corto);
        const std::uint32_t unico = g.read32(parte + 16u);
        std::uint32_t metodo = hud_metodo(g, unico, 8u, 112u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001C8BE4u, unico, origen);
        std::uint32_t obj = g.read32(g.read32(parte + 16u) + 12u);
        metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C8BFCu, obj, 1u);
        hud_prende_bits(g, global - 32156u, parte + 6u);
        parte = g.read32(self + 96u);
        hud_prende_bits(g, global - 32132u, parte + 6u);
        g.cycles(11);
        for (std::uint32_t i = 0;;) {
            g.cycles(largo);
            const std::uint32_t elemento = g.read32(parte + 16u) + i * 384u;
            metodo = hud_metodo(g, elemento, 8u, 112u);
            g.cycles(6);
            co_await g.invoke(metodo, 0x001C8C50u, elemento, origen);
            obj = g.read32(g.read32(parte + 16u) + i * 384u + 12u);
            metodo = hud_metodo(g, obj, 16u, 28u);
            g.cycles(7);
            co_await g.invoke(metodo, 0x001C8C6Cu, obj, 1u);
            ++i;
            g.cycles(4);
            if (i >= 3) break;
            co_await g.loop(0x001C8C28u);
        }
        g.cycles(1);
    }
    g.cycles(2);
    for (std::uint32_t i = 0;;) {
        g.cycles(largo);
        const std::uint32_t elemento = g.read32(self + 76u) + i * 384u;
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 112u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C8CB0u, elemento, origen);
        ++i;
        g.cycles(4);
        if (i >= 9) break;
        co_await g.loop(0x001C8C88u);
    }
    g.cycles(2);
    for (std::uint32_t i = 0;;) {
        g.cycles(largo);
        const std::uint32_t elemento = g.read32(self + 80u) + i * 224u;
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 48u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C8CF0u, elemento, origen);
        ++i;
        g.cycles(4);
        if (i >= 4) break;
        co_await g.loop(0x001C8CC8u);
    }
    g.cycles(2);
    for (std::uint32_t i = 2;;) {
        const std::uint32_t obj = g.read32(g.read32(self + 76u) + i * 384u + 12u);
        const std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(7);
        co_await g.invoke(metodo, 0x001C8D24u, obj, 1u);
        ++i;
        g.cycles(4);
        if (i >= 9) break;
        co_await g.loop(0x001C8D08u);
    }
    li(c, v1, 0u);
    parte = g.read32(self + 92u);
    g.cycles(3);
    if (parte != 0) {
        g.cycles(2 + corto);
        const std::uint32_t elemento = g.read32(parte + 16u);
        std::uint32_t metodo = hud_metodo(g, elemento, 8u, 112u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001C8D60u, elemento, origen);
        const std::uint32_t obj = g.read32(g.read32(parte + 16u) + 12u);
        metodo = hud_metodo(g, obj, 16u, 28u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001C8D78u, obj, 1u);
        li(c, v1, hud_prende_bits(g, global - 32196u, parte + 6u));
        g.cycles(4);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// hud_life_bar_animate_fade_pulse_001C9EE0: con +16 distinto de 0, +28 sube hasta 1.0 a 0.1 por fotograma si +42 es mayor que el numero de 0x00470140, o baja hasta 0 a
// 0.15; pasa +28 * +32 a set_float_at_12_0015F010 con los elementos 2 a 6 y llama a su metodo +36. +36 va y viene entre 1.0 y 1.8 (+46 dice si sube) y
// multiplica a los +40 elementos desde el 7: los primeros +44 reciben el valor del metodo +32 del objeto del elemento 2; los otros, 1.
// MOD-HOOK: pulso del medidor de la barra: aparece si +42 > u16 en 0x470140; escala entre 1.0 y 1.8 (0x3FE66666) a 0x3D4CCCCD (0,05) por paso.
// MOD-HOOK: fundido +0,1 / -0,15. El umbral 0x470140 tambien decide el BBA de la maquina (ai_control_try_big_bang_attack_0033AE50).
Task hud_life_bar_animate_fade_pulse_001C9EE0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    constexpr std::uint32_t paso = dato::paso_tiempo_combate;
    li(c, v1, g.read32(self + 16u));
    g.cycles(9);
    if (c.r[v1].w[0] == 0) {
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    const std::uint16_t actual = g.read16(self + 42u);
    const std::uint16_t tope = g.read16(dato::umbral_nivel_cosmo_pulso_y_bba);
    g.cycles(6);
    const std::uint32_t previo = g.read32(self + 28u);
    if (tope < actual) {
        fpu_compare(c, fp::key(previo) < fp::key(0x3F800000u));
        g.cycles(7);
        if ((c.fcr31 & kFpuCondition) != 0) {
            const std::uint32_t avance = g.read32(paso);
            c.facc = fp::ee::add(c.fcr31, 0u, previo);
            const std::uint32_t valor = fp::ee::madd(c.fcr31, c.facc, 0x3DCCCCCDu, avance);
            fpu_compare(c, fp::key(valor) <= fp::key(0x3F800000u));
            g.cycles(11);
            g.write32(self + 28u, valor);
            if ((c.fcr31 & kFpuCondition) == 0) {
                g.cycles(2);
                g.write32(self + 28u, f32(1.0f));
            }
        }
    } else {
        fpu_compare(c, fp::key(previo) <= fp::key(0u));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) == 0) {
            c.facc = fp::ee::add(c.fcr31, 0u, previo);
            const std::uint32_t avance = g.read32(paso);
            const std::uint32_t valor = fp::ee::msub(c.fcr31, c.facc, 0x3E19999Au, avance);
            fpu_compare(c, fp::key(valor) < fp::key(0u));
            g.cycles(11);
            g.write32(self + 28u, valor);
            if ((c.fcr31 & kFpuCondition) != 0) {
                g.write32(self + 28u, 0u);
                g.cycles(1);
            }
        }
    }
    std::uint32_t nivel = g.read32(self + 28u);
    std::uint32_t elemento = g.read32(self + 16u) + 768u;
    std::uint32_t escala = fp::ee::mul(c.fcr31, nivel, g.read32(self + 32u));
    g.cycles(6);
    for (int i = 2; i < 7; ++i) {
        g.cycles(3);
        c.f[12] = escala;
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001C9FD8u, elemento + 192u);
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001C9FE8u, elemento);
        g.cycles(4);
        elemento += 384u;
        if (i < 6) co_await g.loop(0x001C9FCCu);
    }
    const std::uint8_t sube = g.read8(self + 46u);
    g.cycles(3);
    const std::uint32_t pulso = g.read32(self + 36u);
    const std::uint32_t avance = g.read32(paso);
    c.facc = fp::ee::add(c.fcr31, 0u, pulso);
    if (sube != 0) {
        const std::uint32_t valor = fp::ee::madd(c.fcr31, c.facc, 0x3D4CCCCDu, avance);
        fpu_compare(c, fp::key(valor) < fp::key(0x3FE66666u));
        g.cycles(16);
        g.write32(self + 36u, valor);
        if ((c.fcr31 & kFpuCondition) == 0) {
            g.cycles(2);
            g.write8(self + 46u, 0u);
        }
    } else {
        const std::uint32_t valor = fp::ee::msub(c.fcr31, c.facc, 0x3D4CCCCDu, avance);
        fpu_compare(c, fp::key(valor) < fp::key(0x3F800000u));
        g.cycles(15);
        g.write32(self + 36u, valor);
        if ((c.fcr31 & kFpuCondition) != 0) {
            g.write8(self + 46u, 1u);
            g.cycles(2);
        }
    }
    const std::uint32_t parte = g.read32(self + 20u);
    fpu_compare(c, fp::key(parte) < fp::key(0x3F800000u));
    g.cycles(7);
    if ((c.fcr31 & kFpuCondition) == 0) {
        const std::uint32_t factor = g.read32(self + 36u);
        const std::uint32_t lista = g.read32(self + 16u);
        const std::uint32_t tam = g.read32(self + 32u);
        g.cycles(6);
        c.f[12] = fp::ee::mul(c.fcr31, factor, tam);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001CA0C4u, lista + 576u);
        g.cycles(2);
        nivel = g.read32(self + 28u);
    } else {
        const std::uint32_t lista = g.read32(self + 16u);
        c.f[12] = g.read32(self + 32u);
        g.cycles(4);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001CA0DCu, lista + 576u);
        nivel = g.read32(self + 28u);
        g.cycles(1);
    }
    std::uint16_t cantidad = g.read16(self + 40u);
    const std::uint32_t tam = g.read32(self + 32u);
    elemento = g.read32(self + 16u) + 2688u;
    c.f[0] = g.read32(self + 36u);
    escala = fp::ee::mul(c.fcr31, nivel, tam);
    g.cycles(10);
    escala = fp::ee::mul(c.fcr31, c.f[0], escala);
    if (cantidad != 0) {
        for (int i = 0;;) {
            g.cycles(3);
            c.f[12] = escala;
            co_await g.invoke(fn::set_float_at_12_0015F010, 0x001CA114u, elemento + 192u);
            const std::uint16_t llenos = g.read16(self + 44u);
            g.cycles(4);
            if (i < llenos) {
                std::uint32_t obj = g.read32(g.read32(self + 16u) + 780u);
                std::uint32_t metodo = hud_metodo(g, obj, 16u, 32u);
                g.cycles(6);
                const std::uint64_t valor = co_await g.invoke(metodo, 0x001CA13Cu, obj);
                obj = g.read32(elemento + 12u);
                metodo = hud_metodo(g, obj, 16u, 28u);
                g.cycles(5);
                co_await g.invoke(metodo, 0x001CA150u, obj, valor);
            } else {
                const std::uint32_t obj = g.read32(elemento + 12u);
                const std::uint32_t metodo = hud_metodo(g, obj, 16u, 28u);
                g.cycles(5);
                co_await g.invoke(metodo, 0x001CA194u, obj, 1u);
                g.cycles(2);
                co_await g.loop(0x001CA150u);
            }
            const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
            g.cycles(4);
            co_await g.invoke(metodo, 0x001CA160u, elemento);
            cantidad = g.read16(self + 40u);
            ++i;
            g.cycles(5);
            elemento += 384u;
            if (i >= cantidad) break;
            co_await g.loop(0x001CA108u);
        }
        g.cycles(1);
    }
    li(c, v1, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// hud_bars_place_ten_sprites_001CA4A0: la primera vez (gp - 29052 en 0) escribe los 20 vectores de 0x00467F90. Pasa a sprite_set_position_0014C5C0 cada uno de los 10 elementos de
// +16 con su vector (los 10 primeros si +8 es 1, los otros si no) y llama a su metodo +36; si +40 es 2, el elemento 8 pasa a x 12.0 (o 469.0)
// e y 341.0 y se llama otra vez a su metodo +36. Al final llama a hud_bars_draw_two_fill_widths_001CA260.
Task hud_bars_place_ten_sprites_001CA4A0(Guest &g) {
    Cpu &c = *g.c;
    static constexpr std::uint32_t kPosiciones[20][3] = {
        0x41500000u, 0x43BA0000u, 0x45804800u,  // 13, 372, 4105
        0x41A00000u, 0x43BF0000u, 0x45804000u,  // 20, 382, 4104
        0x41500000u, 0x43CA0000u, 0x45802000u,  // 13, 404, 4100
        0x42900000u, 0x43C78000u, 0x45802800u,  // 72, 399, 4101
        0xBF800000u, 0x439C8000u, 0x45806000u,  // -1, 313, 4108
        0xBF800000u, 0x43BC8000u, 0x45806000u,  // -1, 377, 4108
        0x424C0000u, 0x43BC8000u, 0x45806000u,  // 51, 377, 4108
        0x42820000u, 0x43C18000u, 0x45805800u,  // 65, 387, 4107
        0x420C0000u, 0x43A50000u, 0x45805800u,  // 35, 330, 4107
        0x40A00000u, 0x43C18000u, 0x45805800u,  // 5, 387, 4107
        0x438A0000u, 0x43BA0000u, 0x45804800u,  // 276, 372, 4105
        0x43928000u, 0x43BF0000u, 0x45804000u,  // 293, 382, 4104
        0x438A0000u, 0x43CA0000u, 0x45802000u,  // 276, 404, 4100
        0x43948000u, 0x43C78000u, 0x45802800u,  // 297, 399, 4101
        0x43CD0000u, 0x439C8000u, 0x45806000u,  // 410, 313, 4108
        0x43E70000u, 0x43BC8000u, 0x45806000u,  // 462, 377, 4108
        0x43CD0000u, 0x43BC8000u, 0x45806000u,  // 410, 377, 4108
        0x43D00000u, 0x43C18000u, 0x45805800u,  // 416, 387, 4107
        0x43DF0000u, 0x43A50000u, 0x45805800u,  // 446, 330, 4107
        0x43EE0000u, 0x43C18000u, 0x45805800u,  // 476, 387, 4107
    };
    constexpr std::uint32_t vectores = dato::vectores_barras_hud;
    const std::uint64_t saved = g.arg(0);
    const std::uint32_t self = u32(saved);
    const std::uint8_t escritos = g.read8(c.r[gp].w[0] - 29052u);
    g.cycles(9);
    if (escritos == 0) {
        for (std::uint32_t i = 0; i < 20u; ++i) {
            for (std::uint32_t j = 0; j < 3u; ++j) g.write32(vectores + i * 16u + j * 4u, kPosiciones[i][j]);
            g.write32(vectores + i * 16u + 12u, f32(1.0f));
        }
        g.write8(c.r[gp].w[0] - 29052u, 1u);
        li(c, a2, f32(476.0f));
        li(c, a3, f32(416.0f));
        li(c, t0, f32(462.0f));
        li(c, t1, 0x00470000u);
        li(c, t2, f32(410.0f));
        li(c, t3, f32(297.0f));
        g.cycles(201);
        co_await g.loop(0x001CA4C4u);
    }
    std::uint32_t lado = g.read32(self + 8u);
    g.cycles(4);
    const std::uint32_t base = lado == 1u ? 0u : 10u;
    g.cycles(lado == 1u ? 2 : 1);
    g.cycles(2);
    for (std::uint32_t i = 0; i < 10u; ++i) {
        const std::uint32_t lista = g.read32(self + 16u);
        g.cycles(8);
        co_await g.invoke(fn::sprite_set_position_0014C5C0, 0x001CA508u, lista + i * 384u, vectores + (i + base) * 16u);
        const std::uint32_t elemento = g.read32(self + 16u) + i * 384u;
        const std::uint32_t metodo = hud_metodo(g, elemento, 8u, 36u);
        g.cycles(6);
        co_await g.invoke(metodo, 0x001CA520u, elemento);
        g.cycles(4);
        if (i < 9u) co_await g.loop(0x001CA4E8u);
    }
    const std::uint16_t cantidad = g.read16(self + 40u);
    g.cycles(4);
    if (cantidad == 2u) {
        std::uint32_t lista = g.read32(self + 16u);
        g.write32(lista + 3108u, f32(341.0f));
        lado = g.read32(self + 8u);
        g.cycles(8);
        lista = g.read32(self + 16u);
        g.cycles(4);
        g.write32(lista + 3104u, lado == 1u ? 0x41400000u : 0x43EA8000u);
        lista = g.read32(self + 16u);
        const std::uint32_t metodo = hud_metodo(g, lista, 3080u, 36u);
        g.cycles(5);
        co_await g.invoke(metodo, 0x001CA594u, lista + 3072u);
    }
    g.cycles(2);
    co_await g.invoke(fn::hud_bars_draw_two_fill_widths_001CA260, 0x001CA59Cu, saved);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// hud_bars_construct_ten_sprites_001CA8E0: pide 3856 bytes, construye 10 elementos de 384 y los deja en +16 (a1 queda en *self y los cinco decimales de +20 a +36 en
// 1.0); +40 es el resultado de bba_variant_count_001D8620 con +4, y +42 y +44 quedan en 0. A cada elemento le da su tamano, la textura de gp (una para cada
// uno de los cuatro primeros y otra para los demas) al derecho si +8 es 1 y al reves si no, y desde el 4 su recorte: 104 x 64, 52 x 64 y
// 52 x 64 en la posicion de la tabla 0x00467F60 segun +40 - 1, y 31 x 31 en la de 0x00467F84 para los tres ultimos.
Task hud_bars_construct_ten_sprites_001CA8E0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = u32(g.arg(0));
    const std::uint32_t lista = u32(g.arg(1));
    const std::uint32_t marco = c.r[sp].w[0];
    g.cycles(15);
    std::uint64_t elementos = co_await g.invoke(fn::operator_new_array_00100480, 0x001CA91Cu, 3856u);
    g.cycles(2);
    if (elementos != 0) {
        g.cycles(8);
        elementos = co_await g.invoke(fn::construct_new_array_001022A0, 0x001CA944u, elementos, 0x0014C240u, 0x0014C0B0u, 384u, 10u);
        g.cycles(1);
    }
    g.write32(self + 16u, u32(elementos));
    g.write32(self, lista);
    for (const std::uint32_t desp : {28u, 24u, 20u, 36u, 32u}) g.write32(self + desp, f32(1.0f));
    const std::uint32_t personaje = g.read16(self + 4u);
    g.cycles(11);
    const std::uint64_t cantidad = co_await g.invoke(fn::bba_variant_count_001D8620, 0x001CA974u, personaje);
    g.write16(self + 40u, u16(cantidad));
    g.write16(self + 42u, 0u);
    const std::uint32_t punto_x = g.read16(dato::posiciones_sprites_chicos_hud);
    const std::uint32_t punto_y = g.read16(0x00467F86u);
    g.write16(self + 44u, 0u);
    g.cycles(10);
    for (std::uint32_t i = 0; i < 10u; ++i) {
        const std::uint32_t elemento = u32(elementos);
        std::uint32_t metodo = hud_metodo(g, elemento, 8u, 20u);
        g.cycles(4);
        co_await g.invoke(metodo, 0x001CA9ACu, elementos);
        c.f[12] = g.read32(self + 32u);
        g.cycles(3);
        co_await g.invoke(fn::set_float_at_12_0015F010, 0x001CA9B8u, elemento + 192u);
        const std::uint32_t espejo = g.read32(self + 8u) != 1u ? 1u : 0u;
        g.cycles(7);
        constexpr std::uint32_t kTexturas[] = {32188u, 32184u, 32180u, 32176u, 32172u};
        constexpr int kCiclos[] = {13, 11, 8, 5, 14};
        const std::uint32_t cual = i < 4u ? i : 4u;
        const std::uint32_t indice = g.read32(c.r[gp].w[0] - kTexturas[cual]);
        const std::uint32_t texturas = g.read32(lista + 12u);
        g.cycles(kCiclos[cual]);
        g.cycles(4);
        co_await g.invoke(fn::sprite_set_texture_with_flip_flags_001CB270, 0x001CAA80u, elementos, texturas + (indice << 6), espejo, 0u);
        g.cycles(3);
        if (i >= 4u) {
            const std::uint32_t tipo = (g.read16(self + 40u) - 1u) & 0xFFFFu;
            g.cycles(5);
            const std::uint32_t grupo = i < 7u ? i - 4u : 3u;
            const std::uint32_t origen = marco + 272u - grupo * 16u, copia = marco + 208u - grupo * 16u;
            std::uint32_t x = punto_x, y = punto_y, ancho = 31u, alto = 31u;
            if (grupo < 3u) {
                const std::uint32_t tabla = dato::posiciones_sprites_hud + tipo * 4u + grupo * 12u;
                g.cycles(grupo == 2u ? 0 : grupo == 1u ? 3 : 6);
                ancho = grupo == 0u ? 104u : 52u;
                alto = 64u;
                x = g.read16(tabla);
                y = g.read16(tabla + 2u);
            } else {
                g.cycles(8);
            }
            for (const std::uint32_t base : {origen, copia}) {
                g.write32(base, x);
                g.write32(base + 4u, y);
                g.write32(base + 8u, ancho);
                g.write32(base + 12u, alto);
            }
            g.write32(elemento + 164u, fp::cvt_s_w(ancho));
            g.write32(elemento + 168u, fp::cvt_s_w(alto));
            if (grupo < 3u) {
                g.cycles(grupo == 2u ? 29 : 28);
                if (espejo != 0) {
                    g.write32(elemento + 180u, fp::cvt_s_w(x));
                    g.cycles(11);
                    g.write32(elemento + 172u, fp::cvt_s_w(x + ancho - 1u));
                } else {
                    g.write32(elemento + 172u, fp::cvt_s_w(x));
                    g.write32(elemento + 180u, fp::cvt_s_w(x + ancho));
                    g.cycles(10);
                }
                g.write32(elemento + 176u, fp::cvt_s_w(y));
                g.write32(elemento + 184u, fp::cvt_s_w(y + alto));
                metodo = hud_metodo(g, elemento, 8u, 36u);
                g.cycles(grupo == 2u ? 17 : 16);
                constexpr std::uint32_t kVueltas[] = {0x001CABC8u, 0x001CACD8u, 0x001CADECu};
                co_await g.invoke(metodo, kVueltas[grupo], elementos);
                g.cycles(2);
            } else {
                g.write32(elemento + 172u, fp::cvt_s_w(x));
                g.write32(elemento + 180u, fp::cvt_s_w(x + ancho));
                g.write32(elemento + 176u, fp::cvt_s_w(y));
                c.f[0] = fp::cvt_s_w(y + alto);
                g.write32(elemento + 184u, c.f[0]);
                metodo = hud_metodo(g, elemento, 8u, 36u);
                g.cycles(41);
                co_await g.invoke(metodo, 0x001CAE9Cu, elementos, x + ancho, x, ancho);
                g.cycles(1);
            }
        }
        g.cycles(4);
        elementos = word(elemento + 384u);
        if (i < 9u) co_await g.loop(0x001CA99Cu);
    }
    li(c, v1, 0u);
    g.cycles(12);
    co_return c.r[v0].d[0];
}

// lote l149.

}  // namespace
