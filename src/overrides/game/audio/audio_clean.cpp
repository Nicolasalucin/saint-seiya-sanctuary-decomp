// Version limpia de funciones del modulo audio (ver la explicacion en overrides_clean.cpp). Se incluye desde
// overrides_clean.cpp dentro de su espacio de nombres; usa sus ayudantes y los de los modulos incluidos antes.
// Sin evidencia de que es cada objeto, los nombres dicen lo que hace la funcion y la direccion queda como FUN_xxxxxxxx.

namespace clean {

// FUN_001CFCF0: pone en 0 la palabra a0+36 y el byte a0+42. Confianza: alta.
bool clear_36_and_byte_42(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 36u, 0u);
    cost(c, 3);
    st8(object + 42u, 0u);
    return return_nothing(c);
}

// Palabra global en high+low (lui + sw/lw con desplazamiento menor que 0x8000). FUN_002BC478 guarda a0 en 0x3E0D7C
// (v0 queda con la parte alta) y FUN_002BC488 la lee (v1 queda con la parte alta). Confianza: alta.
bool set_static_word(Cpu &c, std::uint32_t high, std::uint32_t low) {
    li(c, v0, high);
    cost(c, 3);
    st32(high + low, argument(c, 0));
    return return_nothing(c);
}
bool get_static_word(Cpu &c, std::uint32_t high, std::uint32_t low) {
    li(c, v1, high);
    cost(c, 3);
    return return_word(c, ld32(high + low));
}

// FUN_002BC1F0: suma 1 al contador global 0x3E0D5C (v1 queda con el valor nuevo) y devuelve 0. Confianza: alta.
bool count_global_3e0d5c(Cpu &c) {
    constexpr std::uint32_t counter = 0x003E0D5Cu;
    c.r[v0].d[0] = 0;
    set32(c.r[v1], ld32(counter) + 1u);
    cost(c, 7);
    st32(counter, c.r[v1].w[0]);
    return return_nothing(c);
}

// FUN_002BC540: suma a2 a las palabras a0+140 (queda en v0) y a0+136 (queda en v1). Confianza: alta.
bool advance_136_and_140_002BC540(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t step = argument(c, 2);
    set32(c.r[v0], ld32(object + 140u) + step);
    set32(c.r[v1], ld32(object + 136u) + step);
    st32(object + 140u, c.r[v0].w[0]);
    cost(c, 7);
    st32(object + 136u, c.r[v1].w[0]);
    return return_nothing(c);
}

// FUN_001CEDE0: constructor; fija la vtable 0x4BF948 en +8, pone en 0 las palabras +0 y +4 y devuelve a0.
// Confianza: alta.
bool construct_4bf948(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 8u, 0x004BF948u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    cost(c, 7);
    return return_self(c);
}

// FUN_001CEDB0: constructor; fija la vtable 0x4BF958 en +36 y pone en 0 las palabras +0 a +12. Devuelve a0.
// Confianza: alta.
bool construct_4bf958(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object + 36u, 0x004BF958u);
    for (std::uint32_t offset = 0; offset <= 12u; offset += 4u)
        st32(object + offset, 0u);
    cost(c, 9);
    return return_self(c);
}

// FUN_0021F8D0: pone -1 en las palabras +0 y +4 (v1 queda con -1), 0 en la palabra +8 y en el byte +12. Devuelve
// a0. Confianza: alta.
bool reset_pair_minus_one_0021F8D0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 0xFFFFFFFFu);
    st32(object, 0xFFFFFFFFu);
    st32(object + 4u, 0xFFFFFFFFu);
    st32(object + 8u, 0u);
    cost(c, 7);
    st8(object + 12u, 0u);
    return return_self(c);
}


// FUN_001CCE80: u16 a0+26 = a1, u16 a0+24 = 0, palabras a0+32 a a0+60 en 0 y byte a0+64 = 0. Confianza: alta.
bool reset_channel_26(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 26u, static_cast<std::uint16_t>(argument(c, 1)));
    st16(object + 24u, 0u);
    for (std::uint32_t offset = 32u; offset <= 60u; offset += 4u) st32(object + offset, 0u);
    cost(c, 12);
    st8(object + 64u, 0u);
    return return_nothing(c);
}


// sound_bank_construct_001CCFA0: constructor: tabla virtual 0x4BF930 en +68, palabras +0 y +4 = -1, +8 y +12 = 0, mitad +20 = 0,
// byte +65 = 0 y en la mitad +22 el contador global gp-32000 << 8, que despues incrementa. Devuelve a0 (v1 queda en el contador
// nuevo). Confianza: alta en lo que hace.
bool sound_bank_construct(Cpu &c) {
    const std::uint32_t bank = argument(c, 0);
    const std::uint32_t counter = reg(c, gp) - 32000u;
    st32(bank + 68u, 0x004C0000u - 1744u);
    st32(bank, 0xFFFFFFFFu);
    st32(bank + 4u, 0xFFFFFFFFu);
    st32(bank + 8u, 0u);
    st32(bank + 12u, 0u);
    st16(bank + 20u, 0u);
    st8(bank + 65u, 0u);
    st16(bank + 22u, static_cast<std::uint16_t>(static_cast<std::uint32_t>(ld16(counter)) << 8));
    li(c, v1, static_cast<std::uint32_t>(ld16(counter)) + 1u);
    cost(c, 18);
    st16(counter, static_cast<std::uint16_t>(c.r[v1].w[0]));
    return return_self(c);
}


// ---- lote pc2-l12 ----

// FUN_002BAB10: +196 = a1 y +200 = a1 / 1536 (division entera con signo; lo/hi quedan como en el original, v0 = 1536 y v1 =
// el cociente). Confianza: alta en lo que hace; media en que 1536 sean muestras por bloque.
bool set_value_and_blocks_1536_002BAB10(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t value = c.r[a1].w[0];
    li(c, v0, 1536);
    st32(object + 196u, value);
    mmi::div(c, 0, value, 1536u);
    c.r[v1].d[0] = c.lo.d[0];
    cost(c, 8);
    st32(object + 200u, c.r[v1].w[0]);
    return return_nothing(c);
}

// FUN_002B85D0: v0 = direccion del 0 final de la cadena a0 (a0 queda un byte despues). Punto de corte por byte.
// Confianza: alta en lo que hace.
bool find_string_end_002B85D0(Cpu &c) {
    for (;;) {
        c.r[v0].d[0] = ld8(c.r[a0].w[0]);
        cost(c, 7);
        const bool more = c.r[v0].d[0] != 0u;
        set32(c.r[a0], c.r[a0].w[0] + 1u);
        if (!more) break;
        if (cut_point(c, 0x002B85D0u)) return true;
    }
    cost(c, 2);
    set32(c.r[v0], c.r[a0].w[0] - 1u);
    return return_nothing(c);
}

// ---- lote 14 (2026-12-14) ----

// FUN_001CC4C0: prepara la entrada a0 desde la fuente a1: copia las palabras +0 y +4 y el u16 +26, pone +20 en 7, +24 en 0,
// las palabras +32 a +60 en 0, el byte +64 en 0 y el +65 en 1. v1 queda en 7. Confianza: alta en lo que hace.
bool reset_entry_from_source_001CC4C0(Cpu &c) {
    const std::uint32_t entry = argument(c, 0);
    const std::uint32_t source = argument(c, 1);
    st8(entry + 65u, 1u);
    st32(entry, ld32(source));
    st32(entry + 4u, ld32(source + 4u));
    st16(entry + 26u, ld16(source + 26u));
    st16(entry + 20u, 7u);
    st16(entry + 24u, 0u);
    for (std::uint32_t at = 32u; at <= 60u; at += 4u) st32(entry + at, 0u);
    st8(entry + 64u, 0u);
    li(c, v1, 7);
    cost(c, 21);
    return return_nothing(c);
}

// FUN_002B7BC0: estado del bloque global 0x3E0280 (palabra de banderas en +0): con el bit 3 devuelve -1 si tambien tiene el
// bit 5 o -2 si no; si el u16 +1024 es negativo devuelve -3; si no devuelve 1 cuando falta el bit 5 (0 si esta) y, si a0 no
// es nulo, guarda en *a0 la palabra +1028. v0 y v1 quedan con el resultado. Confianza: alta en lo que hace; el sentido de
// los bits no esta visto.
bool query_status_3e0280(Cpu &c) {
    constexpr std::uint32_t kState = 0x003E0000u + 640u;
    const std::uint32_t flags = ld32(kState);
    std::int32_t result;
    int cycles = 6;
    if ((flags & 8u) != 0u) {
        result = (flags & 32u) != 0u ? -1 : -2;
        cycles += 4;
    } else if (static_cast<std::int16_t>(ld16(kState + 1024u)) < 0) {
        result = -3;
        cycles += 3;
    } else {
        result = static_cast<std::int32_t>(((flags >> 5) ^ 1u) & 1u);
        cycles += 7;
        const std::uint32_t out = argument(c, 0);
        if (c.r[a0].d[0] != 0u) {
            st32(out, ld32(kState + 1028u));
            cycles += 2;
        }
    }
    li(c, v1, static_cast<std::uint32_t>(result));
    cost(c, cycles + 2);
    return return_unsigned(c, c.r[v1].d[0]);
}

// FUN_002B8B88: busca en las entradas de 52 bytes del bloque 0x3E0280 (puntero en +248, cuenta en +256) la primera con el
// byte +0 en 0, la marca con 1 y la devuelve (0 si no hay). a0 queda con el desplazamiento siguiente, a2 con el indice, a1
// con el bloque y t0 en 1. Punto de corte por vuelta. Confianza: alta en lo que hace.
bool claim_free_entry_52(Cpu &c) {
    constexpr std::uint32_t kState = 0x003E0000u + 640u;
    c.r[a2].d[0] = 0u;
    li(c, v1, kState);
    lw(c, v0, v1, 256);
    c.r[a3].d[0] = 0u;
    cost(c, 6);
    if (c.r[v0].sd[0] > 0) {
        move(c, a1, v1);
        li(c, t0, 1);
        c.r[a0].d[0] = 0u;
        lw(c, v0, a1, 248);
        cost(c, 4);
        for (;;) {
            li(c, v1, c.r[a0].w[0] + c.r[v0].w[0]);
            c.r[v0].d[0] = ld8(c.r[v1].w[0]);
            li(c, a0, c.r[a0].w[0] + 52u);
            cost(c, 4);
            if (c.r[v0].d[0] == 0u) {
                move(c, a3, v1);
                cost(c, 3);
                st8(c.r[a3].w[0], 1u);
                break;
            }
            lw(c, v0, a1, 256);
            set32(c.r[a2], c.r[a2].w[0] + 1u);
            c.r[v0].d[0] = c.r[a2].sd[0] < c.r[v0].sd[0] ? 1u : 0u;
            cost(c, 5);
            if (c.r[v0].d[0] == 0u) break;
            lw(c, v0, a1, 248);
            if (cut_point(c, 0x002B8BB0u)) return true;
        }
    }
    cost(c, 2);
    return return_unsigned(c, c.r[a3].d[0]);
}

// FUN_0021F9E0: busca en la tabla de a0 + 136 (entradas de 16 bytes, cuenta u16 en +132) la primera entrada cuyo id (+0,
// palabra con signo) sea a1 y que tenga el byte +12 en 0; lo pone en 1 y devuelve 1. Si no hay, devuelve 0. Registros de
// trabajo como el original (t0 cuenta, t1 indice, a2 entrada, a0 = entrada + 12 al revisarla). Confianza: alta.
bool claim_entry_by_id_16(Cpu &c) {
    c.r[t0].d[0] = ld16(argument(c, 0) + 132u);
    c.r[v0].d[0] = 0u;
    c.r[at].d[0] = c.r[t0].sd[0] > 0 ? 1u : 0u;
    c.r[t1].d[0] = 0u;
    cost(c, 5);
    if (c.r[at].d[0] != 0u) {
        lw(c, a3, a0, 136);
        cost(c, 1);
        for (;;) {
            li(c, v1, (c.r[t1].w[0] & 0xFFFFu) << 4);
            li(c, a2, c.r[a3].w[0] + c.r[v1].w[0]);
            li(c, v1, ld32(c.r[a2].w[0]));
            cost(c, 6);
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                c.r[v1].d[0] = ld8(c.r[a2].w[0] + 12u);
                li(c, a0, c.r[a2].w[0] + 12u);
                cost(c, 3);
                if (c.r[v1].d[0] == 0u) {
                    li(c, v1, 1);
                    c.r[v0].d[0] = 1u;
                    cost(c, 4);
                    st8(c.r[a0].w[0], 1u);
                    break;
                }
            }
            c.r[t1].d[0] = (c.r[t1].w[0] + 1u) & 0xFFFFu;
            c.r[v1].d[0] = c.r[t1].sd[0] < c.r[t0].sd[0] ? 1u : 0u;
            cost(c, 5);
            if (c.r[v1].d[0] == 0u) break;
            if (cut_point(c, 0x0021F9F8u)) return true;
        }
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_001CC440: arma la clave ([a0] << 16) + (a1 & 0xFFFF) y, por cada palabra de a0 + 32 (cuenta u16 en +26) igual a la
// clave, prende el bit de su indice en el byte +64. Registros de trabajo como el original. Confianza: alta en lo que hace.
bool mark_matching_keys_byte_64(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    li(c, a2, ld32(self) << 16);
    c.r[a1].d[0] &= 0xFFFFu;
    c.r[v1].d[0] = ld16(self + 26u);
    c.r[t1].d[0] = 0u;
    c.r[at].d[0] = c.r[v1].sd[0] > 0 ? 1u : 0u;
    li(c, a3, c.r[a2].w[0] + c.r[a1].w[0]);
    cost(c, 8);
    if (c.r[at].d[0] != 0u) {
        move(c, t0, a0);
        li(c, a2, 1);
        cost(c, 2);
        for (;;) {
            lw(c, v1, t0, 32);
            cost(c, 3);
            if (c.r[v1].d[0] == c.r[a3].d[0]) {
                c.r[a1].d[0] = (1u << (c.r[t1].w[0] & 31u)) & 0xFFu;
                c.r[v1].d[0] = ld8(self + 64u) | c.r[a1].d[0];
                cost(c, 6);
                st8(self + 64u, static_cast<std::uint8_t>(c.r[v1].w[0]));
                if (cut_point(c, 0x001CC478u)) return true;
            } else {
                cost(c, 1);
            }
            c.r[v1].d[0] = ld16(self + 26u);
            li(c, t1, c.r[t1].w[0] + 1u);
            c.r[v1].d[0] = c.r[t1].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
            cost(c, 5);
            li(c, t0, c.r[t0].w[0] + 4u);
            if (c.r[v1].d[0] == 0u) break;
            if (cut_point(c, 0x001CC468u)) return true;
        }
        cost(c, 1);
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_001CFC70: con a1 != 0 lo guarda en a0 + 32 y recorre sus entradas (cuenta en [a1 + 4], datos desde a1 + 16, cada una
// de [entrada + 8] bytes): escribe el puntero de cada una en a0 + 0, + 4, ... y prende en el u16 +40 el bit de su primera
// palabra. Mantiene el orden de lecturas y escrituras del original. Confianza: alta en lo que hace.
bool attach_entries_mark_bits_40(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    cost(c, 2);
    if (c.r[a1].d[0] != 0u) {
        st32(self + 32u, c.r[a1].w[0]);
        lw(c, v1, a0, 32);
        li(c, t2, c.r[v1].w[0] + 16u);
        lw(c, v1, v1, 4);
        c.r[at].d[0] = c.r[v1].sd[0] > 0 ? 1u : 0u;
        c.r[t1].d[0] = 0u;
        cost(c, 7);
        if (c.r[at].d[0] != 0u) {
            move(c, t0, a0);
            li(c, a2, 1);
            cost(c, 2);
            for (;;) {
                st32(c.r[t0].w[0], c.r[t2].w[0]);
                li(c, t1, c.r[t1].w[0] + 1u);
                li(c, a3, ld32(c.r[t0].w[0]));
                c.r[v1].d[0] = ld16(self + 40u);
                const std::uint32_t bit = ld32(c.r[a3].w[0]) & 31u;
                li(c, t0, c.r[t0].w[0] + 4u);
                c.r[a1].d[0] = (1u << bit) & 0xFFFFu;
                c.r[v1].d[0] |= c.r[a1].d[0];
                st16(self + 40u, static_cast<std::uint16_t>(c.r[v1].w[0]));
                lw(c, v1, a0, 32);
                lw(c, a1, a3, 8);
                lw(c, v1, v1, 4);
                c.r[v1].d[0] = c.r[t1].sd[0] < c.r[v1].sd[0] ? 1u : 0u;
                cost(c, 16);
                li(c, t2, c.r[t2].w[0] + c.r[a1].w[0]);
                if (c.r[v1].d[0] == 0u) break;
                if (cut_point(c, 0x001CFC9Cu)) return true;
            }
            cost(c, 1);
        }
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_002B7C18: lee el estado de 0x3E0280. Con el bit 3 prendido devuelve -1 (bit 5 prendido) o -2. Si no, mira el u16 con
// signo de 0x3E0680: negativo devuelve -3; si no, copia los 32 bytes de 0x3E0680 a a0 y devuelve 1 si el bit 5 esta apagado
// (0 si esta prendido). v1 queda igual que v0. Confianza: alta en lo que hace; el significado de los bits no se conoce.
bool read_status_entry_3e0280(Cpu &c) {
    constexpr std::uint32_t kStatus = 0x003E0000u + 640u;
    constexpr std::uint32_t kEntry = kStatus + 1024u;
    const std::uint32_t to = argument(c, 0);
    const std::uint32_t status = ld32(kStatus);
    std::uint32_t result;
    cost(c, 6);
    if ((status & 8u) != 0u) {
        result = (status & 32u) != 0u ? 0xFFFFFFFFu : 0xFFFFFFFEu;
        cost(c, 4);
    } else if (static_cast<std::int16_t>(ld16(kEntry)) < 0) {
        result = 0xFFFFFFFDu;
        cost(c, 3);
    } else {
        // Copia no alineada de 4 palabras dobles con ldl/ldr y sdl/sdr, como el original (escriben la palabra doble entera).
        constexpr int kScratch[4] = {a2, a3, t0, t1};
        for (std::uint32_t i = 0; i < 4u; ++i) {
            ldl(c.r[kScratch[i]], kEntry + i * 8u + 7u);
            ldr(c.r[kScratch[i]], kEntry + i * 8u);
        }
        for (std::uint32_t i = 0; i < 4u; ++i) {
            sdl(c.r[kScratch[i]], to + i * 8u + 7u);
            sdr(c.r[kScratch[i]], to + i * 8u);
        }
        result = ((static_cast<std::uint32_t>(static_cast<std::int32_t>(status) >> 5)) ^ 1u) & 1u;
        cost(c, 3 + 19);
    }
    li(c, v0, result);
    li(c, v1, result);
    cost(c, 2);
    return return_nothing(c);
}

// Mira si los bytes en at y at + 1 son el par {11, 119} o {119, 11}. Deja en v1 el segundo valor esperado, como el original.
static bool bytes_are_pair_11_119(Cpu &c, std::uint32_t at) {
    const std::uint32_t first = ld8(at);
    if (first == 11u) {
        li(c, v1, 119u);
        cost(c, 4);
        if (ld8(at + 1u) == 119u) {
            cost(c, 2);
            return true;
        }
        cost(c, 3);
        return false;
    }
    cost(c, 2);
    if (first == 119u) {
        li(c, v1, 11u);
        cost(c, 4);
        if (ld8(at + 1u) == 11u) {
            cost(c, 2);
            return true;
        }
        cost(c, 1);
    }
    return false;
}

// FUN_002BAC40: devuelve 1 si los bytes +0/+1 o +16/+17 de a0 son el par {11, 119} en cualquier orden, si no 0.
// Confianza: alta en lo que hace; que marcan esos valores no se conoce.
bool has_pair_11_119_002BAC40(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    cost(c, 5);
    if (bytes_are_pair_11_119(c, self)) {
        li(c, v0, 1u);
        return return_nothing(c);
    }
    cost(c, 3);
    if (bytes_are_pair_11_119(c, self + 16u)) {
        li(c, v0, 1u);
        return return_nothing(c);
    }
    cost(c, 2);
    c.r[v0].d[0] = 0u;
    return return_nothing(c);
}

// FUN_002B9258: pone en cero a1 bytes desde a0: bloques de 32 bytes, luego uno de 16 si el bit 4 esta prendido y luego los
// bytes que quedan (a1 & 15). a0 avanza y v0 termina en 0, como el original. Confianza: alta en lo que hace.
bool clear_bytes_002B9258(Cpu &c) {
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a1].w[0]) >> 5));
    cost(c, 3);
    if (c.r[v0].d[0] != 0u) {
        cost(c, 1);
        for (;;) {
            li(c, v0, c.r[v0].w[0] - 1u);
            for (std::uint32_t off = 0; off < 32u; off += 8u) st64(c.r[a0].w[0] + off, 0u);
            cost(c, 7);
            li(c, a0, c.r[a0].w[0] + 32u);
            if (c.r[v0].d[0] == 0u) break;
            if (cut_point(c, 0x002B9268u)) return true;
        }
        cost(c, 1);
    }
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[a1].w[0]) >> 4));
    c.r[v0].d[0] &= 1u;
    cost(c, 3);
    if (c.r[v0].d[0] != 0u) {
        cost(c, 1);
        for (;;) {
            li(c, v0, c.r[v0].w[0] - 1u);
            for (std::uint32_t off = 0; off < 16u; off += 4u) st32(c.r[a0].w[0] + off, 0u);
            cost(c, 7);
            li(c, a0, c.r[a0].w[0] + 16u);
            if (c.r[v0].d[0] == 0u) break;
            if (cut_point(c, 0x002B9298u)) return true;
        }
        cost(c, 1);
    }
    c.r[v0].d[0] = c.r[a1].d[0] & 15u;
    cost(c, 2);
    while (c.r[v0].d[0] != 0u) {
        li(c, v0, c.r[v0].w[0] - 1u);
        st8(c.r[a0].w[0], 0u);
        cost(c, 7);
        li(c, a0, c.r[a0].w[0] + 1u);
        if (c.r[v0].d[0] != 0u && cut_point(c, 0x002B92C0u)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_002BAB90: si [a0 + 192] no es cero, carga valores fijos en la estructura de a0 (48000 en +20, 1536 en +16 y +88, 127 en
// +15 y +84, 15 en el u16 +152, 0x7FFFFFFF en +24), copia +60/+64/+68 a +92/+96/+100, pone en cero los contadores y devuelve
// 1; si no, devuelve 0. Confianza: alta en lo que hace; que 48000 sea una frecuencia de muestreo es una suposicion.
bool init_channel_48000(Cpu &c) {
    const std::uint32_t self = argument(c, 0);
    li(c, v1, ld32(self + 192u));
    c.r[v0].d[0] = 0u;
    cost(c, 4);
    if (c.r[v1].d[0] != 0u) {
        li(c, v1, 0x7FFFFFFFu);
        const std::uint32_t copied[3] = {ld32(self + 60u), ld32(self + 64u), ld32(self + 68u)};
        st8(self + 14u, 1u);
        st8(self + 13u, 16u);
        st32(self + 24u, 0x7FFFFFFFu);
        st8(self + 15u, 127u);
        st16(self + 152u, 15u);
        st32(self + 80u, 1u);
        st32(self + 84u, 127u);
        st32(self + 88u, 1536u);
        st32(self + 92u, copied[0]);
        st32(self + 96u, copied[1]);
        st32(self + 100u, copied[2]);
        st32(self + 136u, 0u);
        st16(self + 2u, 1u);
        st32(self + 16u, 1536u);
        st32(self + 140u, 0u);
        st16(self + 28u, 0u);
        st16(self + 36u, 0u);
        st16(self + 38u, 0u);
        st32(self + 32u, 0u);
        st32(self + 40u, 0u);
        st32(self + 44u, 0u);
        st32(self + 48u, 0u);
        st32(self + 52u, 0u);
        st32(self + 20u, 48000u);
        li(c, v0, 1u);
        cost(c, 38);
    }
    cost(c, 2);
    return return_nothing(c);
}

// Limite del valor +36: [dueno + 8] si a0 tiene dueno en +32, si no 0. Deja el dueno en v1 y el limite en f1.
static void load_limit_36(Cpu &c) {
    lw(c, v1, a0, 32);
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        cost(c, 2);
        c.f[1] = ld32(c.r[v1].w[0] + 8u);
    } else {
        c.f[1] = 0u;
        cost(c, 1);
    }
}

// FUN_001CFBA0: si a0 tiene dueno en +32, suma 0.5 * [a1] al float +36. Con el byte +42 en 0 lo limita al tope [dueno + 8];
// si no, le resta el tope mientras no quede por debajo (vuelta). Registros de trabajo como el original.
// Confianza: alta en lo que hace.
bool advance_float_36(Cpu &c) {
    constexpr std::uint32_t kHalf = 0x3F000000u;
    lw(c, v1, a0, 32);
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        c.f[0] = ld32(c.r[a0].w[0] + 36u);
        li(c, v1, kHalf);
        c.f[2] = ld32(c.r[a1].w[0]);
        c.f[1] = 0u;
        c.f[3] = kHalf;
        c.facc = fp::ee::add(c.fcr31, c.f[1], c.f[0]);
        c.f[0] = fp::ee::madd(c.fcr31, c.facc, c.f[3], c.f[2]);
        st32(c.r[a0].w[0] + 36u, c.f[0]);
        c.r[v1].d[0] = ld8(c.r[a0].w[0] + 42u);
        cost(c, 11);
        if (c.r[v1].d[0] == 0u) {
            lw(c, v1, a0, 32);
            cost(c, 3);
            if (c.r[v1].d[0] != 0u) {
                c.f[1] = ld32(c.r[v1].w[0] + 8u);
                cost(c, 1);
            }
            c.f[0] = ld32(c.r[a0].w[0] + 36u);
            fpu_compare(c, fp::key(c.f[0]) <= fp::key(c.f[1]));
            cost(c, 4);
            if ((c.fcr31 & kFpuCondition) == 0u) {
                cost(c, 2);
                if (c.r[v1].d[0] != 0u) {
                    cost(c, 2);
                    c.f[0] = ld32(c.r[v1].w[0] + 8u);
                } else {
                    c.f[0] = 0u;
                    cost(c, 1);
                }
                st32(c.r[a0].w[0] + 36u, c.f[0]);
                cost(c, 3);
            }
        } else {
            for (;;) {
                load_limit_36(c);
                c.f[0] = ld32(c.r[a0].w[0] + 36u);
                fpu_compare(c, fp::key(c.f[0]) < fp::key(c.f[1]));
                cost(c, 4);
                if ((c.fcr31 & kFpuCondition) != 0u) break;
                cost(c, 2);
                if (c.r[v1].d[0] == 0u) {
                    c.f[1] = 0u;
                    cost(c, 3);
                    c.f[0] = ld32(c.r[a0].w[0] + 36u);
                    if (cut_point(c, 0x001CFC50u)) return true;
                } else {
                    c.f[1] = ld32(c.r[v1].w[0] + 8u);
                    c.f[0] = ld32(c.r[a0].w[0] + 36u);
                    cost(c, 2);
                }
                c.f[0] = fp::ee::sub(c.fcr31, c.f[0], c.f[1]);
                cost(c, 3);
                st32(c.r[a0].w[0] + 36u, c.f[0]);
                if (cut_point(c, 0x001CFC18u)) return true;
            }
        }
    }
    cost(c, 2);
    return return_nothing(c);
}
}  // namespace clean
