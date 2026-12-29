// Team Battle 3V3 y revividas del VS online (F-0171). Lo incluye overrides.cpp; entry() corre al entrar a cada funcion
// enganchada, antes del corte de g_plain. Las reglas las pone src/online (ps2online::g_team, g_revives, g_picks).
//
// Relevo: en el fin de la pelea (estado 7, paso 12) del K.O. de un participante con relevo, se lo saca del equipo, se lo
// destruye y la carga nativa (estado 1) carga solo al siguiente: los demas participantes van en personaje 255 mientras
// carga. Al terminar (1/22) se lo suma al combate como match_build_combat_and_add_fighters_00278B00 y se salta a preparar el asalto (estado 4); el
// escenario, el otro luchador (con su vida y su cosmo) y el combate siguen como estaban. La pantalla VS y la presentacion
// (estados 2 y 3) no se repiten: con un combate ya armado se traban (dibujan la pausa del objeto VS reusado).
// Revividas: el efecto 8 del estado del luchador lo resucita al caer y se borra solo; mientras queden se lo vuelve a poner.
namespace team_battle {

constexpr std::uint32_t kUpdate = 0x00279C50u;                       // match_update: a0 = partida
constexpr std::uint32_t kConfig = 448u, kEntry = 448u, kEntries = 32u;  // partida+448: configuracion_partida (F-0148)
constexpr std::uint32_t kState = 0u, kSub = 420u, kLoading = 14800u, kCombat = 140u, kFighters = 160u, kControls = 288u;
constexpr std::uint32_t kTeams = 276u, kTeamSize = 132u, kSlots = 64u, kList = 44u, kLeader = 128u, kHud = 1156u;
constexpr std::uint32_t kStatus = 16224u, kLife = 16316u, kEffects = 124u, kRevive = 8u;  // efecto i: byte en +124+8i, duracion en +128+8i
constexpr std::uint32_t kCosmoLevel = 16306u, kGaugeLevel = 16310u, kCosmo = 16320u, kGauge = 16328u;
constexpr std::uint32_t kPose = 3264u, kPoseEnd = 3500u, kNode = 3524u;  // matrices de la pose; nodo de la cadena de objetos (+0 tabla, +4 siguiente)
constexpr std::uint32_t kRemoveNode = 0x00338160u, kGetGame = 0x001363C0u;
constexpr std::uint32_t kAddToTeam = 0x00281E90u, kFB660 = 0x001FB660u, k32E730 = 0x0032E730u, k1F62D0 = 0x001F62D0u, k2A7CD0 = 0x002A7CD0u;
constexpr std::uint32_t kDeleteArray = 0x00100380u;  // operator delete[]

constexpr std::uint16_t kNoCharacter = 255;          // id de personaje: entrada vacia / sin elegir
constexpr std::uint32_t kScanEnd = 0x2000000u;       // fin de los barridos de la RAM del juego (32 MB)
constexpr std::uint32_t kPartsSpan = 0x4000u;        // bytes desde el luchador en los que se buscan sus partes
constexpr std::uint32_t kVtableLow = 0x400000u, kVtableHigh = 0x600000u;  // rango donde se acepta una tabla virtual

// Lo que el luchador que sigue lleva de un asalto al siguiente.
struct Kept {
    float life = 0, cosmo = 0, gauge = 0;
    std::uint16_t cosmo_level = 0, gauge_level = 0;
};

struct Match {
    bool on = false, ordered = false;
    std::uint16_t members[2][3] = {};  // personajes de cada lado, en orden
    int next[2] = {};                  // proximo de members por entrar
    int revives[2] = {};
    std::uint32_t armed[2] = {};       // luchador al que se le puso el efecto de revivir
    int phase = 0;                     // 0 pelea; 1 cargando relevos; 2 esperando la entrada
    bool pending[2] = {};              // lados por relevar
    std::uint32_t who = 0;             // lado que esta cargando
    std::uint8_t pose[2][kPoseEnd - kPose] = {};
    Kept kept[2];
    std::uint16_t chars[kEntries] = {};
    std::uint32_t dead[2] = {};        // caido de cada lado y donde estaba anotado
    std::uint32_t refs[2][32] = {};    // lugar de cada referencia y a que parte del caido apuntaba
    std::uint32_t offs[2][32] = {};
    std::uint32_t ref_count[2] = {};
};

bool g_inside = false;

// Para probar el 3V3 en un solo proceso, sin la sala online: PS2_TEAM=3 (o 1), y PS2_TEAM_REVIVES=0..3. Sin la variable no
// cambia nada.
const bool g_test = [] {
    const char *team = std::getenv("PS2_TEAM");
    if (!team) return false;
    const char *revives = std::getenv("PS2_TEAM_REVIVES");
    ps2online::g_team = std::atoi(team) == 3 ? 3 : 1;
    ps2online::g_revives = revives ? std::atoi(revives) : 0;
    ps2online::g_plain = true;
    return true;
}();

// Llama a una funcion del juego y deja los registros como estaban; devuelve v0.
std::uint32_t guest(Cpu &c, std::uint32_t target, std::initializer_list<std::uint32_t> args) {
    static Cpu saved;
    std::memcpy(&saved, &c, sizeof c);
    const Reg regs[] = {a0, a1, a2, a3};
    int k = 0;
    for (const std::uint32_t v : args) set32(c.r[regs[k++]], v);
    g_inside = true;
    c.budget = 1000000;
    c.pc = target;
    call(c, target, 1u);
    g_inside = false;
    const std::uint32_t result = reg(c, v0);
    std::memcpy(&c, &saved, sizeof c);
    return result;
}
std::uint32_t method(std::uint32_t object, std::uint32_t table, std::uint32_t slot) { return ld32(ld32(object + table) + slot); }
// Suelta los buffers cargados del luchador (luch+192: el archivo del personaje de 1,2 MB en +960 y los de +900..+964, +1536) como
// release_stream_00157C10, pero sin destruir los objetos (+968/+972/+1520..+1528), que la escena todavia puede tener enlazados. Sin esto
// cada relevo deja ~3 MB en el monticulo y el segundo se queda sin memoria.
void release_buffers(Cpu &c, std::uint32_t holder) {
    if (ld8(holder + 885u) || ld16(holder + 886u) == kNoCharacter) return;  // copia prestada o vacio
    struct Buffer { std::uint32_t at, flag; };  // flag 0: siempre
    // MOD-HOOK: offsets de los buffers del luchador que se liberan en cada relevo; si falta uno el monticulo se llena.
    constexpr Buffer kBuffers[] = {{900u, 976u}, {904u, 977u}, {928u, 978u}, {932u, 979u}, {960u, 980u}, {964u, 0u}, {1536u, 0u}};
    for (const Buffer b : kBuffers) {
        const std::uint32_t p = ld32(holder + b.at);
        if (b.flag && !ld8(holder + b.flag)) continue;
        if (b.flag) st8(holder + b.flag, 0);
        st32(holder + b.at, 0);
        if (p) guest(c, kDeleteArray, {p});
    }
}
float lf(std::uint32_t at) { return std::bit_cast<float>(ld32(at)); }
void sf(std::uint32_t at, float v) { st32(at, std::bit_cast<std::uint32_t>(v)); }

// Saca al luchador de su equipo como el bucle de team_remove_all_slots_and_unlink_0028A6D0.
void leave_team(Cpu &c, std::uint32_t team, std::uint32_t fighter) {
    guest(c, method(fighter, 12u, 56u), {fighter});
    for (std::uint32_t k = 0; k < 16; ++k) {
        if (ld32(team + kSlots + 4u * k) != fighter) continue;
        st32(team + kSlots + 4u * k, 0);
        guest(c, kRemoveNode, {team + kList, fighter + 60u});
        if (i16(ld16(team + kLeader)) == i16(k)) st16(team + kLeader, 0xFFFFu);
        return;
    }
}

// Cada objeto que se carga se cuelga al final de una cadena: nodo en +3524 (tabla 0x5116F8) y siguiente en +3528 (en la
// partida: luchador 1 -> luchador 2 -> combate+64 -> ...). Destruir al luchador no lo descuelga: el anterior seguiria
// apuntando a memoria liberada. Se busca en la RAM el nodo que lo apunta (misma tabla) y se lo saltea. El relevo se
// cuelga solo al final al cargarse.
// Ademas el luchador cuelga de un objeto propio (+3520; su nodo en +56, tabla 0x4BB220, y +3532 apunta a su "siguiente"
// en +60): esa lista termina en el luchador, asi que se la deja vacia.
void unchain(std::uint32_t fighter) {
    const std::uint32_t node = fighter + kNode, kind = ld32(node), after = ld32(node + 4u);
    bool found = false;
    for (std::uint32_t at = 8; at < kScanEnd; at += 4)
        if (ld32(at) == node && at != node + 4u) {
            const std::uint32_t table = ld32(at - 4u);
            if (table == kind && !found) {
                st32(at, after);
                found = true;
            } else if (table == 0x4BB220u) {
                st32(at, 0u);
            }
        }
    if (!found) std::fprintf(stderr, "[team] el caido no estaba en la cadena de objetos\n");
}

// Las partes del luchador que cuelgan de la escena (un nodo en +480, hijo de un objeto que les pasa su matriz en cada cuadro con
// object_apply_mat4_and_notify_children_003188A0) quedan en la lista de hijos del padre: arreglo con los datos en +0, capacidad en +4 y cantidad en +16
// (get_array_entry_wrapping_negative_index_003219E0). Se sacan de cualquier arreglo asi los elementos que caen dentro del luchador.
void unparent(std::uint32_t f) {
    std::uint32_t hits[16], count = 0, removed = 0;
    for (std::uint32_t at = 8; at < kScanEnd && count < 16u; at += 4) {
        const std::uint32_t v = ld32(at);
        if (v <= f || v >= f + kPartsSpan || (at >= f - 0x100u && at < f + kPartsSpan)) continue;
        const std::uint32_t table = ld32(v + 144u);
        if (table >= kVtableLow && table < kVtableHigh && (table & 3u) == 0) hits[count++] = at;
    }
    // De atras para adelante: sacar un elemento corre los que le siguen en su arreglo.
    for (std::uint32_t h = count; h-- > 0;) {
        const std::uint32_t part = ld32(hits[h]);
        if (part <= f || part >= f + kPartsSpan) continue;
        for (std::uint32_t head = 8; head < kScanEnd; head += 4) {
            const std::uint32_t data = ld32(head), n = ld32(head + 16u);
            if (data == 0 || (data & 3u) || data > hits[h] || n == 0 || n > 4096u || ld32(head + 4u) < n) continue;
            if (hits[h] >= data + 4u * n || ((hits[h] - data) & 3u)) continue;
            bool children = true;  // en una lista de hijos de verdad todos tienen su tabla en +144
            for (std::uint32_t k = 0; k < n && children; ++k) {
                const std::uint32_t e = ld32(data + 4u * k), t = (e && e < kScanEnd) ? ld32(e + 144u) : 0u;
                children = t >= kVtableLow && t < kVtableHigh && (t & 3u) == 0;
            }
            if (!children) continue;
            for (std::uint32_t at = hits[h]; at + 4u < data + 4u * n; at += 4) st32(at, ld32(at + 4u));
            st32(head + 16u, n - 1u);
            std::fprintf(stderr, "[team] la parte +%u del caido sale de la escena (lista %08X, quedan %u)\n", part - f, head, n - 1u);
            ++removed;
            break;
        }
    }
    if (!removed) std::fprintf(stderr, "[team] el caido no tenia partes en la escena\n");
}

// Quien seguia anotando al caido (el rival en +96, una tabla global, un objeto del combate) no lo cambia la carga del relevo:
// el rival golpearia memoria liberada y rompe el heap en la carga siguiente. Se anotan esos lugares al destruirlo y, ya cargado
// el relevo, los que sigan iguales pasan a el. No cuentan la cabecera del bloque del caido ni sus partes (bloques liberados con
// un puntero a si mismos justo antes).
constexpr std::uint32_t kFighterSize = 0x4600u;  // el luchador llega hasta +17758 (STRUCTS.json)

void remember(Match &m, std::uint32_t i, std::uint32_t f) {
    m.dead[i] = f, m.ref_count[i] = 0;
    for (std::uint32_t at = 8; at < kScanEnd; at += 4) {
        const std::uint32_t v = ld32(at);
        if (v < f || v >= f + kFighterSize || ((v - f) & 3u) || (at >= f - 0x100u && at < f + kFighterSize)) continue;
        const std::uint32_t before = ld32(at - 4u);
        if (before > at && before <= at + 0x200u) continue;
        if (m.ref_count[i] < 32u) m.refs[i][m.ref_count[i]] = at, m.offs[i][m.ref_count[i]] = v - f, ++m.ref_count[i];
    }
}

void repoint(Match &m, std::uint32_t i, std::uint32_t fighter) {
    std::uint32_t moved = 0;
    for (std::uint32_t k = 0; k < m.ref_count[i]; ++k)
        if (ld32(m.refs[i][k]) == m.dead[i] + m.offs[i][k]) st32(m.refs[i][k], fighter + m.offs[i][k]), ++moved;
    std::fprintf(stderr, "[team] %u referencias al caido pasan al relevo\n", moved);
    m.ref_count[i] = 0;
}

// La parte por participante de match_build_combat_and_add_fighters_00278B00, con el control que ya tenia, y lo que hace la presentacion (fighter_hang_objects_002A7CD0).
void attach(Cpu &c, std::uint32_t match, std::uint32_t i) {
    const std::uint32_t cfg = match + kConfig + i * kEntry, fighter = ld32(match + kFighters + 4u * i);
    const std::uint32_t combat = ld32(match + kCombat), control = ld32(match + kControls + 4u * i);
    guest(c, kAddToTeam, {combat, ld16(cfg + 8u), fighter});
    if (control) guest(c, method(control, 56u, 176u), {control, fighter, ld16(cfg + 10u)});
    if (ld32(fighter + 3584u)) guest(c, kFB660, {ld32(fighter + 3584u), fighter});
    const std::uint32_t world = ld32(ld32(guest(c, kGetGame, {})) + 48u);
    if (ld32(fighter + 1164u)) guest(c, k32E730, {ld32(fighter + 1164u), world});
    guest(c, k1F62D0, {fighter + 192u, world});
    guest(c, k2A7CD0, {fighter});
    // Mostrarlo (metodo +40 de su tabla en +12: fighter_load_figure_table_002928B0 -> fighter_load_table_notify_subobject_001FA0C0 sobre el modelo en +192). Lo hace la presentacion
    // (estado 3), que el relevo se saltea: sin esto el modelo nunca entra en los hijos de la escena 0x527570 y no se dibuja.
    // El mundo es el de la pelea (combate+120): el de siempre, con 0, es el de los menus y su lista de dibujo no alcanza.
    guest(c, method(fighter, 12u, 40u), {fighter, ld32(combat + 120u), 0u});
}

// Empieza la carga del relevo del lado i (su luchador ya no esta).
void load(Match &m, std::uint32_t match, std::uint32_t i) {
    const std::uint32_t cfg0 = match + kConfig;
    for (std::uint32_t j = 0; j < kEntries; ++j)
        if (j != i) st16(cfg0 + j * kEntry, kNoCharacter);
    st16(cfg0 + i * kEntry, m.members[i][m.next[i]++]);
    m.who = i, m.pending[i] = false;
    st16(match + kLoading, u16(i));
    st16(match + kSub, 10u);
    st16(match + kState, 1u);
}

// Seleccion de personaje en 3V3 (menu_screen_construct_sprites_and_tasks_00198F80, el hijo de character_select_update_0019AB10): cada jugador confirma tres veces. Las dos primeras
// se anotan en g_picks y el jugador vuelve a elegir como si hubiera cancelado (sin el sonido); la tercera sigue el camino del
// juego. Se mira al entrar al hijo, antes de que pruebe si los dos decidieron (estado 101), sea cual sea el orden de las tareas.
constexpr std::uint32_t kSelect = 0x00198F80u, kFighterIds = dato::tabla_ids_personaje_seleccion, kAltIds = dato::tabla_ids_personaje_alternos;
void select(std::uint32_t child) {
    const std::uint32_t data = ld32(child + 88u), state = ld16(child);
    for (std::uint32_t p = 0; p < 2; ++p) {
        auto &picks = ps2online::g_picks[p];
        std::uint32_t count = 0;
        while (count < 3 && picks[count].load(std::memory_order_relaxed) != kNoCharacter) ++count;
        if (state == 140u && count) {  // volvieron atras: se empieza de nuevo
            for (auto &pick : picks) pick = kNoCharacter;
            continue;
        }
        const std::uint32_t player = ld32(child + 60u + 4u * p);
        if (!player || !data || ld16(player) != 403u || ld32(player + 68u) != 1u || count >= 2) continue;
        const std::uint32_t chosen = ld16(data + 1392u + 2u * p);
        const std::uint32_t id = ld32((ld8(data + 1396u + p) ? kAltIds : kFighterIds) + 4u * chosen);
        picks[count] = u16(id);
        std::fprintf(stderr, "[team] eleccion %u del jugador %u: %u (personaje %u, paleta %d)\n", count + 1, p + 1, chosen, id,
                     i16(ld16(data + 1388u + 2u * p)));
        st8(data + 1396u + p, 0);
        st16(data + 1388u + 2u * p, 0xFFFFu);
        st32(player + 68u, 0);
        if (const std::uint32_t portrait = ld32(player + 216u)) st16(portrait, 100u);
        st16(player, 4u);
    }
}

void entry(Cpu &c, std::uint32_t pc) {
    if (g_inside) return;
    if (pc == kSelect) {
        if (ps2online::g_plain.load(std::memory_order_relaxed) && ps2online::g_team.load(std::memory_order_relaxed) == 3) select(reg(c, a0));
        return;
    }
    if (pc != kUpdate) return;
    static Match m;
    const std::uint32_t match = reg(c, a0);
    const std::uint32_t state = ld16(match + kState), sub = ld16(match + kSub), combat = ld32(match + kCombat);
    if (state == 0u) {  // partida nueva
        m = Match{};
        if (!ps2online::g_plain.load(std::memory_order_relaxed)) return;
        const int team = ps2online::g_team.load(std::memory_order_relaxed) == 3 ? 3 : 1;
        const int revives = ps2online::g_revives.load(std::memory_order_relaxed);
        m.on = team == 3 || revives > 0;
        for (std::uint32_t i = 0; i < 2; ++i) {
            m.revives[i] = revives;
            m.next[i] = team == 3 ? 1 : 3;
            for (int k = 0; k < 3; ++k) m.members[i][k] = ps2online::g_picks[i][k].exchange(kNoCharacter, std::memory_order_relaxed);
        }
        if (m.on) std::fprintf(stderr, "[team] partida %s, revividas %d\n", team == 3 ? "3V3" : "1V1", revives);
        return;
    }
    if (!m.on) return;
    // Primera carga: la seleccion dejo en la configuracion la tercera eleccion; sale la primera y la tercera queda ultima.
    // Sin elecciones anotadas (revividas en 1V1, o una seleccion que no paso por aca) los relevos salen del plantel.
    if (state == 1u && m.phase == 0 && !m.ordered) {
        m.ordered = true;
        // MOD-HOOK: orden de los personajes que completan el equipo cuando no hay elecciones (se saltea el titular).
        constexpr std::uint16_t kRoster[] = {5, 7, 0, 1, 2, 3, 4};
        for (std::uint32_t i = 0; i < 2; ++i) {
            const std::uint32_t cfg = match + kConfig + i * kEntry;
            if (m.members[i][0] != kNoCharacter && m.members[i][1] != kNoCharacter) {
                m.members[i][2] = ld16(cfg);
                st16(cfg, m.members[i][0]);
            } else {
                m.members[i][0] = ld16(cfg);
                for (int k = 1, r = 0; k < 3; ++k) {
                    while (kRoster[r] == m.members[i][0]) ++r;
                    m.members[i][k] = kRoster[r++];
                }
            }
        }
        if (ps2online::g_expect_fighter)
            for (const auto &side : m.members)
                for (const std::uint16_t id : side) ps2online::g_expect_fighter(id);
        std::fprintf(stderr, "[team] equipos %u-%u-%u / %u-%u-%u (paso %u)\n", m.members[0][0], m.members[0][1], m.members[0][2], m.members[1][0],
                     m.members[1][1], m.members[1][2], sub);
        return;
    }
    // Durante un relevo (fase 2) preparar el asalto borra los efectos: eso no es una resurreccion y no se cuenta.
    if (state >= 4u && state <= 7u && m.phase != 2) {
        for (std::uint32_t i = 0; i < 2; ++i) {
            const std::uint32_t fighter = ld32(match + kFighters + 4u * i);
            if (!fighter) continue;
            const std::uint32_t flag = fighter + kStatus + kEffects + 8u * kRevive;
            if (ld8(flag)) continue;
            if (m.armed[i] == fighter) {
                --m.revives[i], m.armed[i] = 0;
                std::fprintf(stderr, "[team] el lado %u revivio; le quedan %d\n", i, m.revives[i]);
            }
            if (m.revives[i] > 0 && lf(fighter + kLife) > 0.0f) {
                st8(flag, 1);
                sf(flag + 4u, -1.0f);  // duracion del efecto de revivir
                m.armed[i] = fighter;
            }
        }
    }
    if (m.phase == 0 && state == 7u && sub == 12u) {
        std::uint32_t fighters[2], down = 0, relieved = 0;
        for (std::uint32_t i = 0; i < 2; ++i) {
            fighters[i] = ld32(match + kFighters + 4u * i);
            if (fighters[i] && lf(fighters[i] + kLife) <= 0.0f) {
                ++down;
                if (m.next[i] < 3) m.pending[i] = true, ++relieved;
            }
        }
        // Sin relevo el juego cierra la pelea como siempre: un K.O. definitivo gana, dos son empate. En un doble K.O. con relevo
        // de un solo lado, ese lado gana: su luchador queda con un hilo de vida y el juego ve un solo K.O. (ganador y perdedor,
        // combate+2008/+2012, todavia valen 0 en 7/12: el juego decide despues mirando las vidas).
        if (!relieved) return;
        if (down == 2 && relieved == 1) {
            const std::uint32_t i = m.pending[0] ? 0u : 1u;
            sf(fighters[i] + kLife, 1.0f);  // MOD-HOOK: vida con la que queda el ganador de un doble K.O. con reserva
            m.pending[i] = false;
            std::fprintf(stderr, "[team] doble K.O.: gana el lado %u, que tenia reserva\n", i);
            return;
        }
        for (std::uint32_t i = 0; i < 2; ++i)
            if (m.pending[i] && fighters[i]) release_buffers(c, fighters[i] + 192u);
        const std::uint32_t cfg0 = match + kConfig;
        for (std::uint32_t j = 0; j < kEntries; ++j) m.chars[j] = ld16(cfg0 + j * kEntry);
        for (std::uint32_t i = 0; i < 2; ++i) {
            const std::uint32_t f = fighters[i];
            if (!f) continue;
            m.kept[i] = {lf(f + kLife), lf(f + kCosmo), lf(f + kGauge), ld16(f + kCosmoLevel), ld16(f + kGaugeLevel)};
            if (!m.pending[i]) continue;
            for (std::uint32_t k = 0; k < kPoseEnd - kPose; ++k) m.pose[i][k] = ld8(f + kPose + k);
            const std::uint32_t team = combat + kTeams + kTeamSize * ld16(cfg0 + i * kEntry + 8u);
            leave_team(c, team, f);
            unchain(f);
            unparent(f);
            guest(c, method(f, 12u, 8u), {f, 1u});
            m.armed[i] = 0;
            st32(match + kFighters + 4u * i, 0);
            remember(m, i, f);
            std::fprintf(stderr, "[team] K.O. del lado %u (personaje %u); entra %u\n", i, m.chars[i], m.members[i][m.next[i]]);
        }
        m.phase = 1;
        load(m, match, m.pending[0] ? 0u : 1u);
        return;
    }
    if (m.phase == 1 && state == 1u && sub == 22u) {
        const std::uint32_t i = m.who, cfg0 = match + kConfig, fighter = ld32(match + kFighters + 4u * i);
        m.chars[i] = ld16(cfg0 + i * kEntry);
        if (fighter) {
            attach(c, match, i);
            // La presentacion no corre: la pose arranca de la del caido.
            for (std::uint32_t k = 0; k < kPoseEnd - kPose; ++k) st8(fighter + kPose + k, m.pose[i][k]);
        }
        std::fprintf(stderr, "[team] relevo del lado %u cargado: %08X (personaje %u)\n", i, fighter, m.chars[i]);
        if (fighter) repoint(m, i, fighter);
        if (m.pending[1u - i]) {
            load(m, match, 1u - i);
            return;
        }
        for (std::uint32_t j = 0; j < kEntries; ++j) st16(cfg0 + j * kEntry, m.chars[j]);
        st16(match + kState, 4u);
        st16(match + kSub, 0u);
        st8(match + 435u, 0);
        m.phase = 2;
        return;
    }
    if (m.phase == 2 && state == 5u) {  // preparar el asalto dejo a todos nuevos: el que sigue recupera lo suyo
        for (std::uint32_t i = 0; i < 2; ++i) {
            const std::uint32_t f = ld32(match + kFighters + 4u * i);
            if (!f || m.kept[i].life <= 0.0f) continue;
            sf(f + kLife, m.kept[i].life), sf(f + kCosmo, m.kept[i].cosmo), sf(f + kGauge, m.kept[i].gauge);
            st16(f + kCosmoLevel, m.kept[i].cosmo_level), st16(f + kGaugeLevel, m.kept[i].gauge_level);
        }
        m.kept[0] = m.kept[1] = Kept{};
        m.armed[0] = m.armed[1] = 0;  // se vuelven a armar en el cuadro siguiente
        m.phase = 0;
    }
}

}  // namespace team_battle
