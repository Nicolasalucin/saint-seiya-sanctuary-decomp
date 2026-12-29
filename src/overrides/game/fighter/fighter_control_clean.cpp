// fighter: el control, las funciones que no pueden ser corrutinas, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de
// fighter_clean.cpp. El resto del control esta en fighter_control_tasks.cpp.
//
// Sus puntos de retorno no estan en config/overrides.txt: lo que sobrevive a una llamada va en los registros y la pila del original (ver "Funciones que
// llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 2B2030 2AC340 338160 3381C0 3385A0 338740

namespace clean {

// Lo que un guion de golpe o de tecnica le pide al control.
struct CommandRequest {
    static constexpr OriginalFrame kFrame{144u, 0u, 6u};
    static constexpr std::uint32_t kList = 112u;  // en la pila: copia de la lista de comandos
    static constexpr std::uint32_t kListSize = 15u;
    static constexpr std::uint32_t kKind = 2u, kCommand = 4u;  // en el pedido: que clase es, y el comando si pide uno solo
    static constexpr std::uint32_t kAnyCommand = 11u, kNothing = 13u;  // clases; cualquier otra pide un solo comando
    // Bits de `command` (fighter_control_tasks.cpp): con la guardia, no cuentan adelante ni los dos botones.
    static constexpr std::uint32_t kGuard = 32u, kHiddenByGuard = 1u | 16u | 64u;

    Guest g;
    std::uint32_t frame;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &request = g.c->r[s0].d[0];  // primero, el pedido
    std::uint64_t &index = g.c->r[s0].d[0];    // despues, por que comando de la lista va
    std::uint64_t &given = g.c->r[s1].d[0];    // los comandos que el mando esta dando
    std::uint64_t &answer = g.c->r[s2].d[0];
    std::uint64_t &out = g.c->r[s3].d[0];
    std::uint64_t &control = g.c->r[s4].d[0];
    std::uint64_t &asked = g.c->r[s5].d[0];
    Cpu &c = *g.c;

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, g.depth, target, back, values...);
    }
    bool locked() {
        cost(c, 3);
        return ld8(u32(control) + control_peleador::control_bloqueado) != 0u;
    }

    // Los pasos. Cada uno devuelve false si hubo un corte: hay que salir sin tocar nada mas.

    // Un solo comando; vale tambien si se apreto hace poco.
    bool check_one() {
        if (locked()) return true;
        cost(c, 4);
        if (!call_game(fn::fighter_control_check_command_input_002AC690, 0x002B20A4u, control, ld16(u32(request) + kCommand), 1)) return false;
        cost(c, 2);
        answer = u8(c.r[v0].w[0]);
        return true;
    }
    // La lista vuelve a copiarse en la pila por cada comando, de a uno.
    bool copy_list() {
        std::uint64_t &to = c.r[a0].d[0], &from = c.r[a1].d[0];
        to = word(frame + kList);
        from = word(dato::lista_comandos_control);
        cost(c, 4);
        for (std::uint32_t left = kListSize; left != 0u;) {
            st16(u32(to), ld16(u32(from)));
            to = word(u32(to) + 2u);
            from = word(u32(from) + 2u);
            leave_in_v1(c, --left);
            cost(c, 7);
            if (left != 0u && cut_point(c, 0x002B20D0u)) return false;
        }
        return true;
    }
    // Todos los comandos de la lista; solo vale lo que se apreta en este cuadro.
    bool check_all() {
        if (locked()) return true;
        given = 0u;
        index = 0u;
        cost(c, 2);
        for (bool more = true; more;) {
            if (!copy_list()) return false;
            asked = ld16(frame + kList + 2u * u32(index));
            cost(c, 8);
            if (!call_game(fn::fighter_control_check_command_input_002AC690, 0x002B210Cu, control, asked, 0)) return false;
            cost(c, 2);
            if (c.r[v0].d[0] != 0u) {
                given |= asked;
                cost(c, 3);
            }
            ++index;
            more = index < kListSize;
            cost(c, 5);
            if (more && cut_point(c, 0x002B20C0u)) return false;
        }
        cost(c, 2);
        if (given != 0u) report();
        return true;
    }
    void report() {
        const bool hidden = (given & kHiddenByGuard) != 0u, guarding = (given & kGuard) != 0u;
        cost(c, hidden ? (guarding ? 8 : 6) : 3);
        if (hidden && guarding) given &= ~std::uint64_t{kHiddenByGuard};
        st32(u32(out), u32(given));
        answer = 1u;
        cost(c, 2);
    }
};

// fighter_control_check_command_request_002B2030(a0 = control, a2 = pedido, a3 = donde dejar los comandos): contesta un pedido de un guion de golpe o de
// tecnica. Devuelve 1 si el mando da el comando pedido; con el pedido 11, si da alguno, y en *a3 deja cuales. Con el 13, o si el luchador no le hace caso
// al control, 0. Es la version del jugador; la de la maquina es fighter_control_consume_pending_event_002B1860.
// MOD-HOOK: lectura de comandos para encadenar golpes y tecnicas: que comandos se prueban y en que orden, dato::lista_comandos_control (15 de 16 bits). Que
// MOD-HOOK: cuenta como cada uno, kCommands (fighter_control_tasks.cpp).
bool fighter_control_check_command_request_002B2030(Cpu &c, std::uint32_t depth) {
    const std::uint64_t control_argument = c.r[a0].d[0], request_argument = c.r[a2].d[0], out_argument = c.r[a3].d[0];
    const std::uint32_t frame = CommandRequest::kFrame.open(c);
    CommandRequest command{Guest{&c, depth}, frame};
    command.control = control_argument;
    command.request = request_argument;
    command.out = out_argument;
    command.answer = 0u;

    cost(c, 13);
    if (!command.call_game(fn::fighter_control_can_accept_input_002B14F0, 0x002B2064u, control_argument)) return true;
    cost(c, 2);
    if (c.r[v0].d[0] != 0u) {
        const std::uint32_t kind = ld16(u32(command.request) + CommandRequest::kKind);
        leave_in_v1(c, kind);
        cost(c, 4);
        if (kind != CommandRequest::kNothing) {
            cost(c, 3);
            if (!(kind == CommandRequest::kAnyCommand ? command.check_all() : command.check_one())) return true;
        }
    }
    c.r[v0].d[0] = command.answer;
    cost(c, 10);
    return CommandRequest::kFrame.close(c);
}

// ---- Los botones que valen por varios ----

// pad_apply_shortcut_button_combos_002AC340(a0 = mando): cuatro botones dan cada uno varias ordenes a la vez. Si uno esta apretado, prende tambien los botones de esas ordenes, en lo apretado y en lo
// recien apretado de este cuadro (y en el historial). La corre fighter_control_process_input_002B3380 al empezar.
// MOD-HOOK: que da cada boton combinado: kGives.
bool pad_apply_shortcut_button_combos_002AC340(Cpu &c, std::uint32_t depth) {
    constexpr OriginalFrame kFrame{96u, 0u, 4u};
    constexpr std::uint32_t kPairs = 80u, kPairBytes = 4u, kPairsBytes = 16u;  // en la pila: {boton, lo que prende} por cada uno
    using namespace pad_column;
    constexpr std::uint32_t kNone = 0u;  // en la columna 0 no hay nada
    struct Shortcut {
        std::uint32_t button, gives[3];
    };
    static constexpr Shortcut kGives[] = {{kShortcuts + 0u, {kRevive1, kRevive2, kGuard}}, {kShortcuts + 2u, {kRevive1, kRevive2, kNone}}, {kShortcuts + 4u, {kGuard, kTechnique, kNone}}, {kShortcuts + 6u, {kRevive2, kGuard, kNone}}};
    constexpr std::uint32_t kShortcutCount = 4u;
    // Donde los busca la traduccion.
    std::uint64_t &button = c.r[s0].d[0], &gives = c.r[s1].d[0], &index = c.r[s2].d[0], &port = c.r[s3].d[0];
    const std::uint64_t pad = c.r[a0].d[0];
    const std::uint32_t frame = kFrame.open(c), pairs = frame + kPairs, row = pad_row(u16(pad));
    button = pad;
    cost(c, 8);
    if (!call_game(c, depth, fn::get_pads_00135C90, 0x002AC360u)) return true;
    cost(c, 3);
    if (!call_game(c, depth, fn::pad_get_port_state_0013B240, 0x002AC36Cu, c.r[v0].d[0], u16(pad))) return true;
    port = c.r[v0].d[0];
    li(c, t3, row);
    cost(c, 11);
    // El original pone la lista en 0 de a un byte, con un corte en cada uno, antes de llenarla.
    for (std::uint32_t i = 0u; i < kPairsBytes; ++i) {
        st8(pairs + i, 0u);
        li(c, a0, pairs + i + 1u);
        leave_in_v1(c, kPairsBytes - 1u - i);
        cost(c, 7);
        if (i + 1u < kPairsBytes && cut_point(c, 0x002AC398u)) return true;
    }
    for (std::uint32_t i = 0u; i < kShortcutCount; ++i) {
        std::uint32_t mask = 0u;
        for (const std::uint32_t column : kGives[i].gives) mask |= column != kNone ? ld16(row + column) : 0u;
        st16(pairs + kPairBytes * i, u16(ld16(row + kGives[i].button)));
        st16(pairs + kPairBytes * i + 2u, u16(mask));
    }
    cost(c, 22);
    for (index = 0u;;) {
        button = ld16(pairs + kPairBytes * u32(index));
        gives = ld16(pairs + kPairBytes * u32(index) + 2u);
        cost(c, 9);
        if ((button & ld16(u32(port) + mandos::puerto_apretados)) != 0u) {
            cost(c, 3);
            if (!call_game(c, depth, fn::fighter_input_set_bits_6_14_0013BA10, 0x002AC468u, port, gives)) return true;
            cost(c, 2);
            if (cut_point(c, 0x002AC430u)) return true;
        }
        cost(c, 4);
        if ((button & ld16(u32(port) + mandos::puerto_recien_apretados)) != 0u) {
            cost(c, 3);
            if (!call_game(c, depth, fn::fighter_input_set_bits_8_16_0013B9E0, 0x002AC47Cu, port, gives)) return true;
            cost(c, 2);
            if (cut_point(c, 0x002AC440u)) return true;
        }
        cost(c, 5);
        if (++index == kShortcutCount) break;
        if (cut_point(c, 0x002AC40Cu)) return true;
    }
    leave_in_v1(c, 0u);
    cost(c, 9);
    return kFrame.close(c);
}

// ---- Las listas de lugares fijos (ultimas limpias de la auditoria) ----

// Una lista reserva sus lugares al crearse: cuantos son (+0, 16 bits), donde estan (+4) y cuantos hay ocupados (+8, 16 bits). Sirve para lo que un equipo tiene que poner al dia en cada cuadro
// (cada lugar, un puntero) y para lo que un luchador tiene pendiente (luchador::par_de_arreglos_a; cada lugar, un registro).
struct SlotList {
    Cpu &c;
    std::uint32_t list;
    // Donde los busca la traduccion si el juego corta en el medio.
    std::uint64_t &size = c.r[t0].d[0], &index = c.r[t1].d[0];

    std::uint32_t slot() const { return reg(c, a3) + 4u * u32(index); }
    // Busca el primer lugar que tiene `wanted`. false = hubo un corte: hay que salir sin tocar nada.
    bool find(std::uint64_t wanted, std::uint32_t again, bool &found) {
        found = false;
        size = ld16(list);
        index = 0u;
        cost(c, 4);
        if (size == 0u) return true;
        li(c, a3, ld32(list + lista_fija::lugares));
        cost(c, 1);
        for (;;) {
            cost(c, 6);
            found = word(ld32(slot())) == wanted;
            if (found) return true;
            index = (index + 1u) & 0xFFFFu;
            const bool more = index < size;
            leave_in_v1(c, more ? 1u : 0u);
            cost(c, 5);
            if (!more) return true;
            if (cut_point(c, again)) return false;
        }
    }
    static void count(Cpu &c, std::uint32_t list, std::uint32_t change) {
        li(c, v1, ld16(list + lista_fija::ocupados) + change);
        st16(list + lista_fija::ocupados, u16(reg(c, v1)));
    }
};

// team_slot_list_unlink_entry_by_loop_00338160(a0 = lista, a1 = puntero): lo saca. Si no estaba, no cambia nada.
bool team_slot_list_unlink_entry_by_loop_00338160(Cpu &c) {
    SlotList slots{c, argument(c, 0)};
    bool found;
    if (!slots.find(c.r[a1].d[0], 0x00338174u, found)) return true;
    if (found) {
        st32(slots.slot(), 0u);
        SlotList::count(c, slots.list, 0xFFFFFFFFu);
        cost(c, 5);
    } else if (slots.size != 0u) {
        cost(c, 1);
    }
    cost(c, 2);
    return return_nothing(c);
}

// team_slot_list_link_entry_by_loop_003381C0(a0 = lista, a1 = puntero): lo pone en el primer lugar libre. Si no hay ninguno se pierde, pero la cuenta sube igual.
bool team_slot_list_link_entry_by_loop_003381C0(Cpu &c) {
    SlotList slots{c, argument(c, 0)};
    bool found;
    if (!slots.find(0u, 0x003381D4u, found)) return true;
    if (found) {
        st32(slots.slot(), argument(c, 1));
        cost(c, 2);
    }
    SlotList::count(c, slots.list, 1u);
    cost(c, 4);
    return return_nothing(c);
}

// Copia registro_pendiente::datos como el original: de a dos bytes, y el juego puede cortar entre uno y otro par. Los registros son los que usa la traduccion en cada caso.
bool copy_pending_data(Cpu &c, std::uint32_t from, std::uint32_t to, Reg from_reg, Reg to_reg, Reg left_reg, std::uint32_t again) {
    li(c, from_reg, from);
    li(c, to_reg, to);
    li(c, left_reg, 8u);
    for (;;) {
        const std::uint32_t source = reg(c, from_reg), target = reg(c, to_reg);
        const std::uint8_t first = ld8(source), second = ld8(source + 1u);
        st8(target, first);
        st8(target + 1u, second);
        li(c, from_reg, source + 2u);
        li(c, to_reg, target + 2u);
        li(c, left_reg, reg(c, left_reg) - 1u);
        cost(c, 8);
        if (reg(c, left_reg) == 0u) return true;
        if (cut_point(c, again)) return false;
    }
}

// record_list_pop_earliest_due_entry_003385A0(a0 = donde, a1 = lista, f12 = limite): saca lo pendiente que vence primero, si ya llego a su limite. Entre dos que vencen a la vez, el que esta antes.
// Si no hay ninguno, `clase` queda en 0xFFFF, y en `datos`, lo que hubiera en la pila.
bool record_list_pop_earliest_due_entry_003385A0(Cpu &c) {
    using namespace registro_pendiente;
    constexpr std::uint32_t kFrame = 48u, kData = 6u;  // en la pila, sin guardar ra: no llama a nadie
    // Donde los busca la traduccion si el juego corta en el medio.
    std::uint64_t &size = c.r[t5].d[0], &index = c.r[t7].d[0], &best = c.r[t1].d[0], &best_index = c.r[t0].d[0];
    std::uint32_t &one_float = c.f[2], &due_float = c.f[3], &last_float = c.f[4];
    const std::uint32_t out = argument(c, 0), list = argument(c, 1), stack = reg(c, sp) - kFrame;
    const Float limit = float_argument(c);

    li(c, sp, stack);
    size = ld16(list);
    index = 0u;
    best = 0u;
    li(c, t0, 0xFFFFFFFFu);
    c.r[t6].d[0] = libre;
    leave_in_v1(c, libre);
    li(c, a2, 0xFFFFFFFEu);  // segundo_libre, con signo
    c.r[a3].d[0] = libre;
    one_float = due_float = last_float = kZero.bits;
    cost(c, 14);
    if (size != 0u) {
        li(c, t4, ld32(list + lista_fija::lugares));
        cost(c, 1);
        for (;;) {
            const std::uint32_t record = reg(c, t4) + bytes * u32(index);
            cost(c, 8);
            if (ld16(record + clase) != libre) {
                const Float due{ld32(record + vence)};
                cost(c, 4);
                if (less_or_equal(c, due, limit)) {
                    bool earlier = true;
                    cost(c, 2);
                    if (best != 0u) {
                        const Float before{ld32(u32(best) + vence)};
                        leave_in_f0(c, before);
                        earlier = !less_or_equal(c, before, due);
                        cost(c, 4);
                    }
                    if (earlier) {
                        best = word(record);
                        best_index = u64(i16(u16(u32(index))));
                        cost(c, 4);
                    }
                }
            }
            index = (index + 1u) & 0xFFFFu;
            cost(c, 5);
            if (index >= size) break;
            if (cut_point(c, 0x003385DCu)) return true;
        }
        cost(c, 1);
    }
    cost(c, 2);
    if (best != 0u) {
        const std::uint32_t record = u32(best);
        leave_in_v1(c, ld16(record + clase));
        c.r[a2].d[0] = u64(i16(ld16(record + segundo)));
        c.r[a3].d[0] = ld16(record + lugar);
        cost(c, 6);
        if (!copy_pending_data(c, record + datos, stack + kData, t6, t5, t4, 0x00338680u)) return true;
        one_float = ld32(record + decimal);
        due_float = ld32(record + vence);
        last_float = ld32(record + enviado);
        st16(record + clase, libre);
        st16(record + segundo, segundo_libre);
        st16(record + lugar, libre);
        for (const std::uint32_t field : {decimal, vence, enviado}) st32(record + field, 0u);
        st16(list + lista_fija::ocupados, u16(ld16(list + lista_fija::ocupados) - 1u));
        cost(c, 20);
    }
    st16(out + clase, u16(reg(c, v1)));
    st16(out + segundo, u16(reg(c, a2)));
    st16(out + lugar, u16(reg(c, a3)));
    cost(c, 6);
    if (!copy_pending_data(c, stack + kData, out + datos, t1, t0, a2, 0x00338708u)) return true;
    leave_in_v1(c, u64(i8(ld8(out + datos + 15u))));
    st32(out + decimal, one_float);
    st32(out + vence, due_float);
    st32(out + enviado, last_float);
    cost(c, 5);
    return leave(c, kFrame);
}

// record_list_add_to_free_slot_00338740(a0 = lista, a1 = registro): lo copia al primer lugar libre. Si no hay ninguno se pierde, pero la cuenta sube igual.
bool record_list_add_to_free_slot_00338740(Cpu &c) {
    using namespace registro_pendiente;
    const std::uint32_t list = argument(c, 0), source = argument(c, 1);
    std::uint64_t &size = c.r[t0].d[0], &index = c.r[t1].d[0];  // donde los busca la traduccion
    size = ld16(list);
    index = 0u;
    cost(c, 4);
    if (size != 0u) {
        li(c, a3, ld32(list + lista_fija::lugares));
        cost(c, 1);
        for (;;) {
            const std::uint32_t record = reg(c, a3) + bytes * u32(index);
            cost(c, 10);
            if (ld16(record + clase) == libre) {
                const std::uint32_t kind = ld16(source + clase), second = ld16(source + segundo), third = ld16(source + lugar);
                li(c, t3, record);
                st16(record + clase, u16(kind));
                st16(record + segundo, u16(second));
                st16(record + lugar, u16(third));
                cost(c, 9);
                if (!copy_pending_data(c, source + datos, record + datos, t1, t0, a3, 0x003387A0u)) return true;
                const std::uint32_t one = ld32(source + decimal), due = ld32(source + vence);
                leave_in_f0(c, Float{ld32(source + enviado)});
                st32(record + decimal, one);
                st32(record + vence, due);
                st32(record + enviado, c.f[0]);
                cost(c, 7);
                break;
            }
            index = (index + 1u) & 0xFFFFu;
            cost(c, 5);
            if (index >= size) break;
            if (cut_point(c, 0x00338754u)) return true;
        }
    }
    SlotList::count(c, list, 1u);
    cost(c, 4);
    return return_nothing(c);
}

}  // namespace clean
