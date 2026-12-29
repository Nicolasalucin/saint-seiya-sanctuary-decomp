// fighter: lo que se le puede preguntar a los botones de un jugador (cada orden, cuanto se apreta, hacia donde va la cruz, la palanca y los ultimos cuadros), en C++ comun (etapa 4,
// juego original). Lo incluye overrides.cpp, despues de fighter_control_tasks.cpp, que es quien pregunta.
//
// Los botones de un cuadro son 16 bits. La cruz: 0x10 arriba, 0x20 derecha, 0x40 abajo y 0x80 izquierda. Los demas se nombran por la orden que llevan: cada mando tiene una fila en
// dato::tabla_mandos_luchador con la mascara de cada orden (clean::pad_row), que arma combat_init_pad_button_bit_maps_002AC4B0 con lo que se eligio en las opciones.
// Con combate::control_bloqueado, todas contestan que no hay nada apretado.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 2A96D0 2A9910 2A9B10 2A9BA0 2AA020 2AA250 2AA480 2A9DD0 2A9E10 2AA6B0 2AAAE0 2AAE50 2AAED0 2AAF50 2AB270 2AB590 2AB8B0 2ABBD0 2ABEC0 2ABF40 2ABFC0 2AC040 2AC0C0 2AC140 2AC1C0 2AC240 2AC2C0 2AC4B0 2ACA70 2ACC20

namespace {

namespace cross {
constexpr std::uint32_t kUp = 0x10u, kRight = 0x20u, kDown = 0x40u, kLeft = 0x80u, kAny = 0xF0u;
}  // namespace cross

namespace command {  // lo que se le pide al mando (fighter_clean.cpp)
using namespace clean::command;
}  // namespace command

constexpr std::uint32_t kPortBytes = 336u;  // lo que ocupa cada mando desde mandos::puerto_0

bool controls_locked(Guest &g) { return g.read8(clean::current_combat(*g.c) + combate::control_bloqueado) != 0u; }
// El numero de mando como lo piden pad_get_held y pad_get_pressed: 16 bits con signo (-1 = cualquiera de los dos).
std::uint64_t signed_port(std::uint64_t pad) { return word(u32(i32(i16(pad)))); }

// ---- El boton de una orden ----

// pad_drop_rival_pressed_002AAE50 y las otras diez (a0 = mando): si esta apretado el boton de una orden. `kAsk`: pad_get_held (apretado) o pad_get_pressed (recien apretado). `kColumn`: la orden (de
// clean::pad_column). Los retornos del original, contados desde el comienzo de cada una, son los mismos en todas.
template <std::uint32_t kStart, std::uint32_t kAsk, std::uint32_t kColumn>
Task order_button(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t pad = g.arg(0);
    bool down = false;
    g.cycles(9);
    if (!controls_locked(g)) {
        const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, kStart + 0x2Cu);
        g.cycles(4);
        const std::uint64_t buttons = co_await g.invoke(kAsk, kStart + 0x3Cu, pads, signed_port(pad));
        clean::leave_in_v1(c, clean::kPadRow * u16(pad));
        down = (g.read16(clean::pad_row(u16(pad)) + kColumn) & u16(buttons)) != 0u;
        g.cycles(11);
    }
    g.cycles(4);
    co_return down ? 1u : 0u;
}
constexpr std::uint32_t kHeld = fn::pad_get_held_0013B1E0, kPressed = fn::pad_get_pressed_0013B180;
constexpr auto pad_drop_rival_pressed_002AAE50 = order_button<0x002AAE50u, kPressed, clean::pad_column::kDropRival>;
constexpr auto pad_next_rival_pressed_002AAED0 = order_button<0x002AAED0u, kPressed, clean::pad_column::kNextRival>;
constexpr auto pad_dash_held_002ABEC0 = order_button<0x002ABEC0u, kHeld, clean::pad_column::kDash>;
constexpr auto pad_guard_held_002ABF40 = order_button<0x002ABF40u, kHeld, clean::pad_column::kGuard>;
constexpr auto pad_revive_2_held_002ABFC0 = order_button<0x002ABFC0u, kHeld, clean::pad_column::kRevive2>;
constexpr auto pad_revive_1_held_002AC040 = order_button<0x002AC040u, kHeld, clean::pad_column::kRevive1>;
constexpr auto pad_technique_pressed_002AC0C0 = order_button<0x002AC0C0u, kPressed, clean::pad_column::kTechnique>;
constexpr auto pad_dash_pressed_002AC140 = order_button<0x002AC140u, kPressed, clean::pad_column::kDash>;
constexpr auto pad_guard_pressed_002AC1C0 = order_button<0x002AC1C0u, kPressed, clean::pad_column::kGuard>;
constexpr auto pad_revive_2_pressed_002AC240 = order_button<0x002AC240u, kPressed, clean::pad_column::kRevive2>;
constexpr auto pad_revive_1_pressed_002AC2C0 = order_button<0x002AC2C0u, kPressed, clean::pad_column::kRevive1>;

// ---- Cuanto y desde cuando se aprieta ----

// Los ocho botones, en el orden en que los mira el original. `pressure`: cuanto se apreta (decimal), desde el comienzo de los mandos. `held_time`: hace cuantos cuadros, en +4 de ese lugar.
struct ButtonMeter {
    std::uint32_t bit, pressure, held_time;
};
constexpr ButtonMeter kMeters[] = {{0x8000u, 260u, 332u}, {0x1000u, 252u, 316u}, {0x4000u, 256u, 324u}, {0x2000u, 264u, 340u},
                                   {0x0400u, 268u, 348u}, {0x0100u, 272u, 356u}, {0x0800u, 276u, 364u}, {0x0200u, 280u, 372u}};
constexpr std::uint32_t kMeterCount = 8u;

// fighter_input_get_binding_14_level_002AAF50 y las otras tres(a0 = mando): con que fuerza se apreta el boton de la orden kColumn (si lleva varios, el que mas), sin decimales.
// Los retornos del original, contados desde el comienzo de cada una, son los mismos en las cuatro.
template <std::uint32_t kStart, std::uint32_t kColumn>
Task order_pressure(Guest &g) {
    static constexpr std::uint32_t kPadsBack[kMeterCount] = {0x148u, 0x184u, 0x1BCu, 0x1F4u, 0x22Cu, 0x264u, 0x29Cu, 0x2D4u};
    constexpr std::uint32_t kFirstResume = 0x54u, kResumeBytes = 12u;
    Cpu &c = *g.c;
    const std::uint32_t pad = u16(g.arg(0));
    Float strongest{f32(0.0f)};
    g.cycles(10);
    const bool locked = controls_locked(g);
    if (!locked) {
        const std::uint32_t buttons = g.read16(clean::pad_row(pad) + kColumn);
        clean::leave_in_v1(c, clean::kPadRow * pad);
        g.cycles(8);
        for (std::uint32_t i = 0u; i < kMeterCount; ++i) {
            g.cycles(3);
            if ((buttons & kMeters[i].bit) == 0u) continue;
            g.cycles(2);
            const std::uint32_t port = u32(co_await g.invoke(fn::get_pads_00135C90, kStart + kPadsBack[i])) + kPortBytes * pad;
            clean::leave_in_v1(c, kPortBytes * pad);
            const Float pressure = g.read_float(port + kMeters[i].pressure);
            const bool stronger = clean::less(c, strongest, pressure);
            g.cycles((i == 0u ? 11 : 10) + (stronger ? 2 : 0));
            if (stronger) strongest = pressure;
            co_await g.loop(kStart + kFirstResume + kResumeBytes * i);
        }
    }
    const std::uint32_t whole = clean::to_whole(c, strongest);
    if ((c.fcr31 & kFpuCondition) != 0u) clean::leave_in_v1(c, word(0x80000000u));  // de 2^31 en adelante: no pasa con un mando
    clean::leave_in_f0(c, Float{whole});
    g.cycles(locked ? 8 : 7);
    co_return u16(whole);
}
constexpr auto fighter_input_get_binding_14_level_002AAF50 = order_pressure<0x002AAF50u, clean::pad_column::kDash>;
constexpr auto fighter_input_get_binding_4_level_002AB270 = order_pressure<0x002AB270u, clean::pad_column::kRevive2>;
constexpr auto fighter_input_get_binding_2_level_002AB590 = order_pressure<0x002AB590u, clean::pad_column::kRevive1>;
constexpr auto fighter_input_get_binding_8_level_002AB8B0 = order_pressure<0x002AB8B0u, clean::pad_column::kTechnique>;

// fighter_get_max_held_button_value_002ABBD0(a0 = mando): hace cuantos cuadros que se sostiene el boton de la tecnica (si lleva varios, el que mas).
Task fighter_get_max_held_button_value_002ABBD0(Guest &g) {
    struct Returns {
        std::uint32_t pads, value, resume;
    };
    static constexpr Returns kAt[kMeterCount] = {{0x002ABC8Cu, 0x002ABCACu, 0x002ABC20u}, {0x002ABCCCu, 0x002ABCECu, 0x002ABC2Cu}, {0x002ABD10u, 0x002ABD30u, 0x002ABC38u},
                                                 {0x002ABD54u, 0x002ABD74u, 0x002ABC44u}, {0x002ABD98u, 0x002ABDB8u, 0x002ABC50u}, {0x002ABDDCu, 0x002ABDFCu, 0x002ABC5Cu},
                                                 {0x002ABE20u, 0x002ABE40u, 0x002ABC68u}, {0x002ABE64u, 0x002ABE84u, 0x002ABC74u}};
    Cpu &c = *g.c;
    const std::uint32_t pad = u16(g.arg(0));
    std::uint32_t longest = 0u;
    g.cycles(9);
    if (!controls_locked(g)) {
        const std::uint32_t buttons = g.read16(clean::pad_row(pad) + clean::pad_column::kTechnique);
        clean::leave_in_v1(c, clean::kPadRow * pad);
        g.cycles(8);
        for (std::uint32_t i = 0u; i < kMeterCount; ++i) {
            g.cycles(3);
            if ((buttons & kMeters[i].bit) == 0u) continue;
            g.cycles(2);
            const std::uint32_t port = u32(co_await g.invoke(fn::get_pads_00135C90, kAt[i].pads)) + kPortBytes * pad;
            g.cycles(8);
            const std::uint32_t held_time = u16(co_await g.invoke(fn::convert_float_4_to_unsigned_half_0013CB10, kAt[i].value, port + kMeters[i].held_time));
            if (i != 0u) clean::leave_in_v1(c, held_time);
            g.cycles((i == 0u ? 4 : 5) + (held_time > longest ? 2 : 0));
            longest = std::max(longest, held_time);
            co_await g.loop(kAt[i].resume);
        }
    }
    g.cycles(8);
    co_return longest;
}

// fighter_check_input_level_reaches_13_002A9B10(a0 = mando): 1,0 si alguno de los dos botones de resucitar se apreta con fuerza 13 o mas, y 0,0 si no (en f0).
// MOD-HOOK: con cuanta fuerza hay que apretar para que valga: kEnough.
Task fighter_check_input_level_reaches_13_002A9B10(Guest &g) {
    constexpr std::uint32_t kEnough = 13u;
    Cpu &c = *g.c;
    const std::uint64_t pad = g.arg(0);
    const std::uint32_t locked = g.read8(clean::current_combat(c) + combate::control_bloqueado);
    g.cycles(7);
    std::uint64_t level = locked;  // lo que queda en v0
    bool enough = false;
    if (locked == 0u) {
        g.cycles(2);
        level = u16(co_await g.invoke(fn::fighter_input_get_binding_2_level_002AB590, 0x002A9B40u, pad));
        enough = level >= kEnough;
        g.cycles(4);
        if (!enough) {
            g.cycles(2);
            level = u16(co_await g.invoke(fn::fighter_input_get_binding_4_level_002AB270, 0x002A9B68u, pad));
            enough = level >= kEnough;
            g.cycles(4);
        }
        g.cycles(enough ? 5 : 2);
    } else {
        g.cycles(3);
    }
    clean::leave_in_f0(c, enough ? clean::kOne : clean::kZero);
    g.cycles(3);
    co_return enough ? word(clean::kOne.bits) : level;
}

// ---- Angulos ----

// angle_construct_002A9DD0(a0 = angulo, f12 = valor en radianes): un angulo son dos palabras: el valor y su tabla virtual, con un metodo que lo guarda entre -pi y pi. Devuelve a0.
Task angle_construct_002A9DD0(Guest &g) {
    constexpr std::uint32_t kTableAt = 4u, kSetMethod = 12u;
    const std::uint64_t angle = g.arg(0);
    g.write32(angle + kTableAt, dato::tv_angulo);
    g.cycles(10);
    co_await g.invoke(g.read32(g.read32(angle + kTableAt) + kSetMethod), 0x002A9DF8u, angle);
    g.cycles(5);
    co_return angle;
}

// compute_signed_angle_between_2d_points_002A9E10(a0, a1 = x y z del primer punto; a2, a3 = los del segundo, todos por direccion): hacia donde queda el segundo visto desde el primero, en
// radianes (en f0): 0 es -z, y es negativo si queda del lado de las x menores. 0 si son el mismo punto, o si la cuenta no da un numero.
Task compute_signed_angle_between_2d_points_002A9E10(Guest &g) {
    constexpr std::uint32_t kDirection = 64u, kReference = 80u, kDifference = 96u, kNormalized = 112u;  // en la pila: cuatro vectores
    constexpr Float kMinusOne{f32(-1.0f)};
    Cpu &c = *g.c;
    const std::uint64_t from_x = g.arg(0), to_x = g.arg(2);
    const std::uint32_t from_z = u32(g.arg(1)), to_z = u32(g.arg(3)), frame = reg(c, sp);
    const auto same = [&](std::uint64_t from, std::uint64_t to) { return clean::equal(c, g.read_float(from), g.read_float(to)); };
    Float result{f32(0.0f)};
    g.cycles(13);
    bool together = same(from_x, to_x);
    if (together) {
        g.cycles(5);
        together = same(from_z, to_z);
    }
    if (!together) {
        const Float z = g.sub(g.read_float(to_z), g.read_float(from_z)), x = g.sub(g.read_float(to_x), g.read_float(from_x));
        clean::store_origin(frame + kReference);
        g.write_float(frame + kReference + 4u, kMinusOne);
        clean::store_origin(frame + kDifference);
        g.write_float(frame + kDifference + 4u, z);
        g.write_float(frame + kDifference, x);
        g.copy128(frame + kDifference, frame + kDirection, v0);
        g.cycles(24);
        co_await g.invoke(fn::vec3_normalize_00323F00, 0x002A9EC0u, frame + kDirection);
        g.copy128(frame + kDirection, frame + kNormalized, v0);
        g.cycles(10);
        Float cosine = (co_await g.invoke(fn::vec3_dot_00323DD0, 0x002A9EE8u, frame + kNormalized, frame + kReference)).f0;

        // Entre -1 y 1, por si el redondeo se pasa.
        const Float least = g.read_float(reg(c, gp) - gp_::coseno_minimo_entre_puntos);
        bool outside = clean::less(c, cosine, least);
        g.cycles(4);
        if (outside) {
            cosine = least;
        } else {
            const Float most = g.read_float(reg(c, gp) - gp_::coseno_maximo_entre_puntos);
            outside = !clean::less_or_equal(c, cosine, most);
            g.cycles(4);
            if (outside) cosine = most;
        }
        if (outside) {
            g.cycles(2);
            co_await g.loop(0x002A9F08u);
        }
        g.cycles(2);
        const Float angle = (co_await g.invoke(fn::maybe_forward_angle_double_math_call_0011D270, 0x002A9F10u, cosine)).f0;  // el arco coseno
        g.cycles(3);
        const std::uint64_t wide = co_await g.invoke(fn::convert_float_to_double_0011F118, 0x002A9F1Cu, angle);
        g.cycles(2);
        const bool not_a_number = co_await g.invoke(fn::double_is_nan_0011CB60, 0x002A9F24u, wide) != 0u;
        g.cycles(2);
        if (!not_a_number) {
            const bool left = clean::less(c, g.read_float(to_x), g.read_float(from_x));
            result = left ? clean::negated(angle) : angle;
            g.cycles(9);
        }
        co_await g.loop(0x002A9E58u);
    }
    clean::leave_in_f0(c, result);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// De que lado queda un angulo: los cuatro cuartos de vuelta.
namespace quarter {
constexpr std::uint32_t kAhead = 0u, kBehind = 1u, kNegative = 2u, kPositive = 3u;
}  // namespace quarter

// fighter_classify_angle_against_six_limits_002AA6B0(a0 = angulo): en que cuarto de vuelta cae (`quarter`): hasta 45 grados a cada lado es adelante. Los seis limites estan en el disco, de a dos por
// cuarto, y cada uno se lleva antes a entre -pi y pi. El de atras es lo que queda.
Task fighter_classify_angle_against_six_limits_002AA6B0(Guest &g) {
    constexpr Float kPi{0x40490FDBu}, kMinusPi{0xC0490FDBu}, kTwoPi{0x40C90FDBu};
    constexpr std::uint32_t kTableAt = 4u, kGetMethod = 8u, kLimits = 6u;
    constexpr std::uint32_t kOverBack = 0x002AA8F8u, kUnderBack = 0x002AA920u, kReduceBytes = 0x50u;  // retornos de la vuelta de cada limite
    struct Limit {
        std::uint32_t resume, back;
        bool inclusive, inside;  // si el limite cuenta; y que tiene que dar "menor que el limite" para seguir en ese cuarto
    };
    static constexpr Limit kLimit[kLimits] = {{0x002AA6F8u, 0x002AA708u, true, false}, {0x002AA750u, 0x002AA760u, false, true},   // -45 y 45: adelante
                                              {0x002AA7B0u, 0x002AA7C0u, false, true}, {0x002AA808u, 0x002AA818u, true, false},   // -45 y -135: del lado negativo
                                              {0x002AA868u, 0x002AA878u, true, false}, {0x002AA8C0u, 0x002AA8D0u, false, true}};  // 45 y 135: del positivo
    static constexpr std::uint32_t kQuarters[] = {quarter::kAhead, quarter::kNegative, quarter::kPositive};
    Cpu &c = *g.c;
    const std::uint64_t angle = g.arg(0);
    g.cycles(3);
    for (std::uint32_t i = 0u; i < kLimits; ++i) {
        const Limit &limit = kLimit[i];
        Float value = g.read_float(reg(c, gp) - gp_::limites_cuarto_de_vuelta + 4u * i);
        const bool over = !clean::less_or_equal(c, value, kPi);
        g.cycles(8);
        if (over) {
            g.cycles(5);
            value = g.sub((co_await g.invoke(fn::forward_to_fmodf_0011D2A0, kOverBack + kReduceBytes * i, g.add(kPi, value), kTwoPi)).f0, kPi);
            g.cycles(5);
            co_await g.loop(limit.resume);
        } else {
            const bool under = clean::less(c, value, kMinusPi);
            g.cycles(7);
            if (under) {
                g.cycles(5);
                value = g.add(kPi, (co_await g.invoke(fn::forward_to_fmodf_0011D2A0, kUnderBack + kReduceBytes * i, g.sub(value, kPi), kTwoPi)).f0);
                g.cycles(5);
                co_await g.loop(limit.resume);
            }
        }
        g.cycles(4);
        const Float turned = (co_await g.invoke(g.read32(g.read32(angle + kTableAt) + kGetMethod), limit.back, angle)).f0;
        const bool inside = (limit.inclusive ? clean::less_or_equal(c, turned, value) : clean::less(c, turned, value)) == limit.inside;
        g.cycles(3);
        const bool second = i % 2u == 1u;
        if (second && inside) {
            g.cycles(7);
            co_return kQuarters[i / 2u];
        }
        if (!second && !inside) ++i;  // el otro limite de ese cuarto ya no se mira
    }
    g.cycles(6);
    co_return quarter::kBehind;
}

// ---- Hacia donde va la cruz ----

// fighter_read_stick_or_dpad_vector_002AAAE0(a0 = donde escribir, a1 = mando): (angulo, cuanto) de la palanca. Si esta en el medio, vale la cruz: entera, en una de ocho direcciones. 0 es arriba y
// los angulos crecen hacia la derecha.
// MOD-HOOK: que la cruz mueva como la palanca: kDirections.
Task fighter_read_stick_or_dpad_vector_002AAAE0(Guest &g) {
    struct Direction {
        std::uint32_t buttons;
        Float angle;
    };
    static constexpr Direction kDirections[] = {{cross::kRight | cross::kDown, Float{0x4016CBE4u}}, {cross::kLeft | cross::kDown, Float{0xC016CBE4u}},  // 135 grados
                                                {cross::kRight | cross::kUp, Float{0x3F490FDBu}},   {cross::kLeft | cross::kUp, Float{0xBF490FDBu}},    // 45
                                                {cross::kRight, Float{0x3FC90FDBu}},                {cross::kLeft, Float{0xBFC90FDBu}},                 // 90
                                                {cross::kDown, Float{0x40490FDBu}},                 {cross::kUp, Float{f32(0.0f)}}};
    constexpr std::uint32_t kStick = 72u, kAmount = 4u;  // en la pila
    constexpr std::uint32_t kCount = std::size(kDirections);
    Cpu &c = *g.c;
    const std::uint32_t out = u32(g.arg(0)), stick = reg(c, sp) + kStick;
    const std::uint64_t pad = signed_port(g.arg(1));
    const std::uint32_t locked = g.read8(clean::current_combat(c) + combate::control_bloqueado);
    clean::leave_in_v1(c, locked);
    g.cycles(9);
    if (locked != 0u) {
        g.write_float(out, clean::kZero);
        g.write_float(out + kAmount, clean::kZero);
        g.cycles(9);
        co_return c.r[v0].d[0];
    }
    g.cycles(3);
    std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x002AAB1Cu);
    g.cycles(4);
    co_await g.invoke(fn::fighter_compute_point_or_midpoint_pair_0013AC90, 0x002AAB2Cu, stick, pads, pad);
    const bool still = clean::equal(c, clean::kZero, g.read_float(stick + kAmount));
    g.cycles(7);
    if (still) {
        g.cycles(2);
        pads = co_await g.invoke(fn::get_pads_00135C90, 0x002AAB64u);
        g.cycles(3);
        const std::uint32_t buttons = u32(co_await g.invoke(fn::pad_get_held_0013B1E0, 0x002AAB70u, pads, pad)) & cross::kAny;
        clean::leave_in_v1(c, buttons);
        g.cycles(5);
        if (buttons != 0u) {
            // El original compara de a una; con dos lados opuestos a la vez no es ninguna, y queda el angulo de la palanca.
            std::uint32_t i = 0u;
            while (i < kCount && kDirections[i].buttons != buttons) ++i;
            if (i < kCount) g.write_float(stick, kDirections[i].angle);
            g.write_float(stick + kAmount, clean::kOne);
            clean::leave_in_v1(c, word(clean::kOne.bits));
            g.cycles(i == 0u ? 10 : i < 7u ? 11 + 3 * static_cast<int>(i) : 30 - (i == kCount ? 1 : 0));
        }
        co_await g.loop(0x002AAB48u);
    }
    g.write_float(out, g.read_float(stick));
    clean::leave_in_f0(c, g.read_float(stick + kAmount));
    g.write32(out + kAmount, c.f[0]);
    g.cycles(11);
    co_return c.r[v0].d[0];
}

// Que lado de la cruz es una direccion del luchador. Con luchador::codigo_pendiente en 1 o 2 es fijo (1: mira hacia la derecha de la pantalla; 2: hacia la izquierda); en 0 depende de hacia donde
// mira visto desde la camara (`quarter`).
struct CrossSide {
    std::uint32_t facing_right, facing_left, ahead, behind, negative, positive;
};
// fighter_cross_is_forward_002AA480 y las otras tres(a0 = luchador, a1 = botones): 1 si la cruz va para ese lado. Los retornos del original, contados desde el comienzo de cada una, son los mismos.
// MOD-HOOK: controles fijos, sin mirar la camara: contestar siempre con facing_right y facing_left.
template <std::uint32_t kStart, CrossSide kSide>
Task cross_is(Guest &g) {
    constexpr std::uint32_t kForward = 64u, kTurned = 80u, kDirection = 96u, kCamera = 112u;                         // en la pila: tres vectores y una matriz
    constexpr std::uint32_t kRelative = 176u, kOwnAngle = 184u, kCameraAngle = 192u, kDirectionZ = 200u, kDirectionX = 204u;  // tres angulos y dos decimales
    constexpr std::uint32_t kAngleTable = dato::tv_angulo, kAngleTableAt = 4u, kSetAngle = 12u;
    constexpr std::uint32_t kFacingRight = 1u, kFacingLeft = 2u;
    constexpr Float kHalfTurn{f32(3.14159274f)};
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), buttons = u16(g.arg(1)), frame = reg(c, sp), combat = clean::current_combat(c);
    clean::leave_in_v1(c, word(combat));
    g.cycles(11);
    if (g.read8(combat + combate::control_bloqueado) != 0u) {
        g.cycles(7);
        co_return 0u;
    }
    const std::uint32_t facing = g.read16(fighter + luchador::codigo_pendiente);
    std::uint32_t wanted = 0u;
    g.cycles(3);
    if (facing == kFacingLeft) {
        wanted = kSide.facing_left;
        g.cycles(3);
    } else if (facing != 0u) {
        if (facing == kFacingRight) wanted = kSide.facing_right;
        clean::leave_in_v1(c, 1u);
        g.cycles(6);
    } else {
        // Hacia donde mira la camara: su matriz sin la posicion, aplicada a (0, 0, 1), y sin altura.
        g.cycles(3);
        co_await g.invoke(fn::mat4_copy_002A9FD0, kStart + 0x94u, frame + kCamera, g.read32(combat + combate::camara));
        g.cycles(2);
        const std::uint64_t position = co_await g.invoke(fn::get_address_at_offset_48_00145530, kStart + 0x9Cu, frame + kCamera);
        g.cycles(2);
        co_await g.invoke(fn::vec4_set_origin_00145500, kStart + 0xA4u, position);
        g.cycles(7);
        const std::uint64_t forward = co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, kStart + 0xC0u, frame + kForward, clean::kZero, clean::kZero, clean::kOne, clean::kOne);
        g.cycles(4);
        co_await g.invoke(fn::vec4_transform_mat4_003239D0, kStart + 0xD0u, frame + kTurned, forward, frame + kCamera);
        g.cycles(3);
        co_await g.invoke(fn::vec4_copy_001FD0B0, kStart + 0xDCu, frame + kDirection, frame + kTurned);
        g.cycles(3);
        co_await g.invoke(fn::copy_float_to_offset_4_002A9FC0, kStart + 0xE8u, frame + kDirection, reg(c, gp) - gp_::direccion_camara_altura_cruz);
        g.cycles(2);
        co_await g.invoke(fn::vec3_normalize_and_return_002A9F90, kStart + 0xF0u, frame + kDirection);  // la normaliza
        g.cycles(2);
        g.write_float(frame + kDirectionZ, (co_await g.invoke(fn::get_float_at_8_00194870, kStart + 0xF8u, frame + kDirection)).f0);
        g.cycles(3);
        g.write_float(frame + kDirectionX, (co_await g.invoke(fn::get_float_at_0_00194890, kStart + 0x104u, frame + kDirection)).f0);
        g.cycles(6);
        const Float camera_angle = (co_await g.invoke(fn::compute_signed_angle_between_2d_points_002A9E10, kStart + 0x11Cu, reg(c, gp) - gp_::angulo_origen_x_cruz,
                                                      reg(c, gp) - gp_::angulo_origen_z_cruz, frame + kDirectionX, frame + kDirectionZ)).f0;

        // Hacia donde mira el luchador visto desde la camara.
        g.cycles(6);
        co_await g.invoke(fn::angle_construct_002A9DD0, kStart + 0x134u, frame + kCameraAngle, g.add(kHalfTurn, camera_angle));
        g.cycles(3);
        co_await g.invoke(fn::set_heading_00145270, kStart + 0x140u, frame + kOwnAngle, g.read32(fighter + luchador::puntero_nodo));
        g.write32(frame + kRelative + kAngleTableAt, kAngleTable);
        const Float relative = g.sub(g.read_float(frame + kOwnAngle), g.read_float(frame + kCameraAngle));
        g.cycles(10);
        co_await g.invoke(g.read32(kAngleTable + kSetAngle), kStart + 0x168u, frame + kRelative, relative);
        g.cycles(2);
        const std::uint32_t side = u16(co_await g.invoke(fn::fighter_classify_angle_against_six_limits_002AA6B0, kStart + 0x170u, frame + kRelative));
        g.cycles(4);
        if (side == quarter::kPositive) {
            wanted = kSide.positive;
            g.cycles((buttons & wanted) != 0u ? -1 : 0);  // la unica que tarda uno menos cuando es
        } else if (side == quarter::kNegative) {
            wanted = kSide.negative;
            g.cycles(3);
        } else {
            clean::leave_in_v1(c, 1u);
            wanted = side == quarter::kBehind ? kSide.behind : side == quarter::kAhead ? kSide.ahead : 0u;
            g.cycles(side == quarter::kBehind ? 6 : side == quarter::kAhead ? 8 : 9);
        }
    }
    const bool pointed = (buttons & wanted) != 0u;
    g.cycles(wanted == 0u ? 9 : pointed ? 14 : 12);
    co_return pointed ? 1u : 0u;
}
constexpr auto fighter_cross_is_side_down_002A9BA0 = cross_is<0x002A9BA0u, CrossSide{cross::kDown, cross::kUp, cross::kRight, cross::kLeft, cross::kUp, cross::kDown}>;
constexpr auto fighter_cross_is_side_up_002AA020 = cross_is<0x002AA020u, CrossSide{cross::kUp, cross::kDown, cross::kLeft, cross::kRight, cross::kDown, cross::kUp}>;
constexpr auto fighter_cross_is_back_002AA250 = cross_is<0x002AA250u, CrossSide{cross::kLeft, cross::kRight, cross::kDown, cross::kUp, cross::kRight, cross::kLeft}>;
constexpr auto fighter_cross_is_forward_002AA480 = cross_is<0x002AA480u, CrossSide{cross::kRight, cross::kLeft, cross::kUp, cross::kDown, cross::kLeft, cross::kRight}>;

// ---- Los ultimos cuadros del mando ----

// Un cuadro del historial son tres mascaras: los botones apretados, los recien apretados y los recien soltados. Lo que se busca: de cada una, alguno de estos (0 = esa no se mira).
struct ButtonsWanted {
    static constexpr std::uint32_t kHistory = 14u, kFrames = 20u, kPressed = 2u, kReleased = 4u;  // donde empieza en el mando, cuantos cuadros guarda, y en cada cuadro
    std::uint64_t held, pressed, released;  // enteros, como llegan: el original mira si son 0 con los 64 bits y busca con los 16 de abajo

    bool nothing(Guest &g) const {
        if (u16(held) != 0u) return false;
        g.cycles(3);
        if (u16(pressed) != 0u) return false;
        g.cycles(3);
        return u16(released) == 0u;
    }
    bool are_in(Guest &g, std::uint32_t frame) const {
        g.cycles(2);
        if (held != 0u) {
            g.cycles(4);
            if ((g.read16(frame) & u16(held)) == 0u) return false;
        }
        return one_is_in(g, frame + kPressed, pressed) && one_is_in(g, frame + kReleased, released);
    }

private:
    static bool one_is_in(Guest &g, std::uint32_t at, std::uint64_t mask) {
        g.cycles(2);
        if (mask == 0u) return true;
        const std::uint32_t buttons = g.read16(at);
        clean::leave_in_v1(*g.c, buttons);
        const bool found = (buttons & u16(mask)) != 0u;
        g.cycles(found ? 6 : 5);
        return found;
    }
};
// El metodo del control que devuelve al de un jugador, o 0 si es otro. Con uno de jugador, el boton que apunta hacia el rival tuvo que haberse soltado en algun momento de esos cuadros.
constexpr std::uint32_t kPlayerMethod = 196u;

// Las dos guardan en su pila lo que van a necesitar en cada cuadro, con el registro v0 entero (128 bits). Lo que se lee son las variables; esto es para que la pila quede como la del original.
void keep(Guest &g, std::uint32_t at, std::uint64_t value) {
    g.c->r[v0].d[0] = value;
    st128(at, g.c->r[v0]);
}

// fighter_scan_command_list_with_masks_002A9910(a0 = luchador, a1 = mando, a2 = solo hacia adelante, a3, t0, t1 = botones apretados, recien apretados y recien soltados, t2 = nunca hacia adelante, si
// a2 es 0): 1 si en alguno de los ultimos veinte cuadros se pidio eso.
// MOD-HOOK: que tan atras se perdona un comando: ButtonsWanted::kFrames (20 cuadros, lo que guarda el historial: solo se puede bajar).
Task fighter_scan_command_list_with_masks_002A9910(Guest &g) {
    constexpr std::uint32_t kReleasedAt = 160u, kPressedAt = 176u, kPortAt = 192u, kNeverAt = 222u, kOnlyAt = 223u;  // en la pila
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    const std::uint32_t pad = u16(g.arg(1)), stack = reg(c, sp);
    const bool only_forward = u8(g.arg(2)) != 0u, never_forward = u8(c.r[t2].d[0]) != 0u;
    const ButtonsWanted wanted{g.arg(3), c.r[t0].d[0], c.r[t1].d[0]};
    g.write8(stack + kOnlyAt, u32(g.arg(2)));
    g.write8(stack + kNeverAt, c.r[t2].w[0]);
    g.cycles(19);
    if (wanted.nothing(g)) {
        g.cycles(14);
        co_return 0u;
    }
    g.cycles(2);
    std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x002A9984u);
    g.cycles(3);
    const std::uint64_t port64 = co_await g.invoke(fn::get_record_336_address_at_60_0013B260, 0x002A9990u, pads, pad);
    const std::uint32_t port = u32(port64);
    keep(g, stack + kPortAt, port64);
    keep(g, stack + kPressedAt, u16(wanted.pressed));
    keep(g, stack + kReleasedAt, u16(wanted.released));
    g.cycles(6);
    for (std::uint32_t back = 0u;;) {
        g.cycles(4);
        const std::uint32_t frame = u32(co_await g.invoke(fn::pad_history_get_entry_back_0013B420, 0x002A99B8u, port + ButtonsWanted::kHistory, back));
        g.cycles(4);
        bool good = true;
        int next = 5;  // lo que tarda en pasar al siguiente
        if (only_forward) {
            g.cycles(3);
            good = u8(co_await g.invoke(fn::fighter_cross_is_forward_002AA480, 0x002A9A70u, fighter, g.read16(frame))) != 0u;
            g.cycles(3);
            if (!good) {
                co_await g.loop(0x002A9A48u);
            } else {
                const std::uint32_t control = g.read32(fighter + luchador::control);
                g.cycles(3);
                if (control != 0u) {
                    g.cycles(4);
                    const std::uint64_t player = co_await g.invoke(g.read32(g.read32(control + tarea_control_luchador::tabla_virtual) + kPlayerMethod), 0x002A9A98u, control);
                    g.cycles(2);
                    if (player != 0u) {
                        g.cycles(3);
                        const std::uint32_t forward = u16(co_await g.invoke(fn::fighter_build_direction_bit_mask_002ACA70, 0x002A9AACu, player, command::kForward));
                        g.cycles(2);
                        pads = co_await g.invoke(fn::get_pads_00135C90, 0x002A9AB4u);
                        g.cycles(3);
                        const std::uint32_t own_port = u32(co_await g.invoke(fn::get_record_336_address_at_60_0013B260, 0x002A9AC0u, pads, pad));
                        g.cycles(3);
                        good = u8(co_await g.invoke(fn::command_find_entry_without_mask_bits_0013B3C0, 0x002A9ACCu, own_port + ButtonsWanted::kHistory, forward)) != 0u;
                        g.cycles(3);
                    }
                }
                if (!good) {
                    g.cycles(2);
                    next = 4;
                }
                co_await g.loop(good ? 0x002A99E8u : 0x002A9A4Cu);
            }
        } else {
            g.cycles(3);
            if (never_forward) {
                g.cycles(3);
                good = co_await g.invoke(fn::fighter_cross_is_forward_002AA480, 0x002A99E0u, fighter, g.read16(frame)) == 0u;
                g.cycles(2);
            }
        }
        if (good && wanted.are_in(g, frame)) {
            g.cycles(14);
            co_return 1u;
        }
        g.cycles(next);
        if (++back == ButtonsWanted::kFrames) break;
        co_await g.loop(0x002A99A8u);
    }
    g.cycles(14);
    co_return 0u;
}

// fighter_match_commands_with_pad_masks_002A96D0(a0 = luchador, a1 = mando, a2 = solo hacia adelante, a3, t0, t1 = botones apretados, recien apretados y recien soltados): lo mismo, pero ademas
// los borra de todos los cuadros donde estan, para que no vuelvan a contar.
Task fighter_match_commands_with_pad_masks_002A96D0(Guest &g) {
    constexpr std::uint32_t kReleasedRestAt = 160u, kPressedRestAt = 176u, kHeldRestAt = 192u, kReleasedAt = 208u, kPressedAt = 224u, kPortAt = 240u, kFoundAt = 256u, kOnlyAt = 287u;  // en la pila
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    const std::uint32_t pad = u16(g.arg(1)), stack = reg(c, sp);
    const bool only_forward = u8(g.arg(2)) != 0u;
    const ButtonsWanted wanted{g.arg(3), c.r[t0].d[0], c.r[t1].d[0]};
    g.write8(stack + kOnlyAt, u32(g.arg(2)));
    g.cycles(18);
    if (wanted.nothing(g)) {
        g.cycles(14);
        co_return 0u;
    }
    bool found = false;
    g.write8(stack + kFoundAt, 0u);
    g.cycles(3);
    std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x002A9744u);
    g.cycles(3);
    const std::uint64_t port64 = co_await g.invoke(fn::pad_get_port_state_0013B240, 0x002A9750u, pads, pad);
    const std::uint32_t port = u32(port64), pressed = u16(wanted.pressed), released = u16(wanted.released);
    keep(g, stack + kPortAt, port64);
    keep(g, stack + kPressedAt, pressed);
    keep(g, stack + kReleasedAt, released);
    keep(g, stack + kHeldRestAt, ~std::uint64_t{u16(wanted.held)});
    keep(g, stack + kPressedRestAt, ~std::uint64_t{pressed});
    keep(g, stack + kReleasedRestAt, ~std::uint64_t{released});
    g.cycles(14);
    for (std::uint32_t back = 0u;;) {
        g.cycles(4);
        const std::uint32_t frame = u32(co_await g.invoke(fn::pad_history_get_entry_back_copy_0013B500, 0x002A9798u, port + ButtonsWanted::kHistory, back));
        g.cycles(4);
        bool good = true;
        if (only_forward) {
            g.cycles(3);
            good = u8(co_await g.invoke(fn::fighter_cross_is_forward_002AA480, 0x002A9870u, fighter, g.read16(frame))) != 0u;
            g.cycles(3);
            if (good) {
                const std::uint32_t control = g.read32(fighter + luchador::control);
                g.cycles(3);
                if (control != 0u) {
                    g.cycles(4);
                    const std::uint64_t player = co_await g.invoke(g.read32(g.read32(control + tarea_control_luchador::tabla_virtual) + kPlayerMethod), 0x002A9898u, control);
                    g.cycles(2);
                    if (player != 0u) {
                        g.cycles(3);
                        const std::uint32_t forward = u16(co_await g.invoke(fn::fighter_build_direction_bit_mask_002ACA70, 0x002A98ACu, player, command::kForward));
                        g.cycles(2);
                        pads = co_await g.invoke(fn::get_pads_00135C90, 0x002A98B4u);
                        g.cycles(3);
                        const std::uint32_t own_port = u32(co_await g.invoke(fn::get_record_336_address_at_60_0013B260, 0x002A98C0u, pads, pad));
                        g.cycles(3);
                        good = u8(co_await g.invoke(fn::command_find_entry_without_mask_bits_0013B3C0, 0x002A98CCu, own_port + ButtonsWanted::kHistory, forward)) != 0u;
                        g.cycles(good ? 5 : 3);
                    }
                }
            }
            co_await g.loop(good ? 0x002A97A8u : 0x002A9848u);
        }
        if (good && wanted.are_in(g, frame)) {
            found = true;
            g.write8(stack + kFoundAt, 1u);
            g.write16(frame, g.read16(frame) & ~u32(wanted.held));
            g.write16(frame + ButtonsWanted::kPressed, g.read16(frame + ButtonsWanted::kPressed) & ~u32(wanted.pressed));
            g.write16(frame + ButtonsWanted::kReleased, g.read16(frame + ButtonsWanted::kReleased) & ~u32(wanted.released));
            clean::leave_in_v1(c, u16(~u32(wanted.released)));
            g.cycles(18);
        }
        g.cycles(5);
        if (++back == ButtonsWanted::kFrames) break;
        co_await g.loop(0x002A9788u);
    }
    g.cycles(14);
    co_return found ? 1u : 0u;
}

// ---- De comandos a botones, y al reves ----

struct CommandOrder {
    std::uint32_t bit, mask_of;  // y la funcion que da la mascara de su boton (columnas +2, +4, +6 y +8 de la fila del mando)
};
constexpr std::uint32_t kOrderCount = 4u;
constexpr CommandOrder kOrders[kOrderCount] = {{command::kButton1, 0x002AAD50u}, {command::kButton2, 0x002AAD10u}, {command::kGuard, 0x002AACD0u}, {command::kTechnique, 0x002AAC90u}};  // resucitar 1 y 2, guardia y tecnica
constexpr std::uint32_t kPadMethod = 224u;                    // del control: el numero de su mando
constexpr std::uint32_t kFacingRight = 1u, kFacingLeft = 2u;  // luchador::codigo_vigente; 0 = lo decide la camara

std::uint32_t pad_method(Guest &g, std::uint64_t control) { return g.read32(g.read32(control + tarea_control_luchador::tabla_virtual) + kPadMethod); }

// fighter_build_direction_bit_mask_002ACA70(a0 = control, a1 = comando): con que botones se da. Si adelante depende de la camara, los cuatro de la cruz.
Task fighter_build_direction_bit_mask_002ACA70(Guest &g) {
    struct Returns {
        std::uint32_t pad, mask, resume;
    };
    static constexpr Returns kAt[kOrderCount] = {
        {0x002ACB84u, 0x002ACB8Cu, 0x002ACB48u}, {0x002ACBA8u, 0x002ACBB0u, 0x002ACB54u}, {0x002ACBCCu, 0x002ACBD4u, 0x002ACB60u}, {0x002ACBF0u, 0x002ACBF8u, 0x002ACB6Cu}};
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    const std::uint32_t wanted = u16(g.arg(1));
    const bool forward = (wanted & command::kForward) != 0u, back = (wanted & command::kBack) != 0u;
    std::uint32_t buttons = 0u;
    g.cycles(9);
    const std::uint32_t fighter = u32(co_await g.invoke(fn::control_get_fighter_002B15F0, 0x002ACA94u, control));
    const std::uint32_t facing = g.read16(fighter + luchador::codigo_vigente);
    clean::leave_in_v1(c, facing == kFacingRight || facing == kFacingLeft ? wanted : facing);
    g.cycles(4);
    if (facing == kFacingLeft) {
        buttons = (forward ? cross::kLeft : 0u) | (back ? cross::kRight : 0u);
        g.cycles(8 + (forward ? 2 : 0) + (back ? 2 : 0));
    } else if (facing == kFacingRight) {
        buttons = (forward ? cross::kRight : 0u) | (back ? cross::kLeft : 0u);
        g.cycles(11 + (forward ? 2 : 0) + (back ? 3 : 0));
    } else if (facing == 0u) {
        buttons = forward || back ? cross::kAny : 0u;
        g.cycles(10 + (forward || back ? 3 : 0));
    } else {
        g.cycles(7);
    }
    for (std::uint32_t i = 0u; i < kOrderCount; ++i) {
        g.cycles(3);
        if ((wanted & kOrders[i].bit) == 0u) continue;
        g.cycles(4);
        const std::uint64_t pad = co_await g.invoke(pad_method(g, control), kAt[i].pad, control);
        g.cycles(2);
        buttons |= u16(co_await g.invoke(kOrders[i].mask_of, kAt[i].mask, pad));
        g.cycles(3);
        co_await g.loop(kAt[i].resume);
    }
    g.cycles(8);
    co_return buttons;
}

// fighter_build_input_mask_from_flags_002ACC20(a0 = control, a1 = botones): que comando es. Arriba y abajo no dependen de adonde mira.
Task fighter_build_input_mask_from_flags_002ACC20(Guest &g) {
    struct Returns {
        std::uint32_t pad, mask;
    };
    static constexpr Returns kAt[kOrderCount] = {{0x002ACD54u, 0x002ACD5Cu}, {0x002ACD84u, 0x002ACD8Cu}, {0x002ACDB4u, 0x002ACDBCu}, {0x002ACDE4u, 0x002ACDECu}};
    const std::uint64_t control = g.arg(0), given = g.arg(1);
    const std::uint32_t buttons = u16(given);
    const auto is_down = [&](std::uint32_t side) { return (buttons & side) != 0u; };
    bool forward = false, back = false;
    g.cycles(9);
    std::uint64_t fighter = co_await g.invoke(fn::control_get_fighter_002B15F0, 0x002ACC44u, control);
    const std::uint32_t facing = g.read16(fighter + luchador::codigo_vigente);
    g.cycles(4);
    if (facing == kFacingLeft) {
        forward = is_down(cross::kLeft);
        back = is_down(cross::kRight);
        g.cycles(8 + (forward ? 2 : 0) + (back ? 2 : 0));
    } else if (facing == kFacingRight) {
        forward = is_down(cross::kRight);
        back = is_down(cross::kLeft);
        g.cycles(11 + (forward ? 2 : 0) + (back ? 3 : 0));
    } else if (facing == 0u) {
        g.cycles(7);
        fighter = co_await g.invoke(fn::control_get_fighter_002B15F0, 0x002ACC78u, control);
        g.cycles(3);
        forward = co_await g.invoke(fn::fighter_cross_is_forward_002AA480, 0x002ACC84u, fighter, given) != 0u;
        g.cycles(4 + (forward ? 2 : 0));
        fighter = co_await g.invoke(fn::control_get_fighter_002B15F0, 0x002ACC9Cu, control);
        g.cycles(3);
        back = co_await g.invoke(fn::fighter_cross_is_back_002AA250, 0x002ACCA8u, fighter, given) != 0u;
        g.cycles(3 + (back ? 3 : 0));
    } else {
        g.cycles(7);
    }
    const bool up = is_down(cross::kUp), down = is_down(cross::kDown);
    std::uint32_t result = (forward ? command::kForward : 0u) | (back ? command::kBack : 0u) | (up ? command::kUp : 0u) | (down ? command::kDown : 0u);
    g.cycles(6 + (up ? 2 : 0) + (down ? 2 : 0));
    for (std::uint32_t i = 0u; i < kOrderCount; ++i) {
        g.cycles(4);
        const std::uint64_t pad = co_await g.invoke(pad_method(g, control), kAt[i].pad, control);
        g.cycles(2);
        const bool ordered = is_down(u32(co_await g.invoke(kOrders[i].mask_of, kAt[i].mask, pad)));
        if (ordered) result |= kOrders[i].bit;
        g.cycles(ordered ? 6 : 4);
    }
    g.cycles(7);
    co_return result;
}

// combat_init_pad_button_bit_maps_002AC4B0(sin argumentos): arma las filas de los dos mandos en dato::tabla_mandos_luchador, con la orden que se le dio a cada boton en las opciones. Varios botones
// pueden dar la misma.
// MOD-HOOK: cambiar los botones de la pelea: despues de esta, la fila de cada mando se puede escribir a gusto (24 bytes; las columnas, en clean::pad_column).
Task combat_init_pad_button_bit_maps_002AC4B0(Guest &g) {
    struct Button {
        std::uint32_t number, bit, back;  // numero en las opciones, su bit en el mando y el retorno
    };
    static constexpr Button kButtons[] = {{2u, 0x2000u, 0x002AC54Cu}, {1u, 0x4000u, 0x002AC570u}, {3u, 0x1000u, 0x002AC594u}, {0u, 0x8000u, 0x002AC5B8u},
                                          {6u, 0x0400u, 0x002AC5DCu}, {7u, 0x0100u, 0x002AC600u}, {4u, 0x0800u, 0x002AC624u}, {5u, 0x0200u, 0x002AC648u}};
    constexpr std::uint32_t kPads = 2u, kColumns = 12u, kColumnsPerTurn = 6u;
    Cpu &c = *g.c;
    g.cycles(7);
    const std::uint64_t options = co_await g.invoke(fn::maybe_get_global_config_block_pointer_00359190, 0x002AC4CCu);
    g.cycles(2);
    for (std::uint32_t pad = 0u;;) {
        const std::uint32_t row = clean::pad_row(pad);
        g.cycles(4);
        co_await g.invoke(fn::pad_record_word_60_is_nonzero_00359360, 0x002AC4E4u, options, pad);  // lo que contesta no se usa
        g.cycles(9);
        for (std::uint32_t column = 0u;;) {
            for (std::uint32_t i = 0u; i < kColumnsPerTurn; ++i) g.write16(row + 2u * (column + i), 0u);
            column += kColumnsPerTurn;
            g.cycles(13);
            if (column == kColumns) break;
            co_await g.loop(0x002AC508u);
        }
        g.cycles(4);
        for (const Button &one : kButtons) {
            const std::uint32_t order = u32(co_await g.invoke(fn::pad_record_get_word_by_index_00359380, one.back, options, pad, one.number));
            g.write16(row + 2u * order, g.read16(row + 2u * order) | one.bit);
            g.cycles(9);
        }
        if (++pad == kPads) break;
        co_await g.loop(0x002AC4D4u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

}  // namespace
