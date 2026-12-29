// fighter: envoltorios cortos del luchador que llaman a una o dos funciones del juego, en C++ comun (etapa 4). Lo incluye overrides.cpp.
//
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.
// Comprobacion: python tools/re/etapa4_check.py 1D7130 1DAA90 27ADC0 27B580 27B680 27B6E0 2832D0 28AA40 28AA60 28DA50 28DA70 28DEE0 28FCA0 28FEA0 28FEC0 2928B0 292B30 294180 2941B0 2953F0 296E40 29F3F0
// 2A2460 2A2490 2A6980 2A9F90 2AAD90 2AADF0 2B0C00 2B1960 2B1CC0 2B1D00 2B1D40 2B2210 2B35A0

namespace {

// ---- Reenvios ----

// Llama a Target con los mismos argumentos y devuelve lo que devuelve.
template <std::uint32_t Target, std::uint32_t Back>
Task forward_call(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(Target, Back);
    g.cycles(3);
    co_return result;
}
// De la figura de un luchador.
constexpr auto fighter_figure_load_table_forward_0028AA40 = forward_call<fn::fighter_load_table_notify_subobject_001FA0C0, 0x0028AA50u>;
// De la figura de un luchador.
constexpr auto fighter_figure_reset_forward_0028AA60 = forward_call<fn::fighter_reset_notify_child_3392_001FA070, 0x0028AA70u>;
// De un modelo ya cargado.
constexpr auto model_clone_from_loaded_model_forward_0028DA50 = forward_call<fn::model_clone_from_loaded_model_00158230, 0x0028DA60u>;
// De un modelo que tambien suena.
constexpr auto release_stream_forward_0028DA70 = forward_call<fn::release_stream_00157C10, 0x0028DA80u>;
// De un control: deja de manejar a su luchador.
constexpr auto control_release_fighter_forward_002B1960 = forward_call<fn::control_release_fighter_002B1600, 0x002B1970u>;
// accion_luchador 0x800, cada cuadro: igual que un ataque.
constexpr auto fighter_update_bba_0800_00292B30 = forward_call<fn::fighter_update_attack_0200_00296E40, 0x00292B40u>;
// accion_luchador::ataque (0x200), cada cuadro: se da vuelta hacia el rival.
constexpr auto fighter_update_attack_0200_00296E40 = forward_call<fn::fighter_turn_to_free_rival_002A5FC0, 0x00296E50u>;

// Lo mismo, pero devuelve a0.
template <std::uint32_t Target, std::uint32_t Back>
Task call_then_return_self(Guest &g) {
    const std::uint64_t self = g.arg(0);
    g.cycles(5);
    co_await g.invoke(Target, Back);
    g.cycles(5);
    co_return self;
}
constexpr auto vec3_normalize_and_return_002A9F90 = call_then_return_self<fn::vec3_normalize_00323F00, 0x002A9FA4u>;

// fighter_load_figure_table_002928B0(a0 = luchador): fighter_load_table_notify_subobject_001FA0C0 sobre su figura.
Task fighter_load_figure_table_002928B0(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(fn::fighter_load_table_notify_subobject_001FA0C0, 0x002928C0u, u32(g.arg(0)) + luchador::modelo);
    g.cycles(3);
    co_return result;
}

// fighter_hit_window_with_event_1_002953F0(a0 = luchador): fighter_hit_window_00295680 con un suceso de tipo 1.
Task fighter_hit_window_with_event_1_002953F0(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(fn::fighter_hit_window_00295680, 0x00295400u, g.arg(0), 1);
    g.cycles(3);
    co_return result;
}

// fighter_dead_time_below_limit_002A6980(a0 = luchador): fighter_status_dead_time_below_limit_002B47C0 sobre su estado.
Task fighter_dead_time_below_limit_002A6980(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(fn::fighter_status_dead_time_below_limit_002B47C0, 0x002A6990u, u32(g.arg(0)) + luchador::estado);
    g.cycles(3);
    co_return result;
}

// fighter_get_opposite_team_002B0C00(a0 = luchador): el equipo contrario al suyo.
Task fighter_get_opposite_team_002B0C00(Guest &g) {
    g.cycles(4);
    const std::uint64_t result = co_await g.invoke(fn::combat_get_opposite_team_0028A690, 0x002B0C10u, g.read32(u32(g.arg(0)) + luchador::puntero_equipo));
    g.cycles(3);
    co_return result;
}

// fighter_turn_to_rival_usual_angle_0029F3F0(a0 = luchador): fighter_turn_to_rival_0029F410 con el angulo de siempre.
// MOD-HOOK: hasta que angulo se da vuelta: dato::coseno_minimo_giro_al_rival.
Task fighter_turn_to_rival_usual_angle_0029F3F0(Guest &g) {
    g.c->f[13] = g.read32(dato::coseno_minimo_giro_al_rival);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(fn::fighter_turn_to_rival_0029F410, 0x0029F404u);
    g.cycles(3);
    co_return result;
}

// fighter_control_call_virtual_method_80_002B2210(a0 = control_peleador): el metodo +80 de su tabla, con los mismos argumentos.
Task fighter_control_call_virtual_method_80_002B2210(Guest &g) {
    constexpr std::uint32_t kMethod = 80u;
    const std::uint32_t method = g.read32(g.read32(u32(g.arg(0)) + control_peleador::tabla_virtual) + kMethod);
    g.cycles(6);
    const std::uint64_t result = co_await g.invoke(method, 0x002B2228u);
    g.cycles(3);
    co_return result;
}

// ---- Entrar a un Big Bang Attack ----

// Action es la accion_luchador que empieza.
template <std::uint32_t Action, std::uint32_t Back>
Task enter_bba_scene(Guest &g) {
    constexpr std::uint32_t kKind = 8u;  // de fighter_set_action_0029E440: la clase de accion
    g.cycles(8);
    const std::uint64_t result = co_await g.invoke(fn::fighter_set_action_0029E440, Back, g.arg(0), kKind, Action, 0);
    g.cycles(3);
    co_return result;
}
// El que lo recibe, y el que ataca.
constexpr auto fighter_enter_bba_scene_victim_0A01_00294180 = enter_bba_scene<0x0A01u, 0x002941A0u>;
constexpr auto fighter_enter_bba_scene_attacker_0A00_002941B0 = enter_bba_scene<0x0A00u, 0x002941D0u>;

// ---- Los pies ----

// feet_forget_ground_002A2460(a0 = los registros de los dos pies, uno detras del otro): ninguno tiene piso debajo.
Task feet_forget_ground_002A2460(Guest &g) {
    constexpr std::uint32_t kFootBytes = 80u;
    const std::uint32_t feet = u32(g.arg(0));
    g.cycles(5);
    co_await g.invoke(fn::foot_forget_ground_002A23F0, 0x002A2474u);
    g.cycles(2);
    const std::uint64_t result = co_await g.invoke(fn::foot_forget_ground_002A23F0, 0x002A247Cu, feet + kFootBytes);
    g.cycles(4);
    co_return result;
}

// feet_reset_002A2490(a0 = los registros de los dos pies): los deja como nuevos: el primer byte en 0 y ningun piso debajo.
Task feet_reset_002A2490(Guest &g) {
    constexpr std::uint32_t kFootBytes = 80u;
    const std::uint32_t feet = u32(g.arg(0));
    for (const std::uint32_t foot : {kFootBytes, 0u}) g.write8(feet + foot, 0u);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(fn::feet_forget_ground_002A2460, 0x002A24A4u);
    g.cycles(3);
    co_return result;
}

// ---- El mando ----

// 1 si en el mando de este control (kPad) esta apretado alguno de los botones de Mask.
template <std::uint32_t Mask, std::uint32_t FirstBack, std::uint32_t SecondBack>
Task control_pad_pressed(Guest &g) {
    constexpr std::uint32_t kPad = 76u;
    const std::uint32_t control = u32(g.arg(0));
    g.cycles(5);
    const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, FirstBack);
    g.cycles(3);
    const std::uint32_t pressed = u32(co_await g.invoke(fn::pad_get_pressed_0013B180, SecondBack, pads, i32(i16(g.read16(control + kPad)))));
    g.cycles(7);
    co_return (pressed & 0xFFFFu & Mask) != 0u ? 1u : 0u;
}
constexpr auto control_pad_pressed_f0f0_first_002B1CC0 = control_pad_pressed<0xF0F0u, 0x002B1CD4u, 0x002B1CE0u>;
constexpr auto control_pad_pressed_f0f0_second_002B1D00 = control_pad_pressed<0xF0F0u, 0x002B1D14u, 0x002B1D20u>;
constexpr auto control_pad_pressed_2000_002B1D40 = control_pad_pressed<0x2000u, 0x002B1D54u, 0x002B1D60u>;

// Busca en la lista de comandos del luchador (a0) con los botones que un mando (a1, 16 bits) tiene para esa orden, de dato::tabla_mandos_luchador. Con el control bloqueado no busca: 0.
// First y Second van tal cual a fighter_scan_command_list_with_masks_002A9910 (tercer y septimo argumento).
template <std::uint32_t First, std::uint32_t Second, std::uint32_t Back>
Task control_scan_order_14(Guest &g) {
    constexpr std::uint32_t kOrder = 14u;  // en la fila del mando
    const std::uint32_t combat = g.read32(g.c->r[gp].w[0] - gp_::puntero_combate);
    std::uint64_t found = 0u;
    if (g.read8(combat + combate::control_bloqueado) != 0u) {
        g.cycles(8);
    } else {
        const std::uint32_t mask = g.read16(clean::pad_row(u32(g.arg(1)) & 0xFFFFu) + kOrder);
        g.cycles(19);
        found = co_await g.invoke(fn::fighter_scan_command_list_with_masks_002A9910, Back, g.arg(0), g.arg(1), First, 0, mask, 0, Second);
    }
    g.cycles(3);
    co_return found;
}
constexpr auto control_scan_order_14_first_form_002AAD90 = control_scan_order_14<1u, 0u, 0x002AADE4u>;
constexpr auto control_scan_order_14_second_form_002AADF0 = control_scan_order_14<0u, 1u, 0x002AAE44u>;

// control_forget_pad_and_release_fighter_002B35A0(a0 = control de una persona): se queda sin mando (kPad = 0xFFFF) y deja de manejar a su luchador.
Task control_forget_pad_and_release_fighter_002B35A0(Guest &g) {
    constexpr std::uint32_t kPad = 76u;
    g.write16(u32(g.arg(0)) + kPad, 0xFFFFu);
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(fn::control_release_fighter_002B1600, 0x002B35B4u);
    g.cycles(3);
    co_return result;
}

// ---- Destructores ----

// Todos reciben a1: positivo en 16 bits = liberar tambien la memoria. Con a0 en 0 no hacen nada. Devuelven a0.

// El que no tiene nada propio para destruir: solo vuelve a poner la tabla virtual, en Field.
template <std::uint32_t Table, std::uint32_t Field, std::uint32_t Back>
Task set_table_and_maybe_release(Guest &g) {
    const std::uint64_t self = g.arg(0);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(6);
    if (self != 0u) {
        g.write32(u32(self) + Field, Table);
        clean::leave_in_v1(*g.c, Table);
        g.cycles(6);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, Back);
        }
    }
    g.cycles(5);
    co_return self;
}
constexpr auto hit_object_base_destroy_0028DEE0 = set_table_and_maybe_release<dato::tv_objeto_golpe_base, 336u, 0x0028DF18u>;
constexpr auto input_history_destroy_0028FCA0 = set_table_and_maybe_release<dato::tv_historial_entradas, 124u, 0x0028FCD8u>;

// El que primero suelta lo suyo con `release`, o destruye su clase base (`base`: recibe un 0, que no libere la memoria).
struct DeletingDestructor {
    std::uint32_t table_at, table, release, back_release, back_delete;
    bool base;
};
Task deleting_destructor(Guest &g, DeletingDestructor how) {
    const std::uint64_t self = g.arg(0);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        g.write32(u32(self) + how.table_at, how.table);
        g.cycles(how.base ? 5 : 4);
        if (how.base) {
            co_await g.invoke(how.release, how.back_release, self, 0);
        } else {
            co_await g.invoke(how.release, how.back_release, self);
        }
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, how.back_delete, self);
        }
    }
    g.cycles(6);
    co_return self;
}
// list_destroy_0027B580(a0 = lista).
Task list_destroy_0027B580(Guest &g) {
    static constexpr DeletingDestructor kHow{12u, dato::tv_lista, fn::list_clear_and_delete_counted_array_00338800, 0x0027B5ACu, 0x0027B5C4u, false};
    return deleting_destructor(g, kHow);
}
// slot_list_destroy_0027B680(a0 = lista de lugares).
Task slot_list_destroy_0027B680(Guest &g) {
    static constexpr DeletingDestructor kHow{12u, dato::tv_lista_de_lugares, fn::list_clear_and_delete_array_00338220, 0x0027B6ACu, 0x0027B6C4u, false};
    return deleting_destructor(g, kHow);
}
// fight_camera_destroy_0027B6E0(a0 = camara de pelea).
Task fight_camera_destroy_0027B6E0(Guest &g) {
    static constexpr DeletingDestructor kHow{292u, dato::tv_camara_pelea, fn::noop_combat_five_part_task_destroy_00289940, 0x0027B70Cu, 0x0027B724u, false};
    return deleting_destructor(g, kHow);
}
// placed_light_destroy_001D7130(a0 = luz con lugar).
Task placed_light_destroy_001D7130(Guest &g) {
    static constexpr DeletingDestructor kHow{32u, dato::tv_luz_con_lugar, 0x00329CE0u, 0x001D7160u, 0x001D7178u, true};
    return deleting_destructor(g, kHow);
}
// hit_object_destroy_0027ADC0(a0 = objeto_golpe).
Task hit_object_destroy_0027ADC0(Guest &g) {
    static constexpr DeletingDestructor kHow{336u, dato::tv_objeto_golpe, fn::hit_object_base_destroy_0028DEE0, 0x0027ADF0u, 0x0027AE08u, true};
    return deleting_destructor(g, kHow);
}

// Una tarea con tres tablas virtuales (la propia y las de dos clases de las que hereda): suelta lo suyo con `release` y despues la destruye como tarea.
struct TaskDestructor {
    std::uint32_t table_56, table_20, table_36, release, back_release, back_task, back_delete;
};
Task task_destructor(Guest &g, TaskDestructor how) {
    const std::uint64_t self = g.arg(0);
    const std::uint32_t task = u32(self);
    const bool release = i16(u32(g.arg(1))) > 0;
    g.cycles(7);
    if (self != 0u) {
        g.write32(task + 56u, how.table_56);
        g.write32(task + 20u, how.table_20);
        g.write32(task + 36u, how.table_36);
        g.cycles(10);
        co_await g.invoke(how.release, how.back_release, self);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, how.back_task, self, 0);
        g.cycles(4);
        if (release) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, how.back_delete, self);
        }
    }
    g.cycles(6);
    co_return self;
}
// loading_screen_destroy_001DAA90(a0 = tarea_carga_de_combate).
Task loading_screen_destroy_001DAA90(Guest &g) {
    static constexpr TaskDestructor kHow{dato::tv_carga_de_combate_en_56, 0x004BFD18u, 0x004BFD24u, fn::loading_screen_release_001DA730, 0x001DAAD4u, 0x001DAAE0u, 0x001DAAF8u};
    return task_destructor(g, kHow);
}
// hud_loader_task_destroy_002832D0(a0 = la tarea que arma el reloj y las barras).
Task hud_loader_task_destroy_002832D0(Guest &g) {
    static constexpr TaskDestructor kHow{dato::tv_hud_reloj_y_barras_en_56, dato::tv_hud_reloj_y_barras_en_20, dato::tv_hud_reloj_y_barras, 0x00292670u, 0x00283314u, 0x00283320u, 0x00283338u};
    return task_destructor(g, kHow);
}

// ---- Lo que se reserva para una pelea ----

// object_pool_reserve_18_128_0028FEA0(a0 = reserva de objetos): lugar para 128 objetos de la clase 18.
Task object_pool_reserve_18_128_0028FEA0(Guest &g) {
    constexpr std::uint32_t kKind = 18u, kCount = 128u;
    g.cycles(5);
    const std::uint64_t result = co_await g.invoke(fn::object_pool_reserve_001838D0, 0x0028FEB4u, g.arg(0), kKind, kCount);
    g.cycles(3);
    co_return result;
}

// battle_reserve_objects_0028FEC0(a0 = reserva de objetos): carga la textura comun y reserva lugar para cada clase de objeto de una pelea. Una pelea sin entrada (combate::sin_entrada) reserva otra
// cantidad de cada una.
// MOD-HOOK: cuantos objetos de cada clase puede haber a la vez: kQuick (sin entrada) y kUsual, {clase, cuantos}.
Task battle_reserve_objects_0028FEC0(Guest &g) {
    struct Reserve {
        std::uint32_t kind, count;
    };
    static constexpr Reserve kQuick[] = {{1u, 16u}, {2u, 8u}, {3u, 8u}, {4u, 8u}, {5u, 8u}, {6u, 8u}, {7u, 8u}, {8u, 8u}, {9u, 8u}, {30u, 2u}, {31u, 16u}, {10u, 4u}, {11u, 1u}, {13u, 64u}, {14u, 32u}, {25u, 16u}, {16u, 2u},
                                         {17u, 2u}, {19u, 2u}, {21u, 2u}, {20u, 4u}, {22u, 4u}, {23u, 4u}, {24u, 4u}, {26u, 2u}, {27u, 10u}, {28u, 60u}, {29u, 2u}, {39u, 1u}, {40u, 4u}, {41u, 4u}, {42u, 1u}, {43u, 10u}},
                             kUsual[] = {{1u, 8u}, {2u, 8u}, {3u, 8u}, {4u, 8u}, {5u, 8u}, {6u, 8u}, {7u, 8u}, {8u, 8u}, {9u, 8u}, {30u, 2u}, {31u, 16u}, {10u, 4u}, {11u, 1u}, {13u, 64u}, {14u, 32u}, {25u, 16u}, {16u, 16u},
                                         {17u, 2u}, {19u, 2u}, {21u, 2u}, {20u, 4u}, {15u, 32u}, {22u, 2u}, {23u, 2u}, {24u, 2u}, {26u, 2u}, {27u, 5u}, {28u, 30u}, {29u, 2u}, {38u, 1u}, {44u, 1u}, {43u, 10u}};
    constexpr std::uint32_t kTexture = 532u, kFirstQuick = 0x0028FEFCu, kFirstUsual = 0x00290114u, kCallBytes = 16u;  // los retornos: un pedido detras del otro
    Cpu &c = *g.c;
    const std::uint64_t pool = g.arg(0);

    g.cycles(7);
    co_await g.invoke(fn::battle_object_reserve_texture_once_00184280, 0x0028FEDCu, pool, 0, g.read32(u32(pool) + kTexture));
    const bool quick = g.read8(g.read32(c.r[gp].w[0] - gp_::puntero_combate) + combate::sin_entrada) != 0u;
    g.cycles(4);
    const Reserve *const list = quick ? kQuick : kUsual;
    const std::uint32_t count = quick ? std::size(kQuick) : std::size(kUsual), first = quick ? kFirstQuick : kFirstUsual;
    for (std::uint32_t which = 0u; which < count; ++which) {
        g.cycles(4);
        co_await g.invoke(fn::object_pool_reserve_001838D0, first + kCallBytes * which, pool, list[which].kind, list[which].count);
    }
    g.cycles(quick ? 4 : 3);
    const std::uint64_t result = co_await g.invoke(fn::object_pool_reserve_18_128_0028FEA0, 0x00290310u, pool);
    g.cycles(4);
    co_return result;
}

}  // namespace
