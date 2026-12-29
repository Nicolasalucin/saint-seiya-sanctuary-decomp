// fighter: el empujon entre los cuerpos de dos luchadores, en C++ comun (etapa 4). Lo incluye overrides_clean.cpp, despues de
// fighter_clean.cpp. El resto del movimiento esta en fighter_movement_clean.cpp y fighter_movement_tasks.cpp.
//
// No puede ser corrutina: sus puntos de retorno no estan en config/overrides.txt (ver "Funciones que llaman a otras sin ser corrutinas" en fighter_clean.cpp).
// Comprobacion: python tools/re/etapa4_check.py 2AFD80 2A2CF0

namespace clean {

// Los cuerpos son esferas (luchador::radio_cuerpo). Entre rivales hay tres pasos: separarlos si estan casi tocandose, buscar en que momento del cuadro se chocaron
// (para que dos luchadores rapidos no se atraviesen) y separarlos de a poco hasta que no se toquen. Entre companeros, un solo empujon.
struct BodyPush {
    // Quien se mueve, segun luchador::prioridad_empuje de los dos: el que tiene 2 cede ante el que tiene 1, y con el mismo valor se mueven los dos.
    static constexpr std::uint32_t kIgnored = 0u, kStands = 1u, kYields = 2u;
    enum Movers : std::uint32_t { kBothStand = 0u, kSecondMoves = 1u, kFirstMoves = 2u, kBothYield = 3u, kNobody = 0xFFFFFFFFu };

    // El marco del original: los decimales, los registros y la vuelta.
    static constexpr std::uint32_t kFrameSize = 816u, kSavedFloats = 6u, kSavedRegisters = 32u, kSavedS8 = 160u, kSavedReturn = 176u;
    // En la pila: la distancia despues del choque; lo que se acercaron y lo que los separaba; lo que se movio cada uno y donde quedo, sin altura; cada uno a la
    // altura del otro; y la posicion guardada de cada uno.
    static constexpr std::uint32_t kGap = 224u, kClosing = 528u, kApart = 544u, kSecondMove = 560u, kFirstMove = 576u, kSecondPlace = 592u, kFirstPlace = 608u;
    static constexpr std::uint32_t kSecondLevel = 688u, kFirstLevel = 704u, kKeptFirst = 720u, kKeptSecond = 768u;
    static constexpr std::uint32_t kKeptPosition = 16u, kKeptStill = 32u;  // en la guardada: despues de a donde devolverla, la posicion y si estaba quieto

    // Una direccion entre los dos. En la pila: la diferencia, donde se normaliza y donde queda.
    struct Direction {
        std::uint32_t difference, normalized, result;
        int cycles;
        std::uint32_t back;
    };
    struct PushReturns {
        std::uint32_t both_stand, second, first, both_yield;
    };
    // Un desplazamiento por una parte del cuadro. En la pila: el resultado de la cuenta y su copia.
    struct Slide {
        std::uint32_t move, scaled, copy, back;
    };

    Guest g;
    Cpu &c = *g.c;
    std::uint32_t frame = 0u;
    // Lo que sobrevive a las llamadas (y donde lo busca la traduccion).
    std::uint64_t &first = c.r[s0].d[0], &second = c.r[s6].d[0];
    std::uint64_t &first_position = c.r[s3].d[0], &second_position = c.r[s2].d[0];              // donde estan, en los nodos
    std::uint64_t &still = c.r[s1].d[0];                                                        // al guardar la posicion, si esta quieto
    std::uint64_t &movers = c.r[s1].d[0];                                                       // despues, quien se mueve
    std::uint64_t &keep_first_going = c.r[s4].d[0], &keep_second_going = c.r[s5].d[0];          // en el choque: los dos siguen el resto de ese movimiento
    std::uint64_t &rounds = c.r[s4].d[0], &pushed = c.r[s5].d[0], &ever_pushed = c.r[s7].d[0];  // al separarlos de a poco
    std::uint64_t &first_place_z = c.r[s7].d[0];  // en el choque: solo la usa la traduccion, si el primer vec4_scale_00323B10 no vuelve enseguida
    std::uint64_t &touched = c.r[30].d[0];
    std::uint32_t &first_radius = c.f[25], &second_radius = c.f[24], &reach = c.f[23];  // reach: la suma de los dos radios
    std::uint32_t &contact_time = c.f[22];                                              // en que parte del cuadro se chocaron, de 0 a 1
    std::uint32_t &apart_squared = c.f[21], &closing_squared = c.f[20];                 // antes de saberlo
    std::uint32_t &first_height = c.f[21], &second_height = c.f[20];                    // y despues

    template <class... A> bool call_game(std::uint32_t target, std::uint32_t back, A... values) {
        return clean::call_game(c, g.depth, target, back, values...);
    }
    Float global(std::uint32_t address) const { return Float{ld32(address)}; }
    void set_touching(std::uint64_t fighter, bool value) { st8(u32(fighter) + luchador::cuerpos_en_contacto, value ? 1u : 0u); }
    std::uint32_t priority(std::uint64_t fighter) const { return ld16(u32(fighter) + luchador::prioridad_empuje); }
    std::uint32_t team(std::uint64_t fighter) const {
        constexpr std::uint32_t kTeamIndex = 60u;
        return ld16(ld32(u32(fighter) + luchador::puntero_equipo) + kTeamIndex);
    }

    void open() {
        const std::uint64_t first_argument = c.r[a0].d[0], second_argument = c.r[a1].d[0];
        li(c, sp, reg(c, sp) - kFrameSize);
        frame = reg(c, sp);
        st64(frame + kSavedReturn, c.r[ra].d[0]);
        st128(align16(frame + kSavedS8), c.r[30]);
        for (std::uint32_t i = 0u; i < 8u; ++i) st128(align16(frame + kSavedRegisters + 16u * i), c.r[s0 + i]);
        for (std::uint32_t i = 0u; i < kSavedFloats; ++i) st32(frame + 4u * i, c.f[20u + i]);
        first = first_argument;
        second = second_argument;
        first_radius = ld32(u32(first) + luchador::radio_cuerpo);
        second_radius = ld32(u32(second) + luchador::radio_cuerpo);
        reach = g.add(Float{first_radius}, Float{second_radius}).bits;
        first_position = word(ld32(u32(first) + luchador::puntero_nodo) + 48u);
        second_position = word(ld32(u32(second) + luchador::puntero_nodo) + 48u);
        still = 0u;
        cost(c, 29);
    }
    // Repone los registros y vuelve a quien llamo. Siempre true: es lo que tiene que devolver la funcion.
    bool finish(int cycles) {
        c.r[ra].d[0] = ld64(frame + kSavedReturn);
        ld128(align16(frame + kSavedS8), c.r[30]);
        for (std::uint32_t i = 0u; i < 8u; ++i) ld128(align16(frame + kSavedRegisters + 16u * i), c.r[s0 + i]);
        for (std::uint32_t i = 0u; i < kSavedFloats; ++i) c.f[20u + i] = ld32(frame + 4u * i);
        cost(c, cycles);
        return leave(c, kFrameSize);
    }

    // Lo que tarda el original en encontrar el caso: compara con 2, 1, 3 y 0, en ese orden.
    int case_cycles(std::uint32_t who) const { return who == kFirstMoves ? 0 : who == kSecondMoves ? 3 : who == kBothYield ? 6 : who == kBothStand ? 8 : 10; }

    // Los pasos. Los que devuelven false tuvieron un corte: hay que salir con `return true` sin tocar nada mas.

    // Si se movio menos de kStillLimit en este cuadro. `cycles`: lo que tarda el original en anotarlo.
    bool check_still(std::uint64_t fighter, std::uint32_t back, int cycles) {
        constexpr Float kStillLimit{f32(0.25f)};
        cost(c, 2);
        if (!call_game(fn::vec3_length_00323E30, back, u32(fighter) + luchador::delta_x)) return false;
        cost(c, 6);
        if (less(c, Float{c.f[0]}, kStillLimit)) {
            still = 1u;
            cost(c, cycles);
        }
        return true;
    }
    void keep_position(std::uint32_t kept, std::uint64_t position) {
        store_origin(frame + kept + kKeptPosition);
        g.copy128(position, frame + kept + kKeptPosition, v1);
        st8(frame + kept + kKeptStill, u8(still));
        st32(frame + kept, u32(position));
    }
    // Devuelve a su lugar a los que estaban quietos.
    bool restore_still(std::uint32_t after_first, std::uint32_t after_second) {
        if (ld8(frame + kKeptFirst + kKeptStill) != 0u) {
            g.copy128(frame + kKeptFirst + kKeptPosition, ld32(frame + kKeptFirst), a0);
            cost(c, 5);
            if (cut_point(c, after_first)) return false;
        }
        const std::uint32_t second_still = ld8(frame + kKeptSecond + kKeptStill);
        leave_in_v1(c, second_still);
        cost(c, 3);
        if (second_still == 0u) return true;
        const std::uint32_t place = ld32(frame + kKeptSecond);
        g.copy128(frame + kKeptSecond + kKeptPosition, place, a0);
        leave_in_v1(c, word(place));
        cost(c, 5);
        return !cut_point(c, after_second);
    }

    // Copia `from` a la pila, con otra altura.
    void copy_at_height(std::uint32_t copy, std::uint64_t from, Float height) {
        store_origin(frame + copy);
        g.copy128(from, frame + copy, v1);
        g.write_float(frame + copy + 4u, height);
    }

    // Una pregunta al modelo (el metodo +32 de una de sus tablas): si contesta que si, no se lo empuja. fighter_update_0029FC50 hace la misma antes de guardar
    // luchador::posicion_previa.
    bool ask_model(std::uint64_t fighter, std::uint32_t back, bool &excluded) {
        constexpr std::uint32_t kInactive = 84u, kModel = 448u, kModelTable = 16u, kMethod = 32u;
        const bool active = ld16(u32(fighter) + kInactive) == 0u;
        excluded = false;
        cost(c, active ? 7 : 6);
        if (!active || fighter == 0u) return true;
        const std::uint32_t model = ld32(u32(fighter) + kModel);
        cost(c, 5);
        if (!call_game(ld32(ld32(model + kModelTable) + kMethod), back, model)) return false;
        excluded = c.r[v0].d[0] != 0u;
        cost(c, 2);
        return true;
    }

    std::uint32_t choose_movers() {
        const std::uint32_t mine = priority(first), other = priority(second);
        if (mine == kYields) {
            cost(c, other == kYields ? 10 : other == kStands ? 15 : 14);
            return other == kYields ? kBothYield : other == kStands ? kFirstMoves : kNobody;
        }
        if (mine == kStands) {
            cost(c, other == kYields ? 15 : 16);
            return other == kYields ? kSecondMoves : other == kStands ? kBothStand : kNobody;
        }
        cost(c, 10);
        return kNobody;
    }

    // Entre companeros, un solo empujon. Con el mismo valor se mueve solo el primero, la mitad: la otra mitad le toca a una copia. El segundo se mueve cuando a esta
    // funcion la llaman con los dos al reves. false tambien si nadie se mueve, y entonces `done`: ya volvio.
    bool push_teammates(std::uint32_t who) {
        const Float radius_1{first_radius}, radius_2{second_radius};
        cost(c, 10 + case_cycles(who));
        const bool called =
            who == kFirstMoves    ? call_game(fn::push_apart_00146250, 0x002B0860u, first_position, frame + kSecondLevel, radius_1, radius_2)
            : who == kSecondMoves ? call_game(fn::push_apart_00146250, 0x002B0844u, second_position, frame + kFirstLevel, radius_1, radius_2)
                                  : call_game(fn::separate_spheres_001464B0, who == kBothYield ? 0x002B0828u : 0x002B080Cu, first_position, frame + kSecondLevel,
                                              radius_1, radius_2);
        if (!called) return false;
        const bool touching = u8(c.r[v0].d[0]) != 0u;
        cost(c, touching ? 8 : 6);
        set_touching(first, touching);
        if (touching) set_touching(second, true);
        return !cut_point(c, 0x002B0798u);
    }

    void store_difference(std::uint32_t out, std::uint64_t to, std::uint64_t from) {
        for (const std::uint32_t axis : {8u, 4u, 0u}) g.write_float(frame + out + axis, g.sub(g.read_float(u32(to) + axis), g.read_float(u32(from) + axis)));
        g.write_float(frame + out + 12u, kOne);
    }
    // Hacia donde empujar a uno para alejarlo del otro, de largo 1.
    bool find_direction(const Direction &d, std::uint64_t to, std::uint64_t from) {
        store_difference(d.difference, to, from);
        store_origin(frame + d.normalized);
        g.copy128(frame + d.difference, frame + d.normalized, v1);
        cost(c, d.cycles);
        if (!call_game(fn::vec3_normalize_00323F00, d.back, frame + d.normalized)) return false;
        g.copy128(frame + d.normalized, frame + d.result, v1);
        return true;
    }
    // Un empujon entre rivales, a quien le toque. Deja en v0 si se tocaban.
    bool push_rivals(const Direction &away_first, const Direction &away_second, Float radius_1, Float radius_2, const PushReturns &at) {
        const std::uint32_t who = u32(movers);
        if (who == kFirstMoves)
            return call_game(fn::push_apart_00145DE0, at.first, first_position, frame + kSecondLevel, frame + away_first.result, radius_1, radius_2);
        if (who == kSecondMoves)
            return call_game(fn::push_apart_00145DE0, at.second, second_position, frame + kFirstLevel, frame + away_second.result, radius_1, radius_2);
        return call_game(fn::push_apart_00145F00, who == kBothYield ? at.both_yield : at.both_stand, first_position, second_position, frame + away_first.result,
                         frame + away_second.result, radius_1, radius_2);
    }

    // Primer paso: con los radios un poco mas grandes.
    // MOD-HOOK: cuanto aire queda entre dos luchadores pegados: kMargin (0,1 en cada uno), fijo en el codigo.
    bool push_with_margin() {
        static constexpr Direction kAwayFirst{448u, 256u, 672u, 21, 0x002B0110u}, kAwaySecond{432u, 240u, 656u, 28, 0x002B0180u};
        static constexpr PushReturns kReturns{0x002B01E0u, 0x002B0214u, 0x002B022Cu, 0x002B01FCu};
        constexpr Float kMargin{f32(0.1f)};
        if (!find_direction(kAwayFirst, first_position, second_position) || !find_direction(kAwaySecond, second_position, first_position)) return false;
        const Float radius_1 = g.add(kMargin, Float{first_radius}), radius_2 = g.add(kMargin, Float{second_radius});
        const std::uint32_t who = u32(movers);
        cost(c, 9 + case_cycles(who));
        if (who == kNobody) return true;
        const bool one = who == kFirstMoves || who == kSecondMoves;
        cost(c, one ? 4 : 5);
        if (!push_rivals(kAwayFirst, kAwaySecond, radius_1, radius_2, kReturns)) return false;
        cost(c, who == kFirstMoves ? 1 : 3);
        return true;
    }

    // Largo al cuadrado, con las cuentas en el orden del original.
    Float squared_length(Float x, Float y, Float z) {
        c.facc = fp::ee::mul(c.fcr31, y.bits, y.bits);
        c.facc = fp::ee::madd(c.fcr31, c.facc, x.bits, x.bits);
        return Float{fp::ee::madd(c.fcr31, c.facc, z.bits, z.bits)};
    }
    // Lo que separa dos vectores de la pila; queda en `out`.
    Float squared_distance(std::uint32_t out, std::uint32_t to, std::uint32_t from) {
        const auto axis = [&](std::uint32_t at) { return g.sub(g.read_float(frame + to + at), g.read_float(frame + from + at)); };
        const Float y = axis(4u), x = axis(0u), z = axis(8u);
        g.write_float(frame + out, x);
        g.write_float(frame + out + 4u, y);
        g.write_float(frame + out + 8u, z);
        g.write_float(frame + out + 12u, kOne);
        return squared_length(x, y, z);
    }
    // position = place + el movimiento de `slide` ya multiplicado, que esta en slide.scaled. La suma queda en la pila despues de la copia.
    void move_from(std::uint64_t position, std::uint32_t place, const Slide &slide) {
        const std::uint32_t copy = frame + slide.copy, sum = copy + 16u;
        store_origin(copy);
        g.copy128(frame + slide.scaled, copy, v1);
        for (const std::uint32_t axis : {0u, 4u, 8u}) g.write_float(sum + axis, g.add(g.read_float(frame + place + axis), g.read_float(copy + axis)));
        g.write_float(sum + 12u, kOne);
        g.copy128(sum, position, v1);
    }
    // Los dos avanzan juntos la mitad de lo que le quedaba por moverse a uno.
    bool slide_together(const Slide &slide, int cycles) {
        constexpr Float kHalf{f32(0.5f)};
        cost(c, 9);
        if (!call_game(fn::vec4_scale_00323B10, slide.back, frame + slide.scaled, frame + slide.move, g.mul(kHalf, g.sub(kOne, Float{contact_time})))) return false;
        store_origin(frame + slide.copy);
        g.copy128(frame + slide.scaled, frame + slide.copy, v1);
        move_by(c, u32(first_position), frame + slide.copy);
        move_by(c, u32(second_position), frame + slide.copy);
        cost(c, cycles);
        return true;
    }

    // Segundo paso: en que momento del cuadro la distancia entre los dos fue la suma de los radios (la primera solucion de la ecuacion de segundo grado). Si fue en
    // este cuadro, los lleva a donde estaban entonces y sigue desde ahi.
    // MOD-HOOK: arrastrar al rival al correr contra el: kHalf, en slide_together, es que parte del movimiento que falta hacen los dos juntos. Con 1,0 lo empuja sin perder
    // MOD-HOOK: velocidad; con 0,0 los dos se quedan donde se chocaron.
    bool stop_at_contact() {
        static constexpr Slide kFirstBack{kFirstMove, 384u, 400u, 0x002B03B8u}, kSecondBack{kSecondMove, 336u, 352u, 0x002B0424u};
        static constexpr Slide kFirstRest{kFirstMove, 320u, 512u, 0x002B0904u}, kSecondRest{kSecondMove, 304u, 496u, 0x002B0518u};
        constexpr Float kTolerance{f32(0.01f)};
        copy_at_height(kSecondPlace, u32(second) + luchador::pos_x, global(reg(c, gp) - gp_::choque_segundo_altura));
        copy_at_height(kFirstPlace, u32(first) + luchador::pos_x, global(reg(c, gp) - gp_::choque_primero_altura));
        copy_at_height(kFirstMove, u32(first) + luchador::delta_x, global(reg(c, gp) - gp_::choque_primero_subida));
        copy_at_height(kSecondMove, u32(second) + luchador::delta_x, global(reg(c, gp) - gp_::choque_segundo_subida));
        apart_squared = squared_distance(kApart, kFirstPlace, kSecondPlace).bits;
        closing_squared = squared_distance(kClosing, kFirstMove, kSecondMove).bits;
        first_place_z = word(frame + kFirstPlace + 8u);
        const bool same_move = equal(c, Float{closing_squared}, kZero);
        cost(c, 69);
        if (same_move) return true;

        cost(c, 3);
        if (!call_game(fn::vec3_dot_00323DD0, 0x002B0350u, frame + kApart, frame + kClosing)) return false;
        const Float approach{c.f[0]};
        c.facc = fp::ee::add(c.fcr31, 0u, apart_squared);
        const Float outside{fp::ee::msub(c.fcr31, c.facc, reach, reach)};
        c.facc = fp::ee::mul(c.fcr31, approach.bits, approach.bits);
        const Float root{fp::ee::sqrt(c.fcr31, fp::ee::msub(c.fcr31, c.facc, closing_squared, outside.bits))};
        contact_time = g.div(g.sub(negated(approach), root), Float{closing_squared}).bits;
        cost(c, 14);
        if (!less_or_equal(c, kZero, Float{contact_time})) return true;
        cost(c, 6);
        if (!less_or_equal(c, Float{contact_time}, kOne)) return true;

        first_height = ld32(u32(first_position) + 4u);
        second_height = ld32(u32(second_position) + 4u);
        cost(c, 6);
        if (!call_game(fn::vec4_scale_00323B10, kFirstBack.back, frame + kFirstBack.scaled, frame + kFirstBack.move, Float{contact_time})) return false;
        move_from(first_position, kFirstPlace, kFirstBack);
        cost(c, 27);
        if (!call_game(fn::vec4_scale_00323B10, kSecondBack.back, frame + kSecondBack.scaled, frame + kSecondBack.move, Float{contact_time})) return false;
        move_from(second_position, kSecondPlace, kSecondBack);
        store_difference(kGap, first_position, second_position);
        cost(c, 39);
        if (!call_game(fn::vec3_length_00323E30, 0x002B04C0u, frame + kGap)) return false;
        const bool touching = less(c, Float{c.f[0]}, g.mul_add(Float{reach}, kTolerance, Float{reach}));
        cost(c, 9);
        if (touching) {
            cost(c, 2);
            if (keep_first_going != 0u && (!slide_together(kFirstRest, 31) || cut_point(c, 0x002B04ECu))) return false;
            cost(c, 2);
            if (keep_second_going != 0u && !slide_together(kSecondRest, 30)) return false;
        }
        st32(u32(first_position) + 4u, first_height);
        st32(u32(second_position) + 4u, second_height);
        touched = 1u;
        cost(c, 3);
        return true;
    }

    // Tercer paso: empujones hasta que no se toquen, 18 como mucho.
    bool push_until_apart() {
        static constexpr Direction kAwayFirst{288u, 208u, 480u, 24, 0x002B05FCu}, kAwaySecond{272u, 192u, 464u, 28, 0x002B066Cu};
        static constexpr PushReturns kReturns{0x002B06CCu, 0x002B0718u, 0x002B0738u, 0x002B06F4u};
        constexpr std::uint32_t kLastRound = 17u;
        ever_pushed = 0u;
        pushed = 0u;
        if (!find_direction(kAwayFirst, first_position, second_position) || !find_direction(kAwaySecond, second_position, first_position)) return false;
        rounds = 0u;
        cost(c, 3);
        const std::uint32_t who = u32(movers);
        const bool one = who == kFirstMoves || who == kSecondMoves;
        for (;;) {
            cost(c, 3 + case_cycles(who));
            if (who != kNobody) {
                cost(c, one ? 6 : 7);
                if (!push_rivals(kAwayFirst, kAwaySecond, Float{first_radius}, Float{second_radius}, kReturns)) return false;
                pushed = u8(c.r[v0].d[0]);
                cost(c, 2);
            }
            if (pushed != 0u) ever_pushed = 1u;
            const bool last = rounds >= kLastRound;
            ++rounds;
            cost(c, pushed != 0u ? 9 : 7);
            if (last) break;
            cost(c, 2);
            if (pushed == 0u) {
                cost(c, 2);
                break;
            }
            if (cut_point(c, 0x002B0678u)) return false;
        }
        if (ever_pushed != 0u) touched = 1u;
        cost(c, ever_pushed != 0u ? 4 : 2);
        return !cut_point(c, 0x002B0778u);
    }

    // Lo que tarda el original en decidir con que movimientos sigue el choque.
    int going_cycles() const { return u32(movers) == kFirstMoves ? 2 : u32(movers) == kSecondMoves ? 6 : u32(movers) == kBothYield ? 7 : u32(movers) == kBothStand ? 12 : 10; }
};

// fighter_pair_push_apart_bodies_002AFD80(a0 = luchador, a1 = otro): si los cuerpos se tocan, los separa y lo anota en luchador::cuerpos_en_contacto de los dos.
// combat_push_every_pair_apart_0027FE40 la llama para cada par, en los dos ordenes; entre rivales solo trabaja cuando el primero no es del equipo 1.
// MOD-HOOK: atravesar a los rivales: con luchador::prioridad_empuje en 0 a un luchador no lo empuja ningun rival, ni el empuja a otro.
// MOD-HOOK: personajes que no se dejan correr: con prioridad_empuje en 1 contra uno que tiene 2, se mueve solo el que tiene 2.
// MOD-HOOK: tamano del cuerpo: luchador::radio_cuerpo. La distancia minima entre dos luchadores es la suma de los dos.
bool fighter_pair_push_apart_bodies_002AFD80(Cpu &c, std::uint32_t depth) {
    BodyPush push{Guest{&c, depth}};
    push.open();

    // Guarda donde estan, y si estan quietos los devuelve ahi al final. Solo lo mira en los que tienen luchador::medir_si_esta_quieto.
    const auto watched = [](std::uint64_t fighter) { return ld8(u32(fighter) + luchador::medir_si_esta_quieto) != 0u; };
    if (watched(push.first) && (!push.check_still(push.first, 0x002AFF2Cu, 2) || cut_point(c, 0x002AFDF4u))) return true;
    push.keep_position(BodyPush::kKeptFirst, push.first_position);
    push.still = 0u;
    cost(c, 15);
    if (watched(push.second) && !push.check_still(push.second, 0x002AFE38u, 1)) return true;
    push.keep_position(BodyPush::kKeptSecond, push.second_position);

    // Uno muy por encima del otro: no se tocan.
    const Float first_y{ld32(u32(push.first_position) + 4u)}, second_y{ld32(u32(push.second_position) + 4u)};
    push.copy_at_height(BodyPush::kFirstLevel, push.first_position, second_y);
    push.copy_at_height(BodyPush::kSecondLevel, push.second_position, first_y);
    cost(c, 32);
    if (!push.call_game(fn::libm_fabsf_0011CF48, 0x002AFED4u, push.g.sub(first_y, second_y))) return true;
    const bool same_height = less_or_equal(c, Float{c.f[0]}, Float{push.reach});
    cost(c, 3);
    if (!same_height) {
        push.set_touching(push.first, false);
        return push.finish(20);
    }
    for (const auto &[fighter, back] : {std::pair{push.first, 0x002AFF14u}, std::pair{push.second, 0x002AFF88u}}) {
        bool excluded = false;
        if (!push.ask_model(fighter, back, excluded)) return true;
        if (excluded) {
            push.set_touching(push.first, false);
            return push.finish(20);
        }
    }

    const std::uint32_t who = push.choose_movers(), first_team = push.team(push.first), second_team = push.team(push.second);
    push.touched = 0u;
    cost(c, 5);
    if (first_team == second_team) {
        if (who == BodyPush::kNobody) {
            cost(c, 18);
            push.set_touching(push.first, false);
            return push.restore_still(0x002B0878u, 0x002B0884u) ? push.finish(20) : true;
        }
        if (!push.push_teammates(who)) return true;
    } else {
        cost(c, first_team == 1u ? 5 : 3);
        const bool reversed = first_team == 1u && second_team == 0u;  // el par al reves ya hizo el trabajo
        if (!reversed) {
            const bool first_ignored = push.priority(push.first) == BodyPush::kIgnored;
            if (first_ignored || push.priority(push.second) == BodyPush::kIgnored) {
                leave_in_v1(c, first_ignored ? 1u : 0u);
                push.set_touching(push.first, false);
                push.set_touching(push.second, false);
                return push.finish(first_ignored ? 23 : 26);
            }
            push.movers = word(who);
            push.keep_first_going = who == BodyPush::kSecondMoves || who == BodyPush::kBothStand ? 1u : 0u;
            push.keep_second_going = who == BodyPush::kFirstMoves || who == BodyPush::kBothStand ? 1u : 0u;
            cost(c, 11 + push.going_cycles());
            if (!push.push_with_margin() || !push.stop_at_contact() || !push.push_until_apart()) return true;
            const bool touched = push.touched != 0u;
            push.set_touching(push.first, touched);
            push.set_touching(push.second, touched);
            cost(c, touched ? 6 : 4);
        }
    }
    cost(c, 4);
    return push.restore_still(0x002B07A8u, 0x002B07B4u) ? push.finish(19) : true;
}

// fighter_update_push_priority_002A2CF0(a0 = luchador): quien cede cuando se tocan (luchador::prioridad_empuje). Ceden los soldados y demas personajes desde el id 29 y, en una pelea comun, el
// que esta atacando. En la carrera el luchador no cede nunca: pasa entre los soldados corriendolos. Vuelve a apagar luchador::medir_si_esta_quieto.
// MOD-HOOK: que atacar no lo haga ceder: sacar la comparacion con estado_accion::ataque. Un personaje que nadie corre: devolverle siempre BodyPush::kStands.
bool fighter_update_push_priority_002A2CF0(Cpu &c) {
    const std::uint32_t fighter = argument(c, 0);
    const auto decide = [&](std::uint32_t priority, int cycles) {
        st16(fighter + luchador::prioridad_empuje, u16(priority));
        leave_in_v1(c, priority);
        cost(c, cycles);
    };
    st8(fighter + luchador::medir_si_esta_quieto, 0u);
    cost(c, 5);
    const std::uint32_t group = character_group(c, ld16(fighter + luchador::id_personaje));
    if (group == 0u) {
        leave_in_v1(c, group);
        if (cut_point(c, 0x002A2D1Cu)) return true;
    }
    cost(c, 5);
    if (group != 0u) {
        decide(BodyPush::kYields, 3);
        if (cut_point(c, 0x002A2D64u)) return true;
    } else {
        const bool is_race = ld8(current_combat(c) + combate::sin_entrada) == 0u;
        cost(c, 4);
        if (is_race) {
            decide(BodyPush::kStands, 3);
            if (cut_point(c, 0x002A2D64u)) return true;
        } else {
            const bool attacks = ld16(fighter + luchador::estado_accion) == estado_accion::ataque;
            cost(c, 4);
            decide(attacks ? BodyPush::kYields : BodyPush::kStands, attacks ? 3 : 2);
        }
    }
    cost(c, 4);
    return return_nothing(c);
}

}  // namespace clean
