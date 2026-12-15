// Funciones del juego reescritas a mano en C++ legible: variables con nombre, campos de docs/re/STRUCTS.json, sin goto ni
// registros de trabajo salvo los que el contrato exige. Rama feat/vu1-harness, por lotes desde el 2026-12-13 (F-0188).
//
// NO se compila solo: overrides.cpp lo incluye dentro de su espacio de nombres anonimo (usa reg, li, leave, Float, word...).
// Cada modulo tiene su archivo en game/<modulo>/<modulo>_clean.cpp, dentro del espacio de nombres `clean` (asi no choca con
// los nombres de las automaticas de la misma direccion, que siguen en overrides_auto.inc como respaldo sin usar).
//
// Contrato (el de las "hoja"/"coro" automaticas, modo contrato de tools/re/override_check.py): quien llama ve lo mismo que con el
// original: memoria, v0, v1, f0, s0-s7, gp, sp, fp, ra, f20-f31, hi, lo, sa, fcr31 y el presupuesto de ciclos. Los registros
// de trabajo (at, a0-a3, t0-t9) pueden quedar distintos. Solo funciones sin puntos de corte (ni bucles con preempt ni llamadas):
// si el hilo cambiara en medio, la traduccion seguiria desde el original con sus registros de trabajo.
// Verificacion de cada lote: python tools/re/clean_check.py (comparador en modo contrato) y las puertas 450/450 y 150/150.

namespace clean {

// Lo que cuesta en ciclos el original: el presupuesto del hilo tiene que quedar igual (lo comparan las puertas).
void cost(Cpu &c, int cycles) { c.budget -= cycles; }
// Argumento entero n (a0, a1, ...), como palabra de 32 bits.
std::uint32_t argument(const Cpu &c, int n) { return c.r[a0 + n].w[0]; }
// Primer argumento decimal (f12).
Float float_argument(const Cpu &c) { return Float{c.f[12]}; }
// Suma de decimales del EE (no la de la PC).
Float add(Cpu &c, Float x, Float y) { return Float{fp::ee::add(c.fcr31, x.bits, y.bits)}; }
// Valores de retorno en v0 como los deja el procesador: una palabra cargada con signo extendido; un valor sin signo (carga de
// 8 o 16 bits, comparacion) tal cual. Los decimales van en f0.
bool return_word(Cpu &c, std::uint32_t value) {
    li(c, v0, value);
    return leave(c);
}
bool return_unsigned(Cpu &c, std::uint64_t value) {
    c.r[v0].d[0] = value;
    return leave(c);
}
bool return_float(Cpu &c, Float value) {
    c.f[0] = value.bits;
    return leave(c);
}
bool return_nothing(Cpu &c) { return leave(c); }
// Devuelve a0 tal cual (los 64 bits): asi terminan los constructores y los inicializadores.
bool return_self(Cpu &c) { return return_unsigned(c, c.r[a0].d[0]); }
// El combate en curso: puntero global en gp-28968 (la traduccion lo lee asi en las funciones de combate).
std::uint32_t current_combat(const Cpu &c) { return ld32(reg(c, gp) - 28968u); }

// Accesores de dos instrucciones (lote 3): muchos metodos del juego solo leen o escriben un campo de a0. El desplazamiento va
// como parametro; el nombre del campo, en el comentario del case cuando se sabe.
bool empty_method(Cpu &c) {  // jr ra con un nop: metodo vacio de una tabla virtual
    cost(c, 2);
    return return_nothing(c);
}
bool return_constant(Cpu &c, std::uint32_t value) {
    cost(c, 2);
    return return_word(c, value);
}
bool get_word(Cpu &c, std::uint32_t offset) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 2);
    return return_word(c, ld32(object + offset));
}
bool get_u16(Cpu &c, std::uint32_t offset) {
    const std::uint32_t object = argument(c, 0);
    cost(c, 2);
    return return_unsigned(c, ld16(object + offset));
}
bool set_word(Cpu &c, std::uint32_t offset) {
    st32(argument(c, 0) + offset, argument(c, 1));
    cost(c, 2);
    return return_nothing(c);
}
bool set_u16(Cpu &c, std::uint32_t offset) {
    st16(argument(c, 0) + offset, static_cast<std::uint16_t>(argument(c, 1)));
    cost(c, 2);
    return return_nothing(c);
}
bool set_float(Cpu &c, std::uint32_t offset) {
    st32(argument(c, 0) + offset, float_argument(c).bits);
    cost(c, 2);
    return return_nothing(c);
}

bool return_two_cycles_self(Cpu &c) {
    cost(c, 2);
    return return_self(c);
}

// Punto de corte del original (lote 9): con el presupuesto agotado el planificador puede cambiar de hilo aca. Si cambia, la
// funcion sale y el resto lo hace la traduccion desde `resume`, asi que antes de llamarlo tiene que estar hecho todo lo que el
// original hace antes de ese punto (y listos los registros que usa lo que falta). Solo se usa donde lo que falta es corto.
bool cut_point(Cpu &c, std::uint32_t resume) {
    if (c.budget < 0 && preempt(c)) {
        c.pc = resume | kUnwind;
        return true;
    }
    return false;
}

}  // namespace clean

#include "game/ai_cpu/ai_cpu_clean.cpp"
#include "game/combat/combat_clean.cpp"
#include "game/fighter/fighter_clean.cpp"
#include "game/stage/stage_clean.cpp"
#include "game/ui_menu/ui_menu_clean.cpp"
#include "game/core_engine/core_engine_clean.cpp"
#include "game/dialogue/dialogue_clean.cpp"
#include "game/story_map/story_map_clean.cpp"
#include "game/mode_select/mode_select_clean.cpp"
#include "game/audio/audio_clean.cpp"
#include "game/formats_io/formats_io_clean.cpp"
#include "game/math3d/math3d_clean.cpp"
#include "game/camera/camera_clean.cpp"
#include "game/hud/hud_clean.cpp"

// Despacho de las funciones limpias. Con c == nullptr solo dice si la direccion es de esta lista (is_relaxed: el comparador las
// mira en modo contrato).
bool run_clean(Cpu *c, std::uint32_t pc, [[maybe_unused]] std::uint32_t depth = 0) {
#define CLEAN(call) return c ? (call) : true
    switch (pc) {
    // ai_cpu: copias de 56 bytes (lote 12)
    case 0x0033F640u: CLEAN(clean::copy_56_bytes_from_a1(*c));
    case 0x0033F980u: CLEAN(clean::copy_56_bytes_from_a1(*c));
    case 0x0033AAD0u: CLEAN(clean::pack_14_floats(*c));
    // ai_cpu: valores de una fila de 14 parametros de la maquina (F-0149)
    case 0x0033AC20u: CLEAN(clean::ai_parameter_row_value(*c, 0));
    case 0x0033ABF0u: CLEAN(clean::ai_parameter_row_value(*c, 1));
    case 0x0033ABE0u: CLEAN(clean::ai_parameter_row_value(*c, 2));
    case 0x0033ABD0u: CLEAN(clean::ai_parameter_row_value(*c, 3));
    case 0x0033ABC0u: CLEAN(clean::ai_parameter_row_value(*c, 4));
    case 0x0033ABB0u: CLEAN(clean::ai_parameter_row_value(*c, 5));
    case 0x0033ABA0u: CLEAN(clean::ai_parameter_row_value(*c, 6));
    case 0x0033AB90u: CLEAN(clean::ai_parameter_row_value(*c, 7));
    case 0x0033AB80u: CLEAN(clean::ai_parameter_row_value(*c, 8));
    case 0x0033AB70u: CLEAN(clean::ai_parameter_row_value(*c, 9));
    case 0x0033AB60u: CLEAN(clean::ai_parameter_row_value(*c, 10));
    case 0x0033AB50u: CLEAN(clean::ai_parameter_row_value(*c, 11));
    case 0x0033AB40u: CLEAN(clean::ai_parameter_row_value(*c, 12));
    case 0x0033AB30u: CLEAN(clean::ai_parameter_row_value(*c, 13));
    // fighter: el luchador, su control y su estado (estado_luchador)
    case 0x002B15F0u: CLEAN(clean::control_get_fighter(*c));
    case 0x002B0A80u: CLEAN(clean::fighter_set_rival(*c));
    case 0x002A4B40u: CLEAN(clean::fighter_set_invulnerable_time(*c));
    case 0x00295410u: CLEAN(clean::fighter_cosmo_level_at_least_two(*c));
    case 0x002B42F0u: CLEAN(clean::fighter_status_pending_gauge(*c));
    case 0x002B42D0u: CLEAN(clean::fighter_status_add_pending_gauge(*c));  // fighter_status_add_pending_gauge_002B42D0
    case 0x002B47A0u: CLEAN(clean::fighter_status_drop_life_to_zero(*c));
    case 0x002B3C50u: CLEAN(clean::fighter_status_has_effect(*c));  // fighter_status_has_effect_002B3C50
    case 0x002B3C30u: CLEAN(clean::fighter_status_clear_effect(*c));  // fighter_status_clear_effect_002B3C30
    // lote 2
    case 0x0027B920u: CLEAN(clean::combat_set_words_2216(*c));
    case 0x0027B910u: CLEAN(clean::combat_set_word_2224(*c));
    case 0x0027B930u: CLEAN(clean::combat_clear_words_2216(*c));
    case 0x0027FE20u: CLEAN(clean::combat_count_2244(*c));
    case 0x0027A850u: CLEAN(clean::match_set_bytes_422(*c));
    case 0x00277CB0u: CLEAN(clean::combat_value_420_is_20(*c));
    case 0x002A1730u: CLEAN(clean::combat_has_entrance(*c));
    case 0x00292D00u: CLEAN(clean::fighter_big_bang_requested(*c));
    case 0x002B0C30u: CLEAN(clean::object_if_84_clear(*c));
    case 0x002B0A90u: CLEAN(clean::fighter_reset_rival(*c));
    case 0x00295660u: CLEAN(clean::record_reset_16(*c));
    case 0x0029E7B0u: CLEAN(clean::clear_three_bytes(*c));
    case 0x002B3D20u: CLEAN(clean::fighter_status_set_pair_118(*c));
    case 0x002B3D30u: CLEAN(clean::fighter_status_clear_pair_118(*c));
    case 0x002B4CF0u: CLEAN(clean::fighter_status_set_58(*c));
    case 0x002B4330u: CLEAN(clean::fighter_status_set_float_268(*c));
    case 0x002B4320u: CLEAN(clean::fighter_status_set_float_272(*c));
    case 0x002B42E0u: CLEAN(clean::fighter_status_set_floats_284(*c));
    case 0x002B4300u: CLEAN(clean::fighter_status_clear_pending_gauge(*c));
    case 0x002B4CC0u: CLEAN(clean::fighter_status_set_attack_ailment(*c));
    // lote 3: metodos vacios (jr ra + nop); que esten en tablas virtuales es lo esperable, sin verificar (confianza media)
    case 0x001D1770u: CLEAN(clean::empty_method(*c));
    case 0x001D1BA0u: CLEAN(clean::empty_method(*c));
    case 0x0028CE60u: CLEAN(clean::empty_method(*c));
    case 0x0028D1D0u: CLEAN(clean::empty_method(*c));
    case 0x0028FB60u: CLEAN(clean::empty_method(*c));
    case 0x002A14B0u: CLEAN(clean::empty_method(*c));
    case 0x002A14C0u: CLEAN(clean::empty_method(*c));
    case 0x002B0F10u: CLEAN(clean::empty_method(*c));
    case 0x002B1950u: CLEAN(clean::empty_method(*c));
    // lote 3: metodos que devuelven una constante
    case 0x002B1740u: CLEAN(clean::return_constant(*c, 1u));
    case 0x002B1A20u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002B1D80u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002B1E30u: CLEAN(clean::return_constant(*c, 0u));
    case 0x002B1E40u: CLEAN(clean::return_constant(*c, 0u));
    // lote 3: lecturas de un campo de a0 (significado sin medir salvo donde se dice)
    case 0x00284910u: CLEAN(clean::get_word(*c, 8u));
    case 0x00338850u: CLEAN(clean::get_u16(*c, 4u));
    case 0x0028CC30u: CLEAN(clean::get_u16(*c, 448u));
    case 0x002ACA60u: CLEAN(clean::get_u16(*c, 76u));
    case 0x002B0C20u: CLEAN(clean::get_word(*c, 88u));  // a0: luchador (lo dice la traduccion)
    // lote 3: escrituras de un campo de a0
    case 0x00284920u: CLEAN(clean::set_word(*c, 12u));
    case 0x00284930u: CLEAN(clean::set_word(*c, 8u));
    case 0x00389760u: CLEAN(clean::set_u16(*c, 0u));
    case 0x0033AD40u: CLEAN(clean::set_u16(*c, 180u));  // control de la maquina: la fila de parametros sale de +180 (F-0149)
    case 0x00338840u: CLEAN(clean::set_float(*c, 32u));
    case 0x003B5330u: CLEAN(clean::set_float(*c, 12u));
    // lote 4
    case 0x00283660u: CLEAN(clean::flags_2_test(*c, 4u));
    case 0x00283670u: CLEAN(clean::flags_2_test(*c, 6u));
    case 0x001D4480u: CLEAN(clean::set_words_344(*c));
    case 0x0028A550u: CLEAN(clean::team_get_fighter_raw(*c));  // team_get_fighter_raw_0028A550
    case 0x0027F910u: CLEAN(clean::value_is_one(*c));
    case 0x001DA700u: CLEAN(clean::word_144_unset_or_nonzero(*c));
    case 0x001DA6D0u: CLEAN(clean::word_144_unset_or_two(*c));
    case 0x001D8690u: CLEAN(clean::index_below_24(*c));
    case 0x002A9FC0u: CLEAN(clean::copy_float_to_4(*c));
    case 0x0028FBD0u: CLEAN(clean::install_table_124(*c));
    case 0x002A3B50u: CLEAN(clean::set_pair_minus10_3(*c));
    case 0x003BC850u: CLEAN(clean::clear_16_bytes(*c));
    case 0x00292FD0u: CLEAN(clean::record_clear_4_to_16(*c));
    case 0x002B0BE0u: CLEAN(clean::index_92_plus_16_times(*c));
    case 0x002B3710u: CLEAN(clean::float_table_by_level(*c, 0x00470000u - 1456u));  // defense_factor_by_cosmo_level_002B3710
    case 0x002B3730u: CLEAN(clean::float_table_by_level(*c, 0x00470000u - 1488u));  // attack_factor_by_cosmo_level_002B3730
    case 0x002B3750u: CLEAN(clean::float_table_by_level(*c, 0x00470000u - 1520u));
    case 0x002A93F0u: CLEAN(clean::two_unit_w_vectors(*c, 0u, 16u));
    case 0x002A94C0u: CLEAN(clean::two_unit_w_vectors(*c, 32u, 64u));
    case 0x002A6950u: CLEAN(clean::fighter_is_alive(*c));
    // lote 5
    case 0x00352EF0u: CLEAN(clean::global_28616_unset(*c));
    case 0x002B0C40u: CLEAN(clean::identity(*c));
    case 0x0033FA00u: CLEAN(clean::identity(*c));
    case 0x001D57B0u: CLEAN(clean::clear_first_word(*c));
    case 0x00389770u: CLEAN(clean::clear_784_and_combat_832(*c));
    case 0x00498D60u: CLEAN(clean::set_global_470008(*c));
    case 0x003382E0u: CLEAN(clean::construct_4caf28(*c));
    case 0x00338560u: CLEAN(clean::construct_4caf18(*c));
    case 0x00338860u: CLEAN(clean::record_init_ffff(*c));
    case 0x00492880u: CLEAN(clean::set_globals_4686d0(*c));
    case 0x003C28D0u: CLEAN(clean::word_table_408680(*c));
    case 0x00333790u: CLEAN(clean::record_from_source(*c));
    case 0x003337B0u: CLEAN(clean::record_init_two_vectors(*c));
    case 0x00352E50u: CLEAN(clean::screen_reset_1800(*c));
    case 0x002B4CD0u: CLEAN(clean::fighter_status_reset_hit_stop(*c));  // fighter_status_reset_hit_stop_002B4CD0
    case 0x002B3D40u: CLEAN(clean::fighter_status_gauge_is_full(*c));  // fighter_status_gauge_is_full_002B3D40
    case 0x002B4520u: CLEAN(clean::cosmo_or_200(*c, estado_luchador::medidor, estado_luchador::cosmo));  // fighter_status_effective_cosmo_002B4520
    case 0x002B4550u: CLEAN(clean::cosmo_or_200(*c, estado_luchador::medidor, estado_luchador::cosmo));  // copia de la anterior
    case 0x002B36D0u: CLEAN(clean::thirty_times_capped_300(*c));
    case 0x002B3770u: CLEAN(clean::float_table_46f9b0_or_one(*c));
    case 0x00296FA0u: CLEAN(clean::fighter_flags_and_action_200(*c));
    case 0x002B4810u: CLEAN(clean::fighter_status_tick_dead_time(*c));  // fighter_status_tick_dead_time_002B4810
    case 0x0033AC00u: CLEAN(clean::ai_lerp(*c));
    // lote 6
    case 0x003B5340u: CLEAN(clean::active_record_add_to_8(*c));
    case 0x003B5370u: CLEAN(clean::record_reset_72(*c));
    case 0x0028A690u: CLEAN(clean::combat_opposite_team(*c));
    case 0x001D7950u: CLEAN(clean::construct_4bfa10(*c));
    case 0x0027B780u: CLEAN(clean::phase_one_and_772_is_4_or_3(*c));
    case 0x00277CC0u: CLEAN(clean::phase_six_advance_420(*c));
    case 0x0027F930u: CLEAN(clean::combat_scene_value_negative(*c));
    case 0x002AAC90u: CLEAN(clean::unlocked_table_512e82(*c, 6u));
    case 0x002AACD0u: CLEAN(clean::unlocked_table_512e82(*c, 4u));
    case 0x002AAD10u: CLEAN(clean::unlocked_table_512e82(*c, 2u));
    case 0x002AAD50u: CLEAN(clean::unlocked_table_512e82(*c, 0u));
    case 0x003B4FB0u: CLEAN(clean::active_record_add_float(*c, 60u, 64u));
    case 0x003B5050u: CLEAN(clean::active_record_add_float(*c, 48u, 52u));
    case 0x003B52A0u: CLEAN(clean::active_record_raise_20(*c));
    case 0x002B4740u: CLEAN(clean::fighter_status_hp_fraction(*c));  // fighter_status_hp_fraction_002B4740
    case 0x002B47C0u: CLEAN(clean::fighter_status_dead_time_below_limit(*c));  // fighter_status_dead_time_below_limit_002B47C0
    case 0x002B3670u: CLEAN(clean::four_x_times_one_plus_ratio_50(*c));
    case 0x002B3810u: CLEAN(clean::table_46fef0_row(*c));
    case 0x00292F80u: CLEAN(clean::record_update_flag_12(*c));
    case 0x002B0A40u: CLEAN(clean::fighter_is_active_in_team(*c));
    case 0x002B3860u: CLEAN(clean::gp_30272_halfword(*c));
    case 0x0033EF60u: CLEAN(clean::ai_choose_parameter_row(*c));
    // lote 7
    case 0x00289BF0u: CLEAN(clean::lerp_clamped(*c));
    case 0x002A9550u: CLEAN(clean::approach_zero(*c));
    case 0x002B37B0u: CLEAN(clean::character_u16_as_float(*c));
    case 0x002B4340u: CLEAN(clean::fighter_status_cosmo_level_reaches_470050(*c));
    case 0x002950D0u: CLEAN(clean::fighter_action_time_reaches_46fa68(*c));
    case 0x002B4220u: CLEAN(clean::fighter_status_gauge_will_fill(*c));  // fighter_status_gauge_will_fill_002B4220
    case 0x003B4FF0u: CLEAN(clean::active_record_count(*c, 56u, 58u));
    case 0x003B52D0u: CLEAN(clean::active_record_count(*c, 16u, 18u));
    case 0x003B5150u: CLEAN(clean::active_record_count_kind(*c));
    case 0x0029C2C0u: CLEAN(clean::fighter_action_time_above_and_action(*c));
    // lote 8
    case 0x0033F6C0u: CLEAN(clean::copy_three_blocks_of_14_words(*c));
    case 0x0033F820u: CLEAN(clean::lerp_14_floats(*c));
    case 0x0027B1C0u: CLEAN(clean::copy_record_70(*c));
    case 0x003B5210u: CLEAN(clean::active_record_raise_float_24(*c));
    case 0x0028E660u: CLEAN(clean::next_entry_value_if_kind_0_or_1(*c));
    case 0x002B4670u: CLEAN(clean::fighter_status_compare_score(*c));
    case 0x0028F1F0u: CLEAN(clean::store_in_slot_for_kind(*c));
    // lote 9 (sesion b2): funciones con un punto de corte (clean::cut_point)
    case 0x0033ACF0u: CLEAN(clean::store_clamped_unit_184(*c));
    case 0x00281DC0u: CLEAN(clean::words_1992_1996_both_zero(*c));
    case 0x003B2DB0u: CLEAN(clean::record_setup_64_to_72(*c));
    case 0x003B50C0u: CLEAN(clean::active_record_set_u16(*c, 42u, 0x003B50C0u));
    case 0x003B50F0u: CLEAN(clean::active_record_set_u16(*c, 40u, 0x003B50F0u));
    case 0x003B51B0u: CLEAN(clean::active_record_set_u16(*c, 30u, 0x003B51B0u));
    case 0x003B51E0u: CLEAN(clean::active_record_set_u16(*c, 28u, 0x003B51E0u));
    case 0x003B5090u: CLEAN(clean::active_record_add_float_44(*c));
    case 0x003B5120u: CLEAN(clean::active_record_increment_38(*c));
    case 0x0028FBF0u: CLEAN(clean::history_push_u16(*c));
    case 0x0028A4C0u: CLEAN(clean::team_find_fighter_slot(*c));
    case 0x003B53E0u: CLEAN(clean::count_leading_floats(*c, false, 0x003B53E8u));
    case 0x003B5480u: CLEAN(clean::count_leading_floats(*c, true, 0x003B5488u));
    case 0x003B5430u: CLEAN(clean::count_leading_u16_below(*c));
    case 0x0027C610u: CLEAN(clean::battle_start_run_intro_phase(*c));
    case 0x002A4B50u: CLEAN(clean::fighter_raise_invulnerable_time(*c));
    case 0x0028BCA0u: CLEAN(clean::clear_half_508_of_202_objects(*c));
    case 0x002B3CE0u: CLEAN(clean::fighter_status_set_effect(*c));  // fighter_status_set_effect_002B3CE0
    case 0x0028FC40u: CLEAN(clean::clear_60_halves_and_count(*c, 0x0028FC44u));
    case 0x003BC7F0u: CLEAN(clean::load_value_by_id_from_table(*c));
    case 0x002B3C70u: CLEAN(clean::step_effect_timers(*c));
    case 0x0028D1E0u: CLEAN(clean::write_14_entry_bytes_0028D1E0(*c));
    case 0x0028CC50u: CLEAN(clean::any_entry_half_is_1_or_2_0028CC50(*c));
    case 0x00292140u: CLEAN(clean::set_flag_32_in_children_00292140(*c));
    case 0x002921C0u: CLEAN(clean::set_flag_16_in_children_002921C0(*c));
    case 0x0028BCE0u: CLEAN(clean::remove_object_from_202_table(*c));
    case 0x0028BE40u: CLEAN(clean::clear_202_words_and_count(*c));
    case 0x0028BEA0u: CLEAN(clean::clear_202_words_and_count_return_self(*c));
    case 0x0028FB70u: CLEAN(clean::clear_60_halves_and_count(*c, 0x0028FB74u));
    case 0x002B4270u: CLEAN(clean::step_timer_288(*c));
    // lote pc2-1 (stage): metodos de dos instrucciones; a0 sin tipo conocido
    case 0x00164710u: CLEAN(clean::get_u8(*c, 378u));
    case 0x0016AFD0u: CLEAN(clean::get_u8(*c, 190u));
    case 0x00165AD0u: CLEAN(clean::clear_word(*c, 0u));
    case 0x003488C0u: CLEAN(clean::clear_word(*c, 0u));
    case 0x003488D0u: CLEAN(clean::set_word(*c, 0u));
    case 0x0034A2B0u: CLEAN(clean::set_word(*c, 0u));
    case 0x0034B0A0u: CLEAN(clean::set_word(*c, 0u));
    case 0x00169270u: CLEAN(clean::return_constant(*c, 1u));
    case 0x00348880u: CLEAN(clean::return_constant(*c, 1u));
    case 0x001AFFC0u: CLEAN(clean::empty_method(*c));
    case 0x001B0390u: CLEAN(clean::empty_method(*c));
    case 0x001B03F0u: CLEAN(clean::empty_method(*c));
    case 0x001B7A30u: CLEAN(clean::empty_method(*c));
    case 0x001B7E30u: CLEAN(clean::empty_method(*c));
    case 0x00348890u: CLEAN(clean::empty_method(*c));
    case 0x003488A0u: CLEAN(clean::empty_method(*c));
    case 0x003488B0u: CLEAN(clean::empty_method(*c));
    case 0x003BA3B0u: CLEAN(clean::empty_method(*c));
    // lote pc2-2 (stage)
    case 0x003BA400u: CLEAN(clean::empty_method(*c));
    case 0x003BA8F0u: CLEAN(clean::empty_method(*c));
    case 0x003BABE0u: CLEAN(clean::empty_method(*c));
    case 0x003BAC20u: CLEAN(clean::empty_method(*c));
    case 0x003BA8E0u: CLEAN(clean::return_constant(*c, 1u));
    case 0x003BABD0u: CLEAN(clean::return_constant(*c, 1u));
    case 0x003BAC30u: CLEAN(clean::clear_word(*c, 0u));
    case 0x003BAC40u: CLEAN(clean::set_word(*c, 0u));
    case 0x00330D60u: CLEAN(clean::u16_402_nonzero(*c));
    case 0x001F22D0u: CLEAN(clean::clear_two_words(*c));
    case 0x001677B0u: CLEAN(clean::pair_zero_ffff(*c));
    case 0x00167100u: CLEAN(clean::construct_with_table(*c, 0x004C0000u - 21216u, 4u));
    case 0x001B8B50u: CLEAN(clean::construct_with_table(*c, 0x004C0000u - 2952u, 68u));
    case 0x00334FD0u: CLEAN(clean::set_four_bytes(*c));
    // lote pc2-3 (modulo stage; ver game/stage/stage_clean.cpp)
    case 0x001F32B0u: CLEAN(clean::clear_three_words_flag(*c));
    case 0x00340E20u: CLEAN(clean::clear_with_one_at_12(*c));
    case 0x00161610u: CLEAN(clean::clear_record_24(*c));
    case 0x001B79C0u: CLEAN(clean::pointed_flag2(*c, false));
    case 0x001B7E40u: CLEAN(clean::pointed_flag2(*c, true));
    case 0x001D8B80u: CLEAN(clean::clear_record_25(*c));
    case 0x0021FD00u: CLEAN(clean::set_entry_field(*c, 56u, true));
    case 0x0021FD20u: CLEAN(clean::set_entry_field(*c, 80u, false));
    case 0x001B9E50u: CLEAN(clean::push_word_418(*c));
    case 0x002AEE60u: CLEAN(clean::element_208_at_480(*c));
    case 0x001670D0u: CLEAN(clean::construct_with_word(*c));
    // lotes pc2-4 y pc2-5 (modulo stage)
    case 0x001DE760u: CLEAN(clean::active_and_not_1000(*c));
    case 0x00330980u: CLEAN(clean::set_slot_412_if_changed(*c));
    // lote pc2-6 (modulo stage)
    case 0x00161790u: CLEAN(clean::state_48_not_0_or_4(*c));
    case 0x001B8BA0u: CLEAN(clean::flags_in_three_records(*c, true));
    case 0x001B8BD0u: CLEAN(clean::flags_in_three_records(*c, false));
    case 0x00340E40u: CLEAN(clean::init_from_table_479940(*c));
    case 0x001B4E20u: CLEAN(clean::construct_4bf410(*c));
    case 0x001B7980u: CLEAN(clean::pointed_flag4_by_a1(*c));
    case 0x0049B160u: CLEAN(clean::store_vec4_constants(*c, 0x00480000u - 25808u));
    case 0x004A28A0u: CLEAN(clean::store_vec4_constants(*c, 0x00480000u + 2416u));
    case 0x001B5680u: CLEAN(clean::clear_block_130(*c));
    case 0x001B72A0u: CLEAN(clean::clear_record_32(*c));
    // lote pc2-7 (modulo stage)
    case 0x001B4D00u: CLEAN(clean::construct_4bf4d0(*c));
    case 0x001B4C20u: CLEAN(clean::construct_derived_4bf4d0(*c, 0x004C0000u - 3024u, 1u));
    case 0x0015EC00u: CLEAN(clean::to_gray_bt601(*c));
    case 0x001677D0u: CLEAN(clean::init_with_four_colors(*c));
    case 0x0049B110u: CLEAN(clean::store_static_479ae0(*c));
    // lote pc2-8 (modulo stage)
    case 0x001B4820u: CLEAN(clean::construct_derived_4bf4d0(*c, 0x004C0000u - 2896u, 2u));
    case 0x0049B0B0u: CLEAN(clean::store_static_1200_680(*c, 0x00480000u - 26032u, 0x00480000u));
    case 0x004A2A30u: CLEAN(clean::store_static_1200_680(*c, 0x00490000u - 23920u, 0x00490000u));
    case 0x0049AF60u: CLEAN(clean::store_static_479230(*c));
    case 0x0049B1A0u: CLEAN(clean::store_static_479be0(*c));
    // lote pc2-9 (modulo stage)
    case 0x0015EB90u: CLEAN(clean::invert_color_unless_black(*c));
    // lote pc2-10 (modulo stage)
    case 0x001F3360u: CLEAN(clean::lookup_code_at_12(*c));
    case 0x0015ED20u: CLEAN(clean::unpack_color_to_floats(*c));
    case 0x0049B010u: CLEAN(clean::store_static_4799b0(*c));
    case 0x00165490u: CLEAN(clean::point_to_grid_cell(*c));
    // lote pc2-10, con puntos de corte
    case 0x00161750u: CLEAN(clean::find_in_table_45c1a0(*c));
    case 0x001694A0u: CLEAN(clean::set_276_and_payload(*c));
    case 0x0021FD70u: CLEAN(clean::set_entry_60_96(*c));
    case 0x001B8AF0u: CLEAN(clean::clear_block_4_to_64(*c));
    case 0x001B8170u: CLEAN(clean::find_nth_with_886(*c));
    case 0x00167870u: CLEAN(clean::init_identity_and_bytes(*c, 0x001678C0u));
    case 0x00167900u: CLEAN(clean::init_identity_and_bytes(*c, 0x00167950u));
    case 0x001B917Cu: CLEAN(clean::copy_byte_to_records(*c));
    // lote pc2-11 (modulo ui_menu)
    case 0x002569B0u: CLEAN(clean::get_u16(*c, ventana_lista::visibles));
    case 0x002569C0u: CLEAN(clean::get_u16(*c, ventana_lista::primera_visible));
    case 0x0025C740u: CLEAN(clean::identity(*c));
    case 0x00359480u: CLEAN(clean::identity(*c));
    case 0x0025C770u: CLEAN(clean::empty_method(*c));
    case 0x0025E2F0u: CLEAN(clean::empty_method(*c));
    case 0x003591A0u: CLEAN(clean::empty_method(*c));
    case 0x002B5760u: CLEAN(clean::return_constant(*c, 2u));
    case 0x00395C20u: CLEAN(clean::return_constant(*c, 1u));
    case 0x0025C750u: CLEAN(clean::field_address(*c, 16u));
    case 0x0025C760u: CLEAN(clean::field_address(*c, 24u));
    case 0x00260FC0u: CLEAN(clean::get_word(*c, 24u));
    case 0x0025D9E0u: CLEAN(clean::set_word(*c, 8u));
    case 0x003AD1B0u: CLEAN(clean::set_u16(*c, 2u));
    case 0x0025F860u: CLEAN(clean::clear_first_byte(*c));
    case 0x002B5730u: CLEAN(clean::set_global_u16_28964(*c));
    case 0x0025B3D0u: CLEAN(clean::get_float(*c, 32u));
    case 0x0025D840u: CLEAN(clean::get_float(*c, 16u));
    case 0x0025E990u: CLEAN(clean::get_float(*c, 1984u));
    case 0x0025E9A0u: CLEAN(clean::get_float(*c, 2064u));
    case 0x0025EFA0u: CLEAN(clean::get_float(*c, 1904u));
    case 0x0025EFB0u: CLEAN(clean::get_float(*c, 1824u));
    case 0x00261150u: CLEAN(clean::get_float(*c, 24u));
    case 0x00261210u: CLEAN(clean::get_float(*c, 544u));
    case 0x00261290u: CLEAN(clean::get_float(*c, 16u));
    case 0x002613C0u: CLEAN(clean::get_float(*c, 16u));
    case 0x002615B0u: CLEAN(clean::get_float(*c, 464u));
    case 0x00261D70u: CLEAN(clean::get_float(*c, 2164u));
    case 0x00261D80u: CLEAN(clean::get_float(*c, 2160u));
    // lote pc2-12 (modulo ui_menu)
    case 0x003AD1C0u: CLEAN(clean::get_word(*c, 16u));
    case 0x003AD1D0u: CLEAN(clean::get_u16(*c, 0u));
    case 0x003AEA80u: CLEAN(clean::field_address(*c, 48u));
    case 0x003AF4D0u: CLEAN(clean::empty_method(*c));
    case 0x003AF870u: CLEAN(clean::empty_method(*c));
    case 0x003BDD50u: CLEAN(clean::empty_method(*c));
    case 0x003B18A0u: CLEAN(clean::set_word(*c, 0u));
    case 0x003B2620u: CLEAN(clean::get_u8(*c, 100u));
    case 0x00221920u: CLEAN(clean::store_first_word_return_self(*c, c->r[a1].w[0]));
    case 0x003BEB10u: CLEAN(clean::store_first_word_return_self(*c, 0u));
    case 0x002600A0u: CLEAN(clean::clear_first_byte_return_self(*c));
    case 0x00258220u: CLEAN(clean::set_float_and_return(*c, 52u));
    case 0x00258230u: CLEAN(clean::set_float_and_return(*c, 48u));
    case 0x002582B0u: CLEAN(clean::set_float_pair_16(*c));
    case 0x002612E0u: CLEAN(clean::set_float_16_clear_20(*c));
    case 0x00261410u: CLEAN(clean::set_float_16_clear_20(*c));
    case 0x002614A0u: CLEAN(clean::return_zero_float(*c));
    case 0x002614B0u: CLEAN(clean::return_zero_float(*c));
    case 0x002614C0u: CLEAN(clean::return_zero_float(*c));
    case 0x002614D0u: CLEAN(clean::return_zero_float(*c));
    case 0x00261DA0u: CLEAN(clean::return_zero_float(*c));
    case 0x00261DE0u: CLEAN(clean::return_zero_float(*c));
    case 0x0025D620u: CLEAN(clean::static_address(*c, 0x0046EDC0u));
    case 0x00359190u: CLEAN(clean::static_address(*c, 0x00527B90u));
    case 0x003AEA00u: CLEAN(clean::static_address(*c, 0x00480250u));
    case 0x002B5770u: CLEAN(clean::static_word(*c, 0x003E0238u));
    case 0x002B5780u: CLEAN(clean::static_word(*c, 0x003E0228u));
    case 0x0037CBA0u: CLEAN(clean::clear_words_64_68(*c));
    case 0x003BD450u: CLEAN(clean::set_global_object_float_72(*c));
    case 0x003BEB20u: CLEAN(clean::word_64_nonzero(*c));
    case 0x0025FA00u: CLEAN(clean::flag_byte_4_test(*c, 4u));
    case 0x00261120u: CLEAN(clean::flag_byte_4_test(*c, 8u));
    case 0x00261CE0u: CLEAN(clean::flag_byte_4_bit2(*c, false));
    case 0x00261CF0u: CLEAN(clean::flag_byte_4_bit2(*c, true));
    case 0x003AE680u: CLEAN(clean::store_two_through_first_word(*c));
    case 0x003AEEE0u: CLEAN(clean::clear_72_set_byte_4(*c));
    case 0x003B0760u: CLEAN(clean::set_bytes_100_and_4(*c));
    case 0x003BD460u: CLEAN(clean::global_object_u16_nonzero(*c));
    case 0x003BD470u: CLEAN(clean::set_global_object_word_68_two(*c));
    case 0x002238E0u: CLEAN(clean::clear_header_and_words_48_52(*c));
    case 0x002553B0u: CLEAN(clean::copy_pair_132_to_out(*c));
    case 0x0025D420u: CLEAN(clean::pointer_table_16_word_0(*c));
    case 0x0025D440u: CLEAN(clean::pointer_table_16_word_4(*c));
    case 0x0025D460u: CLEAN(clean::pointer_table_16_address_8(*c));
    case 0x0025E010u: CLEAN(clean::clear_32_34_and_first_target(*c));
    case 0x0025E3F0u: CLEAN(clean::set_child_2140_flag_if_zero(*c));
    case 0x002B5740u: CLEAN(clean::set_global_u16_pair(*c));
    case 0x003AD1E0u: CLEAN(clean::u16_0_not_above_u16_4(*c));
    case 0x003AD4E0u: CLEAN(clean::clear_words_8_to_16_return_self(*c));
    case 0x003AE660u: CLEAN(clean::first_target_word_48_is_four(*c));
    case 0x00255CA0u: CLEAN(clean::copy_pair_to_child_152(*c));
    case 0x003BD430u: CLEAN(clean::set_global_object_80_and_flag_65(*c));
    case 0x00359360u: CLEAN(clean::record_36_word_60_nonzero(*c));
    case 0x003ADB80u: CLEAN(clean::table_entry_nonzero(*c));
    case 0x003ADFF0u: CLEAN(clean::init_with_4d0880(*c));
    case 0x003B2370u: CLEAN(clean::init_zero_xyz_one_w(*c));
    case 0x00221900u: CLEAN(clean::u16_table_offset_address(*c));
    case 0x00258D20u: CLEAN(clean::set_120_and_optional_124_128(*c));
    case 0x00359380u: CLEAN(clean::record_36_word(*c));
    case 0x003B1790u: CLEAN(clean::float_32_not_below_44(*c));
    case 0x00258240u: CLEAN(clean::set_target_keep_position(*c));
    case 0x00260180u: CLEAN(clean::set_position_and_target(*c));
    case 0x003B1A20u: CLEAN(clean::init_header_zero_xyz_one_w(*c));
    case 0x00223550u: CLEAN(clean::init_two_zero_one_vectors(*c));
    case 0x00261010u: CLEAN(clean::selected_record_to_float_12(*c));
    case 0x00260720u: CLEAN(clean::flag_byte_4_set(*c, 4u));
    case 0x00260F80u: CLEAN(clean::flag_byte_4_set(*c, 8u));
    case 0x002B7280u: CLEAN(clean::copy_84_to_76_if_flag_92(*c));
    case 0x00260FD0u: CLEAN(clean::select_record_by_code(*c));
    case 0x00395200u: CLEAN(clean::decrement_byte_clamped(*c));
    case 0x00395240u: CLEAN(clean::increment_byte_clamped(*c));
    case 0x0025A140u: CLEAN(clean::word_by_mode_106(*c));
    case 0x0025A180u: CLEAN(clean::word_by_mode_106(*c));
    case 0x003BD5D0u: CLEAN(clean::append_to_list_68(*c));
    case 0x003BDB10u: CLEAN(clean::finish_state_64_only(*c));
    case 0x003BDB50u: CLEAN(clean::finish_state_64_and_store(*c));
    case 0x00258270u: CLEAN(clean::set_target_x_and_value_52(*c));
    case 0x002612A0u: CLEAN(clean::set_target_x_and_value_52(*c));
    case 0x002613D0u: CLEAN(clean::set_target_x_and_value_52(*c));
    case 0x00261B20u: CLEAN(clean::fill_three_records_u16(*c));
    case 0x001DB240u: CLEAN(clean::clear_324_return_self(*c));
    case 0x002581D0u: CLEAN(clean::set_bitmap_bit(*c));
    case 0x003C2880u: CLEAN(clean::static_table_408140_entry(*c));
    case 0x00100260u: CLEAN(clean::clear_global_byte(*c, 29168u));
    case 0x001363C0u: CLEAN(clean::global_word(*c, 29148u));
    case 0x00137920u: CLEAN(clean::global_word(*c, 29144u));
    case 0x0031B060u: CLEAN(clean::global_word(*c, 28684u));
    case 0x00137930u: CLEAN(clean::clear_global_word(*c, 29144u));
    case 0x00136670u: CLEAN(clean::empty_method(*c));
    case 0x00136680u: CLEAN(clean::empty_method(*c));
    case 0x00137A30u: CLEAN(clean::empty_method(*c));
    case 0x0013A890u: CLEAN(clean::empty_method(*c));
    case 0x0016AF10u: CLEAN(clean::empty_method(*c));
    case 0x002761B0u: CLEAN(clean::empty_method(*c));
    case 0x0031C428u: CLEAN(clean::empty_method(*c));
    case 0x0031C40Cu: CLEAN(clean::empty_after_jump(*c));
    case 0x00136920u: CLEAN(clean::get_word(*c, 8u));
    case 0x00136930u: CLEAN(clean::get_word(*c, 4u));
    case 0x00136CC0u: CLEAN(clean::get_word(*c, 0u));
    case 0x00136CD0u: CLEAN(clean::get_word(*c, 16u));
    case 0x00136CE0u: CLEAN(clean::get_word(*c, 20u));
    case 0x003240A0u: CLEAN(clean::get_word(*c, 0u));
    case 0x00136CB0u: CLEAN(clean::clear_byte_at_second_argument(*c));
    case 0x00137F20u: CLEAN(clean::get_float(*c, 0u));
    case 0x00139420u: CLEAN(clean::set_u8(*c, 8u));
    case 0x00139430u: CLEAN(clean::get_u8(*c, 8u));
    case 0x0015F010u: CLEAN(clean::set_float(*c, 12u));
    case 0x0015F020u: CLEAN(clean::set_float(*c, 8u));
    case 0x0015F030u: CLEAN(clean::set_float(*c, 4u));
    case 0x0015F040u: CLEAN(clean::set_float(*c, 0u));
    case 0x00314EE0u: CLEAN(clean::return_constant(*c, 1u));
    case 0x001378F0u: CLEAN(clean::clear_word_return_self(*c, 12u));
    case 0x0031AA50u: CLEAN(clean::child_68_word(*c, 48u));
    case 0x0031AA60u: CLEAN(clean::child_68_word(*c, 44u));
    case 0x0031AAB0u: CLEAN(clean::queue_28_push(*c));
    case 0x0031AA80u: CLEAN(clean::queue_40_push(*c));
    case 0x0031AA90u: CLEAN(clean::queue_36_push_and_clear_channels(*c));
    case 0x0031AAA0u: CLEAN(clean::queue_32_push_and_mark_channels(*c));
    case 0x0031AAC0u: CLEAN(clean::child_68_word(*c, 4u));
    case 0x0031C0E0u: CLEAN(clean::static_address(*c, 0x00479090u));
    case 0x0031C1A0u: CLEAN(clean::static_address(*c, 0x00479098u));
    case 0x0049AC60u: CLEAN(clean::clear_global_word_and_byte_28664(*c));
    case 0x00135C80u: CLEAN(clean::game_task(*c, tareas_base::cargador));
    case 0x00135C90u: CLEAN(clean::game_task(*c, tareas_base::mandos));
    case 0x00136890u: CLEAN(clean::clear_three_words(*c));
    case 0x00136CA0u: CLEAN(clean::copy_word_return_self(*c));
    case 0x00137130u: CLEAN(clean::clear_byte_0_word_4_return_self(*c));
    case 0x0031AC58u: CLEAN(clean::restore_s0_s1_pop_48(*c));
    case 0x00352670u: CLEAN(clean::float_constant(*c, 0x44000000u));
    case 0x00352680u: CLEAN(clean::float_constant(*c, 0x44000000u));
    case 0x00352690u: CLEAN(clean::float_constant(*c, 0x43E00000u));
    case 0x003526A0u: CLEAN(clean::float_constant(*c, 0x44000000u));
    case 0x003526B0u: CLEAN(clean::float_constant(*c, 0x43E00000u));
    case 0x003526F0u: CLEAN(clean::float_constant(*c, 0x44000000u));
    case 0x003527C0u: CLEAN(clean::global_word_28620_not_two(*c));
    case 0x0013A8A0u: CLEAN(clean::reset_sequencer(*c));
    case 0x00352700u: CLEAN(clean::float_constant(*c, 0x3F333333u, 5));
    case 0x0031BA70u: CLEAN(clean::same_word_4(*c));
    case 0x003241D0u: CLEAN(clean::set_vtable_return_self(*c, 0x004CC6D0u));
    case 0x00101BB0u: CLEAN(clean::round_up_to_multiple(*c));
    case 0x00139280u: CLEAN(clean::set_global_bit_29140(*c, true));
    case 0x00139260u: CLEAN(clean::set_global_bit_29140(*c, false));
    case 0x0013B800u: CLEAN(clean::store_vec4_return_self(*c));
    case 0x00137900u: CLEAN(clean::register_global_29144(*c));
    case 0x0013B240u: CLEAN(clean::pad_port_state(*c));
    case 0x0013B260u: CLEAN(clean::pad_port_state(*c));
    case 0x0013B280u: CLEAN(clean::pad_port_byte_3(*c));
    case 0x003526C0u: CLEAN(clean::video_mode_float(*c, 0x44000000u, 0x43E00000u));
    case 0x00352790u: CLEAN(clean::video_mode_float(*c, 0x42480000u, 0x42700000u));
    case 0x001027D0u: CLEAN(clean::push_list_4ee4c8(*c));
    case 0x001388A0u: CLEAN(clean::table_8_entry_byte_1(*c));
    case 0x00139F80u: CLEAN(clean::shift_u16_1272(*c));
    case 0x00498D30u: CLEAN(clean::store_4654c8_minus_100(*c));
    case 0x00138AB0u: CLEAN(clean::set_table_8_entry(*c));
    case 0x00138D10u: CLEAN(clean::construct_4b9788(*c));
    case 0x0031B190u: CLEAN(clean::construct_4cc128(*c));
    case 0x0031BAE0u: CLEAN(clean::construct_4cc160_numbered(*c));
    case 0x0013B9E0u: CLEAN(clean::or_bits_u16_and_current_entry(*c, 8u, 16u));
    case 0x0013BA10u: CLEAN(clean::or_bits_u16_and_current_entry(*c, 6u, 14u));
    case 0x0031B510u: CLEAN(clean::queue_28_push_body(*c));
    case 0x0031AA10u: CLEAN(clean::reset_bytes_255_and_0(*c));
    case 0x0013B740u: CLEAN(clean::clamp_float_pointed(*c));
    case 0x0013CFD0u: CLEAN(clean::construct_4b9668(*c));
    case 0x00140910u: CLEAN(clean::get_word(*c, 512u));
    case 0x00141440u: CLEAN(clean::get_float(*c, 0u));
    case 0x00142370u: CLEAN(clean::get_float(*c, 632u));
    case 0x001428C0u: CLEAN(clean::get_float(*c, 0u));
    case 0x00142960u: CLEAN(clean::get_float(*c, 4u));
    case 0x001429A0u: CLEAN(clean::get_float(*c, 16u));
    case 0x001429E0u: CLEAN(clean::get_float(*c, 4u));
    case 0x00142A00u: CLEAN(clean::get_u8(*c, 12u));
    case 0x00142A10u: CLEAN(clean::get_word(*c, 20u));
    case 0x0015B7C0u: CLEAN(clean::clear_u8(*c, 32u));
    case 0x0015CE50u: CLEAN(clean::set_u8(*c, 0u));
    case 0x001698C0u: CLEAN(clean::set_u16(*c, 42u));
    case 0x00169A60u: CLEAN(clean::get_float(*c, 4u));
    case 0x00169B00u: CLEAN(clean::get_float(*c, 8u));
    case 0x00169B40u: CLEAN(clean::get_float(*c, 20u));
    case 0x0016B3D0u: CLEAN(clean::empty_method(*c));
    case 0x0016B3E0u: CLEAN(clean::empty_method(*c));
    case 0x0016B3F0u: CLEAN(clean::empty_method(*c));
    case 0x0016B400u: CLEAN(clean::empty_method(*c));
    case 0x0016BA50u: CLEAN(clean::empty_method(*c));
    case 0x00189F10u: CLEAN(clean::clear_u16(*c, 940u));
    case 0x001BB780u: CLEAN(clean::set_float(*c, 860u));
    case 0x001BB790u: CLEAN(clean::set_float(*c, 856u));
    case 0x001BB7A0u: CLEAN(clean::empty_method(*c));
    case 0x001C01A0u: CLEAN(clean::clear_u8(*c, 380u));
    case 0x001C1B20u: CLEAN(clean::return_constant(*c, 0u));
    case 0x001D9460u: CLEAN(clean::get_float(*c, 112u));
    case 0x001D9890u: CLEAN(clean::get_word(*c, 12u));
    case 0x001D9900u: CLEAN(clean::get_float(*c, 12u));
    case 0x001D9970u: CLEAN(clean::get_word(*c, 12u));
    case 0x00331A40u: CLEAN(clean::set_u8(*c, 936u));
    case 0x001408F0u: CLEAN(clean::set_u16_constant(*c, ventana_texto::estado, 5500u));
    case 0x00140900u: CLEAN(clean::set_u16_constant(*c, ventana_texto::estado, 6000u));
    case 0x00142A40u: CLEAN(clean::copy_s16_to_810(*c));
    case 0x00189F20u: CLEAN(clean::set_u16_constant(*c, 940u, 40u));
    case 0x00189F30u: CLEAN(clean::set_u16_constant(*c, 940u, 20u));
    case 0x00140920u: CLEAN(clean::set_512_and_target_508(*c));
    case 0x00142620u: CLEAN(clean::copy_byte_return_self(*c));
    case 0x001429B0u: CLEAN(clean::float_difference(*c, 8u, 0u));
    case 0x001429C0u: CLEAN(clean::float_difference(*c, 12u, 4u));
    case 0x00169B80u: CLEAN(clean::float_difference(*c, 12u, 4u));
    case 0x00169BC0u: CLEAN(clean::float_difference(*c, 16u, 8u));
    case 0x00169BD0u: CLEAN(clean::byte_40_bit_0(*c));
    case 0x0016A050u: CLEAN(clean::set_word_constant(*c, 120u, 0x0016A0B0u));
    case 0x0016A060u: CLEAN(clean::set_word_constant(*c, 116u, 0x0016A0A0u));
    case 0x0016A070u: CLEAN(clean::set_word_constant(*c, 112u, 0x0016A0C0u));
    case 0x0016A080u: CLEAN(clean::set_word_constant(*c, 108u, 0x0016A130u));
    case 0x0016A090u: CLEAN(clean::set_word_constant(*c, 104u, 0x0016A190u));
    case 0x001BED30u: CLEAN(clean::clear_u16_12_word_16_return_self(*c));
    case 0x001C01B0u: CLEAN(clean::set_382_and_flag_380(*c));
    case 0x001C1390u: CLEAN(clean::clear_words_0_12_return_self(*c));
    case 0x001C5E00u: CLEAN(clean::copy_word_return_self(*c));
    case 0x001897C0u: CLEAN(clean::set_808_of_pair_184(*c));
    case 0x001C01C0u: CLEAN(clean::set_384_one_388_two(*c));
    case 0x001442C0u: CLEAN(clean::clear_416_add_436_to_420(*c));
    case 0x0018A7A0u: CLEAN(clean::set_940_ten_and_flag_968(*c));
    case 0x001C5E40u: CLEAN(clean::init_from_globals_32228(*c));
    case 0x001BFD90u: CLEAN(clean::start_span_348(*c));
    case 0x00142630u: CLEAN(clean::copy_vec4_return_self(*c));
    case 0x00144420u: CLEAN(clean::add_432_unless_flag_408(*c));
    case 0x001C0390u: CLEAN(clean::set_34_if_within_36(*c));
    case 0x001C5E10u: CLEAN(clean::fill_bytes_4_to_11_128(*c));
    case 0x00142400u: CLEAN(clean::text_window_set_line(*c));
    case 0x00144220u: CLEAN(clean::sum_420_440_436_exceeds_168(*c));
    case 0x001C10F0u: CLEAN(clean::table_29060_entry_word_8(*c));
    case 0x001427F0u: CLEAN(clean::init_36_to_60(*c));
    case 0x0015BCC0u: CLEAN(clean::construct_4baa38(*c));
    case 0x001D9040u: CLEAN(clean::parameter_as_int(*c));
    case 0x00142DF0u: CLEAN(clean::set_child_12_flag_8(*c));
    case 0x0016A000u: CLEAN(clean::move_point_24(*c));
    case 0x00376F70u: CLEAN(clean::get_float(*c, 92));
    case 0x00376F80u: CLEAN(clean::get_u16(*c, 14));
    case 0x00376F90u: CLEAN(clean::address_of(*c, 17744));
    case 0x00376FA0u: CLEAN(clean::set_u16(*c, 78));
    case 0x00376FD0u: CLEAN(clean::set_u16(*c, 76));
    case 0x0037B850u: CLEAN(clean::get_word(*c, 68));
    case 0x0038CB60u: CLEAN(clean::clear_u8(*c, 76));
    case 0x0038FE10u: CLEAN(clean::set_u16(*c, 84));
    case 0x0039F080u: CLEAN(clean::set_u8(*c, 80));
    case 0x00377000u: CLEAN(clean::copy_u16_16818(*c));
    case 0x00379AF0u: CLEAN(clean::child_word(*c, 60, 80));
    case 0x00379B00u: CLEAN(clean::child_word(*c, 60, 124));
    case 0x00379B10u: CLEAN(clean::child_word(*c, 60, 60));
    case 0x00379B40u: CLEAN(clean::child_word(*c, 60, 144));
    case 0x0038FDC0u: CLEAN(clean::set_u16_constant(*c, 0, 10));
    case 0x003B9EC0u: CLEAN(clean::pointed_byte(*c, 108));
    case 0x003B9FC0u: CLEAN(clean::clear_word_return_self(*c, 0));
    case 0x00379250u: CLEAN(clean::clear_three_bytes(*c));
    case 0x0037AE50u: CLEAN(clean::clear_three_bytes(*c));
    case 0x0037BE00u: CLEAN(clean::u16_not_100(*c));
    case 0x00194820u: CLEAN(clean::get_float(*c, 24));
    case 0x00194830u: CLEAN(clean::get_float(*c, 20));
    case 0x00194860u: CLEAN(clean::get_float(*c, 16));
    case 0x00194870u: CLEAN(clean::get_float(*c, 8));
    case 0x00194880u: CLEAN(clean::get_float(*c, 4));
    case 0x00194890u: CLEAN(clean::get_float(*c, 0));
    case 0x0019CEF0u: CLEAN(clean::clear_word(*c, 84));
    case 0x00274180u: CLEAN(clean::return_constant(*c, 8293));
    case 0x00274190u: CLEAN(clean::return_constant(*c, 11));
    case 0x002741A0u: CLEAN(clean::return_constant(*c, 0));
    case 0x002741B0u: CLEAN(clean::return_constant(*c, 1));
    case 0x002741C0u: CLEAN(clean::return_constant(*c, 2));
    case 0x002741D0u: CLEAN(clean::return_constant(*c, 3));
    case 0x001947F0u: CLEAN(clean::set_float_and_return(*c, 40));
    case 0x00194800u: CLEAN(clean::set_float_and_return(*c, 36));
    case 0x00194810u: CLEAN(clean::set_float_and_return(*c, 32));
    case 0x002685E0u: CLEAN(clean::clear_32_set_byte_34(*c));
    case 0x002741E0u: CLEAN(clean::return_float_zero(*c));
    case 0x00362350u: CLEAN(clean::set_u16_constant(*c, 0, 1000));
    case 0x001946A0u: CLEAN(clean::table_1396_byte(*c));
    case 0x002BA788u: CLEAN(clean::clear_u8(*c, 1));
    case 0x002BAAB0u: CLEAN(clean::set_word(*c, 32));
    case 0x001CFCF0u: CLEAN(clean::clear_36_and_byte_42(*c));
    case 0x0021F340u: CLEAN(clean::static_address(*c, 0x0046EB90u));
    case 0x002BC478u: CLEAN(clean::set_static_word(*c, 0x003E0000u, 3452));
    case 0x002BC488u: CLEAN(clean::get_static_word(*c, 0x003E0000u, 3452));
    case 0x001CEDE0u: CLEAN(clean::construct_4bf948(*c));
    case 0x0021F8D0u: CLEAN(clean::reset_pair_minus_one(*c));
    case 0x002BC1F0u: CLEAN(clean::count_global_3e0d5c(*c));
    case 0x002BC540u: CLEAN(clean::advance_136_and_140(*c));
    case 0x001CEDB0u: CLEAN(clean::construct_4bf958(*c));
    case 0x00155090u: CLEAN(clean::get_float(*c, 268));
    case 0x00158820u: CLEAN(clean::empty_method(*c));
    case 0x00274B10u: CLEAN(clean::set_word(*c, 0));
    case 0x00274B70u: CLEAN(clean::clear_word_return_self(*c, 0));
    case 0x00274DD0u: CLEAN(clean::clear_word_return_self(*c, 0));
    case 0x00154760u: CLEAN(clean::file_name_by_id(*c));
    case 0x00154D40u: CLEAN(clean::file_request_construct(*c));
    case 0x001557F0u: CLEAN(clean::child_968_word_888(*c));
    case 0x002AFD00u: CLEAN(clean::id_in_1000_2121(*c));
    case 0x0034C0C0u: CLEAN(clean::clear_header_0034c0c0(*c));
    case 0x00145530u: CLEAN(clean::address_of(*c, 48));
    case 0x00147E50u: CLEAN(clean::set_word(*c, 8));
    case 0x003C3880u: CLEAN(clean::address_of(*c, 8));
    case 0x003C3890u: CLEAN(clean::address_of(*c, 4));
    case 0x003C38A0u: CLEAN(clean::identity(*c));
    case 0x00322DF0u: CLEAN(clean::set_vtable_return_self(*c, 0x004CC6A0u));
    case 0x003C3860u: CLEAN(clean::store_vec4_return_self(*c));
    case 0x001474F0u: CLEAN(clean::set_unit_w(*c));
    case 0x003227F0u: CLEAN(clean::set_diagonal_from_vec3(*c));
    case 0x00323FA0u: CLEAN(clean::construct_4cc6b0(*c));
    case 0x00322CB0u: CLEAN(clean::set_matrix_column(*c));
    case 0x00322D30u: CLEAN(clean::set_matrix_16(*c));
    case 0x0015ECB0u: CLEAN(clean::lerp_vec4(*c));
    case 0x00289940u: CLEAN(clean::empty_method(*c));
    case 0x00288D20u: CLEAN(clean::fight_camera_stop_shake(*c));
    case 0x00288D30u: CLEAN(clean::fight_camera_shake(*c));
    case 0x00287B40u: CLEAN(clean::float_constant(*c, 0x42200000u));
    case 0x00285F60u: CLEAN(clean::point_add_or_sub(*c, false));
    case 0x00285FA0u: CLEAN(clean::point_add_or_sub(*c, true));
    case 0x001C5F40u: CLEAN(clean::get_word(*c, 36));
    case 0x001C7690u: CLEAN(clean::word_nonzero(*c, 88));
    case 0x001C7880u: CLEAN(clean::clear_three_words_return_self(*c));
    case 0x00376FB0u: CLEAN(clean::u16_pointed_equal(*c, true));
    case 0x00376FE0u: CLEAN(clean::u16_pointed_equal(*c, false));
    case 0x00379780u: CLEAN(clean::clear_three_bytes_return_self(*c));
    case 0x003797A0u: CLEAN(clean::clear_three_bytes_return_self(*c));
    case 0x0037BE10u: CLEAN(clean::set_340_336_and_200(*c));
    case 0x003783B0u: CLEAN(clean::u16_table_by_field_2(*c));
    case 0x003798B0u: CLEAN(clean::u16_table_47a82e(*c));
    case 0x0039D6E0u: CLEAN(clean::screen_reset_step(*c, false));
    case 0x00379540u: CLEAN(clean::copy_three_bytes_return_self(*c));
    case 0x00379560u: CLEAN(clean::copy_three_bytes_return_self(*c));
    case 0x00379760u: CLEAN(clean::clear_bytes_14_to_19_return_self(*c));
    case 0x00379B20u: CLEAN(clean::child_60_entry_272(*c));
    case 0x00376F40u: CLEAN(clean::set_float_92_at_most_200(*c));
    case 0x00334350u: CLEAN(clean::reset_99_255_record(*c));
    case 0x00379C10u: CLEAN(clean::child_60_table_offset(*c, 128u));
    case 0x001946D0u: CLEAN(clean::set_table_1396_byte(*c));
    case 0x001968E0u: CLEAN(clean::set_vec3_16(*c));
    case 0x0019D5D0u: CLEAN(clean::reset_globals_29100(*c));
    case 0x00194660u: CLEAN(clean::set_u16_table_entry(*c, 1388u));
    case 0x00194680u: CLEAN(clean::u16_table_entry(*c, 1388u, true));
    case 0x001946B0u: CLEAN(clean::u16_table_entry(*c, 1392u, false));
    case 0x001946E0u: CLEAN(clean::set_u16_table_entry(*c, 1392u));
    case 0x00194700u: CLEAN(clean::u16_table_entry(*c, 1428u, true));
    case 0x00194840u: CLEAN(clean::set_float_table_56(*c));
    case 0x001968C0u: CLEAN(clean::clear_four_words_return_self(*c));
    case 0x0026DC80u: CLEAN(clean::set_unit_w(*c));
    case 0x00222A10u: CLEAN(clean::screen_reset_step(*c, true));
    case 0x0026CA70u: CLEAN(clean::move_point_with_delta(*c));
    case 0x001968F0u: CLEAN(clean::move_point_2d_with_delta(*c));
    case 0x0015EC50u: CLEAN(clean::grayscale_color(*c));
    case 0x00155BE0u: CLEAN(clean::select_entry_64_of_944(*c));
    case 0x002242F0u: CLEAN(clean::construct_4ba7d8(*c));
    case 0x002749D0u: CLEAN(clean::header_data_address(*c));
    case 0x00154790u: CLEAN(clean::file_request_size(*c));
    case 0x0025CB30u: CLEAN(clean::remapped_offset_28_32(*c));
    case 0x0025CB70u: CLEAN(clean::remapped_offset_28_32(*c));
    case 0x001587B0u: CLEAN(clean::word_table_by_global_28964(*c));
    case 0x001CCE80u: CLEAN(clean::reset_channel_26(*c));
    case 0x00379C40u: CLEAN(clean::child_60_table_offset(*c, 112u));
    case 0x00379C70u: CLEAN(clean::child_60_table_offset(*c, 108u));
    case 0x0037AE10u: CLEAN(clean::reset_record_20(*c));
    case 0x003794E0u: CLEAN(clean::copy_record_20_return_self(*c));
    case 0x0038FDD0u: CLEAN(clean::set_pointer_from_half_table(*c));
    case 0x00379920u: CLEAN(clean::threshold_47a760(*c));
    case 0x003798D0u: CLEAN(clean::rank_in_thresholds_47a760(*c));
    case 0x00379210u: CLEAN(clean::set_bitmap_bit_u16(*c));
    case 0x003797C0u: CLEAN(clean::cap_record_float_at_100(*c));
    case 0x0039C490u: CLEAN(clean::screen_reset_256(*c));
    case 0x0049B360u: CLEAN(clean::set_two_float_quads(*c, 0x00480000u - 22160u, 0x42500000u, 0x42E00000u, 0x42480000u, 0x43E60000u));
    case 0x004A2730u: CLEAN(clean::set_two_float_quads(*c, 0x00480000u - 2480u, 0x43A80000u, 0x43800000u, 0x42700000u, 0x43500000u));
    case 0x004A2840u: CLEAN(clean::set_two_float_quads(*c, 0x00480000u + 1728u, 0x43A80000u, 0x43800000u, 0x42700000u, 0x43500000u));
    case 0x0031B3B0u: CLEAN(clean::push_u16_ring(*c));
    case 0x0013AC40u: CLEAN(clean::set_byte_64_of_entry_336(*c));
    case 0x001CCFA0u: CLEAN(clean::sound_bank_construct(*c));
    // lote pc2-l11 (dialogue, ui_menu, story_map, mode_select, formats_io, hud, camera)
    case 0x001BFE20u: CLEAN(clean::start_float_transition(*c));
    case 0x0018A590u: CLEAN(clean::construct_4bb040(*c));
    case 0x0016A130u: CLEAN(clean::cubic_pair(*c));
    case 0x001D9470u: CLEAN(clean::advance_timer_112(*c));
    case 0x0025E9B0u: CLEAN(clean::clear_or_toggle_flag_676(*c, 4u, 0x0025E9E8u));
    case 0x0025EA10u: CLEAN(clean::clear_or_toggle_flag_676(*c, 2u, 0x0025EA48u));
    case 0x00359220u: CLEAN(clean::percent_to_64_100(*c));
    case 0x003AACE0u: CLEAN(clean::scale_from_flag_bits(*c));
    case 0x0049B3C0u: CLEAN(clean::set_two_float_quads_47a9f0(*c));
    case 0x00492660u: CLEAN(clean::set_three_float_quads_465c80(*c));
    case 0x00191700u: CLEAN(clean::step_menu_cursor_64(*c));
    case 0x0019D120u: CLEAN(clean::mode_flag_1386(*c));
    case 0x0034B180u: CLEAN(clean::reset_reader_header(*c));
    case 0x00155C90u: CLEAN(clean::select_record_768(*c));
    case 0x00154510u: CLEAN(clean::clear_records_511750(*c));
    case 0x001C9000u: CLEAN(clean::set_life_bar_value(*c));
    case 0x001591C0u: CLEAN(clean::find_key_above(*c));
    // lote pc2-l12 (formats_io, audio, hud)
    case 0x00154200u: CLEAN(clean::file_id_variant(*c));
    case 0x00223900u: CLEAN(clean::mark_records_57(*c));
    case 0x002BAB10u: CLEAN(clean::set_value_and_blocks_1536(*c));
    case 0x002B85D0u: CLEAN(clean::find_string_end(*c));
    case 0x001C6D00u: CLEAN(clean::clock_expired(*c));
    case 0x0016A0C0u: CLEAN(clean::inverse_cubic_pair(*c));
    case 0x0016A1E0u: CLEAN(clean::move_two_point_pairs(*c));
    case 0x001D8FD0u: CLEAN(clean::typed_value_as_float(*c));
    case 0x001D93F0u: CLEAN(clean::reset_timer_state_5116b0(*c));
    case 0x00359280u: CLEAN(clean::percent_to_75_100(*c));
    case 0x003AF340u: CLEAN(clean::construct_4ce700(*c));
    case 0x00492750u: CLEAN(clean::load_hud_float_tables(*c));
    case 0x00159270u: CLEAN(clean::sample_keyed_float(*c));
    case 0x00289950u: CLEAN(clean::construct_4caf38(*c));
    case 0x0013AD20u: CLEAN(clean::slot_float_208(*c));
    case 0x0013AD80u: CLEAN(clean::slot_float_204(*c));
    case 0x0013ADE0u: CLEAN(clean::slot_float_200(*c));
    case 0x0013AE40u: CLEAN(clean::slot_float_196(*c));
    case 0x0013B3C0u: CLEAN(clean::any_entry_without_bits(*c));
    case 0x00154C20u: CLEAN(clean::request_file_by_id(*c));
    case 0x001566E0u: CLEAN(clean::relocate_offset_table(*c));
    case 0x001CC4C0u: CLEAN(clean::reset_entry_from_source(*c));
    case 0x002B7BC0u: CLEAN(clean::query_status_3e0280(*c));
    case 0x002B8B88u: CLEAN(clean::claim_free_entry_52(*c));
    case 0x00334380u: CLEAN(clean::init_from_descriptor_88(*c));
    case 0x0039CE10u: CLEAN(clean::copy_record_39(*c));
    case 0x0039D7A0u: CLEAN(clean::clear_record_mark_24(*c));
    case 0x003B3C70u: CLEAN(clean::slow_scale_from_flags(*c));
    case 0x003B3D00u: CLEAN(clean::fast_scale_from_flags(*c));
    case 0x0035BF40u: CLEAN(clean::construct_4ce760(*c));
    case 0x0013B120u: CLEAN(clean::pad_repeated_buttons(*c));
    case 0x0013B180u: CLEAN(clean::pad_pressed_buttons(*c));
    case 0x0013B1E0u: CLEAN(clean::pad_held_buttons(*c));
    case 0x0013CAB0u: CLEAN(clean::fill_pairs_1000_at_224(*c));
    case 0x0049B300u: CLEAN(clean::init_block_47a4e0(*c));
    case 0x0021F9E0u: CLEAN(clean::claim_entry_by_id_16(*c));
    case 0x001CC440u: CLEAN(clean::mark_matching_keys_byte_64(*c));
    case 0x001CFC70u: CLEAN(clean::attach_entries_mark_bits_40(*c));
    case 0x0034B0B0u: CLEAN(clean::advance_key_track(*c));
    case 0x0034B6C0u: CLEAN(clean::find_sorted_u16_entry_768(*c));
    case 0x00263410u: CLEAN(clean::wrap_floats_72_by_180(*c));
    case 0x003AAC50u: CLEAN(clean::flag_scale_byte_1_2(*c));
    case 0x0038FF30u: CLEAN(clean::clear_buffer_80_17_words(*c));
    case 0x00395A10u: CLEAN(clean::init_pointer_table_407e40(*c));
    case 0x003591B0u: CLEAN(clean::level_factor_3591b0(*c));
    case 0x001BEE90u: CLEAN(clean::copy_two_typed_values(*c));
    case 0x004A2680u: CLEAN(clean::init_rects_47f340(*c));
    case 0x004A2790u: CLEAN(clean::copy_points_480160(*c));
    case 0x00379960u: CLEAN(clean::twelve_marked_ids_47a748(*c));
    case 0x00379800u: CLEAN(clean::scale_pair_by_flags(*c));
    case 0x003780D0u: CLEAN(clean::entry_in_range_3780d0(*c));
    case 0x002B7C18u: CLEAN(clean::read_status_entry_3e0280(*c));
    case 0x002BAC40u: CLEAN(clean::has_pair_11_119(*c));
    case 0x002B9258u: CLEAN(clean::clear_bytes_002b9258(*c));
    case 0x002BAB90u: CLEAN(clean::init_channel_48000(*c));
    case 0x0031B550u: CLEAN(clean::u16_at_slot_pointer(*c));
    case 0x00136690u: CLEAN(clean::append_to_list_32(*c));
    case 0x001C0A40u: CLEAN(clean::init_record_1c0a40(*c));
    case 0x00395730u: CLEAN(clean::pointer_table_407e40(*c));
    case 0x003592E0u: CLEAN(clean::percent_factor_3592e0(*c));
    case 0x001CFBA0u: CLEAN(clean::advance_float_36(*c));
    case 0x0013CB10u: CLEAN(clean::float_to_u16_at_4(*c));
    case 0x00136700u: CLEAN(clean::remove_from_list_32(*c));
    case 0x00379130u: CLEAN(clean::reset_record_379130(*c));
    case 0x003783D0u: CLEAN(clean::table_value_3783d0(*c));
    case 0x003C28F0u: CLEAN(clean::match_sequence_3c28f0(*c));
    case 0x001C03C0u: CLEAN(clean::load_scaled_values_1c03c0(*c));
    case 0x001368A0u: CLEAN(clean::remove_link_from_owner_list(*c));
    case 0x0013AC90u: CLEAN(clean::point_pair_13ac90(*c));
    case 0x0049AEC0u: CLEAN(clean::init_float_table_479120(*c));
    case 0x00102860u: CLEAN(clean::read_varint_102860(*c));
    case 0x0031B400u: CLEAN(clean::push_word_31b400(*c));
    case 0x0031B480u: CLEAN(clean::push_word_31b480(*c));
    case 0x00102900u: CLEAN(clean::read_signed_varint_102900(*c));
    case 0x0025AC20u: CLEAN(clean::unlink_entry_25ac20(*c));
    case 0x003593A0u: CLEAN(clean::reset_entries_3593a0(*c));
    case 0x0025D480u: CLEAN(clean::has_entry_type_5_25d480(*c));
    case 0x002B0AB0u: CLEAN(clean::unlink_002B0AB0(*c));
    case 0x00292AA0u: CLEAN(clean::match_halves_00292AA0(*c));
    case 0x0028CE70u: CLEAN(clean::clear_entries_0028CE70(*c));
    case 0x002A9420u: CLEAN(clean::init_records_002A9420(*c));
    case 0x002B0B40u: CLEAN(clean::append_002B0B40(*c));
    case 0x0028F760u: CLEAN(clean::fill_free_record_0028F760(*c));
    case 0x0028F800u: CLEAN(clean::reset_records_0028F800(*c));
    case 0x0028F6B0u: CLEAN(clean::reset_records_0028F6B0(*c));
    case 0x002A2CF0u: CLEAN(clean::set_half_164_002A2CF0(*c));
    case 0x0028B1F0u: CLEAN(clean::scan_max_half_436_0028B1F0(*c));
    case 0x0029CE40u: CLEAN(clean::pick_limit_0029CE40(*c));
    case 0x0029C120u: CLEAN(clean::at_least_half_0029C120(*c));
    case 0x0029C1F0u: CLEAN(clean::below_half_0029C1F0(*c));
    case 0x0028D260u: CLEAN(clean::clear_blocks_0028D260(*c));
    case 0x0028E700u: CLEAN(clean::init_slots_0028E700(*c));
    case 0x002B4580u: CLEAN(clean::func_002B4580(*c));
    case 0x002B38A0u: CLEAN(clean::func_002B38A0(*c, depth));
    case 0x002A4E20u: CLEAN(clean::func_002A4E20(*c));
    case 0x002B40B0u: CLEAN(clean::func_002B40B0(*c));
    case 0x002B3AB0u: CLEAN(clean::func_002B3AB0(*c));
    // lote 26: accesores de dos instrucciones
    case 0x0013D090u: CLEAN(clean::get_word(*c, 8));
    case 0x0013EB80u: CLEAN(clean::set_word(*c, 0));
    case 0x001481D0u: CLEAN(clean::get_word(*c, 8));
    case 0x00148420u: CLEAN(clean::get_word(*c, 8));
    case 0x00148530u: CLEAN(clean::get_word(*c, 8));
    case 0x001489F0u: CLEAN(clean::clear_word(*c, 0));
    case 0x0014AB90u: CLEAN(clean::clear_word(*c, 144));
    case 0x0014B7C0u: CLEAN(clean::clear_word(*c, 160));
    case 0x0014C610u: CLEAN(clean::clear_word(*c, 144));
    case 0x0014CAF0u: CLEAN(clean::empty_method(*c));
    case 0x00153BF0u: CLEAN(clean::get_float(*c, 4));
    case 0x00153C00u: CLEAN(clean::get_float(*c, 0));
    case 0x00153C10u: CLEAN(clean::get_float(*c, 8));
    case 0x00153C20u: CLEAN(clean::get_float(*c, 12));
    case 0x00153D00u: CLEAN(clean::return_two_cycles_self(*c));
    case 0x00173F40u: CLEAN(clean::empty_method(*c));
    case 0x00184480u: CLEAN(clean::get_u8(*c, 132));
    default: return false;
    }
#undef CLEAN
}
