// fighter: quien crea los efectos de todos (combate::gestor_efectos) y como se le pide uno, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Los efectos que deja un luchador salen de fighter_effects_clean.cpp, que llama a estas.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 28FCF0 28FD60 28FDD0 28FE40 28FE60 290320 290360

namespace {

// El gestor es una tarea_con_modelos: la que carga los archivos de los efectos.
struct EffectsManager {
    static constexpr std::uint32_t kSet = 528u, kNoSet = 0xFFFFu;  // std::uint16_t: que juego de efectos cargo
    static constexpr std::uint32_t kWord532 = 532u;                // siempre 0 aca; no se sabe quien la lee
    static constexpr std::uint32_t kView = 120u;                   // del combate: lo recibe quien crea los efectos
    static constexpr std::uint32_t kCreateMethod = 128u;           // (gestor, efecto, nodo que sigue, kView, a quien sigue): devuelve el efecto, o 0
    static constexpr std::uint32_t kEffectTable = 144u;            // del efecto: su tabla virtual
    static constexpr std::uint32_t kMoveMethod = 96u, kPlaceMethod = 100u;  // (efecto, punto) y (efecto, matriz)

    static std::uint32_t create(Guest &g, std::uint64_t manager) { return g.read32(g.read32(u32(manager) + tarea_con_modelos::tabla_virtual) + kCreateMethod); }
    static std::uint32_t view(Guest &g) { return g.read32(clean::current_combat(*g.c) + kView); }
};

// effect_create_on_node_0028FCF0(a0 = gestor, a1 = nodo que sigue, o 0; a2 = punto, a3 = indice del efecto, t0 = a quien sigue, o 0) -> v0: el efecto, o 0 si no hubo lugar.
Task effect_create_on_node_0028FCF0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t manager = g.arg(0), node = g.arg(1), point = g.arg(2), effect = g.arg(3), followed = c.r[t0].d[0];
    g.cycles(12);
    const std::uint64_t made = co_await g.invoke(EffectsManager::create(g, manager), 0x0028FD20u, manager, effect, node, EffectsManager::view(g), followed);
    g.cycles(3);
    if (made != 0u) {
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(u32(made) + EffectsManager::kEffectTable) + EffectsManager::kMoveMethod), 0x0028FD40u, made, point);
    }
    g.cycles(6);
    co_return made;
}

// (a0 = gestor, a1 = donde, a2 = indice del efecto, a3 = a quien sigue, o 0) -> v0: el efecto, o 0. `kPut`: el metodo del efecto que entiende ese `donde`.
template <std::uint32_t kPut, std::uint32_t kCreateBack, std::uint32_t kPutBack>
Task create_free_effect(Guest &g) {
    const std::uint64_t manager = g.arg(0), where = g.arg(1), effect = g.arg(2), followed = g.arg(3);
    g.cycles(13);
    const std::uint64_t made = co_await g.invoke(EffectsManager::create(g, manager), kCreateBack, manager, effect, 0, EffectsManager::view(g), followed);
    g.cycles(3);
    if (made != 0u) {
        g.cycles(5);
        co_await g.invoke(g.read32(g.read32(u32(made) + EffectsManager::kEffectTable) + kPut), kPutBack, made, where);
    }
    g.cycles(6);
    co_return made;
}
constexpr auto effect_create_at_matrix_0028FD60 = create_free_effect<EffectsManager::kPlaceMethod, 0x0028FD94u, 0x0028FDB4u>;
constexpr auto effect_create_at_point_0028FDD0 = create_free_effect<EffectsManager::kMoveMethod, 0x0028FE04u, 0x0028FE24u>;

// call_00183D00_with_global_120_0028FE40(a0 = gestor): le pide lo mismo a todos sus grupos de modelos (el metodo +72; que hace no se miro). La llama combat_release_fighters_and_effects_0027F980, cuando suelta lo que llevan los luchadores.
Task call_00183D00_with_global_120_0028FE40(Guest &g) {
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(fn::object_groups_call_method_72_00183D00, 0x0028FE54u, g.arg(0), EffectsManager::view(g));
    g.cycles(3);
    co_return result;
}

// call_00183D00_then_clear_528_0028FE60(a0 = gestor): lo mismo y, ademas, queda como si no hubiera cargado ningun juego de efectos.
Task call_00183D00_then_clear_528_0028FE60(Guest &g) {
    const std::uint64_t manager = g.arg(0);
    g.cycles(7);
    const std::uint64_t result = co_await g.invoke(fn::object_groups_call_method_72_00183D00, 0x0028FE7Cu, manager, EffectsManager::view(g));
    g.write16(u32(manager) + EffectsManager::kSet, EffectsManager::kNoSet);
    g.write32(u32(manager) + EffectsManager::kWord532, 0u);
    clean::leave_in_v1(*g.c, EffectsManager::kNoSet);
    g.cycles(7);
    co_return result;
}

// effects_load_set_00290320(a0 = gestor, a1 = juego de efectos, 16 bits): empieza a cargar sus archivos.
Task effects_load_set_00290320(Guest &g) {
    constexpr std::uint32_t kPriority = 35u, kLoader = 8u;  // el tercer argumento (que es no se miro), y la palabra de la tarea global que recibe la carga
    const std::uint64_t manager = g.arg(0);
    g.write16(u32(manager) + EffectsManager::kSet, u32(g.arg(1)));
    g.cycles(6);
    const std::uint64_t global = co_await g.invoke(fn::maybe_task_get_current_global_pointer_00137920, 0x00290338u);
    g.cycles(6);
    const std::uint64_t result = co_await g.invoke(fn::model_load_task_init_and_load_files_001847F0, 0x00290350u, manager, 0, kPriority, g.read32(u32(global) + kLoader), 0);
    g.cycles(4);
    co_return result;
}

// construct_task_with_model_tables_00290360(a0 = donde) -> v0: a0. Construye el gestor, sin ningun juego de efectos cargado.
Task construct_task_with_model_tables_00290360(Guest &g) {
    constexpr std::uint32_t kTaskKind = 1536u, kStage = 160u;  // kStage: la parte que tambien tiene la tarea de un escenario
    constexpr std::uint32_t kHalf512 = 512u, kWord516 = 516u;
    const std::uint64_t manager = g.arg(0);
    const std::uint32_t self = u32(manager);
    // Las cuatro tablas: mientras se arma, las de la base; al final, las suyas.
    const auto put_tables = [&](std::uint32_t main, std::uint32_t second, std::uint32_t third, std::uint32_t fourth) {
        g.write32(self + tarea_con_modelos::tabla_virtual, main);
        g.write32(self + tarea_con_modelos::tabla_virtual_secundaria, second);
        g.write32(self + tarea_con_modelos::tabla_virtual_terciaria, third);
        g.write32(self + tarea_con_modelos::tabla_virtual_cuarta, fourth);
    };

    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x00290378u, manager, kTaskKind);
    g.cycles(2);
    co_await g.invoke(fn::task_construct_with_unit_scale_0013F640, 0x00290380u, self + tarea_con_modelos::tarea_incrustada);
    g.cycles(2);
    co_await g.invoke(fn::construct_zeroed_six_field_record_00161610, 0x00290388u, self + tarea_con_modelos::registro_seis_campos);

    put_tables(dato::tv_tarea_adjunta_de_modelo, dato::tv_tarea_escenario, dato::tv_tarea_con_tablas_modelo, dato::tv_tarea_modelos_combate);
    for (const std::uint32_t empty : {128u, 136u, 148u, 152u}) g.write32(self + empty, 0u);
    for (const std::uint32_t empty : {132u, 140u, 141u}) g.write8(self + empty, 0u);
    for (const std::uint32_t empty : {142u, 144u}) g.write16(self + empty, 0u);
    g.cycles(23);
    co_await g.invoke(fn::stage_construct_clear_fields_and_slots_00161460, 0x002903E4u, self + kStage);

    g.write16(self + kHalf512, 0u);
    g.write32(self + kWord516, 0u);
    put_tables(dato::tv_gestor_efectos, dato::tv_gestor_efectos_en_20, dato::tv_tarea_con_modelos, dato::tv_gestor_efectos_en_72);
    g.write16(self + EffectsManager::kSet, EffectsManager::kNoSet);
    g.write32(self + EffectsManager::kWord532, 0u);
    clean::leave_in_v1(*g.c, EffectsManager::kNoSet);
    g.cycles(22);
    co_return manager;
}

}  // namespace
