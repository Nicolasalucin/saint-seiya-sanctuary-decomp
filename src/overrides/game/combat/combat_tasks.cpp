// combat: envoltorios cortos del combate que llaman a una o dos funciones del juego, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 1D06D0 1D5760 1D8700 281E90 2835B0 28A510 331240 331280 338220 338800

namespace {

// team_get_fighter_0028A510(a0 = uno de combate::equipos, a1 = hueco, 16 bits): el luchador de ese hueco, o 0 si el hueco esta vacio o si el luchador tiene algo en +84
// (return_self_if_field_84_zero_002B0C30). Sin esa pregunta: team_get_fighter_raw_0028A550.
Task team_get_fighter_0028A510(Guest &g) {
    constexpr std::uint32_t kFighters = 64u;
    const std::uint32_t fighter = g.read32(u32(g.arg(0)) + kFighters + 4u * (u32(g.arg(1)) & 0xFFFFu));
    std::uint64_t found = 0u;
    g.cycles(9);
    if (fighter != 0u) {
        found = co_await g.invoke(fn::return_self_if_field_84_zero_002B0C30, 0x0028A534u, fighter);
        g.cycles(4);
    } else {
        g.cycles(2);
    }
    co_return found;
}

// combat_add_fighter_to_team_00281E90(a0 = combate, a1 = cual equipo, 16 bits, a2 = luchador): suma el luchador a ese equipo.
Task combat_add_fighter_to_team_00281E90(Guest &g) {
    constexpr std::uint32_t kTeamBytes = 132u;
    const std::uint32_t team = u32(g.arg(0)) + combate::equipos + kTeamBytes * (u32(g.arg(1)) & 0xFFFFu);
    g.cycles(10);
    const std::uint64_t result = co_await g.invoke(fn::team_add_fighter_0028A570, 0x00281EB8u, team, g.arg(2));
    g.cycles(3);
    co_return result;
}

// cutscene_cancel_001D06D0(a0 = escena_cinematica_combate): corta la escena: la marca como cancelada y la esconde (cutscene_base_hide_001D4150, el metodo +60 de su tabla).
Task cutscene_cancel_001D06D0(Guest &g) {
    constexpr std::uint32_t kHideMethod = 60u;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t scene = u32(self);
    g.write8(scene + escena_cinematica_combate::cancelada, 1u);
    g.cycles(8);
    const std::uint64_t result = co_await g.invoke(g.read32(g.read32(scene + escena_cinematica_combate::tabla_virtual) + kHideMethod), 0x001D06F0u, self, 0);
    g.cycles(3);
    co_return result;
}

// character_base_id_with_sagittarius_as_seiya_001D8700(a0 = personaje): el personaje sin su variante (map_variant_character_id_to_base_001D8740); Sagitario (19) cuenta como Seiya (0).
Task character_base_id_with_sagittarius_as_seiya_001D8700(Guest &g) {
    constexpr std::uint32_t kSeiya = 0u, kSagittarius = 19u;
    g.cycles(4);
    const std::uint32_t base = u32(co_await g.invoke(fn::map_variant_character_id_to_base_001D8740, 0x001D8710u)) & 0xFFFFu;
    clean::leave_in_v1(*g.c, kSagittarius);
    g.cycles(8);
    co_return base == kSagittarius ? kSeiya : base;
}

// copy_float_140_and_voices_002835B0(a0 = destino, a1 = origen): copia el decimal de +140 y despues las voces (copy_voices_0021F830).
Task copy_float_140_and_voices_002835B0(Guest &g) {
    constexpr std::uint32_t kValue = 140u;
    g.write_float(u32(g.arg(0)) + kValue, g.read_float(u32(g.arg(1)) + kValue));
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(fn::copy_voices_0021F830, 0x002835C4u);
    g.cycles(3);
    co_return result;
}

// file_request_derived_construct_001D5760(a0 = peticion_archivo): la construye con lugar para la tabla del archivo, vacia. Devuelve a0.
Task file_request_derived_construct_001D5760(Guest &g) {
    const std::uint64_t self = g.arg(0);
    const std::uint32_t request = u32(self);
    g.cycles(5);
    co_await g.invoke(fn::file_request_construct_00154D40, 0x001D5774u);
    g.write32(request + peticion_archivo::tabla_virtual, dato::tv_peticion_archivo);
    for (const std::uint32_t empty : {20u, 24u, 28u}) g.write32(request + empty, 0u);                        // el indice, donde empiezan los datos, y uno que no se sabe
    for (const std::uint32_t empty : {32u, 34u}) g.write16(request + empty, 0u);
    clean::leave_in_v1(*g.c, dato::tv_peticion_archivo);
    g.cycles(13);
    co_return self;
}

// list_clear_and_delete_array_00338220(a0 = lista: cuantos hay, 16 bits, y en +4 el arreglo): la vacia y libera el arreglo.
Task list_clear_and_delete_array_00338220(Guest &g) {
    constexpr std::uint32_t kArray = 4u;
    const std::uint32_t list = u32(g.arg(0));
    g.write16(list, 0u);
    g.cycles(7);
    co_await g.invoke(fn::operator_delete_array_00100380, 0x0033823Cu, g.read32(list + kArray));
    g.write32(list + kArray, 0u);
    g.cycles(5);
    co_return g.c->r[v0].d[0];
}

// list_clear_and_delete_counted_array_00338800(a0 = lista): igual, con un arreglo que lleva adelante 16 bytes con su cuenta (operator_new_array): se libera desde ahi. Si no hay arreglo no libera nada.
Task list_clear_and_delete_counted_array_00338800(Guest &g) {
    constexpr std::uint32_t kArray = 4u, kHeader = 16u;
    const std::uint32_t list = u32(g.arg(0));
    g.write16(list, 0u);
    const std::uint32_t array = g.read32(list + kArray);
    clean::leave_in_v1(*g.c, array);
    g.cycles(7);
    if (array != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::operator_delete_array_00100380, 0x00338824u, array - kHeader);
    }
    g.write32(list + kArray, 0u);
    g.cycles(5);
    co_return g.c->r[v0].d[0];
}

// object_with_sprites_init_sprite_00331280(a0 = donde esta el dibujo): sprite_init_rect_color_texture_fields_0014BFF0 sobre ese dibujo.
Task object_with_sprites_init_sprite_00331280(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(fn::sprite_init_rect_color_texture_fields_0014BFF0, 0x00331290u, g.read32(u32(g.arg(0))));
    g.cycles(3);
    co_return result;
}

// object_with_sprites_release_parts_00331240(a0 = objeto con un dibujo en +0, un modelo en +4 y un menu en +8): vacia el menu, le saca la palabra +144 al dibujo y suelta las partes del modelo.
Task object_with_sprites_release_parts_00331240(Guest &g) {
    constexpr std::uint32_t kSprite = 0u, kModel = 4u, kMenu = 8u;
    const std::uint32_t object = u32(g.arg(0));
    g.cycles(7);
    co_await g.invoke(fn::menu_drain_child_list_delete_items_002B7430, 0x0033125Cu, g.read32(object + kMenu), 0);
    g.cycles(2);
    co_await g.invoke(fn::clear_word_at_144_0014C610, 0x00331264u, g.read32(object + kSprite));
    g.cycles(2);
    const std::uint64_t result = co_await g.invoke(fn::model_parts_release_all_00151250, 0x0033126Cu, g.read32(object + kModel));
    g.cycles(4);
    co_return result;
}

}  // namespace
