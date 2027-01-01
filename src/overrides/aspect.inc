// Pantalla ancha de verdad (Hor+). Lo incluye overrides.cpp; aspect_entry() corre al entrar a cada funcion enganchada, antes del reemplazo.
// Por que: el juego ignora el ajuste 16:9 de la consola y dibuja siempre en 4:3 (F-0159); presentar eso en 16:9 lo estira.
// Que hace, con k = (4/3) / proporcion de la imagen:
//   - Proyeccion: camera_build_view_screen_matrices_00317A00, llamada por la camara (camera_apply_fov_via_method_0015E340), recibe en f13 la escala horizontal, 1,0. Con k se ve mas arena a los lados. Es la
//     misma constante que cambia el parche de pantalla ancha de PCSX2 (F-0015), pero solo la horizontal.
//   - Logica: fight_camera_mode_04_pair_002868F0 (camara de pelea con dos luchadores) usa camara+320 para saber si los dos entran en cuadro. Se le muestra la matriz de
//     4:3, calculada por el juego, y decide lo mismo en las dos proporciones.
//   - Sprites: los cinco armadores de paquetes 2D terminan en packet_append_block_00325650 con las X ya en coordenadas del GS. Se acercan al centro por k. Excepto
//     los colores lisos a pantalla entera (fundidos), y los que usan de textura la propia pantalla (desenfoques), que la cubren toda. Los destellos del sol
//     (maybe_FlareDraw_003433B0) ya estan en su lugar por la proyeccion: solo se angostan.
//   - Una imagen que cubre toda la pantalla (titulo, video, ilustraciones): con g_picture_fill se agranda entera, sin deformarla, hasta cubrir
//     16:9, y pierde un octavo arriba y otro abajo. Lo que falte de ancho (clasico, o ventanas mas anchas que 16:9) es una franja negra con su
//     misma transparencia. Los logos del arranque no se agrandan: son letras sobre negro, y el recorte las cortaria.
//   - Los personajes del titulo son recortes sueltos sobre ese fondo, varios cortados por el borde de la pantalla. Agrandarlos les cortaria la cara:
//     conservan el tamaño y se reparten por el ancho nuevo, asi el que tocaba el borde lo sigue tocando.
//   - Una ilustracion de toda la altura pegada a un solo borde (retratos de los ataques especiales) se achica hacia ese borde y sigue pegada a el.
//   - Un panel de lado a lado (texto de los menus) y los bordes que el juego dibuja pegados por fuera de la pantalla no se tocan: siguen de lado a lado.
//   - Los fondos de efecto de las cinematicas (espiral, lineas de velocidad, resplandores) no son sprites sino laminas de cuatro vertices en 3D, del
//     tamaño justo para 4:3 (F-0163). La que mira a la camara y cubre el cuadro de 4:3 se ensancha hasta cubrir el nuevo.
//   - En la seleccion de escenario, con g_picture_room, el cartel con el nombre y el marco de la vista suben: abajo queda lugar para la franja de la musica.
// Apagado salvo que alguien ponga g_picture_aspect: ni una lectura de la memoria del juego.
// Verificacion: F-0159 (Shun contra Shiryu, 9000 fotogramas: 1652 de 1652 estados de camara y luchadores iguales en 4:3 y 16:9).
namespace aspect {

constexpr std::uint32_t kProjection = 0x00317A00u, kFromCamera = 0x0015E468u, kUpdateProjection = 0x0015E340u, kBuildView = 0x0031A3D0u;
constexpr std::uint32_t kMultiply = 0x00322740u, kPairFraming = 0x00286AF0u, kIdentity = 0x00322CE0u;
constexpr std::uint32_t kSpriteDraw = 0x0014BAE0u, kFlareReturn = 0x003437D8u, kSendPacket = 0x00325650u;
constexpr std::uint32_t kFlat = 0x0031E060u, kTextured = 0x0031DC10u, kRotated = 0x0031D594u, kColorMesh = 0x0031CF50u, kTextureMesh = 0x0031C900u;
constexpr std::uint32_t kDrawCamera = 0x003178A0u, kMeshPart = 0x0032CD40u, kSendMatrix = 0x00325720u, kPartMatrix = 0x0032CDC8u, kGroup = 0x003191A0u, kGroupMatrix = 0x00316408u;
constexpr std::uint32_t kGrid = 1024;  // vertices de la lamina mas fina que se reconoce como fondo
constexpr float kCurve = 0.3f;         // y cuanto puede combarse, en proporcion a su lado mayor
constexpr std::uint32_t kPacketEnd = 32;  // del objeto que arma paquetes: donde escribe el proximo
constexpr std::uint32_t kObjectMatrix = 0x003164B4u;  // donde vuelve el envio del objeto: indicador, color y su matriz (6 x 16 bytes)
constexpr std::uint32_t kSkinned = 0x004CCD40u;  // tabla virtual de las piezas que llevan una matriz por hueso; las demas usan la del objeto
constexpr std::uint32_t kScreenMatrix = 320u;  // de la camara: proyeccion por pantalla
constexpr int kWidth = 512 * 16, kHeight = 512 * 16;  // el cuadro en coordenadas del GS
constexpr int kPixel = 16;  // un pixel en coordenadas del GS; tambien la tolerancia para "toca el borde"
// MOD-HOOK: tope del agrandado de las imagenes a pantalla completa; mas alto recorta mas arriba y abajo.
constexpr float kMostZoom = 4.0f / 3.0f;       // lo que hace falta para cubrir 16:9
constexpr std::uint16_t kHalfTexel = 8;
// Agrandamiento de los personajes de los costados del titulo en 16:9 (1,2: cierra el hueco bajo "Press START" sin taparle la cara al logo).
// MOD-HOOK: subirlo acerca los personajes al centro y tapa mas el logo.
constexpr float kTitleZoom = 1.2f;
// Acercamiento de la camara del menu principal en 16:9: con 1,18 se ve un ancho de 1,13 veces el de 4:3 y la caja de al lado queda afuera
// (con 1,0 se veian 3 cajas; probado en el giro del carrusel, 2700 a 3000, nunca mas de 2). La logica no cambia: mismos ciclos que sin el.
// MOD-HOOK: zoom del menu principal; se limita a 1/k (ver menu_zoom).
constexpr float kMenuZoom = 1.18f;
// MOD-HOOK: la seleccion de escenario: cuanto suben el cartel y el marco, y desde que altura un dibujo es de los de abajo (en pixeles de 512x512; el marco termina en 497).
constexpr int kRoom = 32, kLowerPart = 230;
constexpr std::uint32_t kTaskLists = 0x004EE018u, kStageSelection = 0x004BD944u;  // las listas de tareas, y la tabla de la tarea que arma esa pantalla
constexpr std::uint32_t kLogos = 6u, kTitle = 8u, kSelect = 11u, kStory = 12u;  // modos del juego: logos del arranque; titulo y menu principal; seleccion y VS; historia

struct Camera {
    float scale = 1.0f;         // la k con la que se calculo su proyeccion
    float focus = 1.0f;         // y el acercamiento (menu_zoom) con el que se calculo
    std::uint8_t classic[64];   // camara+320 en 4:3
};

struct State {
    std::unordered_map<std::uint32_t, Camera> cameras;
    std::uint32_t swapped = 0;  // direccion que muestra la matriz de 4:3, o 0
    std::uint8_t wide[64];
    std::uint32_t trimmed = 0;  // donde se recorto una UV, o 0; y el valor que tenia
    std::uint16_t trimmed_was = 0;
    std::uint32_t camera = 0, part = 0;  // la camara con la que se dibuja, y la pieza de malla que se esta mandando
    std::uint32_t widened = 0;  // matriz de una lamina ensanchada, o 0; y lo que tenia
    std::uint8_t narrow[64];
    std::uint32_t object = 0;  // la matriz del objeto que se esta dibujando, en su copia del paquete
    std::uint64_t backdrop = 0;  // ultimo fotograma con una imagen agrandada, mas uno
    bool inside = false, flat = false, flare = false, screen_copy = false;
};
State g_state;  // fuera de state(): adentro, cada pregunta pasaba antes por la guarda de la primera vez
State &state() { return g_state; }

float scale() {
    const float a = g_picture_aspect.load(std::memory_order_relaxed);
    return a > 0.0f ? (4.0f / 3.0f) / a : 1.0f;
}

std::uint32_t game_mode();

// En el menu principal (las cajas de Pandora, modo kTitle), el campo de 16:9 deja ver una caja de oro mas que el de 4:3. Se acerca la camara
// (distancia focal por z, sin deformar) para que el ancho visto quede cerca del de 4:3, a cambio de recortar un poco arriba y abajo.
float menu_zoom() {
    if (scale() >= 1.0f || game_mode() != kTitle) return 1.0f;
    return std::clamp(kMenuZoom, 1.0f, 1.0f / scale());
}

// El modo en el que esta el juego (F-0159), o 0 si todavia no hay ninguno.
std::uint32_t game_mode() {
    std::uint32_t at = dato::puntero_juego;
    for (const std::uint32_t offset : {24u, 4u, 60u}) {
        const std::uint32_t object = ld32(at);
        if (object < 0x00100000u || object >= kRamSize - 64u) return 0;
        at = object + offset;
    }
    return ld32(at);
}

// Llama a una funcion del juego y deja los registros, la direccion de retorno y el presupuesto de ciclos como estaban.
void call_apart(Cpu &c, std::uint32_t target) {
    static Cpu saved;
    std::memcpy(&saved, &c, sizeof c);
    state().inside = true;
    c.budget = 1000000;
    call(c, target, 1u);
    state().inside = false;
    std::memcpy(&c, &saved, sizeof c);
}

// Cada columna del marco VS adorna solo media altura: la izquierda la de arriba y la derecha la de abajo. En 16:9 los lados quedan a la vista y se nota
// el hueco. La columna se corta en la mitad de la pantalla y se manda antes una copia en espejo, que completa el lado: se juntan ahi, sin costura.
// `at` es la X del primer vertice; S y T (decimales, con Q = 1) estan 16 y 12 bytes antes.
void whole_column(Cpu &c, std::uint32_t at, std::uint32_t step, std::uint32_t count, int upper, int lower, int middle) {
    if (count != 4 || upper >= middle || lower <= middle) return;
    const bool above = middle - upper > lower - middle;  // la que llega al borde de arriba
    const int outer = above ? upper : lower, inner = above ? lower : upper;
    for (std::uint32_t i = 0; i < count; ++i) {
        if (const int y = ld16(at + i * step + 2u); y != upper && y != lower) return;
    }
    float outer_t = 0.0f, inner_t = 0.0f;
    for (std::uint32_t i = 0; i < count; ++i) (ld16(at + i * step + 2u) == outer ? outer_t : inner_t) = std::bit_cast<float>(ld32(at + i * step - 12u));
    const float cut_t = outer_t + (inner_t - outer_t) * static_cast<float>(middle - outer) / static_cast<float>(inner - outer);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t vertex = at + i * step;
        if (ld16(vertex + 2u) == outer) st16(vertex + 2u, u16(2 * middle - outer));
        else st16(vertex + 2u, u16(middle)), st32(vertex - 12u, std::bit_cast<std::uint32_t>(cut_t));
    }
    call_apart(c, kSendPacket);
    for (std::uint32_t i = 0; i < count; ++i) {
        if (const std::uint32_t y = at + i * step + 2u; ld16(y) != middle) st16(y, u16(outer));
    }
}

// La seleccion de escenario existe, tambien mientras entra y sale. La lista de tareas: centinela en +12, primer nodo en +16; cada nodo, el siguiente en +4 y la tarea en +12.
bool stage_selection() {
    const auto word = [](std::uint32_t at) { return at &= 0x1FFFFFFFu, at >= 0x1000u && at <= kRamSize - 4u && !(at & 3u) ? ld32(at) : 0u; };
    const std::uint32_t list = word(word(kTaskLists));
    std::uint32_t node = list ? word(list + 16u) : 0u;
    for (int k = 0; k < 64 && node && node != list + 12u; ++k, node = word(node + 4u))
        if (word(word(node + 12u) + 36u) == kStageSelection) return true;
    return false;
}

void sprite_packet(Cpu &c, std::uint32_t kind) {
    State &s = state();
    const bool flare = std::exchange(s.flare, false);
    const std::uint32_t src = c.r[a1].w[0], size = c.r[a2].w[0];
    // Donde esta la X de cada vertice (los 16 bits bajos de XYZ2) y, relativo a ella, su color.
    std::uint32_t first = 64, step = 24, count = 2;
    int color = 0;  // 0: un solo color para todo el paquete, en +80
    if (kind == kFlat) first = 24, step = 16;
    else if (kind == kRotated) count = 4;
    else if (kind == kColorMesh) first = 56, step = 16, count = (size - 48) / 16, color = -8;
    else if (kind == kTextureMesh) first = 64, step = 24, count = (size - 48) / 24, color = -8;
    if (size < 48 || size > 0x10000 || !count || first + (count - 1) * step + 8 > size || src >= kRamSize || size > kRamSize - src) return;

    const int origin = static_cast<int>(ld32(c.r[a0].w[0] + 288u)), top = static_cast<int>(ld32(c.r[a0].w[0] + 292u));
    int low = 0xFFFF, high = 0, upper = 0xFFFF, lower = 0;
    for (std::uint32_t i = 0; i < count; ++i) {
        const int x = ld16(src + first + i * step), y = ld16(src + first + i * step + 2u);
        low = std::min(low, x), high = std::max(high, x), upper = std::min(upper, y), lower = std::max(lower, y);
    }
    const bool full = low <= origin + kPixel && high >= origin + kWidth - kPixel;
    const bool tall = upper <= top + kPixel && lower >= top + kHeight - kPixel;
    if (g_picture_room.load(std::memory_order_relaxed) && !tall && (upper + lower) / 2 - top >= kLowerPart * kPixel && stage_selection())
        for (std::uint32_t i = 0; i < count; ++i) {
            const std::uint32_t at = src + first + i * step + 2u;
            st16(at, u16(ld16(at) - kRoom * kPixel));
        }
    if (!(g_picture_aspect.load(std::memory_order_relaxed) > 0.0f)) return;
    if ((kind == kFlat && (full || tall)) || (kind == kTextured && s.screen_copy)) return;
    const bool covers = full && tall && kind != kFlat;
    const auto at_edge = [](int x, int edge) { return std::abs(x - edge) <= kPixel; };
    if (!flare && !covers && kind == kTextured) {
        if (at_edge(low, origin) && at_edge(high, origin + kWidth)) return;  // panel de lado a lado
        if (at_edge(high, origin) || at_edge(low, origin + kWidth)) return;  // su borde, pegado por fuera
    }
    const bool fill = g_picture_fill.load(std::memory_order_relaxed);
    const float most = std::clamp(1.0f / scale(), 1.0f, kMostZoom), zoom = covers && fill && game_mode() != kLogos ? most : 1.0f;
    if (zoom > 1.0f) s.backdrop = frames_run() + 1u;
    const float k = scale() * zoom;
    float centre = flare ? static_cast<float>(low + high) * 0.5f : static_cast<float>(origin + kWidth / 2);
    const bool touches = at_edge(low, origin) || at_edge(high, origin + kWidth) || at_edge(lower, top + kHeight);
    float title_x = 0.0f;  // donde empieza una pieza del titulo
    const bool titled = fill && k < 1.0f && !covers && kind == kTextured && touches && s.backdrop == frames_run() + 1u && game_mode() == kTitle;
    if (titled) {
        // El punto fijo que deja el borde izquierdo en el borde izquierdo de la imagen, el derecho en el derecho, y lo demas en proporcion.
        const float spare = static_cast<float>(kWidth - (high - low)), at = spare > 0.0f ? static_cast<float>(low - origin) / spare : 0.5f;
        const float shown = static_cast<float>(kWidth) * k * most, left = static_cast<float>(origin) + (static_cast<float>(kWidth) - shown) * 0.5f;
        const float start = left + at * (shown - static_cast<float>(high - low) * k);
        // Pegados a los bordes, los personajes de los costados dejaban un hueco bajo "Press START". Se agrandan por kTitleZoom alrededor del punto
        // de la pieza que queda fijo (su borde exterior, si toca uno) y de la base de la pantalla: siguen llegando al borde y su lado interior se acerca
        // al centro. Correrlos sin agrandarlos dejaba ver el corte de su dibujo (terminan en el borde de 4:3).
        const float anchor = start + at * static_cast<float>(high - low) * k;
        title_x = anchor + (start - anchor) * kTitleZoom;
    }
    // Una ilustracion de arriba a abajo pegada a un borde (el retrato de los ataques especiales de la historia) sigue pegada a ese borde.
    // En la historia tambien mientras entra desde afuera. En los demas modos, solo si termina justo en el borde (Atenea, tras la derrota): los retratos
    // de la seleccion pasan el borde por 52 a 80 pixeles en algunos cuadros de su entrada, y pegarlos los haria saltar.
    const bool past = game_mode() == kStory;
    const bool to_left = at_edge(low, origin) || (past && low < origin), to_right = at_edge(high, origin + kWidth) || (past && high > origin + kWidth);
    // Los personajes del titulo son altos y tocan un borde: ya los ubico la regla del titulo, que no se pisa.
    if (!titled && tall && kind == kTextured && to_left != to_right) centre = static_cast<float>(to_left ? origin : origin + kWidth);
    const auto near = [](int at, int px) { return std::abs(at - px * kPixel) <= kPixel; };
    // El Seiya de pixeles de las pantallas de carga va en la esquina de abajo a la derecha. Conserva su margen con el borde, que con la imagen ancha
    // esta mas lejos: llevado hacia el centro quedaba suelto en medio del negro (F-0272).
    // MOD-HOOK: rectangulo del muñeco de carga, en pixeles de 512x512.
    const bool loading = near(low - origin, 420) && near(high - origin, 484) && near(upper - top, 342) && near(lower - top, 489);
    if (loading && fill && kind == kTextured) centre = static_cast<float>(origin + kWidth);
    const auto narrow = [&](int x) {
        if (titled) return static_cast<int>(std::floor(title_x + static_cast<float>(x - low) * k * kTitleZoom + 0.5f));
        return static_cast<int>(std::floor(centre + static_cast<float>(x - centre) * k + 0.5f));
    };

    std::uint32_t corners = 0;
    for (std::uint32_t i = 0; i < count; ++i) {
        const int x = ld16(src + first + i * step);
        corners += x == low || x == high;
    }
    std::uint8_t packet[160];
    if (covers && corners == count && count <= 4 && size <= sizeof packet) {
        std::memcpy(packet, g_ram + src, size);
        const int sides[2][2] = {{origin, narrow(low)}, {narrow(high), origin + kWidth}};
        for (const auto &side : sides) {
            if (side[0] >= side[1]) continue;
            for (std::uint32_t i = 0; i < count; ++i) {
                const std::uint32_t at = src + first + i * step, rgb = color ? at + u32(color) : src + 80u;
                st16(at, u16(ld16(at) == low ? side[0] : side[1]));
                st16(rgb, 0), st8(rgb + 2u, 0);  // negro; la transparencia queda
            }
            call_apart(c, kSendPacket);
            std::memcpy(g_ram + src, packet, size);
        }
    }
    if (kind == kTextured && k < 1.0f && !covers) {
        // UV de las dos esquinas (registro UV, 4 bits de fraccion), en +48 y +72. El juego las da justas para el ancho original: con otro ancho, la
        // ultima columna leeria medio texel fuera de la textura y saldria una raya del color del lado opuesto. El juego reusa el paquete sin
        // reescribirlas: entry() devuelve el valor en la llamada siguiente, con el paquete ya enviado.
        const std::uint32_t left = src + 48u, right = src + 72u, far = ld16(right) > ld16(left) ? right : left;
        if (std::abs(static_cast<int>(ld16(right)) - static_cast<int>(ld16(left))) > 16) {
            s.trimmed = far, s.trimmed_was = ld16(far);
            st16(far, u16(s.trimmed_was - kHalfTexel));
        }
    }
    // El marco de piedra de la pantalla VS (F-0166): las dos columnas van pegadas cada una a su borde, sin cambiar de forma; los escalones van de su
    // columna al retrato, que sigue centrado, y se estiran a lo ancho para unirlos. Se reconocen por el rectangulo exacto, en pixeles de 512x512.
    // Es la misma pantalla en Versus (kSelect) y antes de cada pelea de la historia (kStory).
    struct Piece { int x0, y0, x1, y1, from, to; };  // y a que se pega cada punta: -1 borde izquierdo, 0 centro, +1 borde derecho
    // MOD-HOOK: rectangulos del marco VS; una textura con otra geometria no se reconoce y se trata como sprite comun.
    static constexpr Piece kFrame[] = {{8, 9, 112, 301, -1, -1}, {72, 9, 328, 146, -1, 0}, {400, 210, 504, 502, 1, 1}, {184, 365, 440, 502, 0, 1}};
    const Piece *piece = nullptr;
    if (kind == kTextureMesh && fill && k < 1.0f && !covers && (game_mode() == kSelect || game_mode() == kStory)) {
        for (const Piece &p : kFrame)
            if (near(low - origin, p.x0) && near(high - origin, p.x1) && near(upper - top, p.y0) && near(lower - top, p.y1)) piece = &p;
    }
    const auto place = [&](int x, int to) {
        if (!to) return static_cast<float>(narrow(x));
        const float edge = static_cast<float>(to < 0 ? origin : origin + kWidth);
        return edge + static_cast<float>(x - edge) * k;
    };
    const float from_x = piece ? place(low, piece->from) : 0.0f, to_x = piece ? place(high, piece->to) : 0.0f;
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t at = src + first + i * step;
        if (piece) {
            const float t = static_cast<float>(ld16(at) - low) / static_cast<float>(std::max(1, high - low));
            st16(at, u16(std::floor(from_x + (to_x - from_x) * t + 0.5f)));
            continue;
        }
        st16(at, u16(narrow(ld16(at))));
        if (titled) {
            const float base = static_cast<float>(top + kHeight);
            st16(at + 2u, u16(std::clamp(std::floor(base + (static_cast<float>(ld16(at + 2u)) - base) * kTitleZoom + 0.5f), 0.0f, 65535.0f)));
        } else if (zoom > 1.0f) {
            const float middle = static_cast<float>(top + kHeight / 2);
            st16(at + 2u, u16(std::clamp(std::floor(middle + (static_cast<float>(ld16(at + 2u)) - middle) * zoom + 0.5f), 0.0f, 65535.0f)));
        }
    }
    if (piece && piece->from == piece->to) whole_column(c, src + first, step, count, upper, lower, top + kHeight / 2);
}

// Cuanto hay que ensanchar una lamina (cuatro esquinas, en pixeles desde el centro de la imagen de 4:3) para que siga cubriendo la imagen ancha.
// Solo si en 4:3 la cubria: entonces lo justo, hasta 1/k. Si se esta yendo del cuadro, el ensanche baja de a poco hasta 1 y no hay saltos.
float plate_stretch(const float (&x)[4], const float (&y)[4], float k) {
    // kHalf: medio cuadro en pixeles; kGone: fraccion cubierta por debajo de la cual la lamina ya no se ensancha.
    constexpr float kHalf = 256.0f, kGone = 0.75f;
    const auto share = [](float covered) { return std::clamp((covered - kGone) / (1.0f - kGone), 0.0f, 1.0f); };
    const float up = -std::min({y[0], y[1], y[2], y[3]}), down = std::max({y[0], y[1], y[2], y[3]});
    float keep = share(std::min(up, down) / kHalf), reach = 1e9f;
    if (keep <= 0.0f) return 1.0f;
    // Hasta donde llega a cada lado, en la altura en que llega menos. Los seis lados y diagonales dan el contorno sea cual sea el orden de las esquinas.
    for (const float line : {-std::min(up, kHalf) * 0.999f, 0.0f, std::min(down, kHalf) * 0.999f}) {
        float low = 1e9f, high = -1e9f;
        for (int a = 0; a < 4; ++a) {
            for (int b = a + 1; b < 4; ++b) {
                if ((y[a] < line) == (y[b] < line)) continue;
                const float at = x[a] + (x[b] - x[a]) * (line - y[a]) / (y[b] - y[a]);
                low = std::min(low, at), high = std::max(high, at);
            }
        }
        reach = std::min({reach, -low, high});
    }
    keep *= share(reach / kHalf);
    if (keep <= 0.0f) return 1.0f;
    return 1.0f + (std::clamp(1.02f * kHalf / (k * reach), 1.0f, 1.0f / k) - 1.0f) * keep;
}

// Las cuatro esquinas de una malla, si es una lamina: cuatro vertices, o una cuadricula rectangular con un vertice en cada esquina. Puede estar algo
// curvada (la del dragon del capitulo 6), con las cuatro esquinas del mismo lado y ninguna del otro: una caja no pasa. `bulge` es cuanto se comba.
bool outline(std::uint32_t at, std::uint32_t count, float (&corner)[4][4], float (&bulge)[3]) {
    if (count == 4u) return std::memcpy(corner, g_ram + at, sizeof corner), true;
    if (count < 4u || count > kGrid || at + count * 16u > kRamSize) return false;
    float low[3] = {1e9f, 1e9f, 1e9f}, high[3] = {-1e9f, -1e9f, -1e9f}, v[4];
    for (std::uint32_t i = 0; i < count; ++i) {
        std::memcpy(v, g_ram + at + i * 16u, sizeof v);
        for (int a = 0; a < 3; ++a) low[a] = std::min(low[a], v[a]), high[a] = std::max(high[a], v[a]);
    }
    const float size[3] = {high[0] - low[0], high[1] - low[1], high[2] - low[2]};
    const int thin = static_cast<int>(std::min_element(size, size + 3) - size), one = (thin + 1) % 3, two = (thin + 2) % 3;
    const float slack = 0.002f * std::max(size[one], size[two]);
    if (!(size[thin] <= kCurve * std::max(size[one], size[two])) || !(std::min(size[one], size[two]) > 2.0f * size[thin]) || !(std::min(size[one], size[two]) > slack)) return false;
    unsigned found = 0;
    bool front = false, back = false;
    for (std::uint32_t i = 0; i < count; ++i) {
        std::memcpy(v, g_ram + at + i * 16u, sizeof v);
        const bool left = v[one] - low[one] <= slack, right = high[one] - v[one] <= slack, top = v[two] - low[two] <= slack, bottom = high[two] - v[two] <= slack;
        if (!(left || right) || !(top || bottom)) continue;
        (v[thin] - low[thin] <= high[thin] - v[thin] ? back : front) = true;
        if (std::min(v[thin] - low[thin], high[thin] - v[thin]) > slack) return false;
        const int k = (right ? 1 : 0) + (bottom ? 2 : 0);
        std::memcpy(corner[k], v, sizeof v), found |= 1u << k;
    }
    if (size[thin] > slack) bulge[thin] = back ? size[thin] : -size[thin];
    return found == 15u && (size[thin] <= slack || front != back);
}

// Los fondos de efecto (espiral, lineas de velocidad) son una lamina de cuatro vertices, o una cuadricula, delante de la camara, del tamaño justo para 4:3. Se
// ensancha sobre el eje horizontal de la camara, en la matriz que lleva sus vertices al mundo. En un modelo con huesos (skinned) es la del hueso,
// que es del juego: se cambia solo mientras se envia, y entry() la repone en la llamada siguiente. En los demas es la del objeto, que ya esta
// copiada en el paquete, y se cambia ahi; la matriz del grupo no mueve los vertices (F-0163).
void plate(Cpu &c, bool skinned) {
    State &s = state();
    const std::uint32_t part = std::exchange(s.part, 0u), sent = std::exchange(s.object, 0u), matrix = skinned ? c.r[a1].w[0] : sent;
    const auto known = s.cameras.find(s.camera);
    const auto inside = [](std::uint32_t p) { return p >= 0x00100000u && p < kRamSize - 0x400u && !(p & 15u); };
    if (!part || known == s.cameras.end() || scale() >= 1.0f || !inside(part) || !inside(matrix)) return;
    const std::uint32_t corners = ld32(part + 8u);
    if ((skinned ? ld32(part) != kSkinned || ld32(part + 208u) != 1u : ld32(part) == kSkinned) || !inside(corners) || ld32(corners - 16u) != 16u) return;
    float world[4][4], view[4][4], screen[4][4], corner[4][4], bulge[3] = {}, x[4], y[4], near = 1e9f, far = 0.0f;
    std::memcpy(world, g_ram + matrix, sizeof world), std::memcpy(view, g_ram + s.camera, sizeof view);
    std::memcpy(screen, known->second.classic, sizeof screen), std::memset(corner, 0, sizeof corner);
    if (!outline(corners, ld32(corners - 12u), corner, bulge)) return;
    const auto times = [](const float (&v)[4], const float (&m)[4][4], float (&out)[4]) {
        for (int i = 0; i < 4; ++i) out[i] = v[0] * m[0][i] + v[1] * m[1][i] + v[2] * m[2][i] + v[3] * m[3][i];
    };
    const float centre = 2048.0f;  // el centro de la imagen en coordenadas del GS
    const auto project = [&](int i, float (&drawn)[4]) {
        float at[4], seen[4];
        corner[i][3] = 1.0f;
        times(corner[i], world, at), times(at, view, seen), times(seen, screen, drawn);
        x[i] = drawn[0] / drawn[3] - centre, y[i] = drawn[1] / drawn[3] - centre;
        return drawn[3] > 0.01f;  // si no, detras de la camara
    };
    for (int i = 0; i < 4; ++i) {
        float drawn[4];
        if (!project(i, drawn)) return;
        near = std::min(near, drawn[3]), far = std::max(far, drawn[3]);
    }
    float wanted = plate_stretch(x, y, scale());
    if (bulge[0] != 0.0f || bulge[1] != 0.0f || bulge[2] != 0.0f) {  // lo mismo con la parte combada, que si esta mas lejos se ve mas angosta
        for (int i = 0; i < 4; ++i) {
            float drawn[4];
            for (int a = 0; a < 3; ++a) corner[i][a] += bulge[a];
            if (!project(i, drawn)) return;
        }
        wanted = std::max(wanted, plate_stretch(x, y, scale()));
    }
    // Un fondo mira mas o menos a la camara: sus esquinas estan a distancias parecidas (hasta 1,9 veces en el capitulo 6, muy inclinado). Un piso o una
    // pared del templo no, y esos ya siguen a los lados.
    const float facing = std::clamp((2.5f - far / near) / 0.5f, 0.0f, 1.0f);
    const float stretch = 1.0f + (wanted - 1.0f) * facing;
    if (!(stretch > 1.0f)) return;
    if (skinned) std::memcpy(s.narrow, world, sizeof s.narrow), s.widened = matrix;  // esta es del juego: entry() la repone
    for (int r = 0; r < 4; ++r) {
        const float across = (stretch - 1.0f) * (world[r][0] * view[0][0] + world[r][1] * view[1][0] + world[r][2] * view[2][0] + world[r][3] * view[3][0]);
        for (int i = 0; i < 3; ++i) world[r][i] += across * view[i][0];
    }
    std::memcpy(g_ram + matrix, world, sizeof world);
}

void entry(Cpu &c, std::uint32_t pc) {
    State &s = state();
    if (s.inside) return;
    if (!(g_picture_aspect.load(std::memory_order_relaxed) > 0.0f) && pc != kFlat && pc != kSendPacket) return;  // solo g_picture_room: ni camaras ni formas
    if (const std::uint32_t at = std::exchange(s.widened, 0u)) std::memcpy(g_ram + at, s.narrow, sizeof s.narrow);
    if (const std::uint32_t at = std::exchange(s.trimmed, 0u); at && ld16(at) == s.trimmed_was - kHalfTexel) st16(at, s.trimmed_was);
    const std::uint32_t back = c.r[ra].w[0];
    switch (pc) {
    case kProjection:
        if (back == kFromCamera) {
            const std::uint32_t camera = c.r[a0].w[0];
            Camera &known = s.cameras[camera];
            call_apart(c, kProjection);  // primero en 4:3, para la logica
            std::memcpy(known.classic, g_ram + camera + kScreenMatrix, sizeof known.classic);
            known.scale = scale(), known.focus = menu_zoom();
            c.f[13] = std::bit_cast<std::uint32_t>(std::bit_cast<float>(c.f[13]) * known.scale);
            c.f[12] = std::bit_cast<std::uint32_t>(std::bit_cast<float>(c.f[12]) * known.focus);
        }
        break;
    case kBuildView:  // cada camara, en cada actualizacion: si la ventana cambio de forma, se rehace su proyeccion
        if (const auto known = s.cameras.find(c.r[a0].w[0]); known != s.cameras.end() && (known->second.scale != scale() || known->second.focus != menu_zoom())) {
            static Cpu saved;
            std::memcpy(&saved, &c, sizeof c);
            c.budget = 1000000;
            c.r[ra].sd[0] = i32(kUpdateProjection);
            call(c, kUpdateProjection, 1u);  // vuelve a pasar por kProjection
            std::memcpy(&c, &saved, sizeof c);
        }
        break;
    case kMultiply:
        if (back == kPairFraming) {
            const std::uint32_t at = c.r[a2].w[0];
            if (const auto known = s.cameras.find(at - kScreenMatrix); known != s.cameras.end()) {
                std::memcpy(s.wide, g_ram + at, sizeof s.wide);
                std::memcpy(g_ram + at, known->second.classic, sizeof s.wide);
                s.swapped = at;
            }
        }
        break;
    case kIdentity:  // lo primero que llama fight_camera_mode_04_pair_002868F0 despues de multiplicar
        if (s.swapped) std::memcpy(g_ram + std::exchange(s.swapped, 0u), s.wide, sizeof s.wide);
        break;
    case kDrawCamera: s.camera = c.r[a0].w[0]; break;
    case kGroup: s.part = ld32(c.r[a0].w[0] + 36u); break;
    case kMeshPart: s.part = c.r[a0].w[0]; break;
    case kSendMatrix:
        if (back == kPartMatrix || back == kGroupMatrix) plate(c, back == kPartMatrix);
        break;
    case kSpriteDraw: {
        const std::uint32_t texture = ld32(c.r[a0].w[0] + 160u);
        s.screen_copy = texture && !ld32(texture + 8u);  // sin datos propios: es lo ya dibujado
        s.flare = back == kFlareReturn;
        break;
    }
    case kFlat: s.flat = true; break;  // termina con un salto a kSendPacket, sin direccion de retorno propia
    case kSendPacket:
        if (std::exchange(s.flat, false)) sprite_packet(c, kFlat);
        else if (back == kObjectMatrix) s.object = (ld32(c.r[a0].w[0] + kPacketEnd) & (kRamSize - 1u)) + 16u + 32u;
        else if (back == kTextured || back == kRotated || back == kColorMesh || back == kTextureMesh) sprite_packet(c, back);
        break;
    default: break;
    }
}

}  // namespace aspect
