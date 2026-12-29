// fighter: que hace el luchador con lo que pide su control, sea jugador o maquina, en C++ comun (etapa 4).
// Lo incluye overrides.cpp.
//
// En cada cuadro fighter_control_process_input_002B3380 mira los botones que valen siempre (rival, resucitar, cortar una tecnica) y le pasa el resto a
// fighter_control_dispatch_by_fighter_action_002B0F20, que elige una de las fighter_control_*_input de abajo segun la accion del luchador.
// Las que empiezan con try_ prueban una sola cosa (embestida, tecnica, paso) y devuelven 1 si la hicieron. Las demas las encadenan en orden de
// prioridad: con la primera que sale se saltean las siguientes.
//
// Los botones: cada mando tiene una fila de 24 bytes en dato::tabla_mandos_luchador, con una mascara de botones de 16 bits por orden. Cada orden se
// pregunta de dos maneras: `held` (el boton esta apretado) y `pressed` (se apreto en este cuadro). Las maquinas llenan un mando propio.
// Como leer estas funciones: el comienzo de fighter_damage_tasks.cpp.

namespace {

// Lo que se le puede preguntar al mando: cada una mira una columna de la fila (+N) y contesta 0 o 1. Con combate::control_bloqueado contestan 0.
namespace button {
constexpr std::uint32_t kRevive1Held = fn::pad_revive_1_held_002AC040, kRevive1Pressed = fn::pad_revive_1_pressed_002AC2C0;  // +2
constexpr std::uint32_t kRevive2Held = fn::pad_revive_2_held_002ABFC0, kRevive2Pressed = fn::pad_revive_2_pressed_002AC240;  // +4
constexpr std::uint32_t kGuardHeld = fn::pad_guard_held_002ABF40, kGuardPressed = fn::pad_guard_pressed_002AC1C0;      // +6
constexpr std::uint32_t kTechniquePressed = fn::pad_technique_pressed_002AC0C0;                                          // +8
constexpr std::uint32_t kNextRivalPressed = fn::pad_next_rival_pressed_002AAED0;                                          // +10
constexpr std::uint32_t kDropRivalPressed = fn::pad_drop_rival_pressed_002AAE50;                                          // +12
constexpr std::uint32_t kDashHeld = fn::pad_dash_held_002ABEC0, kDashPressed = fn::pad_dash_pressed_002AC140;        // +14
}  // namespace button

// El control de un luchador (control_peleador). Cada llamada lleva la direccion de retorno del original.
struct Control {
    Guest &g;
    std::uint64_t argument;  // el a0 entero con el que se llamo

    std::uint32_t field(std::uint32_t offset) const { return u32(argument) + offset; }
    std::uint32_t pad() const { return g.read16(field(control_peleador::indice_mando)); }
    std::uint64_t signed_pad() const { return word(u32(i32(i16(pad())))); }  // asi lo piden pad_get_held y pad_get_pressed
    bool blocked(std::uint32_t flag) const { return g.read8(field(flag)) != 0u; }
    Guest::Call fighter(std::uint32_t back) const { return g.invoke(fn::control_get_fighter_002B15F0, back, argument); }
    Guest::Call ask_pad(std::uint32_t question, std::uint32_t back) const { return g.invoke(question, back, pad()); }
    Guest::Call run(std::uint32_t function, std::uint32_t back) const { return g.invoke(function, back, argument); }  // otra funcion del control
};
// Las funciones del control contestan en el byte bajo.
std::uint64_t low_byte(std::uint64_t value) { return value & 0xFFu; }

std::uint64_t answer(Guest &g, bool yes) {
    g.cycles(yes ? 5 : 6);
    return yes ? 1u : 0u;
}

// fighter_control_can_accept_input_002B14F0(a0 = control): 1 si este cuadro el luchador le hace caso a su control. No, si el control o el combate estan
// bloqueados, si no tiene vida, si esta sin control despues de un golpe o si su tiempo esta parado.
// MOD-HOOK: cuando un luchador le hace caso al control, jugador o maquina: el tiempo sin control es luchador::tiempo_sin_control. Para dejar quieto a uno solo,
// MOD-HOOK: control_luchador_base::bloqueado.
Task fighter_control_can_accept_input_002B14F0(Guest &g) {
    constexpr std::uint32_t kAliveMethod = 96u;  // en el juego, fighter_is_alive_by_life_002A6950
    constexpr Float kStopped{f32(0.001f)};  // con luchador::dt hasta aca, el tiempo no corre
    Cpu &c = *g.c;
    const std::uint32_t control = u32(g.arg(0));
    const auto alive_method = [&](std::uint32_t fighter) { return g.read32(g.read32(fighter + luchador::tabla_virtual) + kAliveMethod); };

    g.cycles(6);
    if (g.read8(control + control_luchador_base::bloqueado) != 0u) co_return answer(g, false);
    const bool combat_locked = g.read8(clean::current_combat(c) + combate::control_bloqueado) != 0u;
    g.cycles(4);
    if (combat_locked) co_return answer(g, false);

    std::uint32_t fighter = g.read32(control + control_luchador_base::luchador);
    g.cycles(5);
    const bool alive = low_byte(co_await g.invoke(alive_method(fighter), 0x002B153Cu, fighter)) != 0u;
    g.cycles(3);
    if (!alive) co_return answer(g, false);

    fighter = g.read32(control + control_luchador_base::luchador);
    clean::leave_in_v1(c, word(fighter));
    clean::leave_in_f0(c, clean::kZero);
    const bool stunned = !clean::less_or_equal(c, g.read_float(fighter + luchador::tiempo_sin_control), clean::kZero);
    g.cycles(6);
    if (stunned) co_return answer(g, false);
    clean::leave_in_f0(c, kStopped);
    const bool stopped = clean::less_or_equal(c, g.read_float(fighter + luchador::dt), kStopped);
    g.cycles(8);
    if (stopped) co_return answer(g, false);

    // Con combate::sin_entrada, el rival (si tiene) tambien tiene que estar vivo.
    const bool needs_rival = g.read8(clean::current_combat(c) + combate::sin_entrada) != 0u;
    g.cycles(4);
    if (!needs_rival) co_return answer(g, true);
    const std::uint32_t rival = g.read32(fighter + luchador::rival);
    g.cycles(3);
    if (rival == 0u) co_return answer(g, true);
    g.cycles(4);
    const bool rival_alive = low_byte(co_await g.invoke(alive_method(rival), 0x002B15ACu, rival)) != 0u;
    g.cycles(3);
    co_return answer(g, rival_alive);
}

// fighter_control_process_input_002B3380(a0 = control): un cuadro del control de un jugador. Guarda los botones, atiende los que valen siempre, le pasa el
// resto a la rutina de la accion en curso y al final avisa si la tecnica sigue apretada.
// MOD-HOOK: botones de cada jugador, en el orden en que se atienden: soltar al rival, cambiar de rival, resucitar (los dos de `button::kRevive*` a la vez y sin
// MOD-HOOK: guardia), la accion en curso, y cortar una tecnica con el medidor lleno. Un boton nuevo que valga siempre va antes de la accion en curso.
Task fighter_control_process_input_002B3380(Guest &g) {
    constexpr std::uint32_t kEntry = 32u, kNoEntry = 0xFFFFu;  // en la pila: lo que se saco de la lista de pendientes
    constexpr Float kNow{f32(0.0f)};
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    const std::uint32_t entry = reg(c, sp) + kEntry;

    g.cycles(6);
    co_await control.ask_pad(fn::pad_apply_shortcut_button_combos_002AC340, 0x002B3398u);

    // Descarta los pendientes que ya vencieron, de a uno, hasta que no queda ninguno.
    for (bool more = true; more;) {
        g.cycles(2);
        const std::uint32_t fighter = u32(co_await control.fighter(0x002B33A0u));
        g.cycles(4);
        co_await g.invoke(fn::record_list_pop_earliest_due_entry_003385A0, 0x002B33B0u, entry, fighter + luchador::par_de_arreglos_a, kNow);
        more = g.read16(entry) != kNoEntry;
        g.cycles(5);
        if (more) co_await g.loop(0x002B3398u);
    }

    // Lo que se apreto en este cuadro va al historial.
    g.cycles(2);
    const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x002B33CCu);
    g.cycles(3);
    const std::uint64_t pressed = co_await g.invoke(fn::pad_get_pressed_0013B180, 0x002B33D8u, pads, control.signed_pad());
    g.cycles(3);
    co_await g.invoke(fn::input_history_push_u16_ring_60_0028FBF0, 0x002B33E4u, control.field(control_peleador::historial_entradas), pressed);

    // Rival: soltarlo, o pasar a otro.
    g.cycles(2);
    const bool has_rival = g.read32(u32(co_await control.fighter(0x002B33ECu)) + luchador::rival) != 0u;
    g.cycles(3);
    if (has_rival) {
        g.cycles(2);
        const bool drops = co_await control.ask_pad(button::kDropRivalPressed, 0x002B3400u) != 0u;
        g.cycles(2);
        if (drops) {
            g.cycles(2);
            const std::uint64_t fighter = co_await control.fighter(0x002B3410u);
            g.cycles(2);
            co_await g.invoke(fn::fighter_clear_rival_and_codes_002B0A90, 0x002B3418u, fighter);
        }
    }
    g.cycles(2);
    const bool next_rival = co_await control.ask_pad(button::kNextRivalPressed, 0x002B3420u) != 0u;
    g.cycles(2);
    if (next_rival) {
        g.cycles(2);
        const std::uint64_t fighter = co_await control.fighter(0x002B34ECu);
        g.cycles(2);
        co_await g.invoke(fn::fighter_pick_near_rival_0029F140, 0x002B34F4u, fighter);
    }
    const bool locked = control.blocked(control_peleador::control_bloqueado);
    g.cycles(next_rival ? 2 : 1);
    if (next_rival) co_await g.loop(0x002B342Cu);

    // Resucitar: sin guardia, los dos botones apretados y por lo menos uno recien apretado.
    g.cycles(2);
    if (!locked) {
        g.cycles(2);
        bool revives = g.read8(u32(co_await control.fighter(0x002B343Cu)) + luchador::puede_resucitar) != 0u;
        g.cycles(3);
        if (revives) {
            g.cycles(2);
            revives = low_byte(co_await control.ask_pad(button::kGuardHeld, 0x002B3450u)) == 0u;
            g.cycles(3);
        }
        if (revives) {
            g.cycles(2);
            revives = co_await control.ask_pad(button::kRevive1Pressed, 0x002B3464u) != 0u;
            g.cycles(2);
            if (!revives) {
                g.cycles(2);
                revives = co_await control.ask_pad(button::kRevive2Pressed, 0x002B3474u) != 0u;
                g.cycles(2);
            }
        }
        if (revives) {
            g.cycles(2);
            revives = co_await control.ask_pad(button::kRevive1Held, 0x002B3484u) != 0u;
            g.cycles(2);
        }
        if (revives) {
            g.cycles(2);
            revives = co_await control.ask_pad(button::kRevive2Held, 0x002B3494u) != 0u;
            g.cycles(2);
        }
        if (revives) {
            g.cycles(2);
            const std::uint64_t fighter = co_await control.fighter(0x002B34A4u);
            g.cycles(3);
            co_await g.invoke(fn::fighter_enter_revive_0901_00294800, 0x002B34B0u, fighter, 0);
        }
    }

    // La accion en curso.
    g.cycles(2);
    co_await control.run(fn::fighter_control_dispatch_by_fighter_action_002B0F20, 0x002B34B8u);

    // Con el medidor lleno, una tecnica se puede cortar con una embestida o con otra tecnica.
    g.cycles(2);
    const std::uint64_t attacker = co_await control.fighter(0x002B34C0u);
    g.cycles(2);
    const bool can_cancel = co_await g.invoke(fn::fighter_can_cancel_technique_00296EF0, 0x002B34C8u, attacker) != 0u;
    g.cycles(2);
    bool tried_technique = false;
    if (can_cancel) {
        g.cycles(2);
        const bool dashed = low_byte(co_await control.run(fn::fighter_control_try_dash_input_002B2CE0, 0x002B3504u)) != 0u;
        g.cycles(3);
        if (dashed) {
            co_await g.loop(0x002B34D0u);
        } else {
            g.cycles(3);
            co_await g.invoke(fn::fighter_control_try_technique_input_002B2AB0, 0x002B351Cu, control.argument, 1);
            g.cycles(2);
            tried_technique = true;
        }
    }
    const std::uint32_t lock = g.read8(control.field(control_peleador::control_bloqueado));
    clean::leave_in_v1(c, lock);
    if (tried_technique) co_await g.loop(0x002B34D4u);
    else g.cycles(1);
    g.cycles(2);
    if (lock != 0u) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }

    // El Big Bang Attack de los personajes 0 a 28 necesita saber si el boton de la tecnica sigue apretado.
    g.cycles(2);
    const std::uint32_t character = g.read16(u32(co_await control.fighter(0x002B352Cu)) + luchador::id_personaje);
    g.cycles(4);
    const std::uint32_t group = clean::character_group(c, character);
    clean::leave_in_v1(c, group);
    if (group == 0u) co_await g.loop(0x002B3554u);
    g.cycles(3);
    if (group == 0u) {
        g.cycles(2);
        const std::uint32_t fighter = u32(co_await control.fighter(0x002B3568u));
        g.cycles(3);
        const bool still_held = co_await control.ask_pad(fn::fighter_input_get_binding_8_level_002AB8B0, 0x002B3574u) != 0u;
        g.cycles(3);
        co_await g.invoke(fn::bba_charge_set_held_00292F80, 0x002B3580u, fighter + luchador::bba_personaje, still_held ? 1 : 0);
        g.cycles(2);
        co_await g.loop(0x002B34DCu);
        g.cycles(2);
    } else {
        g.cycles(1);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// fighter_control_update_pad_and_ai_002B13F0(a0 = control): un cuadro de un control, sea de jugador o de maquina. Con la pelea parada limpia los tiempos del
// mando; con la pelea andando, y si el luchador le hace caso, corre la rutina de ese control.
// MOD-HOOK: quien maneja a cada luchador: kUpdate es fighter_control_process_input_002B3380 en el control del jugador y otra en el de la maquina. Para darle
// MOD-HOOK: un luchador a otro (red, repeticion, maquina propia), cambiar aca que metodo se llama. Para llenar un mando, antes de esa llamada.
Task fighter_control_update_pad_and_ai_002B13F0(Guest &g) {
    constexpr std::uint32_t kIsMachine = 172u, kUpdate = 184u, kPort = 224u;  // metodos de la tabla virtual del control
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    const auto method = [&](std::uint32_t offset) { return g.read32(g.read32(control.field(control_luchador_base::tabla_virtual)) + offset); };

    g.cycles(8);
    const bool machine = u16(co_await control.run(method(kIsMachine), 0x002B1410u)) != 0u;
    g.cycles(3);
    if (!machine) {
        const bool paused = clean::equal(c, clean::kZero, g.read_float(dato::paso_tiempo_combate));
        g.cycles(7);
        if (paused) {
            g.cycles(2);
            const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x002B1440u);
            g.cycles(5);
            const std::uint64_t port = u16(co_await control.run(method(kPort), 0x002B1454u));
            g.cycles(3);
            const std::uint64_t state = co_await g.invoke(fn::pad_get_port_state_0013B240, 0x002B1460u, pads, port);
            g.cycles(2);
            co_await g.invoke(fn::pad_fill_pairs_1000_at_224_0013CAB0, 0x002B1468u, state);
        }
    }

    const std::uint32_t combat = clean::current_combat(c);
    clean::leave_in_v1(c, word(combat));
    clean::leave_in_f0(c, clean::kZero);
    const bool stopped = clean::equal(c, clean::kZero, g.read_float(combat + combate::dt));
    g.cycles(6);
    if (!stopped) {
        // Con el reloj en cero la pelea ya termino y nadie controla nada.
        bool time_over = false;
        const std::uint32_t hud = g.read32(combat + combate::hud);
        g.cycles(3);
        if (hud != 0u) {
            const std::uint32_t clock = g.read32(hud + hud::reloj);
            g.cycles(3);
            if (clock != 0u) {
                g.cycles(2);
                time_over = co_await g.invoke(fn::hud_clock_expired_001C6D00, 0x002B14A0u, clock) != 0u;
                g.cycles(time_over ? 3 : 2);
            }
        }
        clean::leave_in_v1(c, 1u);
        g.cycles(3);
        if (!time_over) {
            g.cycles(2);
            const bool accepts = co_await control.run(fn::fighter_control_can_accept_input_002B14F0, 0x002B14C0u) != 0u;
            g.cycles(2);
            if (accepts) {
                g.cycles(4);
                co_await control.run(method(kUpdate), 0x002B14D8u);
            }
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// Que rutina del control atiende cada accion. Estan en el orden en que las compara el original: es lo que cuesta encontrarlas.
struct ActionInput {
    std::uint32_t action;
    std::uint32_t method;  // en la tabla virtual del control; kNoInput: la accion no le hace caso
};
constexpr std::uint32_t kNoInput = 0u, kFirstMethod = 80u, kLastMethod = 168u;
constexpr ActionInput kActionInputs[] = {
    {0xF01u, kLastMethod},  // resucitar (fighter_control_try_enter_revive_002B1B30)
    {accion_luchador::levantarse_sin_vida, 164u}, {accion_luchador::levantarse, 164u},
    {accion_luchador::tendido_sin_vida, 160u}, {accion_luchador::tendido, 160u},
    // Por el aire: 0x408, 0x409 y 0x40A no estan, asi que no aceptan nada.
    {0x407u, 156u}, {0x406u, 156u}, {0x405u, 156u}, {0x404u, 156u}, {accion_luchador::choca_pared, 156u}, {0x402u, 156u}, {0x401u, 156u},
    {accion_luchador::lanzado_0, 156u},
    {accion_luchador::desplome, kNoInput},
    {accion_luchador::tambaleo_7, 152u}, {accion_luchador::tambaleo_6, 152u}, {accion_luchador::tambaleo_5, 152u}, {accion_luchador::tambaleo_4, 152u},
    {accion_luchador::agarrado, 152u}, {accion_luchador::tambaleo_2, 152u}, {accion_luchador::tambaleo_1, 152u}, {accion_luchador::tambaleo_0, 152u},
    {accion_luchador::revive, 148u},
    {accion_luchador::aura_cosmo, 144u},  // fighter_control_try_enter_idle_002B1E60
    {accion_luchador::tecnica_5, 140u}, {accion_luchador::tecnica_4, 136u}, {accion_luchador::tecnica_3, 132u}, {accion_luchador::tecnica_2, 128u},
    {accion_luchador::tecnica_1, 124u},
    {accion_luchador::big_bang_attack, 120u},
    {accion_luchador::ataque, 116u},
    {accion_luchador::guardia_rota, 112u},
    {accion_luchador::guardia_justa, 108u},
    {accion_luchador::golpe_en_guardia, 104u},
    {accion_luchador::guardia, 100u},  // fighter_control_guard_or_idle_input_002B2250
    {accion_luchador::frenada, 96u}, {accion_luchador::carrera, 96u},  // fighter_control_handle_run_stop_input_002B23D0
    {accion_luchador::embestida_adelante, 92u}, {accion_luchador::embestida_atras, 92u},  // fighter_control_handle_run_input_chain_002B2530
    {accion_luchador::embestida_lateral_abajo, 92u}, {accion_luchador::embestida_lateral_arriba, 92u},
    {accion_luchador::paso_lateral_arriba, 88u}, {accion_luchador::paso_lateral_abajo, 88u},  // fighter_control_guard_and_step_input_002B26C0
    {accion_luchador::paso_atras, 88u}, {accion_luchador::paso_adelante, 88u},
    {accion_luchador::correr_libre, 84u}, {accion_luchador::caminar, 84u},  // fighter_control_guard_and_move_input_002B27A0
    {accion_luchador::quieto, kFirstMethod},  // fighter_control_handle_aura_guard_idle_002B28A0
};

// fighter_control_dispatch_by_fighter_action_002B0F20(a0 = control): le pasa el cuadro a la rutina de la accion en curso y devuelve lo que contesta (1 si
// el luchador hizo algo). Con una accion que no esta en la lista, 0.
// MOD-HOOK: que se puede hacer durante cada accion: kActionInputs. Para que una accion nueva le haga caso al control, agregarla ahi con el metodo de otra que
// MOD-HOOK: responda igual. Los metodos salen de la tabla virtual de cada control: el del jugador es dato::tv_control_peleador y la maquina tiene la suya.
Task fighter_control_dispatch_by_fighter_action_002B0F20(Guest &g) {
    constexpr std::uint32_t kFirstReturn = 0x002B1188u, kCallSize = 24u;  // en el original hay una llamada por metodo, cada 24 bytes
    const Control control{g, g.arg(0)};
    const std::uint32_t action = g.read16(g.read32(control.field(control_luchador_base::luchador)) + luchador::accion);
    clean::leave_in_v1(*g.c, action);

    const ActionInput *found = nullptr;
    g.cycles(4);
    for (const ActionInput &entry : kActionInputs) {
        g.cycles(3);
        if (entry.action != action) continue;
        found = &entry;
        break;
    }
    if (found == nullptr) {
        g.cycles(4);
        co_return 0u;
    }
    if (found->method == kNoInput) {
        g.cycles(3);
        co_return 0u;
    }
    const std::uint32_t method = g.read32(g.read32(control.field(control_luchador_base::tabla_virtual)) + found->method);
    const std::uint32_t back = kFirstReturn + (found->method - kFirstMethod) / 4u * kCallSize;
    g.cycles(4);
    const std::uint64_t done = low_byte(co_await g.invoke(method, back, control.argument, action));  // la accion viaja en a1, como en el original
    g.cycles(found->method == kLastMethod ? 4 : 5);
    co_return done;
}

namespace command {  // lo que se le pide al mando (fighter_clean.cpp)
using namespace clean::command;
}  // namespace command

// Como se comprueba cada comando.
enum class CommandRule {
    guard_and_button,     // la guardia apretada y uno de los dos botones recien apretado
    forward_guard,        // adelante recien, y el boton
    forward_button,       // igual, y sin la guardia
    pressed_only,         // recien apretado, sin mirar nada mas
    single,               // recien apretado, sin adelante recien
    single_without_guard  // igual, y sin la guardia
};
struct Command {
    std::uint32_t code;
    CommandRule rule;
};
constexpr Command kCommands[] = {  // en el orden en que los compara el original
    {command::kGuard | command::kButton2, CommandRule::guard_and_button},
    {command::kForward | command::kGuard, CommandRule::forward_guard},
    {command::kForward | command::kTechnique, CommandRule::forward_button},
    {command::kForward | command::kButton2, CommandRule::forward_button},
    {command::kForward | command::kButton1, CommandRule::forward_button},
    {command::kUnused2, CommandRule::pressed_only},
    {command::kUnused1, CommandRule::pressed_only},
    {command::kGuard, CommandRule::single},
    {command::kTechnique, CommandRule::single},
    {command::kButton2, CommandRule::single_without_guard},
    {command::kButton1, CommandRule::single_without_guard},
    {command::kDown, CommandRule::single_without_guard},
    {command::kUp, CommandRule::single_without_guard},
    {command::kBack, CommandRule::single_without_guard},
    {command::kForward, CommandRule::single_without_guard},
};

// fighter_control_check_command_input_002AC690(a0 = control, a1 = comando, a2 = 1 si tambien vale lo apretado hace poco): 1 si el mando esta dando ese
// comando. Lo usan los guiones de las tecnicas y los golpes para encadenar.
// "Adelante recien" es que la palanca apunta adelante ahora y en alguna de las ultimas entradas del mando no: por eso un boton solo no sale si se acaba
// de empujar hacia adelante, y "adelante + boton" no sale si se venia caminando.
// MOD-HOOK: que cuenta como cada comando: kCommands. Un comando nuevo va ahi con una de las reglas; sus bits, en `command`.
Task fighter_control_check_command_input_002AC690(Guest &g) {
    constexpr std::uint32_t kPortMethod = 224u, kHistoryEntries = 14u;  // metodo que dice que mando es; en el registro del mando, donde empieza la lista
    struct Read {
        std::uint32_t question;
        struct { std::uint32_t pads, port, buttons; } at;  // retornos del original
        int after;
    };
    static constexpr Read kPressed{fn::pad_get_pressed_0013B180, {0x002AC700u, 0x002AC714u, 0x002AC724u}, 1};
    static constexpr Read kPressedLately{fn::pad_history_or_newly_pressed_buttons_0013AEA0, {0x002AC6CCu, 0x002AC6E0u, 0x002AC6F0u}, 2};
    static constexpr Read kHeld{fn::pad_get_held_0013B1E0, {0x002AC730u, 0x002AC744u, 0x002AC754u}, 2};
    static constexpr Read kHeldLately{fn::pad_history_or_held_buttons_0013AFE0, {0x002AC764u, 0x002AC778u, 0x002AC788u}, 2};
    struct History { std::uint32_t direction, pads, port, record, found; };
    static constexpr History kAfterSingle{0x002AC9F4u, 0x002AC9FCu, 0x002ACA10u, 0x002ACA1Cu, 0x002ACA28u};
    static constexpr History kAfterForward{0x002AC938u, 0x002AC940u, 0x002AC954u, 0x002AC960u, 0x002AC96Cu};

    const Control control{g, g.arg(0)};
    const std::uint32_t code = u16(g.arg(1));
    const bool lately = g.arg(2) != 0u;
    const auto port_method = [&] { return g.read32(g.read32(control.field(control_peleador::tabla_virtual)) + kPortMethod); };
    const auto mask_of = [&](std::uint64_t buttons, std::uint32_t back) {
        return g.invoke(fn::fighter_build_input_mask_from_flags_002ACC20, back, control.argument, buttons);
    };

    // Los botones: recien apretados, apretados, y apretados hace poco.
    const Read *const reads[] = {lately ? &kPressedLately : &kPressed, &kHeld, &kHeldLately};
    std::uint64_t buttons[3];
    g.cycles(13);
    for (int i = 0; i < (lately ? 3 : 2); ++i) {
        const Read &read = *reads[i];
        g.cycles(2);
        const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, read.at.pads);
        g.cycles(5);
        const std::uint32_t port = u32(co_await g.invoke(port_method(), read.at.port, control.argument));
        g.cycles(4);
        buttons[i] = u16(co_await g.invoke(read.question, read.at.buttons, pads, word(u32(i32(i16(port))))));
        g.cycles(read.after);
    }
    if (!lately) {
        buttons[2] = buttons[1];
        g.cycles(2);
    }
    const std::uint64_t pressed = buttons[0], held = buttons[1], held_lately = buttons[2];

    const Command *asked = nullptr;
    g.cycles(1);
    for (const Command &entry : kCommands) {
        g.cycles(3);
        if (entry.code != code) continue;
        asked = &entry;
        break;
    }
    if (asked == nullptr) {
        g.cycles(12);
        co_return 0u;
    }

    bool given = false;
    const History *history = nullptr;  // falta mirar si lo de adelante es reciente
    std::uint32_t mask = 0u;
    switch (asked->rule) {
    case CommandRule::guard_and_button:
        g.cycles(3);
        mask = u32(co_await mask_of(held, 0x002AC988u));
        g.cycles(4);
        if ((mask & command::kGuard) == 0u) break;
        g.cycles(4);
        mask = u32(co_await mask_of(pressed, 0x002AC9A8u));
        given = (mask & command::kButton2) != 0u;
        g.cycles(given ? 8 : 7);
        mask = u32(co_await mask_of(pressed, 0x002AC9C8u));
        g.cycles(4);
        if ((mask & command::kButton1) != 0u) {
            given = true;
            g.cycles(1);
        }
        break;
    case CommandRule::forward_button:
        g.cycles(3);
        mask = u32(co_await mask_of(held, 0x002AC8E0u));
        g.cycles(4);
        if ((mask & command::kGuard) != 0u) break;
        [[fallthrough]];
    case CommandRule::forward_guard:
        g.cycles(3);
        mask = u16(co_await mask_of(pressed, 0x002AC8FCu));
        clean::leave_in_v1(*g.c, mask);
        g.cycles(5);
        if ((mask & code & command::kButtons) == 0u) break;
        g.cycles(3);
        mask = u32(co_await mask_of(held, 0x002AC91Cu));
        g.cycles(4);
        if ((mask & command::kForward) != 0u) history = &kAfterForward;
        break;
    case CommandRule::pressed_only:
        g.cycles(3);
        mask = u32(co_await mask_of(pressed, 0x002AC8BCu));
        given = (mask & code) != 0u;
        g.cycles(given ? 6 : 4);
        break;
    case CommandRule::single_without_guard:
        g.cycles(2);
        mask = u32(co_await mask_of(held_lately, 0x002AC860u));
        g.cycles(4);
        if ((mask & command::kGuard) != 0u) break;
        [[fallthrough]];
    case CommandRule::single:
        g.cycles(3);
        mask = u32(co_await mask_of(pressed, 0x002AC87Cu));
        g.cycles(4);
        if ((mask & code) == 0u) break;
        g.cycles(3);
        mask = u32(co_await mask_of(held, 0x002AC898u));
        given = (mask & command::kForward) == 0u;
        g.cycles(given ? 6 : 4);
        if (!given) history = &kAfterSingle;
        break;
    }

    if (history != nullptr) {
        g.cycles(3);
        const std::uint64_t forward = u16(co_await g.invoke(fn::fighter_build_direction_bit_mask_002ACA70, history->direction, control.argument, command::kForward));
        g.cycles(2);
        const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, history->pads);
        g.cycles(5);
        const std::uint64_t port = u16(co_await g.invoke(port_method(), history->port, control.argument));
        g.cycles(3);
        const std::uint32_t record = u32(co_await g.invoke(fn::get_record_336_address_at_60_0013B260, history->record, pads, port));
        g.cycles(3);
        // distinto de 0: hay una entrada sin la palanca hacia adelante
        const std::uint64_t without = co_await g.invoke(fn::command_find_entry_without_mask_bits_0013B3C0, history->found, record + kHistoryEntries, forward);
        const bool single = history == &kAfterSingle;
        given = single ? low_byte(without) == 0u : without != 0u;
        g.cycles((single ? 3 : 2) + (given ? 2 : 0));
        if (single) co_await g.loop(0x002AC9DCu);
    }
    g.cycles(11);
    co_return given ? 1u : 0u;
}

// Las tecnicas que pide el control. Cual es cada una lo decide el personaje (fighter_enter_technique_00295510).
// fighter_control_try_technique_input_002B2AB0(a0 = control, a1 = 1 si tambien vale la tecnica del boton solo): 1 si empezo una tecnica. Prueba cuatro, en
// orden, y se queda con la primera que sale. Los botones se buscan en las ultimas 20 entradas del mando, no solo en este cuadro.
// MOD-HOOK: que comando saca cada tecnica: boton sostenido, 0x803; guardia + boton, 0x802; adelante + boton, 0x804; boton solo, 0x805. El orden es la
// MOD-HOOK: prioridad. Cuanto hay que sostenerlo: dato::tecnica_boton_sostenido (128 cuadros). La 0x801 sale de la embestida y la carrera.
Task fighter_control_try_technique_input_002B2AB0(Guest &g) {
    constexpr int kForward = 1, kAnyDirection = 0;  // la palanca hacia el rival, o como este
    constexpr int kNoButton = 0;
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    const bool button_alone = g.arg(1) != 0u;

    const bool blocked = control.blocked(control_peleador::control_bloqueado);
    g.cycles(13);
    std::uint32_t technique_button = 0u;
    if (!blocked) {
        const std::uint32_t pad = control.pad();
        technique_button = g.read16(clean::pad_row(pad) + clean::pad_column::kTechnique);
        clean::leave_in_v1(c, clean::kPadRow * pad);
        g.cycles(10);
    }
    if (technique_button == 0u) {
        g.cycles(11);
        co_return 0u;
    }
    std::uint64_t started = 0u;  // lo que contesta fighter_enter_technique_00295510

    // Boton sostenido.
    g.cycles(2);
    const std::uint32_t held_time = u16(co_await control.ask_pad(fn::fighter_get_max_held_button_value_002ABBD0, 0x002B2B24u));
    const bool long_press = g.read16(dato::tecnica_boton_sostenido) < held_time;
    g.cycles(6);
    if (long_press) {
        g.cycles(3);
        const std::uint64_t fighter = co_await control.fighter(0x002B2C44u);
        g.cycles(4);
        started = low_byte(co_await g.invoke(fn::fighter_enter_technique_00295510, 0x002B2C54u, fighter, accion_luchador::tecnica_3));
        g.cycles(2);
        co_await g.loop(0x002B2B3Cu);
    }

    // Guardia apretada y el boton.
    g.cycles(3);
    if (started == 0u) {
        const std::uint32_t pad = control.pad(), guard_button = g.read16(clean::pad_row(pad) + clean::pad_column::kGuard);
        g.cycles(10);
        if (guard_button != 0u) {
            g.cycles(2);
            const std::uint64_t reader = co_await control.fighter(0x002B2B78u);
            g.cycles(8);
            const bool found = co_await g.invoke(fn::fighter_scan_command_list_with_masks_002A9910, 0x002B2B98u, reader, pad, kAnyDirection, guard_button,
                                                 technique_button, kNoButton, 0) != 0u;
            g.cycles(2);
            if (found) {
                g.cycles(3);
                const std::uint64_t fighter = co_await control.fighter(0x002B2BACu);
                g.cycles(4);
                started = low_byte(co_await g.invoke(fn::fighter_enter_technique_00295510, 0x002B2BBCu, fighter, accion_luchador::tecnica_2));
                g.cycles(1);
            }
        }
    }

    // Hacia adelante y el boton.
    g.cycles(3);
    if (started == 0u) {
        g.cycles(2);
        const std::uint64_t reader = co_await control.fighter(0x002B2C64u);
        g.cycles(8);
        const bool found = co_await g.invoke(fn::fighter_scan_command_list_with_masks_002A9910, 0x002B2C84u, reader, control.pad(), kForward, kNoButton,
                                             technique_button, kNoButton, 0) != 0u;
        g.cycles(2);
        if (found) {
            g.cycles(3);
            const std::uint64_t fighter = co_await control.fighter(0x002B2C98u);
            g.cycles(4);
            started = low_byte(co_await g.invoke(fn::fighter_enter_technique_00295510, 0x002B2CA8u, fighter, accion_luchador::tecnica_4));
            g.cycles(2);
        }
        co_await g.loop(0x002B2BCCu);
    }

    // El boton solo. En la embestida y la carrera no vale: ahi el boton solo es la tecnica 0x801.
    g.cycles(2);
    if (button_alone) {
        g.cycles(3);
        if (started == 0u) {
            g.cycles(2);
            const std::uint64_t reader = co_await control.fighter(0x002B2BE8u);
            g.cycles(8);
            const bool found = co_await g.invoke(fn::fighter_scan_command_list_with_masks_002A9910, 0x002B2C08u, reader, control.pad(), kAnyDirection, kNoButton,
                                                 technique_button, kNoButton, 0) != 0u;
            g.cycles(2);
            if (found) {
                g.cycles(3);
                const std::uint64_t fighter = co_await control.fighter(0x002B2C1Cu);
                g.cycles(4);
                started = low_byte(co_await g.invoke(fn::fighter_enter_technique_00295510, 0x002B2C2Cu, fighter, accion_luchador::tecnica_5));
                g.cycles(1);
            }
        }
    }
    g.cycles(11);
    co_return started;
}

// Hacia donde va la palanca, vista desde el luchador: cada pregunta recibe (luchador, botones apretados) y contesta si es esa direccion.
namespace direction {
constexpr std::uint32_t kSideUp = fn::fighter_cross_is_side_up_002AA020, kSideDown = fn::fighter_cross_is_side_down_002A9BA0;
constexpr std::uint32_t kForward = fn::fighter_cross_is_forward_002AA480, kBack = fn::fighter_cross_is_back_002AA250;
}  // namespace direction

// fighter_control_try_dash_input_002B2CE0(a0 = control): si se apreto el boton de la embestida, embiste hacia donde va la palanca. Devuelve 1 si salio.
// MOD-HOOK: entrada a la embestida: que direccion lleva a cual (kDashes); con ninguna de las tres, o sin rival, es hacia adelante. Cada
// MOD-HOOK: fighter_enter_dash_* decide si puede. Para prohibirla, control_peleador::impulso_bloqueado.
Task fighter_control_try_dash_input_002B2CE0(Guest &g) {
    struct Dash {
        std::uint32_t question, enter;
        struct { std::uint32_t reader, pads, held, question, fighter, enter; } at;  // retornos del original
    };
    static constexpr Dash kDashes[] = {
        {direction::kSideUp, fn::fighter_enter_dash_side_up_010A_0029C820,
         {0x002B2D68u, 0x002B2D70u, 0x002B2D80u, 0x002B2D8Cu, 0x002B2D9Cu, 0x002B2DA4u}},
        {direction::kSideDown, fn::fighter_enter_dash_side_down_0109_0029C5E0,
         {0x002B2DB8u, 0x002B2DC0u, 0x002B2DD0u, 0x002B2DDCu, 0x002B2DECu, 0x002B2DF4u}},
        {direction::kBack, fn::fighter_enter_dash_back_0108_0029CA60,
         {0x002B2E08u, 0x002B2E10u, 0x002B2E20u, 0x002B2E2Cu, 0x002B2E3Cu, 0x002B2E44u}},
    };
    constexpr std::uint32_t kForward = fn::fighter_enter_dash_forward_0107_0029CCA0;
    constexpr Float kFullSpeed{f32(1.0f)};
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};

    const bool blocked = control.blocked(control_peleador::impulso_bloqueado);
    g.cycles(11);
    if (blocked) {
        g.cycles(6);
        co_return 0u;
    }
    const bool asked = co_await control.ask_pad(button::kDashPressed, 0x002B2D14u) != 0u;
    g.cycles(2);
    if (!asked) {
        g.cycles(10);
        co_return 0u;
    }

    // Que embestida: hacia adelante si no hay rival o si la palanca no va a un costado ni hacia atras.
    g.cycles(2);
    const std::uint32_t code = g.read16(u32(co_await control.fighter(0x002B2D34u)) + luchador::codigo_vigente);
    const bool free = code == g.read16(reg(c, gp) - gp_::valor_codigo_sin_rival);
    g.cycles(4);
    std::uint32_t enter = kForward, fighter_at = free ? 0x002B2D4Cu : 0x002B2E54u, enter_at = free ? 0x002B2D54u : 0x002B2E5Cu;
    if (!free) {
        for (const Dash &dash : kDashes) {
            const std::uint64_t pad = control.signed_pad();
            g.cycles(3);
            const std::uint64_t reader = co_await control.fighter(dash.at.reader);
            g.cycles(2);
            const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, dash.at.pads);
            g.cycles(4);
            const std::uint64_t held = co_await g.invoke(fn::pad_get_held_0013B1E0, dash.at.held, pads, pad);
            g.cycles(3);
            const bool chosen = co_await g.invoke(dash.question, dash.at.question, reader, held) != 0u;
            g.cycles(2);
            if (chosen) {
                enter = dash.enter;
                fighter_at = dash.at.fighter;
                enter_at = dash.at.enter;
                break;
            }
        }
    }
    g.cycles(2);
    const std::uint64_t fighter = co_await control.fighter(fighter_at);
    g.cycles(2);
    const std::uint64_t dashed = low_byte(co_await g.invoke(enter, enter_at, fighter));
    g.cycles(2);
    co_await g.loop(0x002B2D1Cu);

    // Si salio, se olvidan los botones anteriores. Sin rival, ademas, gira hacia donde apunta la palanca.
    g.cycles(2);
    if (dashed != 0u) {
        g.cycles(2);
        co_await g.invoke(fn::fighter_dash_input_history_clear_0028FC40, 0x002B2E6Cu, control.field(control_peleador::historial_entradas));
        g.cycles(2);
        const bool has_rival = g.read32(u32(co_await control.fighter(0x002B2E74u)) + luchador::rival) != 0u;
        g.cycles(3);
        if (!has_rival) {
            g.cycles(4);
            co_await g.invoke(fn::fighter_control_apply_camera_relative_move_002B30E0, 0x002B2E90u, control.argument, kFullSpeed);
            g.cycles(2);
        }
        co_await g.loop(0x002B2D24u);
    }
    g.cycles(8);
    co_return dashed;
}

// fighter_control_try_step_input_002B2EB0(a0 = control): camina alrededor del rival segun la palanca. Devuelve 1 si empezo un paso o si volvio a quieto;
// 0 si ya estaba haciendo lo que se le pide.
// MOD-HOOK: entrada a los pasos: que direccion lleva a cual (`steps`). La accion de `current` esta en los datos y la que se pone, en cada fighter_enter_step_*:
// MOD-HOOK: si se cambia una sola, el paso vuelve a empezar en cada cuadro. kBlend es la mezcla al soltar la palanca.
Task fighter_control_try_step_input_002B2EB0(Guest &g) {
    struct Step {
        std::uint32_t question, current, enter;  // `current`: donde esta la accion de quien ya da ese paso
        struct { std::uint32_t reader, pads, held, question, action, fighter, enter; } at;  // retornos del original
    };
    Cpu &c = *g.c;
    const Step steps[] = {
        {direction::kSideUp, reg(c, gp) - gp_::valor_accion_paso_lateral_arriba, fn::fighter_enter_step_side_up_0106_0029D4D0,
         {0x002B2ED8u, 0x002B2EE0u, 0x002B2EF0u, 0x002B2EFCu, 0x002B2F0Cu, 0x002B2F24u, 0x002B2F2Cu}},
        {direction::kSideDown, reg(c, gp) - gp_::valor_accion_paso_lateral_abajo, fn::fighter_enter_step_side_down_0105_0029D420,
         {0x002B2F40u, 0x002B2F48u, 0x002B2F58u, 0x002B2F64u, 0x002B2F74u, 0x002B2F8Cu, 0x002B2F94u}},
        {direction::kForward, reg(c, gp) - gp_::valor_accion_paso_adelante, fn::fighter_enter_step_forward_0103_0029D630,
         {0x002B2FA8u, 0x002B2FB0u, 0x002B2FC0u, 0x002B2FCCu, 0x002B2FDCu, 0x002B2FF4u, 0x002B2FFCu}},
        {direction::kBack, reg(c, gp) - gp_::valor_accion_paso_atras, fn::fighter_enter_step_back_0104_0029D580,
         {0x002B3010u, 0x002B3018u, 0x002B3028u, 0x002B3034u, 0x002B3044u, 0x002B305Cu, 0x002B3064u}},
    };
    constexpr Float kBlend{f32(4.0f)};
    const Control control{g, g.arg(0)};

    g.cycles(7);
    for (const Step &step : steps) {
        const std::uint64_t pad = control.signed_pad();
        g.cycles(3);
        const std::uint64_t reader = co_await control.fighter(step.at.reader);
        g.cycles(2);
        const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, step.at.pads);
        g.cycles(4);
        const std::uint64_t held = co_await g.invoke(fn::pad_get_held_0013B1E0, step.at.held, pads, pad);
        g.cycles(3);
        const bool chosen = co_await g.invoke(step.question, step.at.question, reader, held) != 0u;
        g.cycles(2);
        if (!chosen) continue;

        g.cycles(2);
        const std::uint32_t action = g.read16(u32(co_await control.fighter(step.at.action)) + luchador::accion);
        const std::uint32_t current = g.read16(step.current);
        clean::leave_in_v1(c, current);
        g.cycles(4);
        const bool starts = action != current;
        if (starts) {
            g.cycles(2);
            const std::uint64_t fighter = co_await control.fighter(step.at.fighter);
            g.cycles(2);
            co_await g.invoke(step.enter, step.at.enter, fighter);
            g.cycles(2);
        }
        g.cycles(8);
        co_return starts ? 1u : 0u;
    }

    // Palanca suelta: vuelve a quieto, salvo que ya lo este o que siga en la guardia justa.
    g.cycles(2);
    std::uint32_t action = g.read16(u32(co_await control.fighter(0x002B3074u)) + luchador::accion);
    const std::uint32_t idle = g.read16(reg(c, gp) - gp_::valor_accion_quieto_paso);
    clean::leave_in_v1(c, idle);
    g.cycles(4);
    bool stops = action != idle;
    if (stops) {
        g.cycles(2);
        action = g.read16(u32(co_await control.fighter(0x002B308Cu)) + luchador::accion);
        clean::leave_in_v1(c, action);
        g.cycles(4);
        stops = action != accion_luchador::guardia_justa;
    }
    if (stops) {
        g.cycles(2);
        const std::uint64_t fighter = co_await control.fighter(0x002B30A4u);
        g.cycles(5);
        co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x002B30B8u, fighter, 0, kBlend);
        g.cycles(1);
    }
    g.cycles(8);
    co_return stops ? 1u : 0u;
}


// ---- La guardia y lo que se hace quieto, caminando o cubierto ----

// Retornos del original de los cuatro llamados con los que el control se cubre.
struct GuardReturns { std::uint32_t held, fighter, pressed, enter; };

// Se cubre: el segundo argumento de la entrada abre la ventana de la guardia justa, y solo va en 1 si el boton se apreto en este cuadro.
Guest::Call enter_guard(Guest &g, std::uint32_t back, std::uint64_t fighter, std::uint64_t just_pressed) {
    return g.invoke(fn::fighter_enter_guard_010F_0029B740, back, fighter, just_pressed, 1);
}

// Retornos y saltos hacia atras del original de cada una de las dos funciones que usan guard_or_idle.
struct GuardOrIdleReturns {
    std::uint32_t aura_time, aura_fighter, aura_enter, aura_entered, aura_done;
    std::uint32_t technique, technique_done;
    std::uint32_t action, done;
    GuardReturns guard;
    std::uint32_t idle_action, idle_time, idle_fighter, idle_enter, guard_done;
};
constexpr GuardOrIdleReturns kGuardOrIdleAlone{0x002B229Cu, 0x002B22C0u, 0x002B22C8u, 0x002B22B0u, 0x002B2274u, 0x002B22DCu, 0x002B2280u, 0x002B22ECu,
                                               0x002B228Cu, {0x002B2320u, 0x002B2330u, 0x002B233Cu, 0x002B234Cu}, 0x002B235Cu, 0x002B2374u, 0x002B2394u,
                                               0x002B23A8u, 0x002B230Cu};
constexpr GuardOrIdleReturns kGuardOrIdleMoving{0x002B2928u, 0x002B294Cu, 0x002B2954u, 0x002B293Cu, 0x002B28D4u, 0x002B2968u, 0x002B28E4u, 0x002B2978u,
                                                0x002B28F0u, {0x002B29ACu, 0x002B29BCu, 0x002B29C8u, 0x002B29D8u}, 0x002B29E8u, 0x002B2A00u, 0x002B2A20u,
                                                0x002B2A34u, 0x002B2998u};

// Lo que tienen en comun las dos: aura del cosmo, tecnica, guardia y, si el boton no esta apretado, volver a quieto. `moves` agrega la embestida antes y
// el movimiento despues.
template <bool moves> Task guard_or_idle(Guest &g) {
    static constexpr const GuardOrIdleReturns &at = moves ? kGuardOrIdleMoving : kGuardOrIdleAlone;
    constexpr Float kBlend{f32(4.0f)};
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    std::uint64_t done = 0u;  // distinto de 0: ya hizo algo en este cuadro

    g.cycles(6);
    if constexpr (moves) {
        done = low_byte(co_await control.run(fn::fighter_control_try_dash_input_002B2CE0, 0x002B28B8u));
        g.cycles(3);
    }

    // Boton del cosmo sostenido: empieza a cargarlo.
    if (done == 0u) {
        const bool blocked = control.blocked(control_peleador::aura_bloqueada);
        g.cycles(moves ? 3 : 2);
        if (blocked) {
            g.cycles(1);
        } else {
            g.cycles(2);
            const Result charge = co_await control.ask_pad(fn::fighter_check_input_level_reaches_13_002A9B10, at.aura_time);
            const bool charges = !clean::equal(c, clean::kZero, charge.f0);
            g.cycles(5);
            if (charges) {
                g.cycles(2);
                const std::uint64_t fighter = co_await control.fighter(at.aura_fighter);
                g.cycles(2);
                co_await g.invoke(fn::fighter_enter_aura_0900_00295120, at.aura_enter, fighter);
                g.cycles(2);
                done = 1u;
                co_await g.loop(at.aura_entered);
            }
            g.cycles(2);
            co_await g.loop(at.aura_done);
        }
        if constexpr (moves) g.cycles(1);
    }
    g.cycles(3);
    if (done == 0u) {
        g.cycles(3);
        done = low_byte(co_await g.invoke(fn::fighter_control_try_technique_input_002B2AB0, at.technique, control.argument, 1));
        g.cycles(2);
        co_await g.loop(at.technique_done);
    }

    // Guardia, salvo que siga en la guardia justa.
    g.cycles(3);
    if (done == 0u) {
        g.cycles(2);
        const std::uint32_t action = g.read16(u32(co_await control.fighter(at.action)) + luchador::accion);
        clean::leave_in_v1(c, action);
        g.cycles(4);
        if (action != accion_luchador::guardia_justa) {
            const bool blocked = control.blocked(control_peleador::guardia_bloqueada);
            g.cycles(3);
            if (blocked) {
                g.cycles(1);
            } else {
                g.cycles(3);
                const bool guards = co_await control.ask_pad(button::kGuardHeld, at.guard.held) != 0u;
                g.cycles(2);
                if (guards) {
                    g.cycles(2);
                    const std::uint64_t fighter = co_await control.fighter(at.guard.fighter);
                    g.cycles(3);
                    const std::uint64_t just_pressed = co_await control.ask_pad(button::kGuardPressed, at.guard.pressed);
                    g.cycles(4);
                    co_await enter_guard(g, at.guard.enter, fighter, just_pressed);
                    g.cycles(2);
                    done = 1u;
                } else {
                    // Boton suelto: vuelve a quieto, pero no antes de dato::guardia_tiempo_minimo.
                    g.cycles(2);
                    const std::uint32_t current = g.read16(u32(co_await control.fighter(at.idle_action)) + luchador::accion);
                    const std::uint32_t idle = g.read16(reg(c, gp) - gp_::valor_accion_quieto_guardia);
                    clean::leave_in_v1(c, idle);
                    g.cycles(4);
                    if (current != idle) {
                        g.cycles(2);
                        const Float time = g.read_float(u32(co_await control.fighter(at.idle_time)) + luchador::tiempo_accion);
                        const Float shortest = g.read_float(dato::guardia_tiempo_minimo);
                        clean::leave_in_f0(c, shortest);
                        const bool too_soon = clean::less(c, time, shortest);
                        g.cycles(6);
                        if (!too_soon) {
                            g.cycles(2);
                            const std::uint64_t fighter = co_await control.fighter(at.idle_fighter);
                            g.cycles(5);
                            co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, at.idle_enter, fighter, 0, kBlend);
                            done = 1u;
                            g.cycles(1);
                        }
                    }
                }
                g.cycles(2);
                co_await g.loop(at.guard_done);
            }
            g.cycles(2);
        }
        co_await g.loop(at.done);
    }

    if constexpr (moves) {
        const bool circles = g.read8(clean::current_combat(c) + combate::sin_entrada) != 0u;
        g.cycles(4);
        if (circles) {
            // Con combate::sin_entrada: sin rival se queda quieto, y con rival camina alrededor.
            g.cycles(2);
            const bool has_rival = g.read32(u32(co_await control.fighter(0x002B2A48u)) + luchador::rival) != 0u;
            g.cycles(3);
            if (!has_rival) {
                g.cycles(2);
                const std::uint64_t fighter = co_await control.fighter(0x002B2A78u);
                g.cycles(5);
                co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x002B2A8Cu, fighter, 0, kBlend);
                g.cycles(2);
                done = 1u;
                co_await g.loop(0x002B2A54u);
            }
            g.cycles(3);
            if (done == 0u) {
                g.cycles(2);
                done = low_byte(co_await control.run(fn::fighter_control_try_step_input_002B2EB0, 0x002B2A68u));
                g.cycles(2);
            }
            co_await g.loop(0x002B2918u);
        } else {
            g.cycles(3);
            if (done == 0u) {
                g.cycles(2);
                done = low_byte(co_await control.run(fn::player_control_free_move_002B3260, 0x002B2914u));
                g.cycles(1);
            }
        }
    }
    g.cycles(7);
    co_return done;
}

// fighter_control_guard_or_idle_input_002B2250(a0 = control): cubierto: aura, tecnica, seguir cubierto o soltar la guardia. Devuelve 1 si hizo algo.
// MOD-HOOK: soltar la guardia: dato::guardia_tiempo_minimo (10 cuadros) es lo menos que dura. Lo miran igual el jugador y la maquina.
Task fighter_control_guard_or_idle_input_002B2250(Guest &g) {
    return guard_or_idle<false>(g);
}
// fighter_control_handle_aura_guard_idle_002B28A0(a0 = control): quieto o en la guardia justa: embestida, aura, tecnica, guardia y, si no hizo nada de eso, moverse.
// MOD-HOOK: prioridad de lo que se puede hacer de pie: el orden de los pasos de guard_or_idle. El primero que sale anula los demas.
Task fighter_control_handle_aura_guard_idle_002B28A0(Guest &g) {
    return guard_or_idle<true>(g);
}

// Embestida, guardia y tecnica, que es lo que se puede hacer durante un paso o caminando. Si no sale ninguna, sigue moviendose: por pasos alrededor del
// rival o, con `walks`, libre.
struct GuardThenMoveReturns {
    std::uint32_t dash;
    GuardReturns guard;
    std::uint32_t entered, guard_done, technique, technique_done, move, move_done;
};
constexpr GuardThenMoveReturns kGuardThenStep{0x002B26D8u, {0x002B2724u, 0x002B273Cu, 0x002B2748u, 0x002B2758u}, 0x002B272Cu, 0x002B26F4u, 0x002B276Cu,
                                              0x002B2704u, 0x002B277Cu, 0x002B2710u};
constexpr GuardThenMoveReturns kGuardThenWalk{0x002B27B8u, {0x002B2804u, 0x002B281Cu, 0x002B2828u, 0x002B2838u}, 0x002B280Cu, 0x002B27D4u, 0x002B284Cu,
                                              0x002B27E4u, 0x002B285Cu, 0x002B27F0u};
template <bool walks> Task guard_then_move(Guest &g) {
    static constexpr const GuardThenMoveReturns &at = walks ? kGuardThenWalk : kGuardThenStep;
    constexpr Float kFullSpeed{f32(1.0f)};
    const Control control{g, g.arg(0)};

    g.cycles(6);
    std::uint64_t done = low_byte(co_await control.run(fn::fighter_control_try_dash_input_002B2CE0, at.dash));
    g.cycles(3);
    if (done == 0u) {
        const bool blocked = control.blocked(control_peleador::guardia_bloqueada);
        g.cycles(3);
        if (blocked) {
            g.cycles(1);
        } else {
            g.cycles(3);
            const bool guards = co_await control.ask_pad(button::kGuardHeld, at.guard.held) != 0u;
            g.cycles(2);
            if (guards) {
                g.cycles(2);
                const std::uint64_t fighter = co_await control.fighter(at.guard.fighter);
                g.cycles(3);
                const std::uint64_t just_pressed = co_await control.ask_pad(button::kGuardPressed, at.guard.pressed);
                g.cycles(4);
                co_await enter_guard(g, at.guard.enter, fighter, just_pressed);
                g.cycles(2);
                done = 1u;
                co_await g.loop(at.entered);
            }
            g.cycles(2);
            co_await g.loop(at.guard_done);
        }
        g.cycles(1);
    }
    g.cycles(3);
    if (done == 0u) {
        g.cycles(3);
        done = low_byte(co_await g.invoke(fn::fighter_control_try_technique_input_002B2AB0, at.technique, control.argument, 1));
        g.cycles(2);
        co_await g.loop(at.technique_done);
    }

    // Moverse no cuenta como haber hecho algo: la respuesta sigue en 0.
    g.cycles(3);
    if (done == 0u) {
        g.cycles(2);
        if constexpr (walks) {
            const bool changed = low_byte(co_await control.run(fn::player_control_free_move_002B3260, at.move)) != 0u;
            g.cycles(3);
            if (!changed) {
                g.cycles(4);
                co_await g.invoke(fn::fighter_control_apply_camera_relative_move_002B30E0, 0x002B2878u, control.argument, kFullSpeed);
                g.cycles(2);
            }
        } else {
            co_await control.run(fn::fighter_control_try_step_input_002B2EB0, at.move);
            g.cycles(2);
        }
        co_await g.loop(at.move_done);
    }
    g.cycles(7);
    co_return done;
}

// fighter_control_guard_and_step_input_002B26C0(a0 = control): durante un paso alrededor del rival (0x103 a 0x106). Devuelve 1 si embistio, se cubrio o saco una tecnica.
// MOD-HOOK: con que se corta un paso: el orden de guard_then_move. Los pasos los elige fighter_control_try_step_input_002B2EB0.
Task fighter_control_guard_and_step_input_002B26C0(Guest &g) {
    return guard_then_move<false>(g);
}
// fighter_control_guard_and_move_input_002B27A0(a0 = control): igual, caminando o corriendo libre (0x101 y 0x102): si no cambia de accion, gira hacia la palanca.
Task fighter_control_guard_and_move_input_002B27A0(Guest &g) {
    return guard_then_move<true>(g);
}


// ---- La embestida y la carrera ----

// Que se puede hacer durante la embestida y la carrera depende de luchador::tiempo_accion: la guardia recien desde dato::embestida_cuadros_sin_guardia (20
// cuadros) y, en la embestida, la tecnica solo antes de dato::umbral_tiempo_accion_corto (24).

// fighter_control_handle_run_input_chain_002B2530(a0 = control): durante una embestida: otra embestida, guardia, seguir en carrera si el boton sigue apretado,
// o una tecnica. Devuelve 1 si hizo algo.
// MOD-HOOK: entrada a la carrera: exige haber embestido hacia adelante y mas de dato::embestida_cuadros_hasta_carrera (10), tanto de accion como de boton
// MOD-HOOK: sostenido. Tecnica de la embestida (0x801): cuanto dura la oportunidad lo dice dato::umbral_tiempo_accion_corto.
Task fighter_control_handle_run_input_chain_002B2530(Guest &g) {
    const Control control{g, g.arg(0)};
    std::uint64_t done = 0u;  // distinto de 0: ya hizo algo en este cuadro

    g.cycles(7);
    const bool dashed = co_await control.run(fn::fighter_control_try_dash_input_002B2CE0, 0x002B254Cu) != 0u;
    g.cycles(dashed ? 3 : 2);
    if (dashed) done = 1u;

    g.cycles(2);
    std::uint64_t fighter = co_await control.fighter(0x002B2560u);
    g.cycles(2);
    const bool can_guard = co_await g.invoke(fn::fighter_action_past_first_frames_0029C120, 0x002B2568u, fighter) != 0u;
    g.cycles(2);
    if (can_guard) {
        g.cycles(3);
        if (done == 0u) {
            const bool blocked = control.blocked(control_peleador::guardia_bloqueada);
            g.cycles(3);
            if (blocked) {
                g.cycles(1);
            } else {
                g.cycles(3);
                const bool guards = co_await control.ask_pad(button::kGuardHeld, 0x002B265Cu) != 0u;
                g.cycles(2);
                if (guards) {
                    g.cycles(2);
                    fighter = co_await control.fighter(0x002B2674u);
                    g.cycles(3);
                    const std::uint64_t just_pressed = co_await control.ask_pad(button::kGuardPressed, 0x002B2680u);
                    g.cycles(4);
                    co_await enter_guard(g, 0x002B2690u, fighter, just_pressed);
                    g.cycles(2);
                    done = 1u;
                    co_await g.loop(0x002B2664u);
                }
                g.cycles(2);
                co_await g.loop(0x002B258Cu);
            }
            g.cycles(1);
        }
    }

    // El boton de la embestida sigue apretado: pasa a la carrera.
    g.cycles(3);
    if (done == 0u) {
        g.cycles(2);
        fighter = co_await control.fighter(0x002B25A4u);
        g.cycles(2);
        const bool long_enough = co_await g.invoke(fn::fighter_dash_can_become_run_0029C2C0, 0x002B25ACu, fighter) != 0u;
        g.cycles(2);
        if (long_enough) {
            g.cycles(2);
            const std::uint32_t held_time = u16(co_await control.ask_pad(fn::fighter_input_get_binding_14_level_002AAF50, 0x002B25BCu));
            const bool runs = g.read16(dato::embestida_cuadros_hasta_carrera) < held_time;
            g.cycles(6);
            if (runs) {
                g.cycles(2);
                fighter = co_await control.fighter(0x002B25DCu);
                g.cycles(2);
                co_await g.invoke(fn::fighter_enter_run_010B_0029BF40, 0x002B25E4u, fighter);
                done = 1u;
                g.cycles(1);
            }
        }
    }

    // Tecnica: las de siempre y, con el boton solo, la de la embestida.
    g.cycles(2);
    fighter = co_await control.fighter(0x002B25F0u);
    g.cycles(2);
    const bool still_early = co_await g.invoke(fn::fighter_action_is_early_0029C1F0, 0x002B25F8u, fighter) != 0u;
    g.cycles(2);
    if (still_early) {
        g.cycles(3);
        if (done == 0u) {
            g.cycles(3);
            done = low_byte(co_await g.invoke(fn::fighter_control_try_technique_input_002B2AB0, 0x002B26A4u, control.argument, 0));
            g.cycles(2);
            co_await g.loop(0x002B260Cu);
        }
        g.cycles(3);
        if (done == 0u) {
            g.cycles(2);
            const bool asked = co_await control.ask_pad(button::kTechniquePressed, 0x002B2620u) != 0u;
            g.cycles(2);
            if (asked) {
                g.cycles(3);
                fighter = co_await control.fighter(0x002B2634u);
                g.cycles(4);
                co_await g.invoke(fn::fighter_enter_technique_00295510, 0x002B2644u, fighter, accion_luchador::tecnica_1);
                done = 1u;
                g.cycles(1);
            }
        }
    }
    g.cycles(7);
    co_return done;
}

// fighter_control_handle_run_stop_input_002B23D0(a0 = control): durante la carrera y la frenada: otra embestida, guardia, una tecnica, o frenar si se solto el boton.
// Devuelve 1 si hizo algo.
// MOD-HOOK: frenada: se frena al soltar el boton de la embestida. Para que la carrera termine sola, preguntar aca por luchador::tiempo_accion.
Task fighter_control_handle_run_stop_input_002B23D0(Guest &g) {
    const Control control{g, g.arg(0)};
    std::uint64_t done = 0u;  // distinto de 0: ya hizo algo en este cuadro

    g.cycles(7);
    const bool dashed = co_await control.run(fn::fighter_control_try_dash_input_002B2CE0, 0x002B23ECu) != 0u;
    g.cycles(dashed ? 3 : 2);
    if (dashed) done = 1u;

    g.cycles(2);
    std::uint64_t fighter = co_await control.fighter(0x002B2400u);
    g.cycles(2);
    const bool can_guard = co_await g.invoke(fn::fighter_action_past_first_frames_0029C120, 0x002B2408u, fighter) != 0u;
    g.cycles(2);
    if (can_guard) {
        g.cycles(3);
        if (done == 0u) {
            const bool blocked = control.blocked(control_peleador::guardia_bloqueada);
            g.cycles(3);
            if (blocked) {
                g.cycles(1);
            } else {
                g.cycles(3);
                const bool guards = co_await control.ask_pad(button::kGuardHeld, 0x002B2468u) != 0u;
                g.cycles(2);
                if (guards) {
                    g.cycles(2);
                    fighter = co_await control.fighter(0x002B2480u);
                    g.cycles(3);
                    const std::uint64_t just_pressed = co_await control.ask_pad(button::kGuardPressed, 0x002B248Cu);
                    g.cycles(4);
                    co_await enter_guard(g, 0x002B249Cu, fighter, just_pressed);
                    g.cycles(2);
                    done = 1u;
                    co_await g.loop(0x002B2470u);
                }
                g.cycles(2);
                co_await g.loop(0x002B242Cu);
            }
            g.cycles(1);
        }
    }

    // Tecnica: las de siempre y, con el boton solo, la de la carrera.
    g.cycles(3);
    if (done == 0u) {
        g.cycles(3);
        done = low_byte(co_await g.invoke(fn::fighter_control_try_technique_input_002B2AB0, 0x002B24B0u, control.argument, 0));
        g.cycles(2);
        co_await g.loop(0x002B243Cu);
    }
    g.cycles(3);
    if (done == 0u) {
        g.cycles(2);
        const bool asked = co_await control.ask_pad(button::kTechniquePressed, 0x002B24C0u) != 0u;
        g.cycles(2);
        if (asked) {
            g.cycles(3);
            fighter = co_await control.fighter(0x002B24D4u);
            g.cycles(4);
            co_await g.invoke(fn::fighter_enter_technique_00295510, 0x002B24E4u, fighter, accion_luchador::tecnica_1);
            g.cycles(2);
            done = 1u;
        }
        co_await g.loop(0x002B2448u);
    }

    // Boton suelto: frena.
    g.cycles(3);
    if (done == 0u) {
        g.cycles(2);
        const bool keeps_running = low_byte(co_await control.ask_pad(button::kDashHeld, 0x002B24F4u)) != 0u;
        g.cycles(3);
        if (!keeps_running) {
            g.cycles(2);
            fighter = co_await control.fighter(0x002B2508u);
            g.cycles(2);
            co_await g.invoke(fn::fighter_enter_run_stop_010C_0029BAF0, 0x002B2510u, fighter);
            g.cycles(2);
            done = 1u;
        }
        co_await g.loop(0x002B2454u);
    }
    g.cycles(7);
    co_return done;
}

// fighter_control_try_enter_revive_002B1B30(a0 = control): durante la accion 0xF01, lo unico que se puede hacer es resucitar. Devuelve 1 si resucito.
// MOD-HOOK: entrada a resucitar: sin la guardia, los dos botones apretados y por lo menos uno recien apretado; el luchador tiene que tener
// MOD-HOOK: luchador::puede_resucitar. La misma condicion esta en fighter_control_process_input_002B3380: si se cambia una, cambiar la otra.
Task fighter_control_try_enter_revive_002B1B30(Guest &g) {
    const Control control{g, g.arg(0)};
    const bool blocked = control.blocked(control_peleador::control_bloqueado);
    g.cycles(7);
    if (blocked) {
        g.cycles(7);
        co_return 0u;
    }
    g.cycles(2);
    const bool can_revive = g.read8(u32(co_await control.fighter(0x002B1B60u)) + luchador::puede_resucitar) != 0u;
    g.cycles(3);
    std::uint64_t revived = 0u;
    if (can_revive) {
        g.cycles(3);
        const bool guarding = low_byte(co_await control.ask_pad(button::kGuardHeld, 0x002B1B80u)) != 0u;
        g.cycles(3);
        if (!guarding) {
            g.cycles(2);
            bool asked = co_await control.ask_pad(button::kRevive1Pressed, 0x002B1B9Cu) != 0u;
            g.cycles(2);
            if (!asked) {
                g.cycles(2);
                asked = co_await control.ask_pad(button::kRevive2Pressed, 0x002B1BACu) != 0u;
                g.cycles(2);
            }
            if (asked) {
                g.cycles(2);
                asked = co_await control.ask_pad(button::kRevive1Held, 0x002B1BBCu) != 0u;
                g.cycles(2);
            }
            if (asked) {
                g.cycles(2);
                asked = co_await control.ask_pad(button::kRevive2Held, 0x002B1BCCu) != 0u;
                g.cycles(2);
            }
            if (asked) {
                g.cycles(2);
                const std::uint64_t fighter = co_await control.fighter(0x002B1BDCu);
                g.cycles(3);
                revived = low_byte(co_await g.invoke(fn::fighter_enter_revive_0901_00294800, 0x002B1BE8u, fighter, 0));
                g.cycles(2);
            }
            co_await g.loop(0x002B1B8Cu);
        }
    }
    g.cycles(2);
    co_await g.loop(0x002B1B50u);
    g.cycles(6);
    co_return revived;
}

// fighter_control_try_enter_idle_002B1E60(a0 = control): cargando cosmo (accion aura_cosmo). Al soltar los dos botones vuelve a quieto, pero no antes de
// dato::umbral_tiempo_accion (20 cuadros). Devuelve siempre 0.
// MOD-HOOK: cuando se deja de cargar cosmo: ese tiempo minimo y la mezcla con la que vuelve a quieto, dato::mezcla_reposo_ia (8 cuadros).
Task fighter_control_try_enter_idle_002B1E60(Guest &g) {
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    g.cycles(5);
    const std::uint64_t charging = co_await control.fighter(0x002B1E74u);
    g.cycles(2);
    const bool can_stop = co_await g.invoke(fn::fighter_action_time_reaches_minimum_002950D0, 0x002B1E7Cu, charging) != 0u;
    g.cycles(2);
    if (can_stop) {
        g.cycles(2);
        const Float pushed = (co_await control.ask_pad(fn::fighter_check_input_level_reaches_13_002A9B10, 0x002B1E94u)).f0;  // 0 = ninguno de los dos botones
        const bool released = clean::equal(c, clean::kZero, pushed);
        g.cycles(5);
        if (released) {
            g.cycles(2);
            const std::uint64_t fighter = co_await control.fighter(0x002B1EB0u);
            const Float blend = Guest::from_int(g.read16(dato::mezcla_reposo_ia));
            g.cycles(10);
            co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x002B1EF4u, fighter, 0, blend);
            g.cycles(2);
        }
        co_await g.loop(0x002B1E84u);
    }
    g.cycles(6);
    co_return 0u;
}

// fighter_control_apply_camera_relative_move_002B30E0(a0 = control, f12 = cuanto girar): gira al luchador hacia donde apunta la palanca vista desde la camara:
// arriba es alejarse de ella. Solo gira; el que avanza es el movimiento de la accion.
// MOD-HOOK: movimiento libre relativo a la camara: kDeadZone es cuanto hay que mover la palanca para que cuente. El giro de este cuadro lo pone quien llama
// MOD-HOOK: (1,0 = de una vez, como en la embestida sin rival). Para controles fijos, reemplazar `camera_angle` por un angulo constante.
Task fighter_control_apply_camera_relative_move_002B30E0(Guest &g) {
    constexpr Float kDeadZone{f32(0.1f)}, kZero{f32(0.0f)}, kOne{f32(1.0f)}, kHalfTurn{f32(3.14159274f)};
    // En la pila. Un angulo son dos palabras: el valor y su tabla virtual, con un metodo que lo guarda entre -pi y pi.
    constexpr std::uint32_t kForward = 48u, kTurned = 64u, kDirection = 80u, kCamera = 96u, kFinalAngle = 168u, kStickAngle = 176u, kCameraAngle = 184u;
    constexpr std::uint32_t kStick = 192u, kStickAmount = 196u, kDirectionZ = 200u, kDirectionX = 204u;
    constexpr std::uint32_t kAngleTable = dato::tv_angulo, kAngleTableAt = 4u, kSetAngle = 12u;
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    const Float amount{c.f[12]};
    const std::uint32_t frame = reg(c, sp);

    g.cycles(9);
    co_await g.invoke(fn::fighter_read_stick_or_dpad_vector_002AAAE0, 0x002B3104u, frame + kStick, control.pad());  // (angulo, cuanto)
    clean::leave_in_v1(c, word(kDeadZone.bits));
    clean::leave_in_f0(c, kDeadZone);
    const bool still = clean::less_or_equal(c, g.read_float(frame + kStickAmount), kDeadZone);
    g.cycles(8);
    if (!still) {
        // Hacia donde mira la camara: su matriz sin la posicion, aplicada a (0, 0, 1), y sin altura.
        const std::uint32_t camera = g.read32(clean::current_combat(c) + combate::camara);
        g.cycles(4);
        co_await g.invoke(fn::mat4_copy_002A9FD0, 0x002B313Cu, frame + kCamera, camera);
        g.cycles(2);
        const std::uint64_t position = co_await g.invoke(fn::get_address_at_offset_48_00145530, 0x002B3144u, frame + kCamera);
        g.cycles(2);
        co_await g.invoke(fn::vec4_set_origin_00145500, 0x002B314Cu, position);
        g.cycles(7);
        const std::uint64_t forward = co_await g.invoke(fn::op_set_vec4_components_from_floats_0013B800, 0x002B3168u, frame + kForward, kZero, kZero, kOne, kOne);
        g.cycles(4);
        co_await g.invoke(fn::vec4_transform_mat4_003239D0, 0x002B3178u, frame + kTurned, forward, frame + kCamera);
        g.cycles(3);
        co_await g.invoke(fn::vec4_copy_001FD0B0, 0x002B3184u, frame + kDirection, frame + kTurned);
        g.cycles(3);
        co_await g.invoke(fn::copy_float_to_offset_4_002A9FC0, 0x002B3190u, frame + kDirection, reg(c, gp) - gp_::direccion_camara_altura);
        g.cycles(2);
        co_await g.invoke(fn::vec3_normalize_and_return_002A9F90, 0x002B3198u, frame + kDirection);  // la normaliza
        g.cycles(2);
        g.write_float(frame + kDirectionZ, (co_await g.invoke(fn::get_float_at_8_00194870, 0x002B31A0u, frame + kDirection)).f0);
        g.cycles(3);
        g.write_float(frame + kDirectionX, (co_await g.invoke(fn::get_float_at_0_00194890, 0x002B31ACu, frame + kDirection)).f0);
        g.cycles(6);
        const Float camera_angle = (co_await g.invoke(fn::compute_signed_angle_between_2d_points_002A9E10, 0x002B31C4u, reg(c, gp) - gp_::angulo_origen_x,
                                                      reg(c, gp) - gp_::angulo_origen_z, frame + kDirectionX, frame + kDirectionZ)).f0;

        // Angulo final = angulo de la camara + media vuelta + angulo de la palanca.
        g.cycles(6);
        co_await g.invoke(fn::angle_construct_002A9DD0, 0x002B31DCu, frame + kCameraAngle, g.add(kHalfTurn, camera_angle));
        const std::uint32_t set_angle = g.read32(kAngleTable + kSetAngle);
        g.write32(frame + kStickAngle + kAngleTableAt, kAngleTable);
        g.cycles(8);
        co_await g.invoke(set_angle, 0x002B31FCu, frame + kStickAngle, g.read_float(frame + kStick));
        g.write32(frame + kFinalAngle + kAngleTableAt, kAngleTable);
        const Float target = g.add(g.read_float(frame + kCameraAngle), g.read_float(frame + kStickAngle));
        g.cycles(10);
        co_await g.invoke(set_angle, 0x002B3224u, frame + kFinalAngle, target);
        g.cycles(2);
        const std::uint64_t fighter = co_await control.fighter(0x002B322Cu);
        g.cycles(4);
        co_await g.invoke(fn::fighter_turn_angle_and_rebuild_matrix_0029F570, 0x002B323Cu, fighter, frame + kFinalAngle, amount);
        g.cycles(2);
        co_await g.loop(0x002B3124u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// Las dos funciones que siguen destruyen un control en dos pasos, como lo escribe el compilador: primero con las tablas virtuales del tipo del objeto y
// despues con las de su base. Cada paso llama a "soltar" con la tabla de ese paso.
struct ControlTables {
    std::uint32_t own, base_1, base_2;  // para +56, +20 y +36
};
constexpr ControlTables kBaseControl{dato::tv_tarea_control_luchador, dato::tv_tarea_control_luchador_base_1, dato::tv_tarea_control};
constexpr ControlTables kOrdersControl{dato::tv_tarea_control_por_pedidos, dato::tv_tarea_control_por_pedidos_base_1, dato::tv_tarea_control_por_pedidos_base_2};
constexpr ControlTables kPlayerControl{dato::tv_control_peleador, dato::tv_control_peleador_base_1, dato::tv_control_peleador_base_2};

void set_tables(Guest &g, std::uint32_t object, const ControlTables &tables) {
    g.write32(object + tarea_control_luchador::tabla_virtual, tables.own);
    g.write32(object + tarea_control_luchador::tabla_virtual_secundaria, tables.base_1);
    g.write32(object + tarea_control_luchador::tabla_virtual_terciaria, tables.base_2);
}
// Pone las tres tablas y devuelve el metodo "soltar" de esa clase.
std::uint32_t become(Guest &g, std::uint32_t object, const ControlTables &tables) {
    constexpr std::uint32_t kRelease = 180u;
    set_tables(g, object, tables);
    return g.read32(tables.own + kRelease);
}
// a1 de un destructor: con un valor positivo tambien se libera la memoria.
bool frees_memory(std::uint64_t flags) { return i16(flags) > 0; }

// fighter_control_destroy_task_002B1750(a0 = control por guion, a1 = 1 si se libera la memoria): destruye el control que atiende pedidos en vez de un mando.
// Devuelve a0.
Task fighter_control_destroy_task_002B1750(Guest &g) {
    const std::uint64_t object = g.arg(0), flags = g.arg(1);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t release = become(g, u32(object), kOrdersControl);
        g.cycles(13);
        co_await g.invoke(release, 0x002B17A0u, object);
        g.cycles(2);
        const std::uint32_t release_base = become(g, u32(object), kBaseControl);
        g.cycles(13);
        co_await g.invoke(release_base, 0x002B17DCu, object);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x002B17E8u, object, 0);
        g.cycles(4);
        if (frees_memory(flags)) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002B1800u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// fighter_control_destroy_with_member_80_002B1A40(a0 = control de un jugador, a1 = 1 si se libera la memoria): igual, y en el medio destruye el historial del
// mando que lleva adentro. Devuelve a0.
Task fighter_control_destroy_with_member_80_002B1A40(Guest &g) {
    constexpr std::uint32_t kHistoryTableAt = 204u;
    const std::uint64_t object = g.arg(0), flags = g.arg(1);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t release = become(g, u32(object), kPlayerControl);
        g.cycles(13);
        co_await g.invoke(release, 0x002B1A90u, object);
        g.write32(object + kHistoryTableAt, dato::tv_historial_entradas);
        g.cycles(7);
        co_await g.invoke(fn::fighter_control_empty_member_destroy_0028FB60, 0x002B1B14u, u32(object) + control_peleador::historial_entradas);
        g.cycles(2);
        co_await g.loop(0x002B1A9Cu);
        g.cycles(2);
        const std::uint32_t release_base = become(g, u32(object), kBaseControl);
        g.cycles(13);
        co_await g.invoke(release_base, 0x002B1AD8u, object);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x002B1AE4u, object, 0);
        g.cycles(4);
        if (frees_memory(flags)) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x002B1AFCu, object);
        }
    }
    g.cycles(7);
    co_return object;
}

// fighter_control_destroy_base_0027AE20(a0 = control, a1 = 1 si se libera la memoria): el de la base de todos los controles (control_construct_base_002B16B0): un solo paso. Devuelve a0.
Task fighter_control_destroy_base_0027AE20(Guest &g) {
    const std::uint64_t object = g.arg(0), flags = g.arg(1);
    g.cycles(7);
    if (object != 0u) {
        const std::uint32_t release = become(g, u32(object), kBaseControl);
        g.cycles(13);
        co_await g.invoke(release, 0x0027AE70u, object);
        g.cycles(3);
        co_await g.invoke(fn::task_destruct_00136DC0, 0x0027AE7Cu, object, 0);
        g.cycles(4);
        if (frees_memory(flags)) {
            g.cycles(2);
            co_await g.invoke(fn::operator_delete_00100400, 0x0027AE94u, object);
        }
    }
    g.cycles(6);
    co_return object;
}

// fighter_control_consume_pending_event_002B1860(a0 = control por pedidos, a1 = numero de evento, a2 = pedido, a3 = donde dejar el comando): contesta un
// pedido de un guion de golpe o de tecnica cuando no hay un mando detras. Lo que se contesta lo dejo anotado antes otra parte del juego, y al contestarlo se
// borra. Con el pedido 11, el comando anotado; con otro, si el evento anotado es ese; con el 13, nada. Devuelve 1 si habia algo.
// La version del jugador es fighter_control_check_command_request_002B2030.
// MOD-HOOK: que hace sin mando un luchador al encadenar golpes: control_eventos_base::accion_pendiente (1 y 2: los dos botones de `command`) y
// MOD-HOOK: control_eventos_base::evento_pendiente (0xFFFF = ninguno). Con anotarlos alcanza: el guion los pide solo.
Task fighter_control_consume_pending_event_002B1860(Guest &g) {
    constexpr std::uint32_t kKind = 2u, kAnyCommand = 11u, kNothing = 13u;  // en el pedido, que clase es
    constexpr std::uint32_t kNoEvent = 0xFFFFu, kFirstNoted = 1u, kSecondNoted = 2u;
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    const std::uint32_t event = u16(g.arg(1)), request = u32(g.arg(2)), out = u32(g.arg(3));

    g.cycles(13);
    const bool accepts = co_await control.run(fn::fighter_control_can_accept_input_002B14F0, 0x002B1894u) != 0u;
    g.cycles(2);
    if (!accepts) {
        g.cycles(9);
        co_return 0u;
    }
    bool answered = false;
    const std::uint32_t kind = g.read16(request + kKind);
    clean::leave_in_v1(c, kind);
    g.cycles(4);
    if (kind == kAnyCommand) {
        const std::uint32_t noted = g.read16(control.field(control_eventos_base::accion_pendiente));
        clean::leave_in_v1(c, noted);
        const std::uint32_t code = noted == kSecondNoted ? command::kButton2 : noted == kFirstNoted ? command::kButton1 : 0u;
        g.cycles(noted == kSecondNoted ? 10 : 14);
        answered = code != 0u;
        if (answered) {
            g.write32(out, code);
            g.write16(control.field(control_eventos_base::accion_pendiente), 0u);
            g.cycles(3);
        }
    } else if (kind != kNothing) {
        const std::uint64_t noted = word(u32(i32(i16(g.read16(control.field(control_eventos_base::evento_pendiente))))));
        clean::leave_in_v1(c, noted);
        g.cycles(6);
        if (i64(noted) >= 0) {
            g.cycles(3);
            answered = noted == event;
            if (answered) {
                g.write16(control.field(control_eventos_base::evento_pendiente), kNoEvent);
                g.cycles(4);
            }
        }
    }
    g.cycles(9);
    co_return answered ? 1u : 0u;
}

// player_control_free_move_002B3260(a0 = control): lo que pide la palanca sola: suelta, vuelve a quieto; apenas inclinada, camina; a fondo, corre
// libre. Devuelve 1 si cambio de accion. Soltarla no corta la guardia justa.
// MOD-HOOK: control del movimiento libre: que accion corresponde a cada inclinacion de la palanca. dato::umbral_palanca (0,8) separa caminar de correr: con 0
// MOD-HOOK: corre siempre; con mas de 1, camina siempre. Hacia donde va lo pone fighter_control_apply_camera_relative_move_002B30E0.
Task player_control_free_move_002B3260(Guest &g) {
    constexpr std::uint32_t kDirection = 56u, kPushed = 60u;  // en la pila: hacia donde apunta la palanca y cuanto
    constexpr Float kBlend{f32(4.0f)};
    // Los puntos de retorno del original para caminar y para correr.
    struct Start {
        std::uint32_t looked, chosen, enter, entered;
        int end;
    };
    static constexpr Start kWalk{0x002B32B8u, 0x002B32D0u, fn::fighter_enter_walk_0101_0029DBF0, 0x002B32D8u, 9};
    static constexpr Start kRun{0x002B32E8u, 0x002B3300u, fn::fighter_enter_free_run_0102_0029D9A0, 0x002B3308u, 8};
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    const std::uint32_t frame = reg(c, sp);

    g.cycles(9);
    co_await g.invoke(fn::fighter_read_stick_or_dpad_vector_002AAAE0, 0x002B3284u, frame + kDirection, control.pad());
    const Float pushed = g.read_float(frame + kPushed);
    const bool released = clean::equal(c, clean::kZero, pushed);
    g.cycles(6);

    if (released) {
        g.cycles(2);
        std::uint32_t action = g.read16(co_await control.fighter(0x002B331Cu) + luchador::accion);
        g.cycles(4);
        bool stays = action == accion_luchador::guardia_justa;
        if (!stays) {
            g.cycles(2);
            action = g.read16(co_await control.fighter(0x002B3334u) + luchador::accion);
            stays = action == g.read16(reg(c, gp) - gp_::valor_accion_quieto_libre);
            g.cycles(4);
        }
        clean::leave_in_v1(c, action);
        if (!stays) {
            g.cycles(2);
            const std::uint64_t fighter = co_await control.fighter(0x002B334Cu);
            g.cycles(5);
            co_await g.invoke(fn::fighter_enter_idle_0100_0029DE50, 0x002B3360u, fighter, 0, kBlend);
            g.cycles(2);
        }
        co_await g.loop(0x002B330Cu);
        g.cycles(7);
        co_return stays ? 0u : 1u;
    }

    const bool walks = clean::less(c, pushed, g.read_float(dato::umbral_palanca));
    const Start &start = walks ? kWalk : kRun;
    g.cycles(7);
    const std::uint32_t action = g.read16(co_await control.fighter(start.looked) + luchador::accion);
    const bool already = action == g.read16(walks ? reg(c, gp) - gp_::valor_accion_caminar_libre : reg(c, gp) - gp_::valor_accion_correr_libre_palanca);
    clean::leave_in_v1(c, action);
    g.cycles(4);
    if (already) {
        g.cycles(7);
        co_return 0u;
    }
    g.cycles(2);
    const std::uint64_t fighter = co_await control.fighter(start.chosen);
    g.cycles(2);
    co_await g.invoke(start.enter, start.entered, fighter);
    g.cycles(start.end);
    co_return 1u;
}

// ---- Armar un control ----

// control_construct_base_002B16B0(a0 = objeto): lo que tienen todos los controles, del jugador o de la maquina: una tarea sin luchador y sin nada bloqueado. Devuelve el objeto.
Task control_construct_base_002B16B0(Guest &g) {
    constexpr std::uint32_t kTaskClass = 512u, kFlags = 5u;  // las cinco marcas de bloqueo, desde control_luchador_base::bloqueado
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    g.cycles(6);
    co_await g.invoke(fn::task_construct_00136ED0, 0x002B16C8u, object, kTaskClass);
    set_tables(g, u32(object), kBaseControl);
    clean::leave_in_v1(c, kBaseControl.base_2);
    g.write32(object + control_luchador_base::luchador, 0u);
    for (std::uint32_t i = 0u; i < kFlags; ++i) g.write8(object + control_luchador_base::bloqueado + i, 0u);
    g.cycles(20);
    co_return object;
}

// control_construct_for_orders_002B19B0(a0 = objeto): el control que atiende pedidos en vez de un mando. Sobre el se arma el de la maquina. Devuelve el objeto.
Task control_construct_for_orders_002B19B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t object = g.arg(0);
    g.cycles(5);
    co_await g.invoke(fn::control_construct_base_002B16B0, 0x002B19C4u, object);
    set_tables(g, u32(object), kOrdersControl);
    clean::leave_in_v1(c, kOrdersControl.base_2);
    g.cycles(14);
    co_return object;
}

// control_take_fighter_002B1670(a0 = control, a1 = luchador): desde ahora lo maneja este control. Avisa al control con su metodo kFighterTaken.
// MOD-HOOK: cambiar quien maneja a un luchador (jugador o maquina) en medio de la pelea: llamarla con el control nuevo.
Task control_take_fighter_002B1670(Guest &g) {
    constexpr std::uint32_t kWord72 = 72u, kFighterTaken = 188u;
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0), fighter = g.arg(1);
    g.write32(control + control_luchador_base::luchador, u32(fighter));
    g.write32(g.read32(control + control_luchador_base::luchador) + luchador::control, u32(control));
    g.write32(control + kWord72, 0u);
    const std::uint32_t taken = g.read32(g.read32(control + tarea_control_luchador::tabla_virtual) + kFighterTaken);
    g.cycles(10);
    co_await g.invoke(taken, 0x002B1698u, control, fighter);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// fighter_set_machine_level_002A6660(a0 = luchador, a1 = tres enteros de 16 bits): si lo maneja la maquina, le cambia los tres numeros con los que ai_choose_parameter_row_0033EF60 elige que
// tan bien pelea (el tercero no se sabe para que es). A un jugador no le hace nada: su control contesta 0.
Task fighter_set_machine_level_002A6660(Guest &g) {
    constexpr std::uint32_t kMachineMethod = 200u, kNumbers = 3u, kFirstNumber = 188u;  // el metodo del control que devuelve a la maquina, o 0
    Cpu &c = *g.c;
    const std::uint32_t control = g.read32(g.arg(0) + luchador::control), numbers = u32(g.arg(1));
    g.cycles(6);
    if (control != 0u) {
        const std::uint32_t get_machine = g.read32(g.read32(control + tarea_control_luchador::tabla_virtual) + kMachineMethod);
        g.cycles(4);
        const std::uint64_t machine = co_await g.invoke(get_machine, 0x002A6688u, control);
        g.cycles(2);
        if (machine != 0u) {
            std::uint32_t values[kNumbers];
            for (std::uint32_t i = 0u; i < kNumbers; ++i) values[i] = g.read16(numbers + 2u * i);
            for (std::uint32_t i = 0u; i < kNumbers; ++i) g.write16(machine + kFirstNumber + 2u * i, values[i]);
            clean::leave_in_v1(c, values[kNumbers - 1u]);
            g.cycles(6);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Tendido ----

// fighter_control_lying_input_002B1D90(a0 = control): con el luchador tendido, cada boton que se aprieta le acorta el tiempo que le falta en el piso (luchador::tiempo_tendido, entre 0 y
// dato::tiempo_tendido_maximo). En el disco acorta 0: apretar botones no sirve de nada. Devuelve 0.
// MOD-HOOK: levantarse antes apretando botones: dato::tendido_acorta_por_boton, en cuadros por cada vez que se aprieta (0 en el juego).
Task fighter_control_lying_input_002B1D90(Guest &g) {
    constexpr std::uint32_t kLeftInV1 = 0x00470000u;  // la mitad alta de esas dos direcciones, que el original deja en v1
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    g.cycles(5);
    const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x002B1DA4u);
    g.cycles(3);
    const std::uint64_t pressed = co_await g.invoke(fn::pad_get_pressed_0013B180, 0x002B1DB0u, pads, control.signed_pad());
    g.cycles(2);
    if (pressed != 0u) {
        g.cycles(2);
        const std::uint32_t left_at = u32(co_await control.fighter(0x002B1DC8u)) + luchador::tiempo_tendido;
        const Float left = g.sub(g.read_float(left_at), g.read_float(dato::tendido_acorta_por_boton)), most = g.read_float(dato::tiempo_tendido_maximo);
        const bool fits = clean::less_or_equal(c, left, most);
        clean::leave_in_v1(c, kLeftInV1);
        g.cycles(11);
        g.write_float(left_at, left);
        if (!fits) {
            g.cycles(2);
            g.write_float(left_at, most);
            co_await g.loop(0x002B1DF4u);
        }
        const bool negative = clean::less(c, g.read_float(left_at), clean::kZero);
        clean::leave_in_f0(c, clean::kZero);
        g.cycles(6);
        if (negative) {
            g.cycles(2);
            g.write_float(left_at, clean::kZero);
        }
        co_await g.loop(0x002B1DB8u);
    }
    g.cycles(6);
    co_return 0u;
}

// ---- Tomar y soltar un luchador ----

// player_control_construct_002B35F0(a0 = objeto): el control de un jugador, todavia sin mando ni luchador. Devuelve el objeto.
Task player_control_construct_002B35F0(Guest &g) {
    constexpr std::uint32_t kNoPad = 0xFFFFu;
    const std::uint64_t object = g.arg(0);
    g.cycles(5);
    co_await g.invoke(fn::control_construct_base_002B16B0, 0x002B3604u, object);
    set_tables(g, u32(object), kPlayerControl);
    g.write16(object + control_peleador::indice_mando, kNoPad);
    g.cycles(13);
    co_await g.invoke(fn::construct_install_method_table_at_124_0028FBD0, 0x002B3638u, u32(object) + control_peleador::historial_entradas);
    g.cycles(5);
    co_return object;
}

// player_control_take_fighter_002B35C0(a0 = control de un jugador, a1 = luchador, a2 = mando): desde ahora ese mando maneja a ese luchador. Empieza sin nada apretado.
// MOD-HOOK: que otro mando maneje a un luchador: llamarla con el numero de mando en a2.
Task player_control_take_fighter_002B35C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0), fighter = g.arg(1);
    g.write16(control + control_peleador::indice_mando, u32(g.arg(2)));
    g.cycles(6);
    co_await g.invoke(fn::control_take_fighter_002B1670, 0x002B35D8u, control, fighter);
    g.cycles(2);
    co_await g.invoke(fn::clear_halfword_buffer_and_half_120_0028FB70, 0x002B35E0u, u32(control) + control_peleador::historial_entradas);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// control_orders_take_fighter_002B1980(a0 = control por pedidos, a1 = luchador): lo mismo para el que atiende pedidos (y el de la maquina). Empieza sin ninguno pendiente.
Task control_orders_take_fighter_002B1980(Guest &g) {
    constexpr std::uint32_t kNoEvent = 0xFFFFu;
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0), fighter = g.arg(1);
    g.cycles(5);
    co_await g.invoke(fn::control_take_fighter_002B1670, 0x002B1994u, control, fighter);
    g.write16(control + control_eventos_base::evento_pendiente, kNoEvent);
    g.write16(control + control_eventos_base::accion_pendiente, 0u);
    clean::leave_in_v1(c, ~std::uint64_t{0});
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// control_release_fighter_002B1600(a0 = control): suelta a su luchador, que queda sin nadie que lo maneje. Si el control ya estaba andando como tarea, ademas la da de baja.
Task control_release_fighter_002B1600(Guest &g) {
    constexpr std::uint32_t kTaskState = 48u, kWaiting = 2u, kRunning = 3u;  // de la tarea
    Cpu &c = *g.c;
    const std::uint64_t control = g.arg(0);
    const std::uint32_t fighter = g.read32(control + control_luchador_base::luchador);
    g.cycles(5);
    if (fighter != 0u) {
        g.write32(fighter + luchador::control, 0u);
        g.write32(control + control_luchador_base::luchador, 0u);
        g.cycles(2);
    }
    const std::uint32_t state = g.read32(control + kTaskState);
    const bool waiting = state == kWaiting, listed = waiting || state == kRunning;
    clean::leave_in_v1(c, kRunning);
    g.cycles(waiting ? 6 : listed ? 9 : 10);
    if (listed) {
        g.cycles(2);
        co_await g.invoke(fn::call_136980_if_set_then_136cf0_00136940, 0x002B1654u, control);
        g.cycles(2);
        co_await g.loop(0x002B1644u);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// ---- Lo que contesta un jugador segun la accion en curso ----

// player_control_attack_input_002B2190(a0 = control): en medio de un ataque, lo corta con una embestida o con una tecnica, si el luchador ya puede encadenar. Devuelve 1 si hizo algo.
// MOD-HOOK: con que se puede cortar un golpe normal: las dos preguntas de aca, en ese orden.
Task player_control_attack_input_002B2190(Guest &g) {
    const Control control{g, g.arg(0)};
    std::uint64_t done = 0u;
    g.cycles(7);
    const std::uint64_t fighter = co_await control.fighter(0x002B21ACu);
    g.cycles(2);
    const bool can_chain = co_await g.invoke(fn::fighter_flags_set_and_action_is_attack_00296FA0, 0x002B21B4u, fighter) != 0u;
    g.cycles(2);
    if (can_chain) {
        g.cycles(2);
        done = low_byte(co_await control.run(fn::fighter_control_try_dash_input_002B2CE0, 0x002B21CCu));
        g.cycles(3);
        if (done == 0u) {
            g.cycles(3);
            done = low_byte(co_await g.invoke(fn::fighter_control_try_technique_input_002B2AB0, 0x002B21E4u, control.argument, 1));
            g.cycles(2);
        }
        co_await g.loop(0x002B21BCu);
    }
    g.cycles(7);
    co_return done;
}

// player_control_technique_1_input_002B1FC0(a0 = control): durante la tecnica 1, encadena con el boton de tecnica los golpes que siguen (fighter_match_commands_with_pad_masks_002A96D0).
// Devuelve 0.
Task player_control_technique_1_input_002B1FC0(Guest &g) {
    const Control control{g, g.arg(0)};
    const std::uint32_t pad = control.pad();
    g.cycles(5);
    const std::uint64_t fighter = co_await control.fighter(0x002B1FD4u);
    g.cycles(14);
    co_await g.invoke(fn::fighter_match_commands_with_pad_masks_002A96D0, 0x002B200Cu, fighter, pad, 0, 0, g.read16(clean::pad_row(pad) + clean::pad_column::kTechnique), 0);
    g.cycles(5);
    co_return 0u;
}

// player_control_technique_3_input_002B1F30(a0 = control): durante la tecnica 3, con cosmo de nivel 2 o mas y el boton sostenido mas de dato::tecnica_3_boton_sostenido cuadros (16), vale
// como si se hubiera acertado en la ventana del guion (fighter_hit_window_00295680). Devuelve 0.
// MOD-HOOK: que pide la version cargada de la tecnica 3: el nivel de cosmo y dato::tecnica_3_boton_sostenido.
Task player_control_technique_3_input_002B1F30(Guest &g) {
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    g.cycles(5);
    const std::uint64_t attacker = co_await control.fighter(0x002B1F44u);
    g.cycles(2);
    const bool enough_cosmo = co_await g.invoke(fn::fighter_cosmo_level_at_least_two_00295410, 0x002B1F4Cu, attacker) != 0u;
    g.cycles(2);
    if (enough_cosmo) {
        g.cycles(2);
        const std::uint32_t held = u16(co_await control.ask_pad(fn::fighter_get_max_held_button_value_002ABBD0, 0x002B1F64u));
        clean::leave_in_v1(c, held);
        g.cycles(6);
        if (held > g.read16(dato::tecnica_3_boton_sostenido)) {
            g.cycles(2);
            const std::uint64_t fighter = co_await control.fighter(0x002B1F84u);
            g.cycles(2);
            co_await g.invoke(fn::fighter_hit_window_with_event_1_002953F0, 0x002B1F8Cu, fighter);
            g.cycles(2);
        }
        co_await g.loop(0x002B1F54u);
    }
    g.cycles(6);
    co_return 0u;
}

// player_control_ask_recovery_002B1C60(a0 = control): al tocar el suelo, si el jugador pide recuperarse de pie: 1 o 2 segun cual de las dos (accion 0x410 o 0x411), 0 si no pide nada.
// Le pregunta fighter_try_ground_recovery_00298100.
// MOD-HOOK: con que se pide recuperarse al caer: los comandos que miran las dos funciones a las que llama, con el boton de la embestida.
Task player_control_ask_recovery_002B1C60(Guest &g) {
    constexpr std::uint32_t kFirst = 1u, kSecond = 2u;
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    g.cycles(5);
    std::uint64_t fighter = co_await control.fighter(0x002B1C74u);
    g.cycles(3);
    const bool first = co_await g.invoke(fn::control_scan_order_14_second_form_002AADF0, 0x002B1C80u, fighter, control.pad()) != 0u;
    g.cycles(4);
    if (first) {
        g.cycles(4);
        co_return kFirst;
    }
    fighter = co_await control.fighter(0x002B1C98u);
    g.cycles(3);
    const bool second = co_await g.invoke(fn::control_scan_order_14_first_form_002AAD90, 0x002B1CA4u, fighter, control.pad()) != 0u;
    clean::leave_in_v1(c, second ? kSecond : 0u);
    g.cycles(7);
    co_return second ? kSecond : 0u;
}

// player_control_vibrate_002B1C00(a0 = control, a1 = fuerza, f12 = cuadros): hace vibrar el mando de ese jugador.
// MOD-HOOK: apagar o cambiar la vibracion de la pelea: aca pasa toda la que pide un luchador.
Task player_control_vibrate_002B1C00(Guest &g) {
    Cpu &c = *g.c;
    const Control control{g, g.arg(0)};
    const std::uint64_t strength = g.arg(1);
    const Float frames{c.f[12]};
    g.cycles(9);
    const std::uint64_t pads = co_await g.invoke(fn::get_pads_00135C90, 0x002B1C24u);
    g.cycles(3);
    const std::uint64_t pad = co_await g.invoke(fn::pad_get_port_state_0013B240, 0x002B1C30u, pads, control.pad());
    g.cycles(4);
    co_await g.invoke(fn::call_329470_by_flag_0013B880, 0x002B1C40u, pad, strength, frames);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// fighter_get_machine_level_002A6600(a0 = luchador): donde estan los tres numeros con los que pelea la maquina que lo maneja (los que pone fighter_set_machine_level_002A6660), o 0 si no lo
// maneja la maquina.
Task fighter_get_machine_level_002A6600(Guest &g) {
    constexpr std::uint32_t kMachineMethod = 200u, kFirstNumber = 188u;  // el metodo del control que devuelve a la maquina, o 0
    const std::uint32_t control = g.read32(g.arg(0) + luchador::control);
    g.cycles(4);
    std::uint64_t level = 0u;
    if (control != 0u) {
        const std::uint32_t get_machine = g.read32(g.read32(control + tarea_control_luchador::tabla_virtual) + kMachineMethod);
        g.cycles(4);
        const std::uint64_t machine = co_await g.invoke(get_machine, 0x002A6620u, control);
        if (machine != 0u) level = word(u32(machine) + kFirstNumber);
        g.cycles(machine != 0u ? 5 : 2);
    }
    g.cycles(4);
    co_return level;
}

}  // namespace
