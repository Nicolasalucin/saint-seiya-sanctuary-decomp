// Opciones > Voz con una tercera eleccion, «Latino» (F-0172). El motor solo conoce dos voces: gp-28964 (0x4EE0CC) vale
// 0 japones o 1 frances, y unas 25 lecturas lo usan como indice de tablas de dos columnas; un 2 cargaria el archivo de la fila
// siguiente. Por eso «Latino» no llega al motor: el 2 se cambia en maybe_SetVoice_002B5730 por japones, y los mods de doblaje (los que
// traen el archivo VOZ_LATINA) reemplazan las rutas japonesas: START/NN, VOICE/WIN, VOICE/THOUSAND/JP, VOICE/CONTINUE/JP,
// BBA y VOICE/MAINTITLE/JP. Las francesas (START_EU, .../EU) no se tocan. La eleccion se guarda en <memcard>.voz, que lee
// el programa al arrancar para poner primero esos mods. Rige desde el proximo arranque: los mods arman el disco una sola vez.
// La etiqueta es la linea 66 de cada idioma de TITLE/MSG_OPTION.BIN, que el original no tiene (66 lineas: 0x3F japones,
// 0x40 frances). El programa pone PS2_VOZ_LATINA=1 solo si el MSG_OPTION.BIN en uso trae esa linea; si no, nada cambia.
namespace voice_latino {

constexpr std::uint32_t kItemInit = 0x00360640u;  // eleccion: a0 el item, a2 la lista de lineas terminada en -1
constexpr std::uint32_t kItemSet = 0x00361BC0u;   // eleccion: a0 el item, a1 el valor
constexpr std::uint32_t kSetVoice = 0x002B5730u;  // FUN_002B5730: a0 la voz (u16 en 0x4EE0CC)
constexpr std::uint32_t kApply = 0x0035E2C0u;     // Opciones al salir: a0 la pantalla, +28 el item de la voz
constexpr std::uint32_t kVoice = dato::idioma_voces;     // u16: 0 japones, 1 frances
// MOD-HOOK: lineas de MSG_OPTION.BIN que se muestran como opciones de voz; kLatino es la etiqueta agregada.
constexpr std::uint32_t kJapanese = 0x3Fu, kFrench = 0x40u, kLatino = 66u, kEnd = 0xFFFFFFFFu;
constexpr std::uint32_t kLatinoValue = 2u;  // valor del item para «Latino» (0 japones, 1 frances)

std::uint32_t g_item = 0;  // el item de la voz de la pantalla abierta

bool available() {
    static const bool on = std::getenv("PS2_VOZ_LATINA") && std::getenv("PS2_VOZ_LATINA")[0] == '1';
    return on;
}

// MOD-HOOK: archivo donde se guarda la voz elegida; lo lee el programa al arrancar para ordenar los mods de doblaje.
std::string choice_file() { return g_options.memcard_path.empty() ? std::string() : g_options.memcard_path + ".voz"; }

int g_chosen = -1;  // -1: todavia no se leyo <memcard>.voz

bool chosen() {
    if (g_chosen >= 0) return g_chosen != 0;
    const std::string path = choice_file();
    std::FILE *in = path.empty() ? nullptr : std::fopen(path.c_str(), "rb");
    if (!in) { g_chosen = 0; return false; }
    char text[8] = {};
    const std::size_t n = std::fread(text, 1, sizeof text - 1, in);
    std::fclose(in);
    g_chosen = n >= 6 && std::memcmp(text, "latino", 6) == 0;
    return g_chosen != 0;
}

void choose(bool latino) {
    g_chosen = latino;
    const std::string path = choice_file();
    if (std::FILE *out = path.empty() ? nullptr : std::fopen(path.c_str(), "wb")) {
        std::fputs(latino ? "latino\n" : "original\n", out);
        std::fclose(out);
    }
    std::fprintf(stderr, "[voz] %s%s\n", latino ? "latino" : "original", latino ? " (los mods de doblaje van primero desde el proximo arranque)" : "");
}

// El motor queda en japones: los mods de doblaje reemplazan esas rutas (el paquete PS2_LATINO solo trae subtitulos y bandera).
constexpr std::uint32_t kEngineValue = 0u;

void entry(Cpu &c, std::uint32_t pc) {
    if (!available()) return;
    // Sin partida cargada (memory card nueva, o antes de cargarla) el motor arranca en 1 (frances) sin pasar por
    // maybe_SetVoice_002B5730, y el juego lee START_EU, VOICE/EFF/FR, MAINTITLE/EU y SE/FR (medido con PS2_AFS_LOG): con «Latino»
    // anotado se corrige en cuanto aparece.
    if (g_chosen != 0 && ld16(kVoice) == 1u && chosen()) st16(kVoice, u16(kEngineValue));
    if (pc == kItemInit) {
        const std::uint32_t list = reg(c, a2);
        if (ld32(list) != kJapanese || ld32(list + 4u) != kFrench || ld32(list + 8u) != kEnd) return;
        // La lista esta en la pila de quien arma la pantalla (sp+232): sp+244 queda libre en su marco de 288 bytes.
        st32(list + 8u, kLatino);
        st32(list + 12u, kEnd);
        g_item = reg(c, a0);
        std::fprintf(stderr, "[voz] opcion Latino agregada\n");
        return;
    }
    if (pc == kItemSet) {
        if (g_item && reg(c, a0) == g_item && reg(c, a1) == kEngineValue && chosen()) set32(c.r[a1], kLatinoValue);
        return;
    }
    if (pc == kApply) {
        // Corre en cada cuadro mientras la pantalla de Sonido esta abierta: solo se anota la eleccion; el item queda como esta.
        const std::uint32_t item = ld32(reg(c, a0) + 28u);
        if (!item || item != g_item) return;
        const float value = std::bit_cast<float>(ld32(ld32(item + 32u)));
        const bool latino = value >= 1.5f;  // el item guarda la eleccion como float; 1,5 separa frances de Latino
        if (latino == chosen()) return;
        choose(latino);
        // El cambio puede llegar despues de maybe_SetVoice_002B5730 en el mismo cuadro: la voz del motor se deja como dice el item.
        st16(kVoice, u16(latino ? kEngineValue : value >= 0.5f ? 1u : 0u));
        return;
    }
    // El motor solo conoce 0 y 1. Con «Latino» anotado tambien se corrige un 1 (memory card nueva o guardada en frances).
    if (pc == kSetVoice && (reg(c, a0) >= kLatinoValue ||(reg(c, a0) != kEngineValue && chosen()))) set32(c.r[a0], kEngineValue);
}

}  // namespace voice_latino
