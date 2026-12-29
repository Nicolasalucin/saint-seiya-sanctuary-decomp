// fighter: los quejidos y los sonidos comunes que se sostienen, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Los demas sonidos del luchador estan en fighter_sound_clean.cpp, y las voces que se sostienen, en fighter_damage_tasks.cpp (fighter_tick_effect_status_scaled_dt_002A6E50).
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 2A6B00 2A72F0 3BC870 3BBF80 3BC620

namespace {

// fighter_cry_out_002A6B00(a0 = luchador, a1 = 0, 1 o 2: que tan fuerte fue el golpe): se queja y le vibra el mando. Con 0 y 1 la voz se sortea entre tres; con 2 es siempre la misma.
// Con cualquier otro numero no hace nada. Devuelve lo que contesto el banco de voces.
// MOD-HOOK: que voces dice al recibir un golpe: kVoices (12 a 14, 15 a 17 y 18). MOD-HOOK: la vibracion del mando de cada una: dato::vibracion_por_quejido (fuerza y cuadros).
Task fighter_cry_out_002A6B00(Guest &g) {
    constexpr std::uint32_t kStrong = 2u, kRowBytes = 4u;
    constexpr std::uint32_t kVoices[] = {12u, 15u, 18u};  // la primera; con 0 y 1, tambien las dos que siguen
    constexpr std::uint32_t kVibrateMethod = 220u;        // de la tabla virtual del control: a1 = fuerza, f12 = cuadros
    constexpr std::uint32_t kBackVoice[] = {0x002A6B54u, 0x002A6BC8u, 0x002A6C30u}, kBackVibrate[] = {0x002A6BACu, 0x002A6C20u, 0x002A6C88u};
    constexpr int kCycles[] = {19, 17, 11};
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    const std::uint32_t strength = u32(g.arg(1)) & 0xFFFFu;

    if (strength > kStrong) {
        clean::leave_in_v1(c, strength);
        g.cycles(21);
        co_return 0u;
    }
    const std::uint32_t voice = kVoices[strength];
    std::uint64_t answer = 0u;
    g.cycles(kCycles[strength]);
    if (strength == kStrong) {
        answer = co_await g.invoke(fn::fighter_play_voice_002A7080, kBackVoice[strength], fighter, voice);
    } else {
        answer = co_await g.invoke(fn::fighter_play_random_voice_002A6CA0, kBackVoice[strength], fighter, voice, voice + 1u, voice + 2u, 0);
    }
    const std::uint32_t control = g.read32(fighter + luchador::control);
    g.cycles(3);
    if (control != 0u) {
        const std::uint32_t row = dato::vibracion_por_quejido + kRowBytes * strength;
        const std::uint32_t vibrate = g.read32(g.read32(control + control_peleador::tabla_virtual) + kVibrateMethod);
        g.cycles(12);
        co_await g.invoke(vibrate, kBackVibrate[strength], control, g.read8(row), Guest::from_int(g.read16(row + 2u)));
        if (strength != kStrong) g.cycles(2);
    }
    g.cycles(6);
    co_return answer;
}

// fighter_keep_common_sound_002A72F0(a0 = luchador, a1 = sonido): pide que un sonido largo del banco comun (pasos de carrera, aura) siga en este cuadro: si ya suena la marca, y si no lo
// empieza. Cada equipo tiene el suyo: el banco los distingue por clean::kSoundOwner. Con el tiempo del luchador detenido no lo pide. Devuelve siempre 1. Con las voces hace lo mismo
// fighter_tick_effect_status_scaled_dt_002A6E50.
Task fighter_keep_common_sound_002A72F0(Guest &g) {
    constexpr std::uint64_t kSoundBits = 0xFFFFu;
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0), sound = g.arg(1);
    const std::uint32_t status = u32(fighter) + luchador::estado;

    Float step = g.read_float(fighter + luchador::dt);
    g.cycles(11);
    const std::uint64_t slow_11 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002A731Cu, status, clean::kEffectSlow11);
    g.cycles(2);
    if (slow_11 != 0u) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_11));
        g.cycles(3);
    } else {
        g.cycles(3);
        const std::uint64_t slow_10 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002A7378u, status, clean::kEffectSlow10);
        g.cycles(2);
        if (slow_10 != 0u) {
            step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_10));
            g.cycles(4);
        }
        co_await g.loop(0x002A7330u);
    }
    g.cycles(3);
    const std::uint64_t slow_15 = co_await g.invoke(fn::fighter_status_has_effect_002B3C50, 0x002A733Cu, status, clean::kEffectSlow15);
    g.cycles(2);
    if (slow_15 != 0u) {
        step = g.mul(step, g.read_float(dato::escala_tiempo_efecto_15));
        g.cycles(3);
    }

    clean::leave_in_f0(c, clean::kZero);
    const bool stopped = clean::less_or_equal(c, step, clean::kZero);
    g.cycles(5);
    if (!stopped) {
        const std::uint32_t bank = g.read32(clean::current_combat(c) + combate::banco_sonidos);
        const std::uint64_t owner = word(g.read32(fighter + clean::kSoundOwner)) & ~kSoundBits;
        g.cycles(7);
        const std::uint64_t playing = co_await g.invoke(fn::effect_claim_idle_entry_by_key_0021F9E0, 0x002A73ACu, bank, sound | owner);
        g.cycles(2);
        if (playing == 0u) {
            g.cycles(3);
            co_await g.invoke(fn::fighter_start_common_sound_002A73E0, 0x002A73C0u, fighter, sound);
            g.cycles(2);
        }
        co_await g.loop(0x002A7364u);
    }
    g.cycles(8);
    co_return 1u;
}

// ---- Lo que suena con cada accion: la pista de sucesos de un personaje ----

// Cada accion trae una lista de claves de 24 bytes en orden de cuadro. estado_luchador::eventos_linea_tiempo lleva la que esta corriendo.
struct Timeline {
    static constexpr std::uint32_t kLists = 0u, kFighter = 4u, kFirst = 8u, kNext = 12u, kClock = 16u;  // las listas del personaje, de quien es, la primera clave, la que viene y el reloj (float)
    static constexpr std::uint32_t kKeyBytes = 24u, kFrame = 0u, kKind = 2u, kValue = 4u;               // de una clave: dos std::uint16_t y cinco float
    static constexpr std::uint32_t kStep = 1u, kCommonSound = 2u, kOwnSound = 3u, kCommand = 4u, kRivalVoice = 5u;  // valores de kKind
};

// fighter_timeline_construct_003BC870(a0 = la pista, a1 = luchador): la deja vacia, con las listas de su personaje.
Task fighter_timeline_construct_003BC870(Guest &g) {
    const std::uint32_t line = u32(g.arg(0)), fighter = u32(g.arg(1));
    for (const std::uint32_t empty : {Timeline::kLists, Timeline::kFighter, Timeline::kNext, Timeline::kFirst}) g.write32(line + empty, 0u);
    g.cycles(12);
    const std::uint64_t lists = co_await g.invoke(fn::lookup_word_table_by_half_index_003C28D0, 0x003BC8A0u, g.read16(fighter + luchador::id_personaje));
    g.write32(line + Timeline::kLists, u32(lists));
    g.write32(line + Timeline::kFighter, fighter);
    for (const std::uint32_t empty : {Timeline::kClock, Timeline::kFirst, Timeline::kNext}) g.write32(line + empty, 0u);
    g.cycles(10);
    co_return lists;
}

// fighter_dispatch_timeline_sound_event_003BBF80(a0 = la pista, a1 = una clave): la cumple: un paso (el sonido depende del escenario), un sonido, un comando de guion o, en las peleas sin
// presentacion, algo que dice el rival.
// MOD-HOOK: que sonido hace cada momento de una accion: `number`, antes de cada llamada.
Task fighter_dispatch_timeline_sound_event_003BBF80(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t line = g.arg(0), key = g.arg(1);
    const std::uint32_t kind = g.read16(u32(key) + Timeline::kKind);
    const auto fighter = [&] { return g.read32(u32(line) + Timeline::kFighter); };
    const auto value = [&] {
        g.cycles(1);
        return clean::to_u16_points(c, g.read_float(u32(key) + Timeline::kValue));
    };

    // El original compara con 5, 4, 3, 2 y 1, en ese orden.
    const bool known = kind >= Timeline::kStep && kind <= Timeline::kRivalVoice;
    g.cycles(9 + 3 * static_cast<int>(Timeline::kRivalVoice - (known ? kind : Timeline::kStep)));
    clean::leave_in_v1(c, known ? kind : Timeline::kStep);
    switch (kind) {
        case Timeline::kStep: {
            const std::uint32_t combat = clean::current_combat(c), stage = g.read32(combat + combate::escenario);
            clean::leave_in_v1(c, word(combat));
            g.cycles(4);
            if (stage == 0u) break;
            g.cycles(2);
            const std::uint64_t step = co_await g.invoke(fn::select_value_002ACE20, 0x003BBFF4u, stage, fighter());
            g.cycles(4);
            co_await g.invoke(fn::fighter_play_common_sound_002A74B0, 0x003BC004u, fighter(), std::uint32_t{u16(step)}, 0);
            g.cycles(2);
            break;
        }
        case Timeline::kCommonSound: {
            const std::uint32_t number = value();
            g.cycles(4);
            co_await g.invoke(fn::fighter_play_common_sound_002A74B0, 0x003BC064u, fighter(), number, 0);
            g.cycles(2);
            break;
        }
        case Timeline::kOwnSound: {
            const std::uint32_t number = value();
            g.cycles(4);
            co_await g.invoke(fn::fighter_play_own_sound_002A71D0, 0x003BC0C4u, fighter(), number, 0);
            g.cycles(2);
            break;
        }
        case Timeline::kCommand:
            g.cycles(2);
            co_await g.invoke(fn::fighter_timeline_send_typed_event_packet_003BC180, 0x003BC0D4u, line, key);
            g.cycles(2);
            break;
        case Timeline::kRivalVoice: {
            const std::uint32_t no_entrance = g.read8(clean::current_combat(c) + combate::sin_entrada);
            clean::leave_in_v1(c, no_entrance);
            g.cycles(4);
            if (no_entrance == 0u) break;
            const std::uint32_t self = fighter(), rival = g.read32(self + luchador::rival);
            clean::leave_in_v1(c, word(self));
            g.cycles(4);
            if (rival == 0u) break;
            g.cycles(2);
            const std::uint64_t speaker = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x003BC104u, rival);
            g.cycles(3);
            if (speaker == 0u) break;
            const std::uint32_t number = value();
            g.cycles(2);
            co_await g.invoke(fn::fighter_play_voice_002A7080, 0x003BC160u, speaker, number);
            break;
        }
        default:
            g.cycles(1);
            break;
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_advance_timeline_events_003BC620(a0 = la pista, a1 = cuantos cuadros tiene la animacion, a2 = si se repite, f12 = cuanto avanzo): adelanta el reloj y cumple las claves que quedaron atras.
// Si la animacion se repite y llego al final, vuelve a la primera clave.
// MOD-HOOK: que los sonidos de una accion vayan a otra velocidad que la animacion: `elapsed`.
Task fighter_advance_timeline_events_003BC620(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t line = g.arg(0), length = g.arg(1), repeats = g.arg(2);
    const std::uint32_t self = u32(line);
    const Float elapsed = clean::float_argument(c);
    const auto clock = [&] { return g.read_float(self + Timeline::kClock); };
    const auto next_key = [&] { return g.read32(self + Timeline::kNext); };
    // El reloj ya paso esa clave?
    const auto passed = [&](std::uint32_t key) {
        const Float now = clock();
        clean::leave_in_f0(c, now);
        clean::leave_in_v1(c, g.read16(key + Timeline::kFrame));
        return clean::less(c, Guest::from_int(g.read16(key + Timeline::kFrame)), now);
    };
    const auto finish = [&](int cycles) {
        g.cycles(cycles);
        return c.r[v0].d[0];
    };

    g.cycles(10);
    for (const std::uint32_t needed : {Timeline::kLists, Timeline::kFirst, Timeline::kNext}) {
        const std::uint32_t pointer = g.read32(self + needed);
        clean::leave_in_v1(c, word(pointer));
        if (needed != Timeline::kLists) g.cycles(3);
        if (pointer == 0u) co_return finish(6);
    }
    g.write_float(self + Timeline::kClock, g.add(clock(), elapsed));
    std::uint32_t key = next_key();
    g.cycles(14);
    if (passed(key)) {
        for (;;) {
            g.cycles(2);
            co_await g.invoke(fn::fighter_dispatch_timeline_sound_event_003BBF80, 0x003BC770u, line, key);
            key = next_key();
            g.cycles(3);
            if (key == 0u) break;  // un comando empezo otro movimiento y la vacio
            g.write32(self + Timeline::kNext, key + Timeline::kKeyBytes);
            key = next_key();
            g.cycles(13);
            if (!passed(key)) {
                g.cycles(2);
                break;
            }
            co_await g.loop(0x003BC768u);
        }
        co_await g.loop(0x003BC6B4u);
    }
    g.cycles(2);
    if (key == 0u) co_return finish(6);
    g.cycles(2);
    if (repeats == 0u) co_return finish(6);

    g.cycles(1);
    const std::uint32_t whole = clean::to_whole(c, clock()), frame = whole & 0xFFFFu;
    clean::leave_in_f0(c, Float{whole});
    g.cycles(5);
    if (frame < u16(length)) {
        clean::leave_in_v1(c, 1u);
        co_return finish(6);
    }
    g.cycles(2);
    const Float now = clock(), start = g.sub(now, clean::unsigned_to_float(g, length));
    clean::leave_in_f0(c, start);
    g.write_float(self + Timeline::kClock, start);
    const std::uint32_t first = g.read32(self + Timeline::kFirst);
    g.write32(self + Timeline::kNext, first);
    clean::leave_in_v1(c, word(first));
    co_return finish(11);
}

}  // namespace
