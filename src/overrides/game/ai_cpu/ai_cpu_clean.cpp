// ai_cpu: funciones limpias (overrides_clean.cpp explica el contrato). Lo incluye overrides_clean.cpp.

namespace clean {

// FUN_0033AC20, 0033ABF0 ... 0033AB30 (14 funciones de dos instrucciones, de 16 en 16 bytes): devuelven en f0 el decimal
// numero `index` (0..13) de una fila que empieza en a0. Por que una fila: el control de la maquina mezcla filas de 14
// parametros decimales (F-0149, 0033A6E0) y estas 14 leen justo los 14 decimales seguidos de +0 a +52. Que fila recibe cada
// llamada y que significa cada parametro no se midio. Evidencia: traduccion; F-0149. Confianza: media (el nombre), alta (lo que hace).
bool ai_parameter_row_value(Cpu &c, unsigned index) {
    const std::uint32_t row = argument(c, 0);
    cost(c, 2);
    return return_float(c, Float{ld32(row + 4u * index)});
}

// ---- lote 5 (2026-12-13) ----

// FUN_0033AC00: interpolacion lineal de decimales apuntados: *a0 + *a2 * (*a1 - *a0), con las operaciones de la FPU del EE en el
// mismo orden (add.s al acumulador, sub.s, madd.s). Confianza: alta en lo que hace.
bool ai_lerp_0033AC00(Cpu &c) {
    const std::uint32_t from = ld32(argument(c, 0)), to = ld32(argument(c, 1)), t = ld32(argument(c, 2));
    c.facc = fp::ee::add(c.fcr31, 0u, from);
    const std::uint32_t difference = fp::ee::sub(c.fcr31, to, from);
    cost(c, 8);
    return return_float(c, Float{fp::ee::madd(c.fcr31, c.facc, t, difference)});
}

// ---- lote 6 (2026-12-13) ----

// FUN_0033EF60: elige la fila de parametros (+180, la que leen las 14 de 0033AB30..0033AC20; F-0149) de la tabla 0x4795B0:
// [valor +188][a1 & 0xFFFF][valor +190], filas de 18 bytes, grupos de 6 y elementos de 16 bits. v1 queda con el valor elegido.
// Que son +188 y +190 no se sabe. Confianza: alta en lo que hace; media en el sentido.
bool ai_choose_parameter_row_0033EF60(Cpu &c) {
    constexpr std::uint32_t kTable = 0x00480000u - 27216u;
    const std::uint32_t control = argument(c, 0);
    const std::uint32_t group = static_cast<std::uint32_t>(c.r[a1].d[0] & 0xFFFFu);
    const std::uint32_t at = kTable + ld16(control + 188u) * 18u + group * 6u + (ld16(control + 190u) << 1);
    const std::uint32_t row = ld16(at);
    c.r[v1].d[0] = row;
    cost(c, 18);
    st16(control + 180u, static_cast<std::uint16_t>(row));
    return return_nothing(c);
}

// ---- lote 8 (2026-12-14) ----

// Copia palabras al destino de 6 en 6 (lee 6, escribe 6), como el original; f0 queda con la ultima leida.
void copy_words_by_six(Cpu &c, std::uint32_t destination, const std::uint32_t *sources, std::uint32_t count) {
    std::uint32_t buffer[6];
    for (std::uint32_t start = 0; start < count; start += 6) {
        const std::uint32_t n = count - start < 6u ? count - start : 6u;
        for (std::uint32_t i = 0; i < n; ++i) buffer[i] = ld32(sources[start + i]);
        for (std::uint32_t i = 0; i < n; ++i) st32(destination + 4u * (start + i), buffer[i]);
        c.f[0] = buffer[n - 1];
    }
}

// FUN_0033F6C0: arma en a0 tres bloques de 14 palabras seguidos: a1, a2 y a3 (168 bytes). Devuelve a0. Confianza: alta.
bool copy_three_blocks_of_14_words_0033F6C0(Cpu &c) {
    std::uint32_t sources[42];
    for (std::uint32_t block = 0; block < 3; ++block) {
        const std::uint32_t from = argument(c, 1 + static_cast<int>(block));
        for (std::uint32_t i = 0; i < 14; ++i) sources[14 * block + i] = from + 4u * i;
    }
    copy_words_by_six(c, argument(c, 0), sources, 42);
    cost(c, 86);
    return return_self(c);
}

// FUN_0033F820: a0[i] = a1[i] + (a2[i] - a1[i]) * f12 para los 14 decimales (interpolacion lineal). Calcula del ultimo al
// primero con el acumulador (add.s 0 + a, sub.s, madd.s) como el original, lee todo antes de escribir, y deja f0 con el
// elemento 6 y el acumulador con 0 + a1[0]. Confianza: alta en lo que hace.
bool lerp_14_floats_0033F820(Cpu &c) {
    const std::uint32_t out = argument(c, 0), from = argument(c, 1), to = argument(c, 2);
    const std::uint32_t t = c.f[12];
    std::uint32_t result[14];
    for (int i = 13; i >= 0; --i) {
        const std::uint32_t a = ld32(from + 4u * i), b = ld32(to + 4u * i);
        std::uint32_t difference;
        if (i == 0) {  // el original arma el acumulador antes de la resta solo en el primero
            c.facc = fp::ee::add(c.fcr31, 0u, a);
            difference = fp::ee::sub(c.fcr31, b, a);
        } else {
            difference = fp::ee::sub(c.fcr31, b, a);
            c.facc = fp::ee::add(c.fcr31, 0u, a);
        }
        result[i] = fp::ee::madd(c.fcr31, c.facc, t, difference);
    }
    for (std::uint32_t i = 0; i < 14; ++i) st32(out + 4u * i, result[i]);
    c.f[0] = result[6];
    cost(c, 86);
    return return_nothing(c);
}

// ---- lote 9 (2026-12-14) ----

// FUN_0033ACF0: guarda en a0+184 el decimal de *a1 recortado a 0..1 (compara primero con 1,0 y despues con 0). f0 queda en
// 1,0 si el valor supera 1,0 (recorta arriba) y en 0 en otro caso; v1 con 1,0 en bits. Al recortar hay un punto de corte antes de guardar (lo que
// falta guarda f1). Confianza: alta en lo que hace; que campo es no se sabe.
bool store_clamped_unit_184_0033ACF0(Cpu &c) {
    constexpr std::uint32_t kOne = 0x3F800000u;
    const std::uint32_t value = ld32(argument(c, 1));
    li(c, v1, kOne);
    c.f[0] = kOne;
    const bool not_above_one = fp::key(value) <= fp::key(kOne);
    fpu_compare(c, not_above_one);
    cost(c, 7);
    std::uint32_t clamped = value;
    bool cut = false;
    if (!not_above_one) {
        clamped = kOne;
        cut = true;
        cost(c, 2);
    } else {
        c.f[0] = 0u;
        const bool below_zero = fp::key(value) < fp::key(0u);
        fpu_compare(c, below_zero);
        cost(c, 5);
        if (below_zero) {
            clamped = 0u;
            cut = true;
            cost(c, 2);
        }
    }
    c.f[1] = clamped;
    if (cut && cut_point(c, 0x0033AD20u)) return true;
    st32(argument(c, 0) + 184u, clamped);
    cost(c, 4);
    return return_nothing(c);
}

}  // namespace clean

namespace clean {

// Lote 12 (2026-12-14, pc1): copias de 56 bytes (14 palabras) a a0, devuelven a0. Que estructura es, no se sabe.

// Copia desde a1 (FUN_0033F640 y FUN_0033F980), en tandas de 6 palabras: el orden importa si las zonas se pisan.
bool copy_56_bytes_from_a1(Cpu &c) {
    const std::uint32_t to = argument(c, 0), from = argument(c, 1);
    std::uint32_t batch[6];
    for (std::uint32_t done = 0; done < 48u; done += 24u) {
        for (std::uint32_t i = 0; i < 6; ++i) batch[i] = ld32(from + done + 4u * i);
        for (std::uint32_t i = 0; i < 6; ++i) st32(to + done + 4u * i, batch[i]);
    }
    const std::uint32_t next_to_last = ld32(from + 48u);
    c.f[0] = ld32(from + 52u);
    st32(to + 48u, next_to_last);
    st32(to + 52u, c.f[0]);
    cost(c, 30);
    return return_unsigned(c, c.r[a0].d[0]);
}

// FUN_0033AAD0: arma la estructura con f12..f19 (8 decimales) y los 6 de la pila (sp+0, +8, ... +40).
bool pack_14_floats_0033AAD0(Cpu &c) {
    const std::uint32_t to = argument(c, 0), stack = reg(c, sp);
    for (std::uint32_t i = 0; i < 7; ++i) st32(to + 4u * i, c.f[12 + i]);
    const std::uint32_t first = ld32(stack);
    st32(to + 28u, c.f[19]);
    const std::uint32_t second = ld32(stack + 8u), third = ld32(stack + 16u), fourth = ld32(stack + 24u), fifth = ld32(stack + 32u);
    st32(to + 32u, first);
    c.f[0] = ld32(stack + 40u);
    st32(to + 36u, second);
    st32(to + 40u, third);
    st32(to + 44u, fourth);
    st32(to + 48u, fifth);
    st32(to + 52u, c.f[0]);
    cost(c, 22);
    return return_unsigned(c, c.r[a0].d[0]);
}

}  // namespace clean
