// fighter: la voz y los sonidos que hace un luchador, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de fighter_clean.cpp.
// Los quejidos y los sonidos que se sostienen estan en fighter_sound_tasks.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 2A7080 2A71D0 2A74B0 2A6CA0 2A6F40 2A73E0

namespace clean {

// Como se toca un sonido desde donde esta el luchador: los lugares de la pila del original, sus puntos de retorno, y quien lo toca. sound_bank_play_at_0021F580 solo lo reparte entre los
// dos parlantes; sound_bank_play_lookup_0021F600 ademas lo baja con la distancia.
struct SoundSpot {
    std::uint32_t matrix, seen, world, heard;  // la matriz de la camara, y el lugar: visto desde ella, en el escenario, y la copia que se pasa
    std::uint32_t play;
    std::uint32_t back_identity, back_seen, back_play;
    int cycles;
};
// `node`: la matriz del luchador. `bank`, `camera` y `sound`: los registros donde sobreviven a las llamadas. Devuelve false si hubo un corte.
bool play_from_node(Guest &g, std::uint32_t frame, std::uint32_t node, const std::uint64_t &bank, const std::uint64_t &camera, const std::uint64_t &sound, const SoundSpot &spot) {
    Cpu &c = *g.c;
    g.copy128(node + matriz_de_nodo::traslacion, frame + spot.world, v0);
    cost(c, spot.cycles);
    if (!call_game(c, g.depth, fn::mat4_set_identity_00322CE0, spot.back_identity, frame + spot.matrix)) return false;
    copy_matrix(g, u32(camera) + camara::vista, frame + spot.matrix, {v0, v0, v0, v0});
    cost(c, 12);
    if (!call_game(c, g.depth, fn::vec4_transform_mat4_003239D0, spot.back_seen, frame + spot.seen, frame + spot.world, frame + spot.matrix)) return false;
    g.copy128(frame + spot.seen, frame + spot.heard, v0);
    cost(c, 11);
    return call_game(c, g.depth, spot.play, spot.back_play, bank, sound, frame + spot.heard);
}

// Una voz con archivo de pistas (luchador::peticion_sonido): busca la pista de esa voz y la pone desde el principio. `tracks` y `voice`: los registros donde sobreviven a las llamadas.
// Devuelve false si hubo un corte.
bool restart_voice_track(Cpu &c, std::uint32_t depth, const std::uint64_t &tracks, const std::uint64_t &voice, std::uint32_t back_find, std::uint32_t back_reset) {
    constexpr std::uint32_t kTrack = 36u;                                              // del pedido: la pista en curso
    constexpr std::uint32_t kTrackFlags = 14u, kTrackKeys = 28u, kTrackHeader = 32u;  // de la pista; kTrackFlags en 0: todavia no se uso
    cost(c, 4);
    if (!call_game(c, depth, fn::find_file_entry_by_id_occurrence_00153E90, back_find, tracks, voice & 0xFFFFu, 0)) return false;
    const std::uint32_t slot = u32(tracks) + kTrack;
    st32(slot, reg(c, v0));
    const std::uint32_t track = ld32(slot);
    cost(c, 4);
    if (track != 0u) {
        const bool fresh = ld16(track + kTrackFlags) == 0u;
        cost(c, 3);
        if (fresh) {
            st16(track + kTrackFlags, 1u);
            st32(track + kTrackKeys, track + kTrackHeader);
            cost(c, 4);
        }
    }
    cost(c, 2);
    return call_game(c, depth, fn::reset_timer_fields_from_descriptor_0034B180, back_reset, slot);
}

// fighter_play_voice_002A7080(a0 = luchador, a1 = numero de voz): dice una de sus voces (luchador::banco_voces) y, si tiene archivo de pistas (luchador::peticion_sonido), pone desde el
// principio la de esa voz, que despues avanza fighter_follow_key_track_0029FBE0. Devuelve lo que contesta el banco, o 0 si no tiene voces.
// MOD-HOOK: cambiar o callar una voz de un personaje: aca pasan todas las que no se sortean, con su numero en a1.
bool fighter_play_voice_002A7080(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{192u, 0u, 4u};
    constexpr SoundSpot kSpot{80u, 144u, 176u, 160u, fn::sound_bank_play_at_0021F580, 0x002A70ECu, 0x002A711Cu, 0x002A7148u, 11};
    const std::uint64_t self = c.r[a0].d[0], voice = c.r[a1].d[0];
    Guest g{&c, depth};
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &fighter = c.r[s3].d[0], &sound = c.r[s2].d[0], &camera = c.r[s1].d[0], &answer = c.r[s1].d[0], &bank = c.r[s0].d[0], &tracks = c.r[s0].d[0];
    fighter = self;
    sound = voice;
    answer = 0u;
    const bool has_voices = ld32(u32(fighter) + luchador::banco_voces) != 0u;
    cost(c, 11);
    if (has_voices) {
        const std::uint32_t combat = current_combat(c);
        cost(c, 3);
        if (combat != 0u) {
            camera = word(ld32(combat + combate::camara));
            cost(c, 2);
        } else {
            cost(c, 2);
            if (!call_game(c, depth, fn::get_game_001363C0, 0x002A71A8u)) return true;
            camera = word(ld32(reg(c, v0) + juego::camara_principal));
            cost(c, 2);
            if (cut_point(c, 0x002A70C0u)) return true;
        }
        bank = word(ld32(u32(fighter) + luchador::banco_voces));
        if (!play_from_node(g, frame, ld32(u32(fighter) + luchador::puntero_nodo), bank, camera, sound, kSpot)) return true;
        tracks = word(ld32(u32(fighter) + luchador::peticion_sonido));
        answer = c.r[v0].d[0];
        cost(c, 3);
        if (tracks != 0u) {
            if (!restart_voice_track(c, depth, tracks, sound, 0x002A7164u, 0x002A7198u)) return true;
        }
    }
    c.r[v0].d[0] = answer;
    cost(c, 9);
    return kFrame.close(c);
}

// fighter_start_voice_002A6F40(a0 = luchador, a1 = numero de voz): empieza una voz larga (cargar cosmo, un Big Bang Attack) que despues hay que sostener cuadro a cuadro. Igual que
// fighter_play_voice_002A7080, pero la toca play_slot_0021F410. Devuelve lo que contesta el banco, o 0 si no tiene voces.
bool fighter_start_voice_002A6F40(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{208u, 0u, 5u};
    constexpr SoundSpot kSpot{96u, 160u, 192u, 176u, fn::play_slot_0021F410, 0x002A6FA8u, 0x002A6FD8u, 0x002A7004u, 12};
    const std::uint64_t self = c.r[a0].d[0], voice = c.r[a1].d[0];
    Guest g{&c, depth};
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &fighter = c.r[s4].d[0], &sound = c.r[s3].d[0], &answer = c.r[s2].d[0], &bank = c.r[s1].d[0], &camera = c.r[s0].d[0], &tracks = c.r[s0].d[0];
    fighter = self;
    sound = voice;
    answer = 0u;
    bank = word(ld32(u32(fighter) + luchador::banco_voces));
    cost(c, 12);
    if (bank != 0u) {
        camera = word(ld32(current_combat(c) + combate::camara));
        if (!play_from_node(g, frame, ld32(u32(fighter) + luchador::puntero_nodo), bank, camera, sound, kSpot)) return true;
        tracks = word(ld32(u32(fighter) + luchador::peticion_sonido));
        answer = c.r[v0].d[0];
        cost(c, 3);
        if (tracks != 0u) {
            if (!restart_voice_track(c, depth, tracks, sound, 0x002A7020u, 0x002A7054u)) return true;
            cost(c, 2);
        }
        if (cut_point(c, 0x002A6F70u)) return true;
    }
    c.r[v0].d[0] = answer;
    cost(c, 10);
    return kFrame.close(c);
}

// fighter_play_random_voice_002A6CA0(a0 = luchador, a1 a a3 y t0 = numeros de voz, 0 = ninguna): dice una de esas voces, al azar. Si no hay ninguna, calla la que este diciendo. Devuelve lo
// que contesta el banco, o 0.
// MOD-HOOK: las voces que se sortean (golpes, quejidos, levantarse): que se diga menos, o que no se repita la anterior, va donde se elige `chosen`.
bool fighter_play_random_voice_002A6CA0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{208u, 0u, 4u};
    constexpr SoundSpot kSpot{80u, 144u, 176u, 160u, fn::sound_bank_play_at_0021F580, 0x002A6D38u, 0x002A6D68u, 0x002A6D94u, 13};
    constexpr std::uint32_t kList = 200u;            // en la pila: las que no son 0, de 16 bits
    constexpr std::uint32_t kSilenceMethod = 116u;  // del banco de sonidos
    constexpr std::uint32_t kAdded[] = {0u, 0x002A6CE4u, 0x002A6CECu, 0x002A6CF4u};
    const std::uint64_t self = c.r[a0].d[0], voices[] = {c.r[a1].d[0], c.r[a2].d[0], c.r[a3].d[0], c.r[t0].d[0]};
    Guest g{&c, depth};
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &fighter = c.r[s3].d[0], &chosen = c.r[s2].d[0], &camera = c.r[s1].d[0], &answer = c.r[s1].d[0], &count = c.r[s0].d[0], &bank = c.r[s0].d[0];
    fighter = self;
    answer = 0u;
    const bool has_voices = ld32(u32(fighter) + luchador::banco_voces) != 0u;
    cost(c, 10);
    if (has_voices) {
        count = 0u;
        for (std::uint32_t i = 0u; i < std::size(voices); ++i) {
            cost(c, 2);
            if (voices[i] == 0u) continue;
            st16(frame + kList + 2u * u32(count), u16(voices[i]));
            ++count;
            cost(c, i == 0u ? 3 : 7);
            if (i != 0u && cut_point(c, kAdded[i])) return true;
        }
        cost(c, 2);
        chosen = 0u;
        if (count != 0u) {
            cost(c, 2);
            if (!call_game(c, depth, fn::random_next_mt19937_001AF5B0, 0x002A6DF8u)) return true;
            mmi::divu(c, 0, reg(c, v0), u32(count));
            chosen = u64(i64(i16(ld16(frame + kList + 2u * u16(c.hi.w[0])))));
            cost(c, 8);
            if (cut_point(c, 0x002A6CFCu)) return true;
        }
        cost(c, 2);
        if (i64(chosen) <= 0) {
            const std::uint32_t voice_bank = ld32(u32(fighter) + luchador::banco_voces);
            const std::uint32_t silence = ld32(ld32(voice_bank + banco_sonido::tabla_virtual) + kSilenceMethod);
            cost(c, 5);
            if (!call_game(c, depth, silence, 0x002A6E2Cu, voice_bank, 0)) return true;
        } else {
            camera = word(ld32(current_combat(c) + combate::camara));
            bank = word(ld32(u32(fighter) + luchador::banco_voces));
            if (!play_from_node(g, frame, ld32(u32(fighter) + luchador::puntero_nodo), bank, camera, chosen, kSpot)) return true;
            answer = c.r[v0].d[0];
            cost(c, 2);
        }
    }
    c.r[v0].d[0] = answer;
    cost(c, 8);
    return kFrame.close(c);
}

// fighter_play_own_sound_002A71D0(a0 = luchador, a1 = sonido, a2 = 1 si tiene que repetirse en la camara lenta del final): un sonido de su propio banco (luchador::banco_sonidos). Lo que
// se repite lo toca combat_update_timer_with_periodic_sound_0027DFB0. Devuelve lo que contesta el banco, o 0 si no tiene.
// MOD-HOOK: cambiar o callar los golpes y las tecnicas de un personaje: aca pasan los sonidos propios que no se sostienen, con su numero en a1.
bool fighter_play_own_sound_002A71D0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{192u, 0u, 4u};
    constexpr SoundSpot kSpot{80u, 144u, 176u, 160u, fn::sound_bank_play_at_0021F580, 0x002A7264u, 0x002A7294u, 0x002A72C0u, 12};
    const std::uint64_t self = c.r[a0].d[0], number = c.r[a1].d[0], repeats = c.r[a2].d[0];
    Guest g{&c, depth};
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &fighter = c.r[s3].d[0], &sound = c.r[s2].d[0], &bank = c.r[s1].d[0], &camera = c.r[s0].d[0], &answer = c.r[s0].d[0];
    fighter = self;
    sound = number;
    bank = repeats;
    answer = 0u;
    cost(c, 12);
    if (!call_game(c, depth, fn::combat_clear_three_words_from_2216_0027B930, 0x002A7200u, current_combat(c))) return true;
    cost(c, 2);
    if (repeats != 0u) {
        cost(c, 4);
        if (!call_game(c, depth, fn::combat_set_words_2216_and_2220_0027B920, 0x002A722Cu, current_combat(c), fighter, sound)) return true;
        bank = word(ld32(u32(fighter) + luchador::banco_sonidos));
        cost(c, 2);
        if (cut_point(c, 0x002A720Cu)) return true;
    } else {
        bank = word(ld32(u32(fighter) + luchador::banco_sonidos));
        cost(c, 1);
    }
    cost(c, 2);
    if (bank != 0u) {
        camera = word(ld32(current_combat(c) + combate::camara));
        if (!play_from_node(g, frame, ld32(u32(fighter) + luchador::puntero_nodo), bank, camera, sound, kSpot)) return true;
        answer = c.r[v0].d[0];
        cost(c, 2);
        if (cut_point(c, 0x002A7214u)) return true;
    }
    c.r[v0].d[0] = answer;
    cost(c, 9);
    return kFrame.close(c);
}

// fighter_play_common_sound_002A74B0(a0 = luchador, a1 = sonido, a2 = 1 si tiene que repetirse en la camara lenta del final): un sonido del banco que comparten todos
// (combate::banco_sonidos): pasos, golpes contra el suelo, bloqueos. En la carrera, los de los personajes 29 en adelante bajan con la distancia; todos los demas suenan siempre igual de fuerte.
// MOD-HOOK: cambiar o callar los sonidos comunes: aca pasan todos los de un luchador que no se sostienen, con su numero en a1.
bool fighter_play_common_sound_002A74B0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{400u, 0u, 3u};
    constexpr SoundSpot kFight{256u, 320u, 384u, 336u, fn::sound_bank_play_at_0021F580, 0x002A7698u, 0x002A76C8u, 0x002A76F4u, 12};
    constexpr SoundSpot kRaceNear{160u, 224u, 368u, 240u, fn::sound_bank_play_at_0021F580, 0x002A7558u, 0x002A7588u, 0x002A75B4u, 13};
    constexpr SoundSpot kRaceFar{64u, 128u, 352u, 144u, fn::sound_bank_play_lookup_0021F600, 0x002A75F0u, 0x002A7620u, 0x002A764Cu, 13};
    const std::uint64_t self = c.r[a0].d[0], number = c.r[a1].d[0], repeats = c.r[a2].d[0];
    Guest g{&c, depth};
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &fighter = c.r[s1].d[0], &bank = c.r[s1].d[0], &camera = c.r[s2].d[0], &sound = c.r[s0].d[0];
    c.r[s2].d[0] = repeats;
    fighter = self;
    sound = number;
    cost(c, 10);
    if (!call_game(c, depth, fn::combat_clear_three_words_from_2216_0027B930, 0x002A74D8u, current_combat(c))) return true;
    cost(c, 2);
    if (repeats != 0u) {
        cost(c, 3);
        if (!call_game(c, depth, fn::combat_set_word_2224_0027B910, 0x002A7660u, current_combat(c), sound)) return true;
        c.r[a1].d[0] = word(current_combat(c));  // la traduccion lo busca ahi despues de un corte
        cost(c, 2);
        if (cut_point(c, 0x002A74E4u)) return true;
    } else {
        cost(c, 1);
    }

    const bool plain_fight = ld8(current_combat(c) + combate::sin_entrada) != 0u;
    cost(c, 3);
    const SoundSpot *spot = &kFight;
    if (!plain_fight) {
        const std::uint32_t character = ld16(u32(fighter) + luchador::id_personaje);
        cost(c, 4);
        const std::uint32_t group = character_group(c, character);
        c.r[v0].d[0] = group;
        if (group == 0u && cut_point(c, 0x002A7518u)) return true;
        cost(c, 3);
        spot = group == 0u ? &kRaceNear : &kRaceFar;
    }
    const std::uint32_t combat = current_combat(c), node = ld32(u32(fighter) + luchador::puntero_nodo);
    camera = word(ld32(combat + combate::camara));
    bank = word(ld32(combat + combate::banco_sonidos));
    if (!play_from_node(g, frame, node, bank, camera, sound, *spot)) return true;
    cost(c, spot == &kRaceNear ? 7 : 8);
    return kFrame.close(c);
}

// fighter_start_common_sound_002A73E0(a0 = luchador, a1 = sonido): empieza un sonido largo del banco que comparten todos (correr, el aura, el medidor lleno). Va marcado con su equipo
// (kSoundOwner) para que el de un luchador no corte el del otro. Los que siguen cuadro a cuadro los sostiene fighter_keep_common_sound_002A72F0.
bool fighter_start_common_sound_002A73E0(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{176u, 0u, 3u};
    constexpr SoundSpot kSpot{64u, 128u, 160u, 144u, fn::play_slot_0021F410, 0x002A7438u, 0x002A7468u, 0x002A7494u, 22};
    constexpr std::uint32_t kTeamBits = 0xFFFF0000u;
    const std::uint64_t self = c.r[a0].d[0], number = c.r[a1].d[0];
    Guest g{&c, depth};
    const std::uint32_t frame = kFrame.open(c);
    std::uint64_t &sound = c.r[s2].d[0], &camera = c.r[s1].d[0], &bank = c.r[s0].d[0];
    const std::uint32_t combat = current_combat(c);
    sound = number | word(ld32(u32(self) + kSoundOwner) & kTeamBits);
    camera = word(ld32(combat + combate::camara));
    bank = word(ld32(combat + combate::banco_sonidos));
    if (!play_from_node(g, frame, ld32(u32(self) + luchador::puntero_nodo), bank, camera, sound, kSpot)) return true;
    cost(c, 6);
    return kFrame.close(c);
}

}  // namespace clean
