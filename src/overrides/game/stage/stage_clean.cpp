// stage: funciones limpias (overrides_clean.cpp explica el contrato). Lo incluye overrides_clean.cpp.
// Ninguna de estas direcciones tiene nombre en config/symbols ni en STRUCTS.json: los campos van por su desplazamiento y que
// objeto es a0 no se sabe (todas son metodos de dos instrucciones de tablas virtuales del modulo stage).

#include <initializer_list>

namespace clean {

// ---- lote pc2-1 (2026-12-14) ----

// FUN_00164710 (+378) y FUN_0016AFD0 (+190): devuelven el byte sin signo a0+offset. Que byte es no se sabe.
// Evidencia: traduccion (lbu + jr ra). Confianza: alta en lo que hace.
bool get_u8(Cpu &c, std::uint32_t offset) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 2);
    return return_unsigned(c, ld8(object + offset));
}

// FUN_00165AD0 y FUN_003488C0: pone en 0 la palabra a0+offset. Evidencia: traduccion (sw zero + jr ra). Confianza: alta en lo
// que hace.
bool clear_word(Cpu &c, std::uint32_t offset) {
    st32(argument(c, 0) + offset, 0u);
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote pc2-2 (2026-12-14) ----

// FUN_00330D60: 1 si el valor de 16 bits de a0+402 no es 0, si no 0. Confianza: alta en lo que hace.
bool u16_402_nonzero_00330D60(Cpu &c) {
    const std::uint32_t value = ld16(argument(c, 0) + 402u);
    cost(c, 3);
    return return_unsigned(c, value != 0u ? 1u : 0u);
}

// FUN_001F22D0: pone en 0 las palabras a0+0 y a0+4 y devuelve a0 (inicializador). Confianza: alta en lo que hace.
bool clear_two_words_001F22D0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    cost(c, 4);
    st32(object + 4u, 0u);
    return return_self(c);
}

// FUN_001677B0: a0+0 = 0 y a0+2 = 0xFFFF (16 bits); devuelve a0. v1 queda en 0xFFFF. Confianza: alta en lo que hace.
bool pair_zero_ffff_001677B0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object, 0u);
    c.r[v1].d[0] = 0xFFFFu;
    cost(c, 5);
    st16(object + 2u, 0xFFFFu);
    return return_self(c);
}

// FUN_00167100 (tabla 0x4BAD20 en +4) y FUN_001B8B50 (tabla 0x4BF478 en +68): constructores; ponen la direccion de la tabla de
// metodos en a0+offset, borran la palabra a0+0 y devuelven a0. Confianza: alta en lo que hace; que sean tablas virtuales, media.
bool construct_with_table(Cpu &c, std::uint32_t table, std::uint32_t offset) {
    const std::uint32_t object = argument(c, 0);
    st32(object + offset, table);
    cost(c, 6);
    st32(object, 0u);
    return return_self(c);
}

// FUN_00334FD0: guarda los bytes bajos de a1, a2, a3 y t0 en a0+0..+3 y devuelve a0. Confianza: alta en lo que hace.
bool set_four_bytes_00334FD0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st8(object, static_cast<std::uint8_t>(argument(c, 1)));
    st8(object + 1u, static_cast<std::uint8_t>(argument(c, 2)));
    st8(object + 2u, static_cast<std::uint8_t>(argument(c, 3)));
    cost(c, 6);
    st8(object + 3u, static_cast<std::uint8_t>(argument(c, 4)));  // t0, el quinto argumento
    return return_self(c);
}

// ---- lote pc2-3 (2026-12-14) ----

// FUN_001F32B0: inicializador; borra las palabras a0+0, +4 y +8, pone 1 en los 16 bits de a0+12 y devuelve a0. v1 queda en 1.
// Confianza: alta en lo que hace.
bool clear_three_words_flag_001F32B0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    li(c, v1, 1u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    cost(c, 7);
    st16(object + 12u, 1u);
    return return_self(c);
}

// FUN_00340E20: a0+0, +4, +8 y +16 en 0 y a0+12 = 0x3F800000 (1.0f). No devuelve nada; v1 queda en 0x3F800000. Que sea un
// vector o cuaternion identidad es una suposicion (confianza baja); lo que hace, alta.
bool clear_with_one_at_12(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    li(c, v1, 0x3F800000u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, 0x3F800000u);
    cost(c, 7);
    st32(object + 16u, 0u);
    return return_nothing(c);
}

// FUN_00161610: inicializador; borra a0+0, +4, los 16 bits de +8, y +12, +16, +20; devuelve a0. Confianza: alta en lo que hace.
bool clear_record_24(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st16(object + 8u, 0u);
    st32(object + 12u, 0u);
    st32(object + 16u, 0u);
    cost(c, 8);
    st32(object + 20u, 0u);
    return return_self(c);
}

// FUN_001B79C0 (borra) y FUN_001B7E40 (pone): el bit 1 de los 16 bits apuntados por la palabra a0+3392, si ese puntero no es 0.
// v1 queda con el valor escrito solo si se escribio. Confianza: alta en lo que hace; que es el bit, desconocido.
bool pointed_flag2(Cpu &c, bool on) {
    const std::uint32_t target = ld32(argument(c, 0) + 3392u);
    cost(c, 3);
    if (target != 0u) {
        const std::uint64_t value = on ? (ld16(target) | 2u) : (ld16(target) & 0xFFFDu);
        c.r[v1].d[0] = value;
        st16(target, static_cast<std::uint16_t>(value));
        cost(c, 3);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_001D8B80: inicializador; borra las palabras a0+0..+16 y el byte a0+24; devuelve a0. Confianza: alta en lo que hace.
bool clear_record_25(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    for (std::uint32_t offset = 0u; offset <= 16u; offset += 4u) {
        st32(object + offset, 0u);
    }
    cost(c, 8);
    st8(object + 24u, 0u);
    return return_self(c);
}

// FUN_0021FD00 (byte en +56) y FUN_0021FD20 (palabra en +80): la tabla de entradas de 128 bytes apuntada por a0+452, si existe;
// guarda a1 en el campo de la entrada a2. v1 queda en la direccion de la entrada solo si se escribio. Confianza: alta en lo que
// hace; que son las entradas, desconocido.
bool set_entry_field(Cpu &c, std::uint32_t field, bool byte) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t value = argument(c, 1);
    const std::uint32_t index = argument(c, 2);
    const std::uint32_t table = ld32(object + 452u);
    cost(c, 3);
    if (table != 0u) {
        const std::uint32_t entry = table + (index << 7);
        li(c, v1, entry);
        if (byte) {
            st8(entry + field, static_cast<std::uint8_t>(value));
        } else {
            st32(entry + field, value);
        }
        cost(c, 3);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_001B9E50: agrega a1 al final de la lista de palabras apuntada por a0+420; la cuenta son los 16 bits de a0+418 (se vuelve a
// leer despues de escribir, como el original). v1 queda en la cuenta nueva. Confianza: alta en lo que hace.
bool push_word_418_001B9E50(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t count = ld16(object + 418u);
    const std::uint32_t list = ld32(object + 420u);
    st32(list + (count << 2), argument(c, 1));
    const std::uint32_t grown = ld16(object + 418u) + 1u;
    li(c, v1, grown);
    cost(c, 9);
    st16(object + 418u, static_cast<std::uint16_t>(grown));
    return return_nothing(c);
}

// FUN_002AEE60: direccion del elemento (a1 & 0xFFFF) de la tabla de elementos de 208 bytes apuntada por a0+480. v1 queda en el
// desplazamiento (indice * 208). Confianza: alta en lo que hace.
bool element_208_at_480_002AEE60(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t index = argument(c, 1) & 0xFFFFu;
    const std::uint32_t offset = index * 208u;
    li(c, v1, offset);
    cost(c, 9);
    return return_word(c, ld32(object + 480u) + offset);
}

// FUN_001670D0: constructor; a0+0 = a1, borra las palabras +4..+16, los bytes +20 y +21 y los 16 bits de +22; devuelve a0.
// Confianza: alta en lo que hace.
bool construct_with_word_001670D0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, argument(c, 1));
    for (std::uint32_t offset = 4u; offset <= 16u; offset += 4u) {
        st32(object + offset, 0u);
    }
    st8(object + 20u, 0u);
    st8(object + 21u, 0u);
    cost(c, 10);
    st16(object + 22u, 0u);
    return return_self(c);
}

// ---- lotes pc2-4 y pc2-5 (2026-12-14) ----

// FUN_001DE760: 1 si la palabra a0+232 no es 0 y la palabra a0+480 no es 1000; si no, 0. Confianza: alta en lo que hace.
bool active_and_not_1000_001DE760(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint32_t enabled = ld32(object + 232u);
    cost(c, 3);
    std::uint64_t result = 0u;
    if (enabled != 0u) {
        result = ld32(object + 480u) != 1000u ? 1u : 0u;
        cost(c, 4);
    } else {
        cost(c, 1);
    }
    cost(c, 2);
    return return_unsigned(c, result);
}

// FUN_00330980: guarda a2 en la palabra a0+412+(a1 & 0xFFFF)*4 si es distinta de la que hay (se comparan los 64 bits de a2 con
// la palabra cargada con signo, como el original). v1 queda en la palabra vieja. Confianza: alta en lo que hace.
bool set_slot_412_if_changed_00330980(Cpu &c) {
    const std::uint32_t slot = argument(c, 0) + ((argument(c, 1) & 0xFFFFu) << 2) + 412u;
    const std::uint64_t value = c.r[a2].d[0];
    li(c, v1, ld32(slot));
    cost(c, 7);
    if (c.r[v1].d[0] != value) {
        st32(slot, static_cast<std::uint32_t>(value));
        cost(c, 1);
    }
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote pc2-6 (2026-12-14) ----

// FUN_00161790: 1 si la palabra a0+48 no es 0 ni 4; si no, 0. Confianza: alta en lo que hace; que estado es, desconocido.
bool state_48_not_0_or_4(Cpu &c) {
    const std::uint32_t state = ld32(argument(c, 0) + 48u);
    li(c, v1, state);
    cost(c, 3);
    if (state != 0u) {
        li(c, v0, 4u);
        cost(c, 3);
        if (state != 4u) {
            cost(c, 4);
            return return_word(c, 1u);
        }
    }
    cost(c, 3);
    return return_unsigned(c, 0u);
}

// FUN_001B8BA0 (pone) y FUN_001B8BD0 (borra): los bits (a1 & 0xFFFF) de los tres valores de 16 bits a0+1024, +1616 y +2208
// (tres registros de 592 bytes). v1 queda en el ultimo valor escrito. Confianza: alta en lo que hace.
bool flags_in_three_records(Cpu &c, bool on) {
    const std::uint32_t object = argument(c, 0);
    std::uint64_t mask = c.r[a1].d[0];
    if (!on) {
        c.r[v1].d[0] = ~mask;
        mask = ~mask;
    }
    mask &= 0xFFFFu;
    for (std::uint32_t offset = 1024u; offset <= 2208u; offset += 592u) {
        const std::uint64_t value = on ? (ld16(object + offset) | mask) : (ld16(object + offset) & mask);
        c.r[v1].d[0] = value;
        st16(object + offset, static_cast<std::uint16_t>(value));
    }
    cost(c, on ? 11 : 12);
    return return_nothing(c);
}

// FUN_00340E40: a0+0 = a1, +4 = 0, +12 = 1.0f, +16 = 0 y +8 = el decimal de la tabla 0x479940 en el indice a0+16 (que se acaba
// de poner en 0, se vuelve a leer como el original). v1 queda en la direccion leida y f0 en el decimal. Confianza: alta en lo
// que hace.
bool init_from_table_479940(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, argument(c, 1));
    st32(object + 4u, 0u);
    st32(object + 12u, 0x3F800000u);
    st32(object + 16u, 0u);
    const std::uint32_t entry = 0x00479940u + (ld32(object + 16u) << 2);
    li(c, v1, entry);
    c.f[0] = ld32(entry);
    cost(c, 13);
    st32(object + 8u, c.f[0]);
    return return_nothing(c);
}

// FUN_001B4E20, FUN_001B4D00 y FUN_001B4C20: constructores de una familia de clases. Todos empiezan igual: tabla 0x4BF490 en
// a0+16 (la de la clase base, parece) y borran a0+0, +4, +8 y los 16 bits de +12 y +14; despues cada uno pone su tabla en
// a0+16 y borra sus campos. Devuelven a0 y v1 queda en la ultima tabla. Confianza: alta en lo que hace; lo de las clases, media.
void construct_base_4bf490(std::uint32_t object) {
    st32(object + 16u, 0x004C0000u - 2928u);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st16(object + 12u, 0u);
    st16(object + 14u, 0u);
}

// FUN_001B4E20: tabla 0x4BF410; borra a0+20.
bool construct_4bf410(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 0x004C0000u - 3056u);
    construct_base_4bf490(object);
    st32(object + 16u, 0x004C0000u - 3056u);
    cost(c, 14);
    st32(object + 20u, 0u);
    return return_self(c);
}

// Parte comun de FUN_001B4D00 y FUN_001B4C20: tabla 0x4BF4D0; borra a0+20, +24 y los 16 bits de +28.
void construct_4bf4d0_fields(std::uint32_t object) {
    construct_base_4bf490(object);
    st32(object + 16u, 0x004C0000u - 2864u);
    st32(object + 20u, 0u);
    st32(object + 24u, 0u);
}

// FUN_001B4D00: clase con tabla 0x4BF4D0.
bool construct_4bf4d0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, 0x004C0000u - 2864u);
    construct_4bf4d0_fields(object);
    cost(c, 16);
    st16(object + 28u, 0u);
    return return_self(c);
}

// FUN_001B4C20 (tabla 0x4BF430, borra a0+32) y FUN_001B4820 (tabla 0x4BF4B0, borra a0+32 y +36): derivadas de la de
// 0x4BF4D0; despues de inicializarla ponen su tabla en a0+16 y borran sus palabras.
bool construct_derived_4bf4d0(Cpu &c, std::uint32_t table, std::uint32_t extra_words) {
    const std::uint32_t object = argument(c, 0);
    li(c, v1, table);
    construct_4bf4d0_fields(object);
    st16(object + 28u, 0u);
    st32(object + 16u, table);
    for (std::uint32_t i = 0; i < extra_words; ++i) {
        st32(object + 32u + i * 4u, 0u);
    }
    cost(c, 19 + static_cast<int>(extra_words));
    return return_self(c);
}

// FUN_001B7980: pone (a1 != 0) o borra (a1 == 0) el bit 2 de los 16 bits apuntados por la palabra a0+3392, si ese puntero no
// es 0. v1 queda con el valor escrito solo si se escribio. Confianza: alta en lo que hace.
bool pointed_flag4_by_a1_001B7980(Cpu &c) {
    const std::uint32_t target = ld32(argument(c, 0) + 3392u);
    const bool on = c.r[a1].d[0] != 0u;
    cost(c, 3);
    if (target != 0u) {
        cost(c, 2);
        const std::uint64_t value = on ? (ld16(target) | 4u) : (ld16(target) & 0xFFFBu);
        c.r[v1].d[0] = value;
        st16(target, static_cast<std::uint16_t>(value));
        cost(c, on ? 4 : 3);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_0049B160 (en 0x479B30) y FUN_004A28A0 (en 0x480970): guardan los decimales -390.0, 0xC47B0F4C (unos -1004.24), -300.0
// y 1.0 en cuatro palabras globales seguidas (inicializadores de datos estaticos, por la direccion). v1 queda en 0x480000.
// Confianza: alta en lo que hace.
bool store_vec4_constants(Cpu &c, std::uint32_t address) {
    st32(address, 0xC3C30000u);
    st32(address + 4u, 0xC47B0F4Cu);
    st32(address + 8u, 0xC3960000u);
    li(c, v1, 0x00480000u);
    cost(c, 14);
    st32(address + 12u, 0x3F800000u);
    return return_nothing(c);
}

// FUN_001B5680: borra los diez valores de 16 bits a0+148..+130 (de atras para adelante) y las palabras +180, +112, +116 y
// +120. Confianza: alta en lo que hace.
bool clear_block_130_001B5680(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    for (std::uint32_t offset = 148u; offset >= 130u; offset -= 2u) {
        st16(object + offset, 0u);
    }
    st32(object + 180u, 0u);
    st32(object + 112u, 0u);
    st32(object + 116u, 0u);
    cost(c, 15);
    st32(object + 120u, 0u);
    return return_nothing(c);
}

// FUN_001B72A0: inicializador de un registro de 32 bytes; algunos campos se borran dos veces (el original tiene dos
// inicializaciones seguidas) y aca se repiten igual. Devuelve a0. Confianza: alta en lo que hace.
bool clear_record_32(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st8(object + 6u, 0u);
    st32(object + 12u, 0u);
    st32(object + 28u, 0u);
    st16(object, 0u);
    st16(object + 2u, 0u);
    st16(object + 4u, 0u);
    st8(object + 6u, 0u);
    st32(object + 12u, 0u);
    st32(object + 28u, 0u);
    st32(object + 8u, 0u);
    st32(object + 16u, 0u);
    st32(object + 20u, 0u);
    cost(c, 15);
    st32(object + 24u, 0u);
    return return_self(c);
}

// ---- lote pc2-7 (2026-12-14) ----

// FUN_0015EC00: pasa a gris el color decimal (r, g, b) de a0+0, +4, +8: 0.299 r + 0.587 g + 0.114 b (pesos BT.601, con la
// suma de decimales del EE en el mismo orden) y lo guarda en los tres. f0 y ACC quedan con el resultado y v1 en 0x3F1645A2.
// Confianza: alta en lo que hace (los tres pesos son los de luminancia).
bool to_gray_bt601_0015EC00(Cpu &c) {
    const std::uint32_t color = argument(c, 0);
    const std::uint32_t red = ld32(color);
    const std::uint32_t green = ld32(color + 4u);
    const std::uint32_t blue = ld32(color + 8u);
    li(c, v1, 0x3F1645A2u);
    c.facc = fp::ee::mul(c.fcr31, 0x3F1645A2u, green);              // 0.587 g
    c.facc = fp::ee::madd(c.fcr31, c.facc, 0x3E991687u, red);       // + 0.299 r
    c.f[0] = fp::ee::madd(c.fcr31, c.facc, 0x3DE978D5u, blue);      // + 0.114 b
    st32(color, c.f[0]);
    st32(color + 4u, c.f[0]);
    cost(c, 19);
    st32(color + 8u, c.f[0]);
    return return_nothing(c);
}

// FUN_001677D0: inicializador; a0+0..+8 = 0, +12 = 1.0f y cuatro colores (palabras 0x80808080, 0xDDD0DDD0, 0xCC0CCC0C,
// 0xB0BBB0BB) en +16..+28; devuelve a0. v1 queda en 0xB0BBB0BB. Que sean colores RGBA es una suposicion por la forma.
// Confianza: alta en lo que hace.
bool init_with_four_colors_001677D0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st32(object, 0u);
    st32(object + 4u, 0u);
    st32(object + 8u, 0u);
    st32(object + 12u, 0x3F800000u);
    st32(object + 16u, 0x80808080u);
    st32(object + 20u, 0xDDD0DDD0u);
    st32(object + 24u, 0xCC0CCC0Cu);
    li(c, v1, 0xB0BBB0BBu);
    cost(c, 19);
    st32(object + 28u, 0xB0BBB0BBu);
    return return_self(c);
}

// Inicializadores de datos estaticos: guardan palabras constantes seguidas desde `address` y dejan v1 en `high` (la parte
// alta de la direccion, con la que el original arma cada direccion). Los valores son decimales; que sean posiciones de camara
// (dos vectores x, y, z, 1) es una suposicion por la forma. Confianza: alta en lo que hacen.
bool store_static_words(Cpu &c, std::uint32_t address, std::initializer_list<std::uint32_t> values, std::uint32_t high,
                        int cycles) {
    for (const std::uint32_t value : values) {
        st32(address, value);
        address += 4u;
    }
    li(c, v1, high);
    cost(c, cycles);
    return return_nothing(c);
}

// FUN_0049B110: ocho palabras desde 0x479AE0 = (0, 0, 1200.0, 1.0, 0, 0, 0, 1.0).
bool store_static_479ae0(Cpu &c) {
    return store_static_words(c, 0x00479AE0u, {0u, 0u, 0x44960000u, 0x3F800000u, 0u, 0u, 0u, 0x3F800000u}, 0x00480000u, 19);
}

// FUN_0049B0B0 (en 0x479A50) y FUN_004A2A30 (en 0x48A290): (1200, -280, 1200, 1) y (680, -280, 350, 1).
bool store_static_1200_680(Cpu &c, std::uint32_t address, std::uint32_t high) {
    return store_static_words(c, address,
                              {0x44960000u, 0xC38C0000u, 0x44960000u, 0x3F800000u, 0x442A0000u, 0xC38C0000u, 0x43AF0000u,
                               0x3F800000u},
                              high, 22);
}

// FUN_0049AF60: desde 0x479230, (-50, -350, -2000, 1) y (-90, -350, -880, 1).
bool store_static_479230(Cpu &c) {
    return store_static_words(c, 0x00479230u,
                              {0xC2480000u, 0xC3AF0000u, 0xC4FA0000u, 0x3F800000u, 0xC2B40000u, 0xC3AF0000u, 0xC45C0000u,
                               0x3F800000u},
                              0x00480000u, 23);
}

// FUN_0049B1A0: desde 0x479BE0, (1120, -420, -1180, 1) y (460, -420, 350, 1).
bool store_static_479be0(Cpu &c) {
    return store_static_words(c, 0x00479BE0u,
                              {0x448C0000u, 0xC3D20000u, 0xC4938000u, 0x3F800000u, 0x43E60000u, 0xC3D20000u, 0x43AF0000u,
                               0x3F800000u},
                              0x00480000u, 24);
}

// ---- lote pc2-9 (2026-12-14) ----

// FUN_0015EB90: invierte el color decimal (r, g, b) de a0+0, +4, +8 (cada componente pasa a 1 - x) salvo que los tres sean
// menores que 1/128 (casi negro), en cuyo caso no lo toca. Compara con la bandera del FPU como el original y deja f0 con lo
// ultimo leido o escrito y v1 en la constante usada. Confianza: alta en lo que hace.
bool invert_color_unless_black_0015EB90(Cpu &c) {
    constexpr std::uint32_t kBlack = 0x3C000000u;  // 1/128
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t color = argument(c, 0);
    const std::uint32_t red = ld32(color);
    const auto below_black = [&c](std::uint32_t value) {
        fpu_compare(c, fp::key(value) < fp::key(kBlack));
        return (c.fcr31 & kFpuCondition) != 0;
    };
    li(c, v1, kBlack);
    cost(c, 7);
    if (below_black(red)) {
        c.f[0] = ld32(color + 4u);
        cost(c, 4);
        if (below_black(c.f[0])) {
            c.f[0] = ld32(color + 8u);
            cost(c, 4);
            if (below_black(c.f[0])) {
                cost(c, 2);
                return return_nothing(c);
            }
        }
    }
    li(c, v1, kOne);
    c.f[0] = fp::ee::sub(c.fcr31, kOne, red);
    st32(color, c.f[0]);
    for (std::uint32_t offset = 4u; offset <= 8u; offset += 4u) {
        c.f[0] = fp::ee::sub(c.fcr31, kOne, ld32(color + offset));
        st32(color + offset, c.f[0]);
    }
    cost(c, 13);
    return return_nothing(c);
}

// ---- lote pc2-10 (2026-12-14) ----

// FUN_0015ED20: pasa un color empaquetado (palabra en a1: byte 0 = r ... byte 3 = alfa) a cuatro decimales en a0: r, g, b
// divididos por 255 y el alfa dividido por 128 (escala de alfa del PS2, 0x80 = opaco). Respeta el orden del original (lee el
// siguiente byte antes de guardar el anterior) por si a0 y a1 se pisan. Deja f0 en el ultimo cociente y v1 en 255.0.
// Confianza: alta en lo que hace.
bool unpack_color_to_floats_0015ED20(Cpu &c) {
    const std::uint32_t out = argument(c, 0);
    const std::uint32_t packed = argument(c, 1);
    const auto to_float = [](std::uint32_t byte) { return fp::cvt_s_w(byte); };
    const auto divide = [&c](std::uint32_t x, std::uint32_t divisor) { return fp::ee::div(c.fcr31, x, divisor); };
    const std::uint32_t alpha = to_float((ld32(packed) >> 24) & 255u);
    const std::uint32_t blue = to_float((ld32(packed) >> 16) & 255u);
    st32(out + 12u, divide(alpha, 0x43000000u));
    const std::uint32_t green = to_float((ld32(packed) >> 8) & 255u);
    st32(out + 8u, divide(blue, 0x437F0000u));
    const std::uint32_t red = to_float(ld8(packed));
    st32(out + 4u, divide(green, 0x437F0000u));
    const std::uint32_t red_value = divide(red, 0x437F0000u);
    st32(out, red_value);
    c.f[0] = red_value;
    li(c, v1, 0x437F0000u);
    cost(c, 52);
    return return_nothing(c);
}

// FUN_0049B010: desde 0x4799B0, (0, 20, 0, 1), (-10, 20, 5, 1), (-20, -6, 0, 1) y (-8, 20, 0, 1).
bool store_static_4799b0(Cpu &c) {
    return store_static_words(c, 0x004799B0u,
                              {0u, 0x41A00000u, 0u, 0x3F800000u, 0xC1200000u, 0x41A00000u, 0x40A00000u, 0x3F800000u,
                               0xC1A00000u, 0xC0C00000u, 0u, 0x3F800000u, 0xC1000000u, 0x41A00000u, 0u, 0x3F800000u},
                              0x00480000u, 40);
}

// FUN_001F3360: traduce el codigo de la palabra a0+12 a otro numero con una tabla fija de 58 pares (codigo, resultado); si el
// codigo no esta devuelve 0. El original compara uno por uno en este orden (3 ciclos por comparacion), asi que el costo depende de
// la posicion; los dos primeros codigos comparten el resultado 6445 y salen un ciclo antes. v1 queda en la palabra leida. Que
// significan los numeros no se sabe. Confianza: alta en lo que hace.
bool lookup_code_at_12(Cpu &c) {
    struct Pair { std::uint32_t code; std::uint32_t result; };
    static constexpr Pair kTable[] = {
        {2627u, 6445u}, {2624u, 6445u}, {2623u, 6437u}, {2622u, 6429u}, {2621u, 6421u}, {2620u, 6413u},
        {2619u, 6405u}, {2618u, 6398u}, {2617u, 6389u}, {2616u, 6380u}, {2615u, 6371u}, {1115u, 6330u},
        {1114u, 6321u}, {1113u, 6312u}, {1112u, 6304u}, {1111u, 6296u}, {1110u, 6285u}, {1109u, 6277u},
        {1108u, 6268u}, {1107u, 6257u}, {1106u, 6248u}, {1105u, 6237u}, {1104u, 6229u}, {1103u, 6220u},
        {1102u, 6213u}, {1101u, 6204u}, {1100u, 6195u}, {515u, 5923u}, {514u, 5922u}, {513u, 5921u},
        {512u, 5920u}, {511u, 5919u}, {510u, 5918u}, {489u, 6189u}, {488u, 6183u}, {487u, 6177u},
        {486u, 6171u}, {485u, 6166u}, {474u, 6159u}, {473u, 6151u}, {472u, 6143u}, {468u, 6136u},
        {466u, 6129u}, {465u, 6124u}, {462u, 6120u}, {461u, 5931u}, {460u, 5930u}, {454u, 6115u},
        {453u, 5929u}, {452u, 6109u}, {451u, 6358u}, {448u, 5928u}, {447u, 5927u}, {446u, 5926u},
        {445u, 6104u}, {444u, 5925u}, {443u, 5924u}, {440u, 6098u},
    };
    const std::uint32_t code = ld32(argument(c, 0) + 12u);
    li(c, v1, code);
    cost(c, 4);
    const std::size_t count = sizeof(kTable) / sizeof(kTable[0]);
    for (std::size_t i = 0; i < count; ++i) {
        if (i != 0u) cost(c, 3);
        if (code == kTable[i].code) {
            cost(c, i < 2u ? 3 : 4);
            return return_word(c, kTable[i].result);
        }
    }
    cost(c, 4);
    return return_unsigned(c, 0u);
}

// FUN_00165490: pasa un punto (x en a1+0, z en a1+8) a indices de celda de una grilla: (p - origen) / lado, con origen x en
// a0+260, origen z en a0+264 y lado en a0+256, truncado a entero; si la diferencia es negativa resta 1 antes de truncar (piso
// aproximado). Guarda el indice x en *a2 y el z en *a3. v1 y f0 quedan en el ultimo indice. Confianza: alta en lo que hace; que
// sea la grilla del escenario es suposicion.
bool point_to_grid_cell_00165490(Cpu &c) {
    const std::uint32_t grid = argument(c, 0);
    const std::uint32_t point = argument(c, 1);
    const std::uint32_t x = ld32(point);
    const std::uint32_t origin_x = ld32(grid + 260u);
    const std::uint32_t z = ld32(point + 8u);
    const std::uint32_t origin_z = ld32(grid + 264u);
    const auto is_negative = [&c](std::uint32_t value) {
        c.f[0] = 0u;
        fpu_compare(c, fp::key(value) < fp::key(0u));
        return (c.fcr31 & kFpuCondition) != 0;
    };
    const auto store_cell = [&c, grid](std::uint32_t difference, bool negative, std::uint32_t out) {
        std::uint32_t cell = fp::ee::div(c.fcr31, difference, ld32(grid + 256u));
        if (negative) {
            li(c, v1, 0x3F800000u);
            cell = fp::ee::sub(c.fcr31, cell, 0x3F800000u);
            cost(c, 10);
        } else {
            cost(c, 7);
        }
        c.f[0] = fp::cvt_w_s(cell);
        li(c, v1, c.f[0]);
        st32(out, c.f[0]);
    };
    const std::uint32_t dx = fp::ee::sub(c.fcr31, x, origin_x);
    const bool x_negative = is_negative(dx);
    cost(c, 10);
    const std::uint32_t dz = fp::ee::sub(c.fcr31, z, origin_z);
    store_cell(dx, x_negative, argument(c, 2));
    const bool z_negative = is_negative(dz);
    cost(c, 5);
    store_cell(dz, z_negative, argument(c, 3));
    cost(c, 2);
    return return_nothing(c);
}

// ---- lote pc2-10, funciones con puntos de corte (clean::cut_point): dejan todos los registros como el original ----

// FUN_00161750: busca a0 en la palabra +24 de una tabla fija de 48 registros de 60 bytes en 0x45C1A0; devuelve el indice o -1.
// a1 queda en el registro donde paro y v1 en lo ultimo comparado. Confianza: alta en lo que hace.
bool find_in_table_45c1a0(Cpu &c) {
    li(c, a1, 0x00460000u - 15968u);
    c.r[v0].d[0] = 0u;
    cost(c, 3);
    for (;;) {
        lw(c, v1, a1, 24u);
        cost(c, 3);
        if (c.r[a0].d[0] == c.r[v1].d[0]) {
            cost(c, 2);
            break;
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        const bool more = c.r[v0].sd[0] < 48;
        c.r[v1].d[0] = more ? 1u : 0u;
        cost(c, 4);
        li(c, a1, c.r[a1].w[0] + 60u);
        if (!more) {
            li(c, v0, 0xFFFFFFFFu);
            cost(c, 1);
            break;
        }
        if (cut_point(c, 0x0016175Cu)) return true;
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_001694A0: guarda a3 en la mitad a0+276 y, si no es 0, a1 en a0+280 y a2 en la mitad a0+284 (con un punto de corte). v1
// queda en la mitad guardada. Confianza: alta en lo que hace.
bool set_276_and_payload_001694A0(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    st16(object + 276u, static_cast<std::uint16_t>(argument(c, 3)));
    c.r[v1].d[0] = ld16(object + 276u);
    cost(c, 4);
    if (c.r[v1].d[0] != 0u) {
        st32(object + 280u, argument(c, 1));
        cost(c, 3);
        st16(object + 284u, static_cast<std::uint16_t>(argument(c, 2)));
        if (cut_point(c, 0x001694B0u)) return true;
    }
    cost(c, 4);
    return return_nothing(c);
}

// FUN_0021FD70: en la tabla de a0+452 (registros de 128 bytes), en el registro a2 guarda a1 en +60 y en +96 la palabra a1+16
// (0 si a1 es 0, con un punto de corte). Si no hay tabla no hace nada. a0 queda en el registro y v1 en lo ultimo cargado.
// Confianza: alta en lo que hace; va con 0021FD00 y 0021FD20 (set_entry_field).
bool set_entry_60_96(Cpu &c) {
    lw(c, a0, a0, 452u);
    cost(c, 3);
    if (c.r[a0].d[0] != 0u) {
        li(c, v1, c.r[a2].w[0] << 7);
        li(c, a0, c.r[a0].w[0] + c.r[v1].w[0]);
        cost(c, 4);
        const std::uint32_t entry = c.r[a0].w[0];
        st32(entry + 60u, argument(c, 1));
        if (c.r[a1].d[0] == 0u) {
            cost(c, 2);
            st32(entry + 96u, 0u);
            if (cut_point(c, 0x0021FD94u)) return true;
        } else {
            lw(c, v1, a1, 16u);
            st32(entry + 96u, c.r[v1].w[0]);
            cost(c, 2);
        }
        cost(c, 2);
    }
    cost(c, 2);
    return return_nothing(c);
}

// FUN_001B8AF0: pone a 0 los bytes a0+52..63 y las palabras a0+4..51 (dos vueltas de 6 bytes y 6 palabras, con un punto de corte
// entre vueltas) y despues la palabra a0+64. Los registros a1, a2, a3 y v1 quedan como en el original. Confianza: alta.
bool clear_block_4_to_64(Cpu &c) {
    c.r[a3].d[0] = 0u;
    move(c, a2, a0);
    cost(c, 2);
    for (;;) {
        li(c, a1, c.r[a0].w[0] + c.r[a3].w[0]);
        const std::uint32_t bytes = c.r[a1].w[0];
        const std::uint32_t words = c.r[a2].w[0];
        for (std::uint32_t i = 0u; i < 6u; ++i) {
            st8(bytes + 52u + i, 0u);
            st32(words + 4u + 4u * i, 0u);
        }
        li(c, a3, c.r[a3].w[0] + 6u);
        const bool again = c.r[a3].sd[0] < 12;
        c.r[v1].d[0] = again ? 1u : 0u;
        cost(c, 17);
        li(c, a2, words + 24u);
        if (!again) break;
        if (cut_point(c, 0x001B8AF8u)) return true;
    }
    cost(c, 2);
    st32(c.r[a0].w[0] + 64u, 0u);
    return return_nothing(c);
}

// FUN_001B8170: recorre 12 punteros desde a0+4 y devuelve el indice del n-esimo (n = byte alto de a1, desde 0) cuyo objeto tiene
// la mitad +886 igual al byte bajo de a1; -1 si no hay. a0, a1, a2 y v1 quedan como en el original. Confianza: alta en lo que
// hace.
bool find_nth_with_886_001B8170(Cpu &c) {
    c.r[v0].d[0] = c.r[a1].d[0] & 0xFFFFu;
    li(c, v0, static_cast<std::uint32_t>(static_cast<std::int32_t>(c.r[v0].w[0]) >> 8));
    c.r[a1].d[0] &= 0xFFu;
    c.r[a2].d[0] = c.r[v0].d[0] & 0xFFu;
    c.r[v0].d[0] = 0u;
    cost(c, 5);
    for (;;) {
        lw(c, v1, a0, 4u);
        cost(c, 3);
        if (c.r[v1].d[0] != 0u) {
            c.r[v1].d[0] = ld16(c.r[v1].w[0] + 886u);
            cost(c, 3);
            if (c.r[a1].d[0] == c.r[v1].d[0]) {
                cost(c, 2);
                if (c.r[a2].d[0] == 0u) {
                    cost(c, 2);
                    return return_nothing(c);
                }
                li(c, v1, c.r[a2].w[0] - 1u);
                c.r[a2].d[0] = c.r[v1].d[0] & 0xFFFFu;
                cost(c, 3);
            }
        }
        li(c, v0, c.r[v0].w[0] + 1u);
        const bool again = c.r[v0].sd[0] < 12;
        c.r[v1].d[0] = again ? 1u : 0u;
        cost(c, 4);
        li(c, a0, c.r[a0].w[0] + 4u);
        if (!again) break;
        if (cut_point(c, 0x001B8184u)) return true;
    }
    li(c, v0, 0xFFFFFFFFu);
    cost(c, 3);
    return return_nothing(c);
}

// FUN_00167870 y FUN_00167900 (iguales salvo el punto de corte, en la funcion + 0x50): ponen en a0 una matriz identidad de 4x4
// decimales (+0..63), a 0 las mitades +96 y +98 y despues los 32 bytes +64..95 en 4 vueltas de 8 (punto de corte entre vueltas).
// Devuelven a0; v1 y a1 quedan como en el original. Confianza: alta en lo que hace.
bool init_identity_and_bytes(Cpu &c, std::uint32_t resume) {
    const std::uint32_t object = argument(c, 0);
    li(c, v0, 0x3F800000u);
    c.r[a1].d[0] = 0u;
    for (std::uint32_t i = 0u; i < 16u; ++i) st32(object + 4u * i, i % 5u == 0u ? 0x3F800000u : 0u);
    st16(object + 96u, 0u);
    st16(object + 98u, 0u);
    cost(c, 20);
    for (;;) {
        li(c, v1, object + c.r[a1].w[0]);
        li(c, a1, c.r[a1].w[0] + 8u);
        const bool again = c.r[a1].sd[0] < 32;
        c.r[v0].d[0] = again ? 1u : 0u;
        for (std::uint32_t i = 0u; i < 8u; ++i) st8(c.r[v1].w[0] + 64u + i, 0u);
        cost(c, 12);
        if (!again) break;
        if (cut_point(c, resume)) return true;
    }
    cost(c, 2);
    return return_self(c);
}

// FUN_001B917C: copia el byte a1 a los tres registros de a0 que lo usan: +1618 si la mitad +1458 no es 0, +2210 si la mitad
// +2050 no es 0 (cada uno con un punto de corte) y siempre al objeto de a0+256 (+8). v1 queda en ese puntero. La entrada
// 001B9170 (que antes mira +866 y +1026) sigue en la traduccion porque salta a esta. Confianza: alta en lo que hace.
bool copy_byte_to_records_001B917C(Cpu &c) {
    const std::uint32_t object = argument(c, 0);
    const std::uint8_t value = static_cast<std::uint8_t>(argument(c, 1));
    c.r[v1].d[0] = ld16(object + 1458u);
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        cost(c, 2);
        st8(object + 1618u, value);
        if (cut_point(c, 0x001B9188u)) return true;
    }
    c.r[v1].d[0] = ld16(object + 2050u);
    cost(c, 3);
    if (c.r[v1].d[0] != 0u) {
        cost(c, 2);
        st8(object + 2210u, value);
        if (cut_point(c, 0x001B9194u)) return true;
    }
    lw(c, v1, a0, 256u);
    cost(c, 3);
    st8(c.r[v1].w[0] + 8u, value);
    cost(c, 2);
    return return_nothing(c);
}

}  // namespace clean
