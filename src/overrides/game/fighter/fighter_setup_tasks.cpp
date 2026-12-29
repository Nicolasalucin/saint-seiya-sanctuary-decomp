// fighter: como empieza un luchador, las partes que son corrutinas, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Lo demas esta en fighter_setup_clean.cpp (fighter_construct_002A8C00 llama a la primera).
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 2B0C50 2A7D30 2A7C20 2A7DD0 2A8330 2A85D0 2A8950 2A8A00 2A8B10 2A8BC0 2A92D0 2A94F0 28DA90 28AA80 28D970 28D9D0 28DBD0 28D350 2A7C70 27AAE0 27B5E0 2A7CD0

namespace {

// fighter_construct_base_002B0C50(a0 = objeto, a1 = 1 si trae su propio nodo, a2 = codigo que va en +84): lo que tiene todo participante de una pelea antes de ser un luchador: sin equipo,
// sin rival, quieto en (0, 0, 0) y con su tiempo a velocidad normal. Devuelve el objeto.
Task fighter_construct_base_002B0C50(Guest &g) {
    constexpr std::uint32_t kOwnNode = 176u, kCode = 84u, kPlace = 92u, kNoPlace = 0xFFFFu;  // kPlace: en su equipo
    constexpr std::uint32_t kByte32 = 32u, kParts = 44u, kPartCount = 64u, kLastRow = 144u;  // kParts: las dos listas de lo que lleva encima; kLastRow: el centro de su esfera
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t self = u32(object), code = u32(g.arg(2));
    const bool own_node = i16(g.arg(1)) != 0;

    g.cycles(9);
    if (own_node) {
        g.cycles(3);
        g.write32(self + luchador::puntero_nodo, self + kOwnNode);
        co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x002B0D48u, self + kOwnNode);
        g.cycles(2);
        co_await g.loop(0x002B0C74u);
    }
    g.write32(self + luchador::tabla_virtual, dato::tv_objeto_con_partes);
    for (const std::uint32_t empty : {0u, 4u, 8u, 16u, luchador::dt, 28u, 36u, 40u}) g.write32(self + empty, 0u);
    g.write_float(self + luchador::escala_tiempo, clean::kOne);
    g.write8(self + kByte32, 0u);
    g.cycles(19);
    co_await g.invoke(fn::fighter_subobject_construct_vtables_00338560, 0x002B0CC0u, self + kParts);

    g.write32(self + luchador::tabla_virtual, dato::tv_base_luchador);
    g.write32(self + luchador::tabla_virtual_base_1, dato::tv_base_luchador_en_76);
    g.write16(self + kCode, code);
    g.write32(self + luchador::puntero_equipo, 0u);
    g.write16(self + kPlace, kNoPlace);
    g.write_float(self + 104u, clean::kOne);
    for (const std::uint32_t empty : {luchador::codigo_vigente, luchador::codigo_pendiente}) g.write16(self + empty, 0u);
    for (const std::uint32_t vector : {luchador::pos_x, luchador::delta_x, kLastRow}) clean::store_origin(self + vector);
    g.cycles(29);
    co_await g.invoke(fn::fighter_allocate_message_lists_00338360, 0x002B0D34u, self + kParts, kPartCount);
    g.cycles(7);
    co_return object;
}

// fighter_sounds_still_loading_002A7D30(a0 = luchador): 1 si todavia se esta cargando alguno de sus archivos de sonido: el banco propio, el de voces o el de pistas. Lo pregunta la
// presentacion de la pelea (run_match_intro_sequence_001DCBE0).
Task fighter_sounds_still_loading_002A7D30(Guest &g) {
    constexpr std::uint32_t kIsLoadingMethod = 24u;  // del pedido de archivo
    struct Bank {
        std::uint32_t field, back;
    };
    constexpr Bank kBanks[] = {{luchador::banco_sonidos, 0x002A7D58u}, {luchador::banco_voces, 0x002A7D78u}};
    const std::uint64_t fighter = g.arg(0);

    bool loading = false;
    g.cycles(8);
    for (const Bank &bank : kBanks) {
        const std::uint32_t sounds = g.read32(fighter + bank.field);
        if (sounds != 0u) {
            g.cycles(2);
            const std::uint64_t pending = co_await g.invoke(fn::sound_bank_load_step_return_pending_001CC980, bank.back, sounds);
            g.cycles(pending != 0u ? 3 : 2);
            loading = loading || pending != 0u;
        }
        g.cycles(3);
    }
    const std::uint32_t tracks = g.read32(fighter + luchador::peticion_sonido);
    if (tracks != 0u) {
        const std::uint32_t is_loading = g.read32(g.read32(tracks + peticion_archivo::tabla_virtual) + kIsLoadingMethod);
        g.cycles(4);
        const std::uint64_t pending = co_await g.invoke(is_loading, 0x002A7DA0u, tracks);
        g.cycles(pending != 0u ? 3 : 2);
        loading = loading || pending != 0u;
    }
    g.cycles(6);
    co_return loading ? 1u : 0u;
}

// ---- Cargar los archivos de un luchador ----
//
// En orden: fighter_start_loading_002A8950 elige el personaje y pide la figura; fighter_create_resource_load_objects_002A85D0 pide los sonidos (o los comparte con otro luchador igual,
// fighter_create_load_objects_from_rival_002A8330); fighter_finish_load_build_id_tables_002A7DD0 se llama en cada cuadro hasta que todo llego. Al cambiarlo por otro,
// fighter_release_resource_objects_002A8A00 suelta todo.

constexpr std::uint32_t kLoading = 16608u, kLoaded = 16609u;                   // del luchador: se pidieron sus archivos, y ya llegaron todos
constexpr std::uint32_t kStartingEffects = 17760u, kStartingEffectsB = 17763u;  // seis bytes: los efectos de estado con los que empieza (los pone combat_round_clean.cpp)

// Los metodos de un banco de sonidos y de un pedido de archivo que se usan aca.
constexpr std::uint32_t kDestroyMethod = 8u, kOpenMethod = 12u, kReadMethod = 20u, kIsLoadingMethod = 24u, kSizeMethod = 32u, kShareMethod = 120u;
std::uint32_t bank_method(Guest &g, std::uint32_t bank, std::uint32_t method) { return g.read32(g.read32(bank + banco_sonido::tabla_virtual) + method); }
std::uint32_t request_method(Guest &g, std::uint32_t request, std::uint32_t method) { return g.read32(g.read32(request + peticion_archivo::tabla_virtual) + method); }

// Lo que ocupan los dos objetos de sonido de un luchador, y lo que les falta despues de construir su base.
constexpr std::uint32_t kBankBytes = 144u, kRequestBytes = 60u;
constexpr std::uint32_t kSoundReach = 140u;  // del banco: hasta que distancia se oye
void become_sound_bank(Guest &g, std::uint32_t bank) {
    g.write32(bank + tarea_banco_sonido_tablas::tabla_virtual_miembro_1, dato::tv_tarea_banco_sonido_tablas);
    g.write32(bank + tarea_banco_sonido_tablas::tabla_virtual_miembro_2, dato::tv_tarea_banco_sonido_tablas_miembro_2);
    g.write32(bank + tarea_banco_sonido_tablas::tabla_virtual_miembro_3, dato::tv_tarea_banco_sonido_tablas_miembro_3);
    g.write32(bank + tarea_banco_sonido_tablas::tabla_virtual_miembro_4, dato::tv_tarea_banco_sonido_tablas_miembro_4);
    g.write_float(bank + kSoundReach, clean::kOne);
    g.cycles(27);
}
// El pedido de las pistas de voz, en dos pasos: entre uno y otro el original pone en 0 su reloj (en +36) con reset_timer_fields_from_descriptor_0034B180.
void prepare_track_request(Guest &g, std::uint32_t request) {
    for (const std::uint32_t empty : {20u, 24u, 28u, luchador_peticiones::base_carga_recursos}) g.write32(request + empty, 0u);
    for (const std::uint32_t empty : {32u, 34u}) g.write16(request + empty, 0u);
    g.write32(request + luchador_peticiones::tabla_virtual, dato::tv_peticion_archivo);
    g.write32(request + luchador_peticiones::tabla_virtual_secundaria, dato::tv_objeto_carga_recursos);
    g.cycles(14);
}
void become_track_request(Guest &g, std::uint32_t request) {
    g.write32(request + luchador_peticiones::tabla_virtual, dato::tv_luchador_peticiones);
    g.write32(request + luchador_peticiones::tabla_virtual_secundaria, dato::tv_luchador_peticiones_en_36);
    g.cycles(6);
}
// Donde esta el numero del archivo de pistas de un personaje, segun el idioma de las voces.
std::uint32_t track_file_at(Guest &g, std::uint32_t character) {
    return dato::tabla_archivos_luchador_por_voz + 8u * character + 4u * g.read16(reg(*g.c, gp) - gp_::idioma_voces);
}

// fighter_start_loading_002A8950(a0 = luchador, a1 = personaje, a2 = traje o version, 0 = la primera): lo convierte en ese personaje: pide su figura, anota si tiene Big Bang Attacks propios
// y lo deja como al empezar una pelea.
// MOD-HOOK: quien es cada luchador: cambiar aca a1 o a2 lo cambia en toda la pelea, tambien en los relevos.
Task fighter_start_loading_002A8950(Guest &g) {
    constexpr std::uint32_t kVariant = 1084u, kByte1090 = 1090u, kPlayable = 24u, kEffectBytes = 6u;
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0), character = g.arg(1);
    const std::uint32_t asked = u16(g.arg(2)), big_bang = u32(fighter) + luchador::bba_personaje;

    g.cycles(asked != 0u ? 7 : 8);
    g.write32(fighter + kVariant, asked != 0u ? asked : 1u);
    g.write8(fighter + kByte1090, 1u);
    g.cycles(5);
    co_await g.invoke(fn::fighter_load_attached_task_by_id_001F8F30, 0x002A8984u, u32(fighter) + luchador::modelo, character, 1);
    g.cycles(2);
    const std::uint32_t base = u16(co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x002A898Cu, g.read16(fighter + luchador::id_personaje)));
    g.cycles(4);
    if (base < kPlayable) {
        g.cycles(2);
        const bool has_big_bang = co_await g.invoke(fn::bba_variant_count_001D8620, 0x002A89A4u, base) != 0u;
        g.cycles(2);
        if (has_big_bang) {
            g.write16(big_bang, base);
            g.cycles(1);
        }
    }
    g.write32(big_bang + clean::kChargeAmount, 0u);
    g.write32(big_bang + clean::kChargeReleased, 0u);
    g.write8(fighter + luchador::tecnicas_bloqueadas, 0u);
    g.write8(big_bang + clean::kChargeWasHeld, 0u);
    g.write16(fighter + luchador::bba_pedido, 0u);
    for (std::uint32_t i = 0u; i < kEffectBytes; ++i) g.write8(fighter + kStartingEffects + i, 0u);
    g.cycles(13);
    co_await g.invoke(fn::fighter_initialize_state_and_gauges_002A80B0, 0x002A89E4u, fighter);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// fighter_create_resource_load_objects_002A85D0(a0 = luchador): pide sus sonidos: el banco propio, el de voces y el archivo de pistas de las voces (los que tenga). Los personajes 29 en
// adelante no tienen sonidos propios.
// MOD-HOOK: de que archivos salen los sonidos de cada personaje: dato::tabla_bancos_luchador, fighter_get_load_entry_from_variant_table_001587B0 (las voces) y
// MOD-HOOK: dato::tabla_archivos_luchador_por_voz (las pistas, por idioma). Hasta que distancia se oyen: dato::sonidos_alcance_pelea y dato::sonidos_alcance_carrera.
Task fighter_create_resource_load_objects_002A85D0(Guest &g) {
    struct Bank {
        std::uint32_t field, kind;
        std::uint32_t back_new, back_built, built, back_open, back_load, ready;
        int fight, race;
    };
    static constexpr Bank kBanks[] = {
        {luchador::banco_sonidos, 2u, 0x002A8660u, 0x002A87C0u, 0x002A8668u, 0x002A8680u, 0x002A8690u, 0x002A86B8u, 4, 5},
        {luchador::banco_voces, 1u, 0x002A8848u, 0x002A88ACu, 0x002A8850u, 0x002A8868u, 0x002A8878u, 0x002A86CCu, 5, 5},
    };
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), character = g.read16(fighter + luchador::id_personaje);

    g.cycles(11);
    const std::uint32_t group = clean::character_group(c, character);
    clean::leave_in_v1(c, group);
    if (group == 0u) co_await g.loop(0x002A8614u);
    g.cycles(3);
    if (group != 0u) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint32_t base = u16(co_await g.invoke(fn::character_base_id_with_sagittarius_as_seiya_001D8700, 0x002A8638u, character));

    for (const Bank &bank : kBanks) {
        std::uint64_t file = 0u;
        if (bank.field == luchador::banco_sonidos) {
            file = word(g.read32(dato::tabla_bancos_luchador + 4u * base));
            g.cycles(8);
        } else {
            g.cycles(2);
            file = co_await g.invoke(fn::fighter_get_load_entry_from_variant_table_001587B0, 0x002A86C0u, base);
            g.cycles(3);
        }
        if (file == 0u) continue;
        g.cycles(2);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, bank.back_new, kBankBytes);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::construct_bank_task_0021FB40, bank.back_built, made);
            become_sound_bank(g, u32(made));
            co_await g.loop(bank.built);
        }
        g.write32(fighter + bank.field, u32(made));
        g.cycles(6);
        co_await g.invoke(bank_method(g, u32(made), kOpenMethod), bank.back_open, u32(made), bank.kind);
        g.cycles(4);
        co_await g.invoke(fn::stream_object_setup_001CCB90, bank.back_load, g.read32(fighter + bank.field), file, -1);
        const std::uint32_t combat = clean::current_combat(c);
        const bool plain_fight = combat != 0u && g.read8(combat + combate::sin_entrada) != 0u;
        const Float reach = g.read_float(plain_fight ? dato::sonidos_alcance_pelea : dato::sonidos_alcance_carrera);
        g.write_float(g.read32(fighter + bank.field) + kSoundReach, reach);
        clean::leave_in_f0(c, reach);
        g.cycles((combat != 0u ? 6 : 3) + (plain_fight ? bank.fight : bank.race));
        if (!plain_fight || bank.field == luchador::banco_voces) co_await g.loop(bank.ready);
    }

    const std::uint32_t file_at = track_file_at(g, base);
    const std::uint64_t file = word(g.read32(file_at));
    clean::leave_in_v1(c, word(file_at));
    g.cycles(10);
    if (file == 0u) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x002A86FCu, kRequestBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::file_request_construct_00154D40, 0x002A870Cu, made);
        prepare_track_request(g, u32(made));
        co_await g.invoke(fn::reset_timer_fields_from_descriptor_0034B180, 0x002A8744u, u32(made) + luchador_peticiones::base_carga_recursos);
        become_track_request(g, u32(made));
    }
    const auto request = [&] { return g.read32(fighter + luchador::peticion_sonido); };
    g.write32(fighter + luchador::peticion_sonido, u32(made));
    g.cycles(6);
    co_await g.invoke(request_method(g, request(), kOpenMethod), 0x002A8774u, request(), file);
    g.cycles(5);
    const std::uint64_t bytes = co_await g.invoke(request_method(g, request(), kSizeMethod), 0x002A8788u, request());
    g.cycles(2);
    const std::uint32_t buffer = u32(co_await g.invoke(fn::operator_new_array_00100480, 0x002A8790u, bytes));
    g.write32(fighter + luchador::bufer_sonido, buffer);
    g.cycles(8);
    co_await g.invoke(request_method(g, request(), kReadMethod), 0x002A87B0u, request(), buffer, 0, 0);
    g.cycles(2);
    co_await g.loop(0x002A8620u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// fighter_create_load_objects_from_rival_002A8330(a0 = luchador, a1 = otro luchador): como la anterior, pero comparte los sonidos que ya cargo el otro, que es el mismo personaje.
Task fighter_create_load_objects_from_rival_002A8330(Guest &g) {
    struct Bank {
        std::uint32_t field, back_new, back_built, built, back_share;
    };
    static constexpr Bank kBanks[] = {
        {luchador::banco_sonidos, 0x002A83C0u, 0x002A84A0u, 0x002A83C8u, 0x002A83E0u},
        {luchador::banco_voces, 0x002A8514u, 0x002A8544u, 0x002A851Cu, 0x002A8534u},
    };
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0)), other = u32(g.arg(1)), character = g.read16(fighter + luchador::id_personaje);

    g.cycles(11);
    const std::uint32_t group = clean::character_group(c, character);
    clean::leave_in_v1(c, group);
    if (group == 0u) co_await g.loop(0x002A8374u);
    g.cycles(3);
    if (group != 0u) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint32_t base = u16(co_await g.invoke(fn::character_base_id_with_sagittarius_as_seiya_001D8700, 0x002A8398u, character));

    for (const Bank &bank : kBanks) {
        const bool voices = bank.field == luchador::banco_voces;
        bool has_file = false;
        if (voices) {
            g.cycles(2);
            has_file = co_await g.invoke(fn::fighter_get_load_entry_from_variant_table_001587B0, 0x002A83E8u, base) != 0u;
            g.cycles(2);
        } else {
            has_file = g.read32(dato::tabla_bancos_luchador + 4u * base) != 0u;
            g.cycles(8);
        }
        if (!has_file) continue;
        g.cycles(2);
        const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, bank.back_new, kBankBytes);
        g.cycles(2);
        if (made != 0u) {
            g.cycles(2);
            co_await g.invoke(fn::construct_bank_task_0021FB40, bank.back_built, made);
            become_sound_bank(g, u32(made));
            co_await g.loop(bank.built);
        }
        g.write32(fighter + bank.field, u32(made));
        g.cycles(6);
        co_await g.invoke(bank_method(g, u32(made), kShareMethod), bank.back_share, u32(made), g.read32(other + bank.field));
        if (voices) {
            g.cycles(2);
            co_await g.loop(0x002A83F0u);
        }
    }

    const bool has_tracks = g.read32(track_file_at(g, base)) != 0u;
    g.cycles(10);
    if (!has_tracks) {
        clean::leave_in_v1(c, 0u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    const std::uint64_t made = co_await g.invoke(fn::operator_new_00100590, 0x002A8420u, kRequestBytes);
    g.cycles(2);
    if (made != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::file_request_construct_00154D40, 0x002A8430u, made);
        prepare_track_request(g, u32(made));
        co_await g.invoke(fn::reset_timer_fields_from_descriptor_0034B180, 0x002A8468u, u32(made) + luchador_peticiones::base_carga_recursos);
        become_track_request(g, u32(made));
    }
    g.write32(fighter + luchador::peticion_sonido, u32(made));
    g.cycles(4);
    co_await g.invoke(fn::request_bind_header_00153FE0, 0x002A8490u, u32(made), g.read32(other + luchador::bufer_sonido));
    g.cycles(2);
    co_await g.loop(0x002A8380u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// Un ataque del personaje (kAttacks): su clase, si es de los que corren un guion, y en que fila de luchador::tabla_sorteo_ia va.
struct AttackHeader {
    static constexpr std::uint32_t kClass = 0u, kKind = 2u, kScript = 4u, kMachineRow = 6u, kNoScript = 0xFFFFu, kScripted = 1u;
};
// fighter_finish_load_build_id_tables_002A7DD0(a0 = luchador): 1 mientras falte alguno de sus archivos. Cuando llegaron todos, arma lo que sale de ellos (que ataques tiene, cuales son
// tecnicas y cuales elige la maquina) y devuelve 0; desde ahi no hace nada mas.
// MOD-HOOK: con que ataques cuenta un personaje: su lista (kAttacks). Los lugares 2 a 6 son las tecnicas 1 a 5: sin guion, la tecnica no sale. Lo que elige la maquina: kMachineRow.
Task fighter_finish_load_build_id_tables_002A7DD0(Guest &g) {
    constexpr std::uint32_t kAttacks = 1156u, kCount = 8u, kFirst = 16u;     // la lista de ataques, que viene con la figura: cuantos son, y un puntero por cada uno
    constexpr std::uint32_t kFirstTechnique = 2u, kLastTechnique = 6u, kTechniqueSlots = 17624u, kSlots = 6u;
    constexpr std::uint32_t kRows = 8u, kRowBytes = 16u, kEmpty = 0xFFu;  // de luchador::tabla_sorteo_ia: cuantos hay en la fila, y hasta quince ataques
    struct Bank {
        std::uint32_t field, back;
    };
    static constexpr Bank kBanks[] = {{luchador::banco_sonidos, 0x002A7E30u}, {luchador::banco_voces, 0x002A7E50u}};
    const std::uint32_t fighter = u32(g.arg(0));

    const bool loaded = g.read8(fighter + kLoaded) != 0u;
    g.cycles(9);
    if (loaded) {
        g.cycles(9);
        co_return 0u;
    }
    g.cycles(4);
    const bool figure = co_await g.invoke(fn::character_ensure_created_and_query_method16_001FA110, 0x002A7E0Cu, fighter + luchador::modelo) != 0u;
    g.cycles(figure ? 4 : 2);
    bool sounds = false;
    for (const Bank &bank : kBanks) {
        const std::uint32_t object = g.read32(fighter + bank.field);
        g.cycles(3);
        if (object == 0u) continue;
        g.cycles(2);
        const bool pending = co_await g.invoke(fn::sound_bank_load_step_return_pending_001CC980, bank.back, object) != 0u;
        g.cycles(pending ? 3 : 2);
        sounds = sounds || pending;
    }
    const std::uint32_t tracks = g.read32(fighter + luchador::peticion_sonido);
    g.cycles(3);
    if (tracks != 0u) {
        g.cycles(4);
        const bool pending = co_await g.invoke(request_method(g, tracks, kIsLoadingMethod), 0x002A7E78u, tracks) != 0u;
        g.cycles(pending ? 4 : 2);
        sounds = sounds || pending;
    }
    g.cycles(sounds ? 4 : 2);
    if (sounds) {
        co_await g.loop(0x002A7E88u);
        g.cycles(1);
    } else {
        co_await g.loop(0x002A7E8Cu);
    }
    g.cycles(3);
    if (figure || sounds) {
        g.cycles(9);
        co_return 1u;
    }

    g.cycles(3);
    co_await g.invoke(fn::fighter_id_tables_clear_12_entries_0028F800, 0x002A7EBCu, fighter + luchador::pistas_movimiento);
    g.cycles(2);
    for (std::uint32_t row = 0u; row < kRows; ++row) {
        const std::uint32_t at = fighter + luchador::tabla_sorteo_ia + kRowBytes * row;
        g.write8(at, 0u);
        g.cycles(7);
        for (std::uint32_t i = 1u; i < kRowBytes; ++i) {
            g.write8(at + i, kEmpty);
            if (i % 5u != 0u) continue;
            g.cycles(24);
            if (i + 1u < kRowBytes) co_await g.loop(0x002A7EE0u);
        }
        g.cycles(5);
        if (row + 1u < kRows) co_await g.loop(0x002A7EC4u);
    }
    for (std::uint32_t i = 0u; i < kSlots; ++i) g.write8(fighter + kTechniqueSlots + i, 0u);
    const auto attack_count = [&] { return g.read32(g.read32(fighter + kAttacks) + kCount); };
    g.cycles(11);
    bool more = attack_count() != 0u;
    for (std::uint32_t i = 0u; more;) {
        const std::uint32_t attack = g.read32(g.read32(fighter + kAttacks) + kFirst + 4u * i);
        const auto half = [&](std::uint32_t offset) { return g.read16(attack + offset); };
        g.cycles(7);
        co_await g.invoke(fn::effect_slots_fill_free_record_0028F760, 0x002A7F9Cu, fighter + luchador::pistas_movimiento, attack);
        g.cycles(4);
        if (i >= kFirstTechnique) g.cycles(3);
        if (i >= kFirstTechnique && i <= kLastTechnique) {
            const bool plain = half(AttackHeader::kClass) == 0u, scripted = plain && half(AttackHeader::kKind) == AttackHeader::kScripted;
            const bool usable = scripted && half(AttackHeader::kScript) != AttackHeader::kNoScript;
            g.cycles(usable ? 14 : scripted ? 13 : plain ? 9 : 5);
            if (usable) {
                g.write8(fighter + kTechniqueSlots + i + 1u - kFirstTechnique, 0xFFu);
                g.cycles(6);
            }
        }
        const bool plain = half(AttackHeader::kClass) == 0u, for_machine = plain && half(AttackHeader::kKind) <= AttackHeader::kScripted;
        const std::uint32_t at = fighter + luchador::tabla_sorteo_ia + kRowBytes * (for_machine ? half(AttackHeader::kMachineRow) : 0u), used = g.read8(at);
        g.write8(at, used + 1u);
        g.write8(at + used + 1u, i);
        g.cycles(for_machine ? 24 : plain ? 23 : 19);
        i = u16(i + 1u);
        more = i < attack_count();
        if (more) co_await g.loop(0x002A7F80u);
    }
    g.cycles(2);
    co_await g.invoke(fn::clear_twelve_slot_table_0028F6B0, 0x002A8070u, fighter + luchador::pistas_movimiento);
    g.cycles(4);
    co_await g.invoke(fn::fighter_model_init_parts_and_aura_001F6D90, 0x002A8080u, fighter + luchador::modelo, 0, 0);
    g.write8(fighter + kLoaded, 1u);
    g.cycles(3);
    co_await g.loop(0x002A7E98u);
    g.cycles(9);
    co_return 0u;
}

// fighter_copy_model_from_002A8BC0(a0 = luchador, a1 = otro luchador): comparte la figura que ya cargo el otro y lo deja como al empezar una pelea.
Task fighter_copy_model_from_002A8BC0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t fighter = g.arg(0);
    g.cycles(7);
    co_await g.invoke(fn::model_clone_from_loaded_model_forward_0028DA50, 0x002A8BDCu, u32(fighter) + luchador::modelo, u32(g.arg(1)) + luchador::modelo);
    g.cycles(2);
    co_await g.invoke(fn::fighter_initialize_state_and_gauges_002A80B0, 0x002A8BE4u, fighter);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fighter_set_starting_status_002A7C20(a0 = luchador): la vida, el cosmo, el medidor y los efectos de estado con los que empieza (kStartingEffects).
// MOD-HOOK: con que empieza un personaje: despues de estas tres llamadas ya esta todo puesto y se puede cambiar.
Task fighter_set_starting_status_002A7C20(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t argument = g.arg(0);
    const std::uint32_t fighter = u32(argument);
    g.cycles(6);
    co_await g.invoke(fn::fighter_status_initialize_gauges_002B49A0, 0x002A7C38u, fighter + luchador::estado);
    g.cycles(3);
    co_await g.invoke(fn::fighter_status_set_gauge_level_002B3F20, 0x002A7C44u, fighter + luchador::estado, g.read16(fighter + luchador::id_personaje));
    g.cycles(4);
    co_await g.invoke(fn::fighter_status_set_effects_from_bits_002A7940, 0x002A7C54u, argument, fighter + kStartingEffects, fighter + kStartingEffectsB);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Soltar y destruir ----

constexpr std::uint32_t kHungObjects[] = {16688u, 16752u, 16640u};  // del luchador: tres cosas que lleva colgadas de su figura; no se sabe que son
constexpr std::uint32_t kDetachMethod = 168u;                       // de la tabla virtual de la figura: (figura, lo que suelta)

// fighter_detach_hung_objects_002A7C70(a0 = luchador): suelta de su figura las tres cosas que lleva colgadas, sin destruirlas. La llaman las escenas; las vuelve a colgar
// fighter_hang_objects_002A7CD0.
Task fighter_detach_hung_objects_002A7C70(Guest &g) {
    static constexpr std::uint32_t kBacks[] = {0x002A7C94u, 0x002A7CA8u, 0x002A7CBCu};  // en el orden de kHungObjects
    Cpu &c = *g.c;
    const std::uint32_t fighter = u32(g.arg(0));

    g.cycles(4);
    for (std::size_t index = 0u; index < std::size(kBacks); ++index) {
        const std::uint32_t detach = g.read32(g.read32(fighter + luchador::tabla_virtual_base_2) + kDetachMethod);
        g.cycles(5);
        co_await g.invoke(detach, kBacks[index], fighter + luchador::modelo, fighter + kHungObjects[index]);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fighter_hang_objects_002A7CD0(a0 = luchador): vuelve a colgar de su figura las tres cosas que suelta fighter_detach_hung_objects_002A7C70.
Task fighter_hang_objects_002A7CD0(Guest &g) {
    constexpr std::uint32_t kHangMethod = 164u;  // de la tabla virtual de la figura: (figura, lo que cuelga)
    struct Hung {
        std::uint32_t field, back;
    };
    static constexpr Hung kHung[] = {{kHungObjects[2], 0x002A7CF4u}, {kHungObjects[0], 0x002A7D08u}, {kHungObjects[1], 0x002A7D1Cu}};
    const std::uint32_t fighter = u32(g.arg(0));

    g.cycles(4);
    for (const Hung &one : kHung) {
        const std::uint32_t hang = g.read32(g.read32(fighter + luchador::tabla_virtual_base_2) + kHangMethod);
        g.cycles(5);
        co_await g.invoke(hang, one.back, fighter + luchador::modelo, fighter + one.field);
    }
    g.cycles(4);
    co_return g.c->r[v0].d[0];
}

// fighter_release_resource_objects_002A8A00(a0 = luchador): suelta todo lo que cargo: los sonidos, sus archivos, la figura y lo que lleva colgado.
Task fighter_release_resource_objects_002A8A00(Guest &g) {
    constexpr std::uint32_t kActionValues = 16624u, kReleaseMethod = 16u;  // el segundo, de la tabla virtual del luchador
    struct Hung {
        std::uint32_t field, back;
    };
    static constexpr Hung kHung[] = {{kHungObjects[0], 0x002A8AB4u}, {kHungObjects[1], 0x002A8AC8u}, {kHungObjects[2], 0x002A8ADCu}};
    static constexpr Hung kBanks[] = {{luchador::banco_sonidos, 0x002A8A34u}, {luchador::banco_voces, 0x002A8A54u}};
    Cpu &c = *g.c;
    const std::uint64_t argument = g.arg(0);
    const std::uint32_t fighter = u32(argument), model = fighter + luchador::modelo;

    g.write8(fighter + kLoading, 0u);
    g.write8(fighter + kLoaded, 0u);
    g.cycles(5);
    for (const Hung &bank : kBanks) {
        const std::uint32_t object = g.read32(fighter + bank.field);
        g.cycles(4);
        if (object != 0u) {
            g.cycles(4);
            co_await g.invoke(bank_method(g, object, kDestroyMethod), bank.back, object, 1);
        }
        g.write32(fighter + bank.field, 0u);
    }
    g.cycles(3);
    co_await g.invoke(fn::operator_delete_00100400, 0x002A8A60u, g.read32(fighter + kActionValues));
    g.write32(fighter + kActionValues, 0u);
    const std::uint32_t tracks = g.read32(fighter + luchador::peticion_sonido);
    g.cycles(4);
    if (tracks != 0u) {
        g.cycles(4);
        co_await g.invoke(request_method(g, tracks, kDestroyMethod), 0x002A8A80u, tracks, 1);
    }
    g.write32(fighter + luchador::peticion_sonido, 0u);
    g.cycles(3);
    co_await g.invoke(fn::operator_delete_array_00100380, 0x002A8A8Cu, g.read32(fighter + luchador::bufer_sonido));
    g.write32(fighter + luchador::bufer_sonido, 0u);
    g.cycles(5);
    co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual) + kReleaseMethod), 0x002A8AA0u, argument);
    for (const Hung &one : kHung) {
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(fighter + luchador::tabla_virtual_base_2) + kDetachMethod), one.back, model, fighter + one.field);
    }
    g.cycles(2);
    co_await g.invoke(fn::release_stream_forward_0028DA70, 0x002A8AE4u, model);
    g.cycles(2);
    co_await g.invoke(fn::fighter_release_subobject_at_3392_001FABF0, 0x002A8AECu, model);
    g.cycles(2);
    co_await g.invoke(fn::fighter_release_attached_children_001F6CD0, 0x002A8AF4u, model);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// fighter_destruct_file_request_members_002A8B10(a0 = pedido de las pistas de voz, a1 = 1 si se libera la memoria): lo destruye. Devuelve a0.
Task fighter_destruct_file_request_members_002A8B10(Guest &g) {
    const std::uint64_t request = g.arg(0);
    const bool frees_memory = i16(g.arg(1)) > 0;
    g.cycles(7);
    if (request != 0u) {
        g.write32(request + luchador_peticiones::tabla_virtual, dato::tv_luchador_peticiones);
        g.write32(request + luchador_peticiones::tabla_virtual_secundaria, dato::tv_objeto_carga_recursos);
        g.cycles(12);
        co_await g.loop(0x002A8B4Cu);
        g.write32(request + luchador_peticiones::tabla_virtual, dato::tv_peticion_archivo);
        g.cycles(7);
        co_await g.invoke(fn::clear_fields_then_154ca0_00154110, 0x002A8B68u, request);
        g.cycles(3);
        co_await g.invoke(fn::file_request_destruct_00154CD0, 0x002A8B74u, request, 0);
        g.cycles(4);
        if (frees_memory) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002A8B8Cu, request);
        }
    }
    g.cycles(7);
    co_return request;
}

// fighter_destroy_base_002A92D0(a0 = objeto, a1 = 1 si se libera la memoria): deshace lo que armo fighter_construct_base_002B0C50: las dos listas de lo que lleva encima y sus partes. A medida
// que avanza le va poniendo la tabla de la clase que queda. Devuelve a0.
Task fighter_destroy_base_002A92D0(Guest &g) {
    constexpr std::uint32_t kClearMethod = 36u, kDropPartsMethod = 20u;
    const std::uint64_t object = g.arg(0), flags = g.arg(1);
    const std::uint32_t self = u32(object), first_list = self + luchador::par_de_arreglos_a, second_list = self + luchador::par_de_arreglos_b;

    g.cycles(7);
    if (object != 0u) {
        g.write32(self + luchador::tabla_virtual, dato::tv_base_luchador);
        g.write32(self + luchador::tabla_virtual_base_1, dato::tv_base_luchador_en_76);
        g.cycles(10);
        co_await g.invoke(g.read32(dato::tv_base_luchador + kClearMethod), 0x002A9314u, object, flags);
        g.cycles(2);
        co_await g.invoke(fn::fighter_free_message_lists_00338300, 0x002A931Cu, first_list);
        g.write32(self + luchador::tabla_virtual_base_1, dato::tv_par_de_listas);
        g.cycles(7);
        co_await g.invoke(fn::fighter_free_message_lists_00338300, 0x002A9390u, first_list);
        g.write32(self + luchador::tabla_virtual_arreglo_b, dato::tv_lista);
        g.cycles(7);
        co_await g.invoke(fn::list_clear_and_delete_counted_array_00338800, 0x002A93D0u, second_list);
        g.cycles(2);
        co_await g.loop(0x002A93A0u);
        g.write32(self + luchador::tabla_virtual_arreglo_a, dato::tv_lista);
        g.cycles(6);
        co_await g.invoke(fn::list_clear_and_delete_counted_array_00338800, 0x002A93B8u, first_list);
        g.cycles(2);
        co_await g.loop(0x002A9328u);
        g.write32(self + luchador::tabla_virtual, dato::tv_objeto_con_partes);
        g.cycles(9);
        co_await g.invoke(g.read32(dato::tv_objeto_con_partes + kDropPartsMethod), 0x002A934Cu, object);
        g.write32(self + luchador::tabla_virtual, dato::tv_base_subobjeto_con_matriz);
        g.cycles(9);
        if (i16(flags) > 0) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002A9378u, object);
        }
    }
    g.cycles(7);
    co_return object;
}

// pair_of_lists_destroy_0027B5E0(a0 = par de listas, a1 = 1 si se libera la memoria): lo mismo para un par de listas suelto, como el que lleva un participante de la pelea en
// luchador::par_de_arreglos_a: lo que haya anotado en las dos, y despues cada lista. Devuelve a0.
Task pair_of_lists_destroy_0027B5E0(Guest &g) {
    constexpr std::uint32_t kSecondList = 16u, kListTable = 12u, kPairTable = 32u;
    const std::uint64_t pair = g.arg(0);
    const std::uint32_t self = u32(pair);
    const bool frees_memory = i16(g.arg(1)) > 0;

    g.cycles(7);
    if (pair != 0u) {
        g.write32(self + kPairTable, dato::tv_par_de_listas);
        g.cycles(4);
        co_await g.invoke(fn::fighter_free_message_lists_00338300, 0x0027B60Cu, pair);
        g.write32(self + kSecondList + kListTable, dato::tv_lista);
        g.cycles(7);
        co_await g.invoke(fn::list_clear_and_delete_counted_array_00338800, 0x0027B664u, self + kSecondList);
        g.cycles(2);
        co_await g.loop(0x0027B618u);
        g.write32(self + kListTable, dato::tv_lista);
        g.cycles(7);
        co_await g.invoke(fn::list_clear_and_delete_counted_array_00338800, 0x0027B634u, pair);
        g.cycles(4);
        if (frees_memory) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0027B64Cu, pair);
        }
    }
    g.cycles(7);
    co_return pair;
}

// vec4_block_construct_002A94F0(a0 = objeto): dos vectores, los dos en (0, 0, 0, 1), con la tabla de su clase. Devuelve el objeto.
Task vec4_block_construct_002A94F0(Guest &g) {
    constexpr std::uint32_t kSecond = 32u, kFirst = 48u, kTable = 32u;  // en la pila, los dos vectores; en el objeto, la tabla virtual
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    const std::uint32_t frame = reg(c, sp);
    clean::store_origin(frame + kSecond);
    clean::store_origin(frame + kFirst);
    g.cycles(16);
    co_await g.invoke(fn::object_init_with_vec4_00329B50, 0x002A9530u, object, frame + kFirst, frame + kSecond);
    g.write32(object + kTable, dato::tv_bloque_vec4_principal);
    clean::leave_in_v1(c, dato::tv_bloque_vec4_principal);
    g.cycles(8);
    co_return object;
}

// ---- El modelo de un luchador y las catorce partes del cuerpo con las que pega ----

// Las tablas virtuales de un luchador_compuesto. La base virtual lleva una suya y a que distancia de ella empieza lo que le sigue.
struct ModelTables {
    static constexpr std::uint32_t kBaseTable = 16u, kBaseDistance = 20u;  // de la base virtual
    std::uint32_t second, base, third, fourth, base_end;

    void put(Guest &g, std::uint32_t self) const {
        const auto virtual_base = [&] { return g.read32(self + luchador_compuesto::puntero_base_virtual); };
        g.write32(self + luchador_compuesto::tabla_virtual_secundaria, second);
        g.write32(virtual_base() + kBaseTable, base);
        g.write32(self + luchador_compuesto::tabla_virtual_tercera, third);
        g.write32(self + luchador_compuesto::tabla_virtual_cuarta, fourth);
        const std::uint32_t object = virtual_base();
        g.write32(object + kBaseDistance, self + base_end - object);
    }
};
constexpr ModelTables kFighterModel{dato::tv_luchador_compuesto, dato::tv_luchador_compuesto_base_virtual, dato::tv_luchador_compuesto_en_432, dato::tv_luchador_compuesto_en_760,
                                    luchador_compuesto::subobjeto_desmontable};
constexpr ModelTables kPlainModel{dato::tv_destructor_de_tablas, dato::tv_destructor_de_tablas_base_virtual, dato::tv_destructor_de_tablas_en_432, dato::tv_destructor_de_tablas_en_760, 6992u};

struct ModelPart {
    static constexpr std::uint32_t kNumber = 14u, kBytes = 560u;
    static constexpr std::uint32_t kNode = 544u, kNoNode = 0xFFFFu;                 // std::uint16_t: el nodo del modelo que sigue
    static constexpr std::uint32_t kStandingCode = 498u, kAirCode = 500u;           // std::uint16_t: la reaccion que provoca, parado y en el aire
    static constexpr std::uint32_t kSparesOwner = 450u;                             // std::uint8_t
    static std::uint32_t at(std::uint64_t model, std::uint32_t number) { return u32(model) + luchador_compuesto::objetos_golpe + kBytes * number; }
};

// fighter_construct_matrices_and_clear_flags_0028DA90(a0 = luchador::modelo, a1 = 1 si trae su propia base virtual): construye el modelo de un luchador: el de cualquier personaje, mas las catorce
// partes del cuerpo que pegan. Devuelve a0.
Task fighter_construct_matrices_and_clear_flags_0028DA90(Guest &g) {
    constexpr std::uint32_t kFlags = 14784u, kFlagsPerTurn = 8u, kUnrolled = 24u, kFlagBytes = 26u;
    constexpr std::uint32_t kLast = 14816u, kLastVector = 14864u;
    constexpr std::uint32_t kNobody = 0xFFFFFFFFu;  // en +6928, el duenio de sus golpes: todavia no esta en ningun equipo
    const std::uint64_t model = g.arg(0);
    const std::uint32_t self = u32(model);
    const bool own_base = i16(g.arg(1)) != 0;

    g.cycles(9);
    if (own_base) {
        g.write32(self + luchador_compuesto::puntero_matriz_compartida, self + luchador_compuesto::matriz_compartida);
        g.write32(self + luchador_compuesto::puntero_base_virtual, self + luchador_compuesto::subobjeto_desmontable);
        g.cycles(5);
        co_await g.invoke(fn::mat4_set_identity_00322CE0, 0x0028DBACu, self + luchador_compuesto::matriz_compartida);
        g.cycles(2);
        co_await g.invoke(fn::construct_object_clear_fields_set_table_0013EF40, 0x0028DBB4u, self + luchador_compuesto::subobjeto_desmontable);
        g.cycles(2);
        co_await g.loop(0x0028DAB8u);
    } else {
        g.cycles(1);
    }
    g.cycles(2);
    co_await g.invoke(fn::construct_fighter_with_ten_matrix_subobjects_001FAC30, 0x0028DAC0u, model, 0);

    kFighterModel.put(g, self);
    g.write32(self + luchador_compuesto::tabla_virtual_arreglo, kNobody);
    g.cycles(27);
    co_await g.invoke(fn::construct_array_001020B0, 0x0028DB2Cu, ModelPart::at(model, 0u), fn::hit_object_init_and_reset_attack_status_0028DD80, fn::hit_object_destroy_0027ADC0, ModelPart::kBytes,
                      ModelPart::kNumber);

    g.cycles(1);
    for (std::uint32_t done = 0u;;) {
        for (std::uint32_t i = 0u; i < kFlagsPerTurn; ++i) g.write8(self + kFlags + done + i, 0u);
        done += kFlagsPerTurn;
        g.cycles(12);
        if (done == kUnrolled) break;
        co_await g.loop(0x0028DB30u);
    }
    for (std::uint32_t i = kUnrolled; i < kFlagBytes; ++i) g.write8(self + kFlags + i, 0u);
    clean::store_origin(self + kLastVector);
    g.cycles(12);
    co_await g.invoke(fn::object_init_with_converted_u16_b_003BA410, 0x0028DB90u, self + kLast);
    g.cycles(7);
    co_return model;
}

// destroy_fighter_composite_model_0028AA80(a0 = luchador::modelo, a1 = 16 bits: mas de 0 libera ademas la memoria; 0 deja la base virtual a quien llama): lo destruye, en el orden inverso: las
// partes que pegan, lo de cualquier personaje y la base virtual. Devuelve a0.
Task destroy_fighter_composite_model_0028AA80(Guest &g) {
    constexpr std::uint32_t kLeaveMethod = 12u;                  // de la tabla virtual en +276
    constexpr std::uint32_t kPartTable = 16u, kPartMethod = 12u;  // del subobjeto_desmontable
    const std::uint64_t model = g.arg(0), mode = g.arg(1);
    const std::uint32_t self = u32(model);
    const auto leave_method = [&] { return g.read32(g.read32(self + luchador_compuesto::tabla_virtual_secundaria) + kLeaveMethod); };

    g.cycles(7);
    if (model == 0u) {
        g.cycles(7);
        co_return model;
    }
    kFighterModel.put(g, self);
    g.cycles(21);
    co_await g.invoke(leave_method(), 0x0028AAF0u, model);
    g.cycles(6);
    co_await g.invoke(fn::destroy_array_00102030, 0x0028AB08u, ModelPart::at(model, 0u), fn::hit_object_destroy_0027ADC0, ModelPart::kBytes, ModelPart::kNumber);
    g.cycles(2);

    kPlainModel.put(g, self);
    g.cycles(21);
    co_await g.invoke(leave_method(), 0x0028AB64u, model);
    g.cycles(3);
    co_await g.invoke(fn::destruct_001F9090, 0x0028AB70u, model, 0);
    g.cycles(4);

    if (mode == 0u) {
        co_await g.loop(0x0028AB9Cu);
    } else {
        const std::uint32_t part = self + luchador_compuesto::subobjeto_desmontable;
        g.cycles(2);
        co_await g.loop(0x0028AB78u);
        g.cycles(9);
        g.write32(self + luchador_compuesto::tabla_virtual_desmontable, dato::tv_objeto_base_desmontable);
        co_await g.invoke(g.read32(g.read32(part + kPartTable) + kPartMethod), 0x0028AB9Cu, part);
    }
    g.cycles(4);
    if (i16(mode) > 0) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x0028ABB4u, model);
    }
    g.cycles(7);
    co_return model;
}

// fighter_destroy_0027AAE0(a0 = luchador, a1 = 16 bits: mas de 0 libera ademas la memoria; 0 deja la base virtual a quien llama): el luchador entero, en el orden inverso a como se armo
// (FighterBuild): lo que cargo, las luces y el registro de la pelea, su modelo con las catorce partes que pegan, las dos listas de lo que lleva encima y la base virtual. A medida que avanza le
// va poniendo la tabla de la clase que queda. Con a0 en 0 no hace nada. Devuelve a0.
Task fighter_destroy_0027AAE0(Guest &g) {
    constexpr ModelTables kWholeFighter{dato::tabla_virtual_luchador_base_2, dato::tabla_virtual_luchador_base_virtual, dato::tabla_virtual_luchador_base_3, dato::tabla_virtual_luchador_base_4,
                                        luchador::estado + estado_luchador::objeto_base_virtual - luchador::modelo};
    constexpr std::uint32_t kReleaseMethod = 36u, kDropPartsMethod = 20u;                        // de la tabla principal
    constexpr std::uint32_t kLeaveMethod = 12u;                                                  // de la del modelo
    constexpr std::uint32_t kPartTable = 16u, kPartMethod = 12u;                                 // de la base virtual
    constexpr std::uint32_t kDestroyLight = 0x001986C0u, kLightBytes = 64u, kLights = 2u;
    const std::uint64_t fighter = g.arg(0), mode = g.arg(1);
    const std::uint32_t self = u32(fighter), status = self + luchador::estado, model = self + luchador::modelo;
    const std::uint32_t first_list = self + luchador::par_de_arreglos_a, second_list = self + luchador::par_de_arreglos_b;

    g.cycles(7);
    if (fighter == 0u) {
        g.cycles(7);
        co_return fighter;
    }
    g.write32(self + luchador::tabla_virtual, dato::tabla_virtual_luchador);
    g.write32(self + luchador::tabla_virtual_base_1, dato::tabla_virtual_luchador_base_1);
    g.write32(self + luchador::tabla_virtual_base_5, dato::tabla_virtual_luchador_base_5);
    kWholeFighter.put(g, model);
    g.cycles(30);
    co_await g.invoke(g.read32(dato::tabla_virtual_luchador + kReleaseMethod), 0x0027AB74u, fighter);
    g.cycles(6);
    co_await g.invoke(fn::destroy_array_00102030, 0x0027AB8Cu, status + estado_luchador::filtros_vector_celda, kDestroyLight, kLightBytes, kLights);
    const std::uint32_t light = status + estado_luchador::objeto_vector_luz;
    g.write32(light + objeto_con_vector::tabla_virtual, dato::tv_bloque_vec4_secundaria);
    g.cycles(8);
    co_await g.invoke(fn::destroy_00329BB0, 0x0027ACA0u, light, 0);
    g.cycles(2);
    co_await g.loop(0x0027AB9Cu);
    g.write32(status + estado_luchador::tabla_virtual_registro, dato::tv_registro_combate);
    g.cycles(8);

    kFighterModel.put(g, model);
    g.cycles(24);
    co_await g.invoke(g.read32(dato::tv_luchador_compuesto + kLeaveMethod), 0x0027ACFCu, model);
    g.cycles(6);
    co_await g.invoke(fn::destroy_array_00102030, 0x0027AD14u, ModelPart::at(model, 0u), fn::hit_object_destroy_0027ADC0, ModelPart::kBytes, ModelPart::kNumber);
    g.cycles(3);
    co_await g.invoke(fn::destroy_tables_001B5EF0, 0x0027AD20u, model, 0);
    g.cycles(2);
    co_await g.loop(0x0027ABC8u);

    // Desde aca, lo mismo que fighter_destroy_base_002A92D0.
    g.write32(self + luchador::tabla_virtual, dato::tv_base_luchador);
    g.write32(self + luchador::tabla_virtual_base_1, dato::tv_base_luchador_en_76);
    g.cycles(12);
    co_await g.invoke(g.read32(dato::tv_base_luchador + kReleaseMethod), 0x0027ABF8u, fighter);
    g.cycles(2);
    co_await g.invoke(fn::fighter_free_message_lists_00338300, 0x0027AC00u, first_list);
    g.write32(self + luchador::tabla_virtual_base_1, dato::tv_par_de_listas);
    g.cycles(7);
    co_await g.invoke(fn::fighter_free_message_lists_00338300, 0x0027AD38u, first_list);
    g.write32(self + luchador::tabla_virtual_arreglo_b, dato::tv_lista);
    g.cycles(7);
    co_await g.invoke(fn::list_clear_and_delete_counted_array_00338800, 0x0027AD78u, second_list);
    g.cycles(2);
    co_await g.loop(0x0027AD48u);
    g.write32(self + luchador::tabla_virtual_arreglo_a, dato::tv_lista);
    g.cycles(6);
    co_await g.invoke(fn::list_clear_and_delete_counted_array_00338800, 0x0027AD60u, first_list);
    g.cycles(2);
    co_await g.loop(0x0027AC0Cu);
    g.write32(self + luchador::tabla_virtual, dato::tv_objeto_con_partes);
    g.cycles(9);
    co_await g.invoke(g.read32(dato::tv_objeto_con_partes + kDropPartsMethod), 0x0027AC30u, fighter);
    g.write32(self + luchador::tabla_virtual, dato::tv_base_subobjeto_con_matriz);
    g.cycles(8);

    if (mode == 0u) {
        co_await g.loop(0x0027AC6Cu);
    } else {
        const std::uint32_t part = status + estado_luchador::objeto_base_virtual;
        g.cycles(2);
        co_await g.loop(0x0027AC48u);
        g.write32(part + kPartTable, dato::tv_objeto_base_desmontable);
        g.cycles(9);
        co_await g.invoke(g.read32(dato::tv_objeto_base_desmontable + kPartMethod), 0x0027AC6Cu, part);
    }
    g.cycles(4);
    if (i16(mode) > 0) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_00100400, 0x0027AC84u, fighter);
    }
    g.cycles(7);
    co_return fighter;
}

// Le da a cada parte la caja de fabrica de su personaje, a escala 1. `kNumbers`: ademas le anota su numero.
template <bool kNumbers, std::uint32_t kBack, std::uint32_t kAgain>
Task fit_factory_boxes(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t model = g.arg(0);
    std::uint64_t result = 0u;
    g.cycles(6);
    for (std::uint32_t number = 0u;;) {
        if (kNumbers) g.write16(ModelPart::at(model, number) + objeto_golpe::indice_parte, number);
        g.cycles(kNumbers ? 13 : 5);
        result = co_await g.invoke(fn::effect_entry_setup_with_scaled_offset_0028D730, kBack, model, number, clean::kOne);
        ++number;
        g.cycles(5);
        if (number == ModelPart::kNumber) break;
        co_await g.loop(kAgain);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(5);
    co_return result;
}
// (a0 = luchador::modelo). Al entrar en un equipo corren las dos, primero la que numera; la otra, ademas, cada vez que corre la de abajo.
// MOD-HOOK: el alcance de todos los golpes del cuerpo de un luchador: la escala, kOne.
constexpr auto fighter_parts_fit_factory_boxes_0028D970 = fit_factory_boxes<false, 0x0028D99Cu, 0x0028D988u>;
constexpr auto fighter_parts_number_and_fit_boxes_0028D9D0 = fit_factory_boxes<true, 0x0028DA1Cu, 0x0028D9E8u>;

// fighter_reset_14_record_slots_0028DBD0(a0 = luchador::modelo): al cambiar de accion, ninguna parte pega con nada especial: la reaccion de siempre, la caja de fabrica, sin contactos por
// atender y otra vez encendidas.
Task fighter_reset_14_record_slots_0028DBD0(Guest &g) {
    constexpr std::uint32_t kPerTurn = 7u;  // el original las hace de a siete
    Cpu &c = *g.c;
    const std::uint64_t model = g.arg(0);
    const auto mark = [&](std::uint32_t first, std::uint32_t field) {
        for (std::uint32_t i = first; i < first + kPerTurn; ++i) g.write8(ModelPart::at(model, i) + field, 1u);
        g.cycles(18);
    };

    g.cycles(6);
    for (std::uint32_t first = 0u; first < ModelPart::kNumber; first += kPerTurn) {
        if (first != 0u) co_await g.loop(0x0028DBE8u);
        for (std::uint32_t i = first; i < first + kPerTurn; ++i) {
            const std::uint32_t part = ModelPart::at(model, i);
            for (const std::uint32_t field : {objeto_golpe::clase, objeto_golpe::contacto_pendiente, ModelPart::kStandingCode, objeto_golpe::codigo_reaccion}) g.write16(part + field, 0u);
            for (const std::uint32_t field : {ModelPart::kAirCode, objeto_golpe::codigo_reaccion_aerea}) g.write16(part + field, 1u);
        }
        g.cycles(53);
    }
    g.cycles(2);
    for (std::uint32_t first = 0u; first < ModelPart::kNumber; first += kPerTurn) {
        if (first != 0u) co_await g.loop(0x0028DCC4u);
        mark(first, objeto_golpe::efecto_activo);
    }
    g.cycles(2);
    co_await g.invoke(fn::fighter_empty_hook_stub_0028D1D0, 0x0028DD14u, model);
    g.cycles(2);
    const std::uint64_t result = co_await g.invoke(fn::fighter_parts_fit_factory_boxes_0028D970, 0x0028DD1Cu, model);
    g.cycles(2);
    for (std::uint32_t first = 0u; first < ModelPart::kNumber; first += kPerTurn) {
        if (first != 0u) co_await g.loop(0x0028DD24u);
        mark(first, ModelPart::kSparesOwner);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(4);
    co_return result;
}

// fighter_update_14_attached_record_matrices_0028D350(a0 = luchador::modelo): en cada cuadro, cada parte que cuelga de un nodo va adonde esta ese nodo, corrida como diga su caja.
Task fighter_update_14_attached_record_matrices_0028D350(Guest &g) {
    constexpr std::uint32_t kTurn = 80u, kShift = 144u, kShiftCopy = 160u, kPose = 176u;  // en la pila
    constexpr std::uint32_t kNodePose = 64u;                                             // del nodo del modelo
    Cpu &c = *g.c;
    const std::uint64_t model = g.arg(0);
    const std::uint32_t frame = c.r[sp].w[0];

    g.cycles(8);
    for (std::uint32_t number = 0u;;) {
        const std::uint32_t part = ModelPart::at(model, number), node = g.read16(part + ModelPart::kNode);
        g.cycles(11);
        if (node != ModelPart::kNoNode) {
            g.cycles(2);
            const std::uint64_t found = co_await g.invoke(fn::get_272_byte_element_at_868_0014F060, 0x0028D3C4u, model, node);
            g.cycles(3);
            co_await g.invoke(fn::mat4_copy_00137CA0, 0x0028D3D0u, frame + kPose, u32(found) + kNodePose);
            g.cycles(2);
            const std::uint64_t place = co_await g.invoke(fn::get_address_at_offset_48_00145530, 0x0028D3D8u, frame + kPose);
            g.cycles(4);
            co_await g.invoke(fn::mat4_copy_without_translation_001FD0E0, 0x0028D3E8u, frame + kTurn, frame + kPose);
            g.cycles(4);
            co_await g.invoke(fn::vec4_transform_mat4_003239D0, 0x0028D3F8u, frame + kShift, part + objeto_golpe::desplazamiento_efecto, frame + kTurn);
            g.cycles(3);
            const std::uint64_t shift = co_await g.invoke(fn::vec4_copy_001FD0B0, 0x0028D404u, frame + kShiftCopy, frame + kShift);
            g.cycles(3);
            co_await g.invoke(fn::op_vec3_add_in_place_001FD070, 0x0028D410u, place, shift);
            g.cycles(3);
            co_await g.invoke(fn::object_set_matrix_and_notify_001FD020, 0x0028D41Cu, part, frame + kPose);
            g.cycles(2);
            co_await g.loop(0x0028D3A0u);
        } else {
            g.cycles(1);
        }
        ++number;
        g.cycles(5);
        if (number == ModelPart::kNumber) break;
        co_await g.loop(0x0028D370u);
    }
    clean::leave_in_v1(c, 0u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

}  // namespace
