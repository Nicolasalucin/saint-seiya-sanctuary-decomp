// Version limpia de funciones del modulo formats_io (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.
// Sin evidencia de que es cada objeto, los nombres dicen lo que hace la funcion y la direccion queda como FUN_xxxxxxxx.

namespace clean {

// file_name_by_id_00154760: puntero al nombre del archivo a0 en la tabla 0x3D7A90 (v1 queda con a0*4).
// Confianza: alta.
bool file_name_by_id_00154760(Cpu &c) {
    constexpr std::uint32_t names = 0x003D7A90u;
    set32(c.r[v1], argument(c, 0) << 2);
    cost(c, 6);
    return return_word(c, ld32(names + c.r[v1].w[0]));
}

// file_request_construct (00154D40): fija la vtable 0x4BA6D0 en +16 y limpia la peticion de archivo; devuelve a0.
// Confianza: alta.
bool file_request_construct(Cpu &c) {
    const std::uint32_t request = argument(c, 0);
    st32(request + 16u, 0x004BA6D0u);
    st8(request + peticion_archivo::activa, 0u);
    st8(request + peticion_archivo::terminada, 0u);
    st32(request + peticion_archivo::id_archivo, 0u);
    st32(request + peticion_archivo::destino, 0u);
    cost(c, 10);
    st32(request + peticion_archivo::ranura, 0u);
    return return_self(c);
}

// FUN_001557F0: palabra +888 del objeto apuntado por a0+968, o 0 si no hay objeto. Confianza: alta.
bool child_968_word_888_001557F0(Cpu &c) {
    const std::uint32_t child = ld32(argument(c, 0) + 968u);
    if (child == 0) {
        cost(c, 6);
        return return_word(c, 0);
    }
    cost(c, 7);
    return return_word(c, ld32(child + 888u));
}

// FUN_002AFD00: 1 si el u16 a0 cae en [1000, 2121); v1 queda con (a0 < 1000). Confianza: alta.
bool id_in_1000_2121_002AFD00(Cpu &c) {
    const std::uint32_t id = argument(c, 0) & 0xFFFFu;
    const bool below = id < 1000u;
    c.r[v1].d[0] = below ? 1u : 0u;
    if (below) {
        cost(c, 6);
        return return_word(c, 0);
    }
    const bool inside = id < 2121u;
    cost(c, inside ? 10 : 9);
    return return_word(c, inside ? 1u : 0u);
}

// FUN_0034C0C0: pone en 0 los u16 +0..+6 y las palabras +8, +12, +16, +24 y +28 (+20 no se toca). Confianza: alta.
bool clear_header_0034C0C0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 2u, 0u);
    st16(object, 0u);
    st16(object + 6u, 0u);
    st16(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, 0u);
    st32(object + 16u, 0u);
    st32(object + 24u, 0u);
    cost(c, 10);
    st32(object + 28u, 0u);
    return return_nothing(c);
}


// FUN_00155BE0: palabra a0+956 = direccion de la entrada (a1 & 0xFFFF) de 64 bytes de la tabla +12 del objeto a0+944,
// o 0 si no hay objeto (v1 queda con ese valor). Confianza: alta.
bool select_entry_64_of_944_00155BE0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    set32(c.r[v1], ld32(object + 944u));
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        cost(c, 5);
        set32(c.r[v1], ld32(c.r[v1].w[0] + 12u) + ((argument(c, 1) & 0xFFFFu) << 6));
    } else {
        c.r[v1].d[0] = 0u;
        cost(c, 1);
    }
    cost(c, 2);
    st32(object + 956u, c.r[v1].w[0]);
    return return_nothing(c);
}

// FUN_002242F0: constructor: tabla virtual 0x4BA7D8 en +20, palabras +0 a +12 y u16 +16 y +18 en 0; devuelve a0.
// Confianza: alta.
bool construct_4ba7d8(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 20u, 0x004BA7D8u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, 0u);
    st16(object + 16u, 0u);
    cost(c, 11);
    st16(object + 18u, 0u);
    return return_self(c);
}

// FUN_002749D0: con h = palabra a0+0, devuelve 0 si el u16 h+14 es 0 y si no h + u16 h+12 + palabra h+8 (v1 queda con
// h + u16 h+12). Confianza: alta.
bool header_data_address_002749D0(Cpu &c) {
    const std::uint32_t header = ld32(argument(c, 0));
    const std::uint64_t count = ld16(header + 14u);
    cost(c, 4);
    if (count == 0u) {
        cost(c, 4);
        return return_unsigned(c, 0u);
    }
    set32(c.r[v1], header + ld16(header + 12u));
    cost(c, 6);
    return return_word(c, c.r[v1].w[0] + ld32(header + 8u));
}

// file_request_size_00154790: tamano en bytes del archivo de la peticion: sectores (u16 de la tabla 0x457460 por id) * 2048, o 0 si
// id_archivo es 0 (v1 queda con id * 2). Confianza: alta.
bool file_request_size_00154790(Cpu &c) {
    const std::uint32_t id = ld32(argument(c, 0) + peticion_archivo::id_archivo);
    cost(c, 3);
    if (id == 0u) {
        cost(c, 4);
        return return_unsigned(c, 0u);
    }
    set32(c.r[v1], id << 1);
    cost(c, 8);
    return return_word(c, ld16(0x00457460u + c.r[v1].w[0]) << 11);
}

// FUN_0025CB30 y FUN_0025CB70 (iguales): con i = u16 de la tabla 0x46ED50 en el indice (a1 & 0xFFFF), devuelve palabra
// a0+32 + la palabra i de la tabla a0+28 (v1 queda con esa palabra). Confianza: alta.
bool remapped_offset_28_32(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t index = ld16(0x0046ED50u + ((argument(c, 1) & 0xFFFFu) << 1));
    const std::uint32_t table = ld32(object + 28u);
    const std::uint32_t base = ld32(object + 32u);
    set32(c.r[v1], ld32(table + (index << 2)));
    cost(c, 13);
    return return_word(c, base + c.r[v1].w[0]);
}

// FUN_001587B0: palabra de una de dos tablas por (a0 & 0xFFFF): 0x45C000 si el u16 global gp-28964 es 0 y 0x45C060 si
// no (v1 queda con el indice por 4). Confianza: alta.
bool word_table_by_global_28964(Cpu &c) {
    const bool first = ld16(c.r[gp].w[0] - 28964u) == 0u;
    cost(c, 3);
    set32(c.r[v1], (argument(c, 0) & 0xFFFFu) << 2);
    cost(c, first ? 9 : 8);
    return return_word(c, ld32((first ? 0x0045C000u : 0x0045C060u) + c.r[v1].w[0]));
}


// ---- lote pc2-l11 ----

// FUN_0034B180: reinicia la cabecera de un lector: +4 = 0, u16 +12 = 0, u16 +16 = 5 y, segun la fuente en +0, +8 = decimal
// +24 de la fuente y u16 +14 = palabra +8 de la fuente (o 0.0 y 0 si no hay fuente, con un punto de corte). Confianza: media
// en el sentido.
bool reset_reader_header(Cpu &c) {
    const std::uint32_t reader = argument(c, 0);
    st32(reader + 4u, 0u);
    li(c, v1, 5);
    st16(reader + 12u, 0u);
    c.f[0] = 0u;
    st16(reader + 16u, 5u);
    set32(c.r[v1], ld32(reader));
    cost(c, 8);
    if (c.r[v1].d[0] == 0u) {
        st16(reader + 14u, 0u);
        cost(c, 3);
        st32(reader + 8u, c.f[0]);
        if (cut_point(c, 0x0034B1B4u)) return true;
    } else {
        const std::uint32_t source = c.r[v1].w[0];
        c.f[0] = ld32(source + 24u);
        st32(reader + 8u, c.f[0]);
        set32(c.r[v1], ld32(ld32(reader) + 8u));
        st16(reader + 14u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        cost(c, 5);
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_00155C90: +952 = registro elegido de la tabla +940 (registros de 768 bytes): si a1 (u16) es menor que la cantidad u16
// +918 pasa a ser el indice u16 +916; con tabla nula +952 = 0 (con un punto de corte). Confianza: media en el sentido.
bool select_record_768_00155C90(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    lw(c, v1, a0, 940);
    cost(c, 3);
    if (c.r[v1].d[0] == 0u) {
        cost(c, 2);
        li(c, v1, 0);
        if (cut_point(c, 0x00155CCCu)) return true;
    } else {
        c.r[v1].d[0] = ld16(object + 918u);
        c.r[a2].d[0] = c.r[a1].d[0] & 0xFFFFu;
        c.r[at].d[0] = c.r[a2].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
        cost(c, 5);
        if (c.r[at].d[0] != 0u) {
            st16(object + 916u, static_cast<std::uint16_t>(c.r[a1].w[0]));
            cost(c, 1);
        }
        c.r[a2].d[0] = ld16(object + 916u);
        set32(c.r[a1], c.r[a2].w[0] * 768u);
        set32(c.r[v1], ld32(object + 940u) + c.r[a1].w[0]);
        cost(c, 6);
    }
    cost(c, 2);
    st32(object + 952u, c.r[v1].w[0]);
    cost(c, 2);
    return return_nothing(c);
}

// FUN_00154510: pone en 0 los 128 registros de 20 bytes en 0x511750 (u16 +0 y palabra +4), de a 8 por vuelta (punto de
// corte por vuelta), y la u16 a0+60. Al final a1 = 0x512150, a2 = 128 y v1 = 0. Confianza: alta en lo que hace.
bool clear_records_511750(Cpu &c) {
    li(c, a1, 0x00510000u + 5968u);
    li(c, a2, 0);
    cost(c, 3);
    for (;;) {
        const std::uint32_t block = c.r[a1].w[0];
        for (std::uint32_t i = 0; i < 8u; ++i) {
            st16(block + 20u * i, 0u);
            st32(block + 20u * i + 4u, 0u);
        }
        set32(c.r[a2], c.r[a2].w[0] + 8u);
        c.r[v1].d[0] = c.r[a2].sd[0] < 128 ? 1u : 0u;
        cost(c, 20);
        set32(c.r[a1], block + 160u);
        if (c.r[v1].d[0] == 0u) break;
        if (cut_point(c, 0x0015451Cu)) return true;
    }
    cost(c, 2);
    st16(argument(c, 0) + 60u, 0u);
    return return_nothing(c);
}

// ---- lote pc2-l12 ----

// file_id_variant_00154200: busca a0 en la tabla a1 de pares de palabras (id, variante) terminada en id 0 y devuelve la
// palabra a2 (u16) del par encontrado (0 = el id mismo, 1 = la variante); si no esta devuelve a0. a3 queda con el indice y
// v1 con el par (o el terminador). Punto de corte por vuelta. Confianza: media en el sentido de la variante.
bool file_id_variant(Cpu &c) {
    set32(c.r[v0], ld32(c.r[a1].w[0]));
    cost(c, 3);
    li(c, a3, 0);
    if (c.r[v0].d[0] != 0u) {
        move(c, v1, a1);
        cost(c, 1);
        for (;;) {
            set32(c.r[v0], ld32(c.r[v1].w[0]));
            cost(c, 3);
            if (c.r[a0].d[0] == c.r[v0].d[0]) {
                set32(c.r[v1], c.r[a1].w[0] + (c.r[a3].w[0] << 3));
                set32(c.r[v0], c.r[v1].w[0] + ((c.r[a2].w[0] & 0xFFFFu) << 2));
                cost(c, 7);
                set32(c.r[v0], ld32(c.r[v0].w[0]));
                cost(c, 2);
                return return_nothing(c);
            }
            set32(c.r[v1], c.r[v1].w[0] + 8u);
            set32(c.r[v0], ld32(c.r[v1].w[0]));
            cost(c, 4);
            const bool more = c.r[v0].d[0] != 0u;
            set32(c.r[a3], c.r[a3].w[0] + 1u);
            if (!more) break;
            if (cut_point(c, 0x00154210u)) return true;
        }
    }
    move(c, v0, a0);
    cost(c, 3);
    return return_nothing(c);
}

// FUN_00223900: pone en 1 el byte +57 de cada registro de 64 bytes de la lista (+12) del objeto, tantos como la cantidad u16
// +16. Al final a1 = 1, a2 = 64 * cantidad, a3 = cantidad y v1 = 0. Punto de corte por vuelta. Confianza: alta en lo que hace.
bool mark_records_57(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    c.r[v1].d[0] = ld16(object + 16u);
    c.r[at].d[0] = c.r[v1].d[0] > 0u ? 1u : 0u;
    cost(c, 4);
    li(c, a3, 0);
    if (c.r[at].d[0] != 0u) {
        li(c, a2, 0);
        li(c, a1, 1);
        cost(c, 2);
        for (;;) {
            set32(c.r[a3], c.r[a3].w[0] + 1u);
            set32(c.r[v1], ld32(object + 12u) + c.r[a2].w[0]);
            st8(c.r[v1].w[0] + 57u, 1u);
            c.r[v1].d[0] = c.r[a3].sd[0] < static_cast<std::int64_t>(ld16(object + 16u)) ? 1u : 0u;
            cost(c, 8);
            const bool more = c.r[v1].d[0] != 0u;
            set32(c.r[a2], c.r[a2].w[0] + 64u);
            if (!more) break;
            if (cut_point(c, 0x00223918u)) return true;
        }
    }
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote 14 (2026-12-14) ----

// file_request_by_id_00154C20: si a1 (id de archivo) no es 0 lo guarda en la peticion a0, la marca activa y le asigna la
// primera de las 128 ranuras de 20 bytes de 0x511750 con el u16 +0 en 0: la ranura queda con 1 en +0 y el id en +4, y la
// peticion con la ranura en +12 y terminada en 0. Si no hay ranura libre guarda 0 y escribe igual en las direcciones 0 y 4,
// como el original. Punto de corte por vuelta de la busqueda. Confianza: alta en lo que hace.
bool file_request_by_id_00154C20(Cpu &c) {
    constexpr std::uint32_t kSlots = 0x00510000u + 5968u;
    constexpr std::uint32_t kSlotSize = 20u;
    constexpr std::int64_t kSlotCount = 128;
    cost(c, 2);
    if (c.r[a1].d[0] != 0u) {
        const std::uint32_t request = c.r[a0].w[0];
        st32(request + peticion_archivo::id_archivo, c.r[a1].w[0]);
        st8(request + peticion_archivo::activa, 1u);
        c.r[a2].d[0] = 0u;
        li(c, a1, kSlots);
        cost(c, 6);
        for (;;) {
            const std::uint32_t used = ld16(c.r[a1].w[0]);
            cost(c, 3);
            if (used == 0u) {
                li(c, a1, c.r[a2].w[0] * kSlotSize);
                li(c, v1, kSlots + c.r[a1].w[0]);
                cost(c, 7);
                break;
            }
            set32(c.r[a2], c.r[a2].w[0] + 1u);
            li(c, a1, c.r[a1].w[0] + kSlotSize);
            cost(c, 4);
            if (c.r[a2].sd[0] >= kSlotCount) {
                c.r[v1].d[0] = 0u;
                cost(c, 1);
                break;
            }
            c.r[v1].d[0] = 1u;
            if (cut_point(c, 0x00154C40u)) return true;
        }
        const std::uint32_t slot = c.r[v1].w[0];
        st32(request + peticion_archivo::ranura, slot);
        li(c, a2, slot);
        li(c, v1, 1);
        li(c, a1, ld32(request + peticion_archivo::id_archivo));
        st32(slot + 4u, c.r[a1].w[0]);
        st16(slot, 1u);
        st8(request + peticion_archivo::terminada, 0u);
        cost(c, 7);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_001566E0: reubica una tabla de desplazamientos: con h = a0+964 (puntero), si la palabra h+12 es 0 suma h a cada una de
// las h+8 palabras desde h+16 que no sean 0 y pone h+12 en 1. Si ya estaba en 1 no hace nada (v1 queda en 1). a0 queda con
// la ultima entrada vista y a2 con la cuenta. Puntos de corte por vuelta y despues de cada reubicada. Confianza: alta en lo
// que hace.
bool relocate_offset_table_001566E0(Cpu &c) {
    lw(c, a1, a0, 964);
    const std::uint32_t header = c.r[a1].w[0];
    c.r[v1].d[0] = ld32(header + 12u) != 0u ? 1u : 0u;
    cost(c, 5);
    if (c.r[v1].d[0] != 0u) {
        cost(c, 2);
        return return_nothing(c);
    }
    cost(c, 3);
    lw(c, v1, a1, 8);
    c.r[at].d[0] = c.r[v1].d[0] != 0u ? 1u : 0u;
    c.r[a2].d[0] = 0u;
    cost(c, 4);
    if (c.r[at].d[0] != 0u) {
        for (;;) {
            const std::uint32_t entry = header + ((c.r[a2].w[0] & 0xFFFFu) << 2) + 16u;
            li(c, a0, entry);
            set32(c.r[v1], ld32(entry));
            cost(c, 7);
            if (c.r[v1].d[0] != 0u) {
                li(c, v1, header + c.r[v1].w[0]);
                cost(c, 3);
                st32(entry, c.r[v1].w[0]);
                if (cut_point(c, 0x00156730u)) return true;
            } else {
                cost(c, 1);
            }
            c.r[a2].d[0] = (c.r[a2].w[0] + 1u) & 0xFFFFu;
            lw(c, v1, a1, 8);
            c.r[v1].d[0] = c.r[a2].d[0] < c.r[v1].d[0] ? 1u : 0u;
            cost(c, 6);
            if (c.r[v1].d[0] == 0u) break;
            if (cut_point(c, 0x00156710u)) return true;
        }
    }
    li(c, v1, 1);
    st32(header + 12u, 1u);
    cost(c, 6);
    return return_nothing(c);
}

// FUN_0034B0B0: avanza una pista de claves con el paso f12. Campos: +4 tiempo, +8 espera, +12 indice u16, +14 cantidad u16,
// +16 valor u16; [a0] + 28 apunta a las claves de 8 bytes ({u16 valor, float tiempo en +4}). Con espera > 0 la descuenta y,
// si se agota, pasa el sobrante al tiempo. Si no, suma f12 al tiempo, toma el valor de la clave actual y avanza el indice
// mientras el tiempo supere el de la clave; si llega al final, el valor queda en 5. Confianza: alta en lo que hace.
bool advance_key_track_0034B0B0(Cpu &c) {
    const std::uint32_t track = argument(c, 0);
    const auto finish = [&c](std::uint32_t resume_cut) {
        if (resume_cut != 0u && cut_point(c, resume_cut)) return true;
        cost(c, 4);
        return return_nothing(c);
    };
    constexpr std::uint32_t kEnd = 0x0034B138u;
    c.f[1] = ld32(track + 8u);
    c.f[0] = 0u;
    fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
    cost(c, 6);
    if (!(c.fcr31 & kFpuCondition)) {
        c.f[1] = fp::ee::sub(c.fcr31, c.f[1], c.f[12]);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        cost(c, 4);
        st32(track + 8u, c.f[1]);
        if (c.fcr31 & kFpuCondition) {
            c.f[0] = fp::ee::sub(c.fcr31, ld32(track + 4u), c.f[1]);
            cost(c, 4);
            st32(track + 4u, c.f[0]);
        }
        return finish(kEnd);
    }
    c.r[a1].d[0] = ld16(track + 12u);
    c.r[v1].d[0] = ld16(track + 14u);
    c.r[at].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
    cost(c, 5);
    if (c.r[at].d[0] == 0u) return finish(0u);
    const std::uint32_t keys = ld32(ld32(track) + 28u);
    li(c, v1, keys);
    li(c, a1, c.r[a1].w[0] << 3);
    c.f[0] = fp::ee::add(c.fcr31, ld32(track + 4u), c.f[12]);
    li(c, a2, keys + c.r[a1].w[0]);
    st32(track + 4u, c.f[0]);
    c.r[v1].d[0] = ld16(c.r[a2].w[0]);
    st16(track + 16u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    cost(c, 9);
    for (;;) {
        c.r[a1].d[0] = ld16(track + 14u);
        c.r[v1].d[0] = ld16(track + 12u);
        c.r[at].d[0] = c.r[v1].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
        cost(c, 5);
        if (c.r[at].d[0] == 0u) break;
        c.f[1] = ld32(track + 4u);
        c.f[0] = ld32(c.r[a2].w[0] + 4u);
        fpu_compare(c, fp::key(c.f[1]) <= fp::key(c.f[0]));
        cost(c, 5);
        if (c.fcr31 & kFpuCondition) break;
        li(c, v1, c.r[v1].w[0] + 1u);
        li(c, a2, c.r[a2].w[0] + 8u);
        cost(c, 4);
        st16(track + 12u, static_cast<std::uint16_t>(c.r[v1].w[0]));
        if (cut_point(c, 0x0034B100u)) return true;
    }
    c.r[v1].d[0] = c.r[v1].sd[0] < c.r[a1].sd[0] ? 1u : 0u;
    cost(c, 3);
    if (c.r[v1].d[0] == 0u) {
        li(c, v1, 5);
        cost(c, 3);
        st16(track + 16u, 5u);
    }
    return finish(kEnd);
}

// FUN_0034B6C0: busca la clave u16 [a1] en la tabla ordenada de a0 + 8 (cantidad u16 en +2) con busqueda binaria (primer
// elemento >= clave). Si la encuentra y hay datos en a0 + 24, guarda el indice en +0 (si es menor que la cantidad) y devuelve
// [+24] + [+0] * 768; si no, devuelve 0. Registros de trabajo como el original. Confianza: alta en lo que hace.
bool find_sorted_u16_entry_768_0034B6C0(Cpu &c) {
    const std::uint32_t table = argument(c, 0);
    lw(c, t0, a0, 8);
    cost(c, 3);
    if (c.r[t0].d[0] == 0u) {
        c.r[v0].d[0] = 0u;
        cost(c, 3);
        return return_nothing(c);
    }
    c.r[a3].d[0] = ld16(table + 2u);
    c.r[t2].d[0] = 0u;
    c.r[at].d[0] = c.r[a3].sd[0] > 0 ? 1u : 0u;
    move(c, t1, a3);
    move(c, v1, a3);
    cost(c, 6);
    if (c.r[at].d[0] != 0u) {
        c.r[a2].d[0] = ld16(c.r[a1].w[0]);
        cost(c, 1);
        for (;;) {
            li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v1].w[0] + (c.r[t2].w[0] & 0xFFFFu)) >> 1));
            c.r[v1].d[0] = c.r[v0].d[0] & 0xFFFFu;
            c.r[v0].d[0] = ld16(c.r[t0].w[0] + (c.r[v1].w[0] << 1));
            c.r[at].d[0] = c.r[v0].sd[0] < c.r[a2].sd[0] ? 1u : 0u;
            cost(c, 10);
            if (c.r[at].d[0] != 0u) {
                li(c, v0, c.r[v1].w[0] + 1u);
                c.r[t2].d[0] = c.r[v0].d[0] & 0xFFFFu;
                cost(c, 3);
            } else {
                move(c, t1, v1);
                cost(c, 2);
            }
            c.r[v1].d[0] = c.r[t1].d[0] & 0xFFFFu;
            c.r[v0].d[0] = (c.r[t2].d[0] & 0xFFFFu) < c.r[v1].d[0] ? 1u : 0u;
            cost(c, 5);
            if (c.r[v0].d[0] == 0u) break;
            if (cut_point(c, 0x0034B6E8u)) return true;
        }
        cost(c, 1);
    }
    c.r[v1].d[0] = c.r[t2].d[0] & 0xFFFFu;
    c.r[a1].d[0] = ld16(c.r[a1].w[0]);
    c.r[v0].d[0] = ld16(c.r[t0].w[0] + (c.r[v1].w[0] << 1));
    cost(c, 7);
    if (c.r[a1].d[0] != c.r[v0].d[0]) {
        c.r[v0].d[0] = 0u;
        cost(c, 3);
        return return_nothing(c);
    }
    lw(c, v0, a0, 24);
    cost(c, 3);
    if (c.r[v0].d[0] == 0u) {
        cost(c, 2);
        if (cut_point(c, 0x0034B790u)) return true;
    } else {
        c.r[at].d[0] = c.r[v1].sd[0] < c.r[a3].sd[0] ? 1u : 0u;
        cost(c, 3);
        if (c.r[at].d[0] != 0u) {
            st16(table, static_cast<std::uint16_t>(c.r[t2].w[0]));
            cost(c, 1);
        }
        c.r[a1].d[0] = ld16(table);
        li(c, v1, c.r[a1].w[0] * 3u << 8);
        li(c, v0, ld32(table + 24u) + c.r[v1].w[0]);
        cost(c, 6);
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_00263410: suma f12 al float +72 de cada entrada de 80 bytes de [a0 + 696] (cantidad u16 en +702) y lo devuelve al
// rango [0, 180): resta 180 si llego a 180 y suma 180 si quedo negativo. Relee el puntero de la tabla en cada paso, como el
// original. Quedan f1 = 0.0 y f2 = 180.0. Confianza: alta en lo que hace; que sean angulos es una suposicion.
bool wrap_floats_72_by_180_00263410(Cpu &c) {
    constexpr std::uint32_t kEntrySize = 80u;
    constexpr std::uint32_t k180 = 0x43340000u;
    const std::uint32_t self = argument(c, 0);
    const auto entry_value = [&c]() {
        lw(c, v1, a0, 696);
        li(c, a1, c.r[v1].w[0] + c.r[a2].w[0]);
        c.f[0] = ld32(c.r[a1].w[0] + 72u);
        li(c, v1, c.r[a1].w[0] + 72u);
    };
    c.r[v1].d[0] = ld16(self + 702u);
    c.r[at].d[0] = c.r[v1].sd[0] > 0 ? 1u : 0u;
    c.r[a3].d[0] = 0u;
    cost(c, 4);
    if (c.r[at].d[0] != 0u) {
        li(c, v1, k180);
        c.r[a2].d[0] = 0u;
        c.f[1] = 0u;
        c.f[2] = k180;
        cost(c, 4);
        for (;;) {
            lw(c, v1, a0, 696);
            li(c, v1, c.r[v1].w[0] + c.r[a2].w[0]);
            st32(c.r[v1].w[0] + 72u, fp::ee::add(c.fcr31, ld32(c.r[v1].w[0] + 72u), c.f[12]));
            entry_value();
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[2]));
            cost(c, 11);
            if (!(c.fcr31 & kFpuCondition)) {
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[2]);
                cost(c, 3);
                st32(c.r[v1].w[0], c.f[0]);
                if (cut_point(c, 0x00263460u)) return true;
            } else {
                cost(c, 1);
            }
            entry_value();
            fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
            cost(c, 6);
            if (c.fcr31 & kFpuCondition) {
                c.f[0] = fp::ee::add(c.fcr31, c.f[0], c.f[2]);
                cost(c, 3);
                st32(c.r[v1].w[0], c.f[0]);
                if (cut_point(c, 0x00263478u)) return true;
            }
            c.r[v1].d[0] = ld16(self + 702u);
            li(c, a3, c.r[a3].w[0] + 1u);
            c.r[v1].d[0] = c.r[a3].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
            cost(c, 5);
            li(c, a2, c.r[a2].w[0] + kEntrySize);
            if (c.r[v1].d[0] == 0u) break;
            if (cut_point(c, 0x00263430u)) return true;
        }
        cost(c, 1);
    }
    cost(c, 4);
    return return_nothing(c);
}
}  // namespace clean
