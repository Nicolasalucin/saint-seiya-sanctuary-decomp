// La opcion ONLINE de «Batalla de los 1000 Dias». Lo incluye overrides.cpp; entry() corre al entrar a cada funcion enganchada.
// El menu de duelos es el objeto que atiende mode_select_screen_update_state_machine_0018AA50, tipo 0: cuatro placas de 224x64, una cada 64 lineas. Aca:
//   - menu_update_textures_and_slide_step_0018BEE0 (dibujo) se reemplaza: cinco placas mas chicas (55/64), una cada 55. La quinta es una placa de verdad, hecha por el constructor del
//     juego (menu_sprites_and_textures_construct_0018C680), que copia los movimientos de la cuarta. El submenu usa las mismas cinco con otras imagenes.
//   - move_cursor_0018BCE0 (cursor, una vez por cuadro de entrada) se reemplaza: cinco renglones. Con ONLINE marcado o el submenu abierto devuelve 0,
//     que para el juego es «ningun renglon elegido», asi que no lee confirmar ni cancelar.
//   - release_slots_0018C0C0 (destruye las placas): antes, la quinta y sus imagenes.
// Las imagenes las arma la PC del jugador con las de su juego (src/online/art.hpp). Sin panel (ps2online::g_panel) nada de esto corre.
// Evidencia: F-0164.
namespace online_menu {

using ps2online::Key;
using ps2online::Panel;
using ps2online::View;

constexpr std::uint32_t kDraw = 0x0018BEE0u, kCursor = 0x0018BCE0u, kDestroy = 0x0018C0C0u;
constexpr std::uint32_t kAllocate = 0x00100590u, kFree = 0x00100400u, kBuildRow = 0x0018C680u, kDrawRow = 0x0018CA30u;
constexpr std::uint32_t kSetImage = 0x0014CC60u, kSparkMode = 0x003B2110u, kSparkDraw = 0x003B1CC0u, kSound = 0x001CC8C0u;
constexpr std::uint32_t kTextureIndex = 0x004660E0u;  // [renglon * 3 + estado]
constexpr std::uint32_t kNative = 4, kRows = View::kRows, kOnline = 4;
constexpr std::uint32_t kGame = dato::puntero_juego, kStep = dato::paso_tiempo_combate;     // objeto raiz del juego (F-0148) y cuanto avanza este cuadro
constexpr float kDim = 0.3f, kFade = 0.04f;                            // renglon sin marcar, y cuanto se apaga por cuadro (0018AA50: 0,01 cuatro veces)
// MOD-HOOK: altura de la primera placa y separacion entre renglones; kPitch tambien fija cuanto se achican.
constexpr float kFirst = 120.0f, kPitch = 55.0f, kShrink = kPitch / 64.0f;
constexpr std::uint32_t kMagic = 0x4C4E4F53u;                          // marca del bloque propio en la memoria del juego
// MOD-HOOK: kImageSize es el maximo en bytes de cada imagen TIM de placa; una mas grande no se copia.
constexpr std::uint32_t kRowAt = 32, kImagesAt = 128, kImageSize = 0x4000;  // y lo que hay en el
constexpr std::uint32_t kLeaving = 1001;  // menu+0 (16 bits): en 1000 el juego saca sus placas de la escena; en 1001 espera a las chispas y destruye
constexpr std::uint32_t kMove = 0x1E, kAccept = 0x1F, kBack = 5;       // sonidos (0x3DFE14..)
// Bits de los botones del mando, como los leen s0 (recien pulsados) y s2 (con repeticion) en la funcion del cursor.
constexpr std::uint32_t kPadUp = 0x10u, kPadRight = 0x20u, kPadDown = 0x40u, kPadLeft = 0x80u;
constexpr std::uint32_t kPadCancel = 0x2000u, kPadConfirm = 0x4000u;

struct State {
    std::uint32_t block = 0, given = 0, menu = 0;  // el bloque alineado, lo que devolvio el juego, y el menu al que pertenece
    bool broken = false;
    bool detached = false;  // la quinta placa ya salio de la escena
    float glow[kRows] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f};  // brillo de los cinco renglones, como menu+184 para los cuatro del juego
};
State &state() {
    static State s;
    return s;
}

std::uint32_t bits(float v) { return std::bit_cast<std::uint32_t>(v); }
bool in_ram(std::uint32_t at, std::uint32_t size) { return at >= 0x00100000u && at < kRamSize && size <= kRamSize - at; }

// Llama a una funcion del juego sin que cueste tiempo del juego ni toque sus registros. Devuelve v0.
std::uint32_t apart(Cpu &c, std::uint32_t target, std::initializer_list<std::uint32_t> args, float f12 = 0.0f) {
    static Cpu saved;
    if (state().broken) return 0;
    std::memcpy(&saved, &c, sizeof c);
    int r = a0;
    for (const std::uint32_t v : args) li(c, static_cast<Reg>(r++), v);
    c.f[12] = bits(f12);
    li(c, sp, reg(c, sp) - 64u);
    c.budget = 50000000;
    const bool back = jal(c, target, kDraw, 0u);
    const std::uint32_t result = reg(c, v0);
    std::memcpy(&c, &saved, sizeof c);
    if (!back) {
        state().broken = true;
        std::fprintf(stderr, "[online] %06X no volvio: sin menu online\n", target);
    }
    return result;
}

std::uint32_t row_at(std::uint32_t menu, std::uint32_t i) { return ld32(menu + 64u + i * 4u); }

// El bloque de este menu: la quinta placa y el lugar para las cinco imagenes. 0 si el juego no tiene memoria.
std::uint32_t block(Cpu &c, std::uint32_t menu) {
    State &s = state();
    if (s.block && s.menu == menu && ld32(s.block) == kMagic && ld32(s.block + 4u) == menu) return s.block;
    s = {.broken = s.broken};
    const std::uint32_t given = apart(c, kAllocate, {kImagesAt + kRows * kImageSize + 128u});
    if (!in_ram(given, kImagesAt + kRows * kImageSize + 128u)) return 0;
    s.given = given, s.block = (given + 127u) & ~127u, s.menu = menu;
    std::memset(g_ram + s.block, 0, kImagesAt + kRows * kImageSize);
    apart(c, kBuildRow, {s.block + kRowAt, ld32(menu + 60u), 0u, 1u});
    const std::uint32_t row = s.block + kRowAt;
    st8(row + 76u, 1);
    // Como mode_select_screen_update_state_machine_0018AA50 despues de construir cada placa: sus tres partes entran en la escena. Sin esto se calculan pero no se dibujan.
    for (const std::uint32_t member : {8u, 56u}) {
        const std::uint32_t part = ld32(row + member);
        apart(c, ld32(ld32(part + 8u) + 40u), {part});
    }
    const std::uint32_t scene = ld32(ld32(kGame) + 8u), spark = ld32(row + 64u);
    apart(c, ld32(ld32(spark + 16u) + 36u), {spark, scene ? scene + 672u : 0u});
    st32(s.block + 4u, menu);
    st32(s.block, kMagic);
    return s.block;
}

bool mine(std::uint32_t menu) { return state().block && state().menu == menu && ld32(state().block) == kMagic; }

// Como mode_select_screen_update_state_machine_0018AA50 en su etapa 1000. Sin esto la escena sigue recorriendo las partes cuando su memoria ya es de otro.
void detach(Cpu &c, std::uint32_t menu) {
    if (!mine(menu) || std::exchange(state().detached, true)) return;
    const std::uint32_t row = state().block + kRowAt;
    for (const auto &[member, table, entry] : {std::tuple{8u, 8u, 44u}, std::tuple{56u, 8u, 44u}, std::tuple{64u, 16u, 20u}}) {
        const std::uint32_t part = ld32(row + member);
        apart(c, ld32(ld32(part + table) + entry), {part});
    }
}

void destroy(Cpu &c, std::uint32_t menu) {
    State &s = state();
    if (!mine(menu)) return;
    detach(c, menu);
    const std::uint32_t row = s.block + kRowAt;
    // Como release_slots_0018C0C0 con las suyas: el destructor virtual de cada parte (entrada 2 de su tabla), con 1 para que libere la memoria.
    for (const auto &[member, table] : {std::pair{4u, 60u}, std::pair{8u, 8u}, std::pair{52u, 60u}, std::pair{56u, 8u}, std::pair{64u, 16u}})
        if (const std::uint32_t part = ld32(row + member)) apart(c, ld32(ld32(part + table) + 8u), {part, 1u});
    st32(s.block, 0u);
    apart(c, kFree, {s.given});
    s = {.broken = s.broken};
}

// La imagen original de un renglon, como la busca menu_update_textures_and_slide_step_0018BEE0.
std::uint32_t own_image(std::uint32_t row) {
    const std::uint32_t archive = ld32(ld32(row) + 8u), index = ld32(kTextureIndex + (ld32(row + 72u) * 3u + ld32(row + 68u)) * 4u);
    return ld32(archive + 24u) + ld32(ld32(archive + 20u) + index * 4u);
}

std::uint32_t put_image(std::uint32_t at, std::uint32_t slot, const std::vector<std::uint8_t> &image) {
    const std::uint32_t to = at + kImagesAt + slot * kImageSize;
    if (image.size() <= kImageSize && std::memcmp(g_ram + to, image.data(), image.size())) std::memcpy(g_ram + to, image.data(), image.size());
    return to;
}

// Las cuatro esquinas de la placa: las escribe el constructor una sola vez, con 112 x 32.
void shrink(std::uint32_t sprite) {
    const std::uint32_t corners = ld32(sprite + 160u);
    for (std::uint32_t i = 0; i < 4; ++i) {
        st32(corners + i * 8u, bits((i < 2 ? -112.0f : 112.0f) * kShrink));
        st32(corners + i * 8u + 4u, bits((i & 1u ? 32.0f : -32.0f) * kShrink));
    }
}

void tint(std::uint32_t row, float bright) {
    for (std::uint32_t i = 0; i < 3; ++i) st32(row + 32u + i * 4u, bits(bright));
}

// El juego apaga de a poco los cuatro suyos segun su cursor. Para la quinta y el submenu, la misma cuenta con lo marcado aca.
void fade(std::uint32_t menu, int marked, bool open, unsigned steady) {
    State &s = state();
    bool moving = open;
    for (std::uint32_t i = 0; i < kNative; ++i) moving |= std::bit_cast<float>(ld32(menu + 184u + i * 4u)) < 1.0f;  // ya termino de entrar
    const float step = kFade * std::clamp(std::bit_cast<float>(ld32(kStep)), 0.0f, 4.0f);
    for (int i = 0; i < static_cast<int>(kRows); ++i) s.glow[i] = i == marked || (open && (steady >> i & 1u)) || !moving ? 1.0f : std::max(kDim, s.glow[i] - step);
}

void draw_row(Cpu &c, std::uint32_t menu, std::uint32_t row, std::uint32_t place, std::uint32_t image, bool marked, bool crossed) {
    const std::uint32_t spark = ld32(row + 64u), was_y = ld32(row + 20u), was_cross = ld32(row + 60u);
    shrink(ld32(row + 8u)), shrink(ld32(row + 56u));
    st32(row + 20u, bits(kFirst + kPitch * static_cast<float>(place)));
    if (!crossed) st32(row + 60u, 0u);
    st32(spark + 80u, bits(216.0f * kShrink)), st32(spark + 84u, bits(56.0f * kShrink));
    apart(c, kSparkMode, {spark, marked ? 1u : 0u});
    st32(row + 68u, marked ? 0u : 1u);
    apart(c, kSetImage, {ld32(row + 4u), image ? image : own_image(row), 1u, 1u});
    if (ld8(menu + 209u)) {
        std::memcpy(g_ram + spark + 96u, g_ram + row + 16u, 16);
        st32(spark + 112u, ld32(row + 48u));
        apart(c, kSparkDraw, {spark}, 1.0f);
    }
    apart(c, kDrawRow, {row});
    st32(row + 20u, was_y);
    st32(row + 60u, was_cross);
}

bool draw(Cpu &c, std::uint32_t menu, Panel &panel) {
    if (!ld8(menu + 152u)) return false;
    for (std::uint32_t i = 0; i < kNative; ++i)
        if (!in_ram(row_at(menu, i), 80u)) return false;
    const std::uint32_t at = block(c, menu);
    if (!at) return false;
    const std::uint32_t fifth = at + kRowAt, last = row_at(menu, kNative - 1u);
    std::memcpy(g_ram + fifth + 16u, g_ram + last + 16u, 32);  // posicion y color
    st32(fifth + 48u, ld32(last + 48u));
    const View view = panel.view();
    const std::uint32_t chosen = ld32(menu + 156u);
    fade(menu, view.open ? view.marked : static_cast<int>(chosen), view.open, view.steady);
    for (std::uint32_t i = 0; i < kRows; ++i) {
        const std::uint32_t row = i < kNative ? row_at(menu, i) : fifth;
        const std::uint32_t was[3] = {ld32(row + 32u), ld32(row + 36u), ld32(row + 40u)};
        if (view.open || i == kOnline) tint(row, state().glow[i]);
        if (view.open) {
            if (view.rows[i]) draw_row(c, menu, row, i, put_image(at, i, *view.rows[i]), view.marked == static_cast<int>(i), false);
        } else {
            draw_row(c, menu, row, i, i < kNative ? 0u : put_image(at, i, panel.plaque()), chosen == i, i < kNative);
        }
        for (std::uint32_t k = 0; k < 3; ++k) st32(row + 32u + k * 4u, was[k]);
    }
    return !state().broken;
}

void sound(Cpu &c, std::uint32_t menu, std::uint32_t id) {
    if (const std::uint32_t player = ld32(ld32(menu + 60u) + 1268u)) apart(c, kSound, {player, id, 127u, 64u});
}

// v0: si el juego puede leer confirmar y cancelar para el renglon marcado.
bool cursor(Cpu &c, std::uint32_t menu, Panel &panel) {
    const std::uint32_t pressed = reg(c, s0) & 0xFFFFu, repeated = reg(c, s2) & 0xFFFFu;
    const int step = static_cast<int>(reg(c, a1));
    const auto enabled = [&](std::uint32_t i) { return i == kOnline || ld8(row_at(menu, i) + 76u) != 0; };
    if (const View before = panel.view(); before.open) {
        const auto tell = [&](Key key, std::uint32_t id) { panel.key(key), sound(c, menu, id); };
        // MOD-HOOK: que boton manda cada tecla al submenu online y con que sonido.
        if (repeated & kPadUp) tell(Key::up, kMove);
        else if (repeated & kPadDown) tell(Key::down, kMove);
        else if (repeated & kPadLeft) tell(Key::left, kMove);
        else if (repeated & kPadRight) tell(Key::right, kMove);
        else if (pressed & kPadConfirm) tell(Key::confirm, kAccept);
        else if (pressed & kPadCancel) tell(Key::cancel, kBack);
        return false;
    }
    std::uint32_t at = ld32(menu + 156u);
    const std::uint32_t was = at;
    if (at >= kRows) at = 0;
    if (step || !enabled(at)) do at = (at + (step < 0 ? kRows - 1u : 1u)) % kRows; while (!enabled(at));
    st32(menu + 156u, at);
    if (at != was) sound(c, menu, kMove);
    if (at != kOnline) return true;
    if (pressed & kPadConfirm) sound(c, menu, kAccept), panel.open();
    else if (pressed & kPadCancel) {  // volver: lo hace el juego, que solo conoce cuatro renglones
        st32(menu + 156u, kNative - 1u);
        return true;
    }
    return false;
}

bool entry(Cpu &c, std::uint32_t pc, Panel &panel) {
    if (pc != kDraw && pc != kCursor && pc != kDestroy) return false;
    const std::uint32_t menu = reg(c, a0);
    if (state().broken || !in_ram(menu, 212u)) return false;
    if (panel.playing()) {
        if (pc == kDraw && ld32(menu + 148u) == 0) panel.returned();
        return false;
    }
    if (pc == kDestroy) return destroy(c, menu), false;
    if (ld32(menu + 148u) != 0) return false;
    if (pc == kDraw) {
        if (ld16(menu) >= kLeaving) {
            detach(c, menu);
            if (!mine(menu)) return false;  // ya destruido: no se arma otra vez
        }
        if (!draw(c, menu, panel)) return false;
    } else li(c, v0, cursor(c, menu, panel) ? 1u : 0u);
    c.budget -= 200;  // costo fijo en ciclos que se le cobra al juego por la funcion reemplazada
    return leave(c);
}

}  // namespace online_menu
