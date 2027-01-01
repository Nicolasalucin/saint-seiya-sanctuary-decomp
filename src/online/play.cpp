#include "online/play.hpp"

#include "assets/install.hpp"
#include "net/code.hpp"
#include "net/stun.hpp"

#include "ps2/aspect.hpp"
#include "ps2/memory.hpp"
#include "ps2/os.hpp"

#include <algorithm>
#include <bit>
#include <charconv>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <thread>

namespace online {

namespace fs = std::filesystem;
namespace netplay = ps2::netplay;
using ps2online::Key;

namespace {

constexpr std::uint64_t kProtocol = 4;              // sube cuando cambia algo que hace distinta la pelea: el estado comun, los paquetes, el runtime
constexpr std::uint64_t kClock = 1104537600;        // 2005-01-01: la hora que ve el juego
constexpr std::uint64_t kStartFrame = 3900;         // ya en la seleccion de personaje
constexpr const char *kOwnCode = "own_code.txt";    // el codigo de la ultima sala propia que se copio: JOIN no lo ofrece, tampoco al abrir el juego de nuevo
constexpr double kComeBack = 12.0;                  // segundos que quien se unio espera al anfitrion para la revancha
constexpr double kStarting = 30.0;                  // segundos que el anfitrion espera al otro despues de START
constexpr double kFarewell = 2.0;                   // segundos que se sigue contestando tras la pelea
constexpr std::uint32_t kDigestEvery = 10;          // cuadros entre sumas de control
constexpr std::uint32_t kFramesPerSecond = 60;  // la pelea va a 60 cuadros por segundo en los dos lados, elija lo que elija cada uno para jugar solo
// MOD-HOOK: limites de tiempo elegibles en la sala, en minutos (0: sin limite).
constexpr std::uint8_t kMinutes[] = {0, 5, 10, 15, 30};  // los limites de tiempo para elegir
constexpr double kSeekLeast = 1.5, kSeekMost = 4.0;      // QUICK MATCH: cuanto buscar antes de abrir una sala
constexpr double kNotice = 0.75;                         // segundos detenida antes de avisar que se espera al otro
constexpr double kCopied = 2.0;                          // segundos que se muestra COPIED
constexpr std::size_t kLongestTyped = 21;  // "255.255.255.255:65535"
constexpr const char *kCursor = "\xE2\x80\x94";  // la raya de la fuente del juego
constexpr std::uint32_t kLoopback = 0x7F000001u;  // 127.0.0.1
constexpr int kDuelMode = 11;                     // pantalla "Batalla de los 1000 Dias" (F-0154)
constexpr int kNoPick = 255;                      // eleccion de luchador vacia
// Banderas de desbloqueo del juego en RAM (direcciones de PS2): las listas y su indicador.
constexpr std::uint32_t kUnlockLists = 0x527BFC, kUnlockListsBytes = 0x17C, kUnlockFlag = 0x527BF4;

// Las de la red local: ahi no hace falta STUN.
bool private_ip(std::uint32_t ip) {
    return (ip >> 24) == 10 || (ip >> 24) == 127 || (ip >> 20) == 0xAC1 || (ip >> 16) == 0xC0A8 || (ip >> 16) == 0xA9FE;
}

// Del encendido a "1P vs 2P", con la memory card vacia: idioma ingles, crear la partida, titulo, menu principal, Batalla de los 1000 Dias.
// MOD-HOOK: entrada programada "cuadro:boton[:cuadros]" del estado comun; si cambia, subir kProtocol y revisar kStartFrame.
constexpr const char *kRoad[] = {"300:start",    "600:cross:8",  "900:cross:8",  "1000:up:6",     "1060:cross:8",  "1200:up:6",     "1260:cross:8",  "1500:cross:8",
                                 "1800:cross:8", "2100:start:12", "2700:right:10", "2900:cross:10", "3150:cross:10", "3400:cross:10", "3650:cross:10"};

double seconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

std::uint64_t mix(std::uint64_t h, const void *data, std::size_t size) {  // FNV-1a
    const auto *p = static_cast<const std::uint8_t *>(data);
    for (std::size_t i = 0; i < size; ++i) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

std::vector<std::uint8_t> read(const fs::path &file) {
    std::ifstream in(file, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

// Primero con otro nombre: un corte a la mitad no deja uno a medias.
bool write(const fs::path &file, const void *data, std::size_t size) {
    fs::path part = file;
    part += ".part";
    {
        std::ofstream out(part, std::ios::binary | std::ios::trunc);
        out.write(static_cast<const char *>(data), static_cast<std::streamsize>(size));
        if (!out.flush()) return false;
    }
    std::error_code error;
    fs::rename(part, file, error);
    return !error;
}

std::string hex(std::uint64_t v) {
    char text[17];
    std::snprintf(text, sizeof text, "%016llx", static_cast<unsigned long long>(v));
    return text;
}

net::Input input(const netplay::Pad &p) {
    net::Input i;
    i.buttons = p.buttons, i.l2 = p.l2, i.r2 = p.r2;
    std::copy(std::begin(p.axes), std::end(p.axes), i.axes.begin());
    return i;
}

netplay::Pad pad(const net::Input &i) {
    netplay::Pad p;
    p.buttons = i.buttons, p.l2 = i.l2, p.r2 = i.r2;
    std::copy(i.axes.begin(), i.axes.end(), std::begin(p.axes));
    return p;
}

std::uint32_t word(std::uint32_t at) {
    std::uint32_t v = 0;
    if (at < ps2::kRamSize - 4) std::memcpy(&v, ps2::g_ram + at, 4);
    return v;
}

// La pantalla del juego: 11 es la Batalla de los 1000 Dias (F-0154).
std::uint32_t mode() { return word(word(word(word(0x4EE014) + 24) + 4) + 60); }

// Las reglas de la sala: el aspecto, que decide que luchadores y piezas se calculan.
std::uint32_t picture_rules() { return (std::bit_cast<std::uint32_t>(ps2::g_picture_aspect.load()) & ~3u) | (ps2::g_picture_fill ? 1u : 0u) | (ps2::g_picture_room ? 2u : 0u); }

}  // namespace

std::uint64_t build_id(const std::vector<std::uint8_t> &program, const fs::path &assets, std::uint64_t active) {
    std::uint64_t h = mix(0xCBF29CE484222325ull, &kProtocol, sizeof kProtocol);
    if (active) h = mix(h, &active, sizeof active);
    h = mix(h, program.data(), program.size());
    std::vector<std::string> mods;
    std::error_code error;
    const fs::path root = assets / assets::kMods;
    for (fs::recursive_directory_iterator it(root, error), end; !error && it != end; it.increment(error))
        if (it->is_regular_file(error)) mods.push_back(assets::utf8(it->path().lexically_relative(root)) + '\n' + std::to_string(it->file_size(error)) + '\n');
    std::sort(mods.begin(), mods.end());
    for (std::string &m : mods) {
        std::replace(m.begin(), m.end(), '\\', '/');
        h = mix(h, m.data(), m.size());
    }
    return h;
}

// --- El estado comun ---------------------------------------------------------------------------------------------------------------

Prepare::Prepare(fs::path folder) : folder_(std::move(folder)) {
    for (const char *step : kRoad) {
        ps2::Press press;
        if (ps2::parse_press(step, press)) ps2::g_options.presses.push_back(press);
    }
    ps2::g_options.rtc_epoch = kClock;
    ps2::g_options.max_frames = kStartFrame + 200;
    ps2online::g_plain = true;
}

bool Prepare::pads(const netplay::Pad &local, netplay::Pad (&pads)[2]) {
    const std::uint64_t frame = ps2::frames_run();
    // Todos los personajes y escenarios, para los dos: las seis listas de banderas del juego y su indicador.
    if (frame >= 1400 && frame < 1634) {
        // MOD-HOOK: que esta desbloqueado en las peleas online.
        for (std::uint32_t at = kUnlockLists; at < kUnlockLists + kUnlockListsBytes; at += 4) std::memset(ps2::g_ram + at, 3, 4);
        constexpr std::uint32_t on = 1;
        std::memcpy(ps2::g_ram + kUnlockFlag, &on, 4);
    }
    if (frame % 100 == 0) {
        const std::string percent = std::to_string(std::min<std::uint64_t>(99, frame * 100 / kStartFrame));
        write(folder_ / "progress.txt", percent.data(), percent.size());
    }
    if (frame >= kStartFrame && !done_) netplay::rest();
    pads[0] = local;
    pads[1] = {};
    return true;
}

void Prepare::at_rest() {
    std::vector<std::uint8_t> state, card;
    if (done_ || !netplay::keep(state, true)) return;  // una interrupcion a medias: el cuadro siguiente
    if (!ps2::memory_card_image(card, true)) return ps2::halt("online: no hay memory card");
    const std::string digest = hex(netplay::digest());
    done_ = write(folder_ / "start.state", state.data(), state.size()) && write(folder_ / "start.ps2", card.data(), card.size()) &&
            write(folder_ / "start.txt", digest.data(), digest.size());  // al final: si esta, los otros dos tambien
    std::fprintf(stderr, "[online] estado comun en el cuadro %llu, modo %u, %zu KB, suma %s%s\n", static_cast<unsigned long long>(ps2::frames_run()), mode(), state.size() >> 10,
                 digest.c_str(), done_ ? "" : " (NO SE PUDO GUARDAR)");
    ps2::halt("online: estado comun listo");
}

// --- El panel ----------------------------------------------------------------------------------------------------------------------

struct Play::Lookup {
    std::mutex lock;
    std::vector<net::Address> found;  // en el orden de Options::stun
    bool done = false;
};

Play::Play(Options options, Art art) : options_(std::move(options)), art_(std::move(art)), plaque_(art_.online()), address_(options_.address) {
    if (options_.delay) rules_.delay = static_cast<std::uint8_t>(std::min<std::uint32_t>(*options_.delay, net::kMostDelay));
    rules_.team = options_.team, rules_.revives = options_.revives;
    rules_ = net::sane(rules_);
}

Play::~Play() {
    if (lobby_) lobby_->leave();
    if (session_) session_->leave();
}

// El estado lleva dentro como lo arma este programa: otro ejecutable arma el suyo.
fs::path Play::folder() const {
    std::error_code error;
    const fs::path self = this_program();
    const std::uint64_t size = fs::file_size(self, error);
    const std::int64_t when = fs::last_write_time(self, error).time_since_epoch().count();
    return options_.saves / "online" / hex(mix(mix(options_.build, &size, sizeof size), &when, sizeof when));
}

std::string Play::address() const {
    std::lock_guard<std::mutex> hold(lock_);
    return address_;
}

void Play::type(const std::string &text) {
    std::lock_guard<std::mutex> hold(lock_);
    for (const char c : text)
        if (typed_.size() < 64) typed_.push_back(c);
}

std::string Play::take_copy() {
    std::lock_guard<std::mutex> hold(lock_);
    return std::exchange(copy_, {});
}

bool Play::take_wish() {
    std::lock_guard<std::mutex> hold(lock_);
    return std::exchange(wish_, false);
}

void Play::offer(std::string_view text) {
    constexpr std::string_view kBlank = " \t\r\n";
    text = text.substr(0, 1024);
    while (!text.empty()) {
        const std::size_t end = std::min(text.find_first_of(kBlank), text.size());
        const std::string_view word = text.substr(0, end);
        // Solo un codigo, que lleva su propio control; una direccion copiada para otra cosa no tapa la ultima que se uso. El de una sala
        // propia tampoco sirve: quien abrio una antes todavia lo tiene copiado.
        if (const auto where = word.size() <= kLongestTyped ? net::parse_room_code(word) : std::nullopt; where) {
            const std::vector<std::uint8_t> mine = read(options_.saves / "online" / kOwnCode);
            if (std::equal(word.begin(), word.end(), mine.begin(), mine.end()) || (where->ip && where->ip == net::local_ip())) return;
            std::lock_guard<std::mutex> hold(lock_);
            offered_ = word;
            return;
        }
        text.remove_prefix(std::min(end + 1, text.size()));
    }
}

const std::vector<std::uint8_t> *Play::words(const std::string &text, Tone tone, int bright) {
    Label label;
    label.words = text, label.tone = tone, label.bright = bright;
    return labels({label});
}

const std::vector<std::uint8_t> *Play::labels(const std::vector<Label> &list) {
    std::string id;
    for (const Label &l : list) {
        char head[96];
        std::snprintf(head, sizeof head, "%d,%d,%d,%g,%d,%d,%d:", l.x, l.width, l.y, static_cast<double>(l.scale), static_cast<int>(l.align), static_cast<int>(l.tone), l.bright);
        id += head + l.words + '\n';
    }
    if (const auto it = made_.find(id); it != made_.end()) return &it->second;
    return &(made_[id] = art_.compose(list));  // view() vacia la lista antes de armar los cinco renglones
}

std::string Play::status() const {
    switch (stage_) {
    case Stage::preparing: {
        const std::vector<std::uint8_t> percent = read(folder() / "progress.txt");
        return "PREPARING " + std::string(percent.begin(), percent.end()) + "/100";
    }
    case Stage::seeking: return "SEARCHING LAN...";
    default:
        if (!message_.empty()) return message_;
        return editing_ == Editing::join ? "TYPE CODE OR IP" : "NOT CONNECTED";
    }
}

// El codigo que se muestra en la sala: quien espera muestra el suyo (para que el otro lo escriba); quien ya esta en una, el de esa sala.
std::string Play::own_code() const {
    if (!lobby_ || !socket_) return {};
    if (!lobby_->hosting() && lobby_->rival()) return net::room_code(lobby_->peer());
    if (const auto p = lobby_->public_address()) return net::room_code(*p);
    const std::uint32_t ip = net::local_ip();
    return net::room_code({ip ? ip : kLoopback, socket_->port()});
}

ps2online::View Play::view() {
    {
        std::lock_guard<std::mutex> hold(lock_);
        for (const char typed : std::exchange(typed_, {})) {
            if (!open_ || editing_ == Editing::none) continue;
            if (const std::string was = std::exchange(filled_, {}); !was.empty() && typing_ == was && typed != '\b') typing_.clear(), place_ = 0;  // escribir otro reemplaza el que ya estaba
            if (typed == '\b') {
                if (place_ < typing_.size() && place_) typing_.erase(--place_, 1);
                else if (!typing_.empty() && place_ >= typing_.size()) typing_.pop_back();
                place_ = std::min(place_, typing_.size());
                continue;
            }
            const char c = typed >= 'a' && typed <= 'z' ? static_cast<char>(typed - 'a' + 'A') : typed;
            if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == ':' || c == '-') || typing_.size() >= kLongestTyped) continue;
            // En muchos teclados los dos puntos piden Mayus: el cuarto punto es el que separa el puerto.
            typing_ += c == '.' && std::count(typing_.begin(), typing_.end(), '.') == 3 && typing_.find(':') == std::string::npos ? ':' : c;
            place_ = typing_.size();
        }
        if (const std::string code = std::exchange(offered_, {}); !code.empty() && open_ && editing_ == Editing::join && typing_ == address_) {
            typing_ = filled_ = code, place_ = code.size();
            message_ = "COPIED CODE: CONFIRM";
        }
    }
    typing_now_ = open_ && editing_ != Editing::none;
    ps2online::View v;
    v.open = open_;
    if (!open_) return v;
    if (made_.size() > 32) made_.clear();
    if (stage_ == Stage::lobby || stage_ == Stage::connecting) room_view(v);
    else menu_view(v);
    return v;
}

void Play::menu_view(ps2online::View &v) {
    v.marked = marked_;
    const bool busy = this->busy();
    const auto tone = [&](int row) { return busy && row < 3 ? Tone::dim : row == marked_ ? Tone::marked : Tone::normal; };
    std::string join = "JOIN";
    int bright = -1;
    if (editing_ == Editing::join) {
        join = typing_ + (place_ >= typing_.size() ? kCursor : "");
        bright = static_cast<int>(place_);
    } else if (const std::string last = address(); !last.empty() && !busy) join = "JOIN " + last;
    const std::string rows[5] = {"QUICK MATCH", "LOBBY", join, status(), busy ? "CANCEL" : "BACK"};
    for (int i = 0; i < 5; ++i) v.rows[i] = words(rows[i], tone(i), i == 2 ? bright : -1);
}

void Play::room_view(ps2online::View &v) {
    v.marked = marked_;
    v.steady = 0x1Fu;  // una pagina para leer entera
    const double now = seconds();
    const bool host = lobby_->hosting(), rival = lobby_->rival(), starting = stage_ == Stage::connecting;
    constexpr int kLeft = 17, kRight = 115, kCell = 92;
    const auto label = [](std::string words, int x, int width, int y, float scale, Tone tone = Tone::normal, int bright = -1) {
        Label l;
        l.words = std::move(words), l.x = x, l.width = width, l.y = y, l.scale = scale, l.tone = tone, l.bright = bright;
        return l;
    };
    const auto ms = [](double s) { return std::to_string(std::lround(s * 1000)) + " MS"; };
    const std::string ping = lobby_->ping() > 0 ? ms(lobby_->ping()) : "-- MS";

    // Los jugadores: P1 es siempre el anfitrion.
    std::vector<Label> players;
    if (editing_ == Editing::rival) {
        players.push_back(label("RIVAL CODE", kLeft, 190, 11, 0.5f));
        players.push_back(label(typing_ + (place_ >= typing_.size() ? kCursor : ""), kLeft, 190, 27, 0.85f, Tone::normal, static_cast<int>(place_)));
    } else {
        players.push_back(label(host ? "P1 YOU" : "P1 HOST", kLeft, kCell, 14, 0.6f));
        players.push_back(label(host ? "HOST" : rival ? ping : "...", kLeft, kCell, 33, 0.6f));
        players.push_back(label(host ? "P2 RIVAL" : "P2 YOU", kRight, kCell, 14, 0.6f, rival ? Tone::normal : Tone::dim));
        std::string second;
        if (host) second = rival ? ping + (lobby_->rival_ready() ? " READY" : "") : marked_ == 0 ? "CONFIRM: HIS CODE" : "WAITING...";
        else second = !rival ? "JOINING..." : lobby_->ready() ? "READY" : "NOT READY";
        players.push_back(label(second, kRight, kCell, 33, 0.6f, rival || host ? Tone::normal : Tone::dim));
    }

    // El codigo.
    std::string code = own_code(), note;
    const bool looking = !quick_ && lookup_ && !lobby_->public_address() && (!lookup_done() || lobby_->asking() || stun_next_ < stun_found());
    if (now < copied_until_) note = "COPIED";
    else if (!message_.empty()) note = message_;
    else if (host && !rival && !lobby_->left().empty()) note = lobby_->left();
    else if (rejoined_ > 0 && (rival || now - rejoined_ < 2 * kComeBack)) note = rival ? "REMATCH?" : now - rejoined_ < kComeBack ? "BACK TO THE ROOM..." : "YOUR RIVAL LEFT";
    else if (!host && !rival) note = looking ? "JOINING... GETTING YOUR CODE" : "JOINING... YOUR CODE";
    else if (looking) note = "GETTING CODE...";
    else if (quick_) note = "LAN QUICK MATCH";
    else if (host && !lobby_->public_address()) note = "LAN ONLY - CONFIRM: COPY";
    else note = options_.shares ? "CONFIRM: SHARE CODE" : "CONFIRM: COPY CODE";
    const std::vector<Label> code_row = {label(code, kLeft, 190, 13, 0.85f), label(note, kLeft, 190, 37, 0.5f)};

    // Las reglas: dos por renglon; las cambia el anfitrion con izquierda y derecha (arriba y abajo pasan de una a otra).
    const auto value = [&](int row, int column, std::string text) {
        return host && !starting && marked_ == row && column_ == column ? "- " + text + " +" : text;
    };
    const net::Rules &rules = lobby_->rules();
    const std::uint8_t minutes = rules.minutes;
    const std::optional<std::uint8_t> delay = rules.delay;
    const std::vector<Label> time_row = {label("BATTLE", kLeft, kCell, 13, 0.5f), label(value(2, 0, rules.team == 3 ? "3V3" : "1V1"), kLeft, kCell, 29, 0.7f),
                                         label("TIME LIMIT", kRight, kCell, 13, 0.5f),
                                         label(value(2, 1, minutes ? std::to_string(minutes) + " MIN" : "OFF"), kRight, kCell, 29, 0.7f)};
    const std::vector<Label> delay_row = {label("REVIVES", kLeft, kCell, 13, 0.5f),
                                          label(value(3, 0, rules.revives ? std::to_string(rules.revives) : "OFF"), kLeft, kCell, 29, 0.7f),
                                          label("INPUT DELAY", kRight, kCell, 13, 0.5f),
                                          label(value(3, 1, delay ? std::to_string(*delay) + " F" : "AUTO"), kRight, kCell, 29, 0.7f)};

    // Los botones.
    std::vector<Label> buttons;
    if (starting) buttons.push_back(label("STARTING...", kLeft, 190, 18, 0.85f));
    else {
        const std::string first = host ? "START" : lobby_->ready() ? "NOT READY" : "READY";
        const bool can = host ? lobby_->can_start() : rival;
        const auto shade = [&](int column, bool on) { return !on || (marked_ == 4 && column_ != column) ? Tone::dim : Tone::normal; };
        buttons.push_back(label(first, kLeft, kCell, 18, 0.85f, shade(0, can)));
        buttons.push_back(label("LEAVE", kRight, kCell, 18, 0.85f, shade(1, true)));
    }
    v.rows[0] = labels(players), v.rows[1] = labels(code_row), v.rows[2] = labels(time_row), v.rows[3] = labels(delay_row), v.rows[4] = labels(buttons);
}

void Play::open() {
    open_ = true, editing_ = Editing::none;
    marked_ = 0;
    message_.clear();
}

void Play::edit(Key key) {
    static constexpr std::string_view kWheel = "0123456789ABCDEFGHJKMNPQRSTVWXYZ.:-";
    const auto turn = [&](std::size_t by) {
        if (place_ >= typing_.size()) {
            if (typing_.size() < kLongestTyped) typing_ += by == 1 ? '0' : '-';
            return;
        }
        const std::size_t at = kWheel.find(typing_[place_]);
        typing_[place_] = kWheel[((at == std::string_view::npos ? 0 : at) + by) % kWheel.size()];
    };
    switch (key) {
    case Key::up: turn(1); break;
    case Key::down: turn(kWheel.size() - 1); break;
    case Key::left:
        if (place_) --place_;
        break;
    case Key::right:
        if (place_ < typing_.size()) ++place_;
        break;
    case Key::cancel:  // borra; con todo borrado deja de escribir
        if (typing_.empty()) editing_ = Editing::none;
        else if (place_ < typing_.size()) typing_.erase(place_, 1);
        else typing_.pop_back(), place_ = typing_.size();
        break;
    case Key::confirm: {
        const auto target = net::parse_target(typing_, kDefaultPort);
        if (!target) {
            message_ = editing_ == Editing::join ? "WRONG CODE OR IP" : "WRONG CODE";
            break;
        }
        message_.clear();
        if (editing_ == Editing::rival) {
            if (lobby_) lobby_->punch(*target);
            message_ = "CALLING YOUR RIVAL...";
            std::fprintf(stderr, "[online] abriendo paso hacia %s\n", net::text(*target).c_str());
        } else {
            {
                std::lock_guard<std::mutex> hold(lock_);
                address_ = typing_;
            }
            target_ = target;
            editing_ = Editing::none;
            return start(Intent::join);
        }
        editing_ = Editing::none;
        break;
    }
    }
}

void Play::key(Key key) {
    if (editing_ != Editing::none) return edit(key);
    if (stage_ == Stage::lobby || stage_ == Stage::connecting) return room_key(key);
    if (again_ && session_) {  // recien termino la pelea: enseguida se vuelve a la sala, y un boton de mas no abre otra. Cancelar si deja la revancha
        if (key == Key::cancel) again_ = false, message_ = "YOU LEFT THE ROOM";
        return;
    }
    if (key == Key::cancel || (key == Key::confirm && marked_ == 4)) {
        if (busy()) stop("CANCELLED");
        else open_ = false;
        return;
    }
    if (busy()) return void(marked_ = 4);
    if (key == Key::up || key == Key::down) {  // la 3 es el estado
        do marked_ = (marked_ + (key == Key::up ? 4 : 1)) % 5; while (marked_ == 3);
    } else if (key == Key::confirm) {
        message_.clear();
        if (marked_ == 2) {
            typing_ = filled_ = address();
            place_ = typing_.size();
            editing_ = Editing::join;
            std::lock_guard<std::mutex> hold(lock_);
            offered_.clear(), wish_ = true;
        } else start(marked_ == 0 ? Intent::quick : Intent::host);
    }
}

void Play::room_key(Key key) {
    const bool host = lobby_->hosting();
    if (key == Key::cancel) return stop("YOU LEFT THE ROOM");
    if (stage_ == Stage::connecting) return;  // ya empieza
    const auto change = [&](int by) {
        net::Rules r = lobby_->rules();
        if (marked_ == 2 && column_ == 0) r.team = r.team == 3 ? 1 : 3;
        else if (marked_ == 3 && column_ == 0) r.revives = static_cast<std::uint8_t>(((r.revives + by) % (net::kMostRevives + 1) + net::kMostRevives + 1) % (net::kMostRevives + 1));
        else if (marked_ == 2) {
            const std::size_t n = std::size(kMinutes), at = static_cast<std::size_t>(std::find(std::begin(kMinutes), std::end(kMinutes), r.minutes) - std::begin(kMinutes));
            r.minutes = kMinutes[(at % n + n + static_cast<std::size_t>(by)) % n];
        } else {  // AUTO, 0 ... kMostDelay
            const int n = net::kMostDelay + 2, at = r.delay ? *r.delay + 1 : 0, next = ((at + by) % n + n) % n;
            r.delay = next ? std::optional<std::uint8_t>(static_cast<std::uint8_t>(next - 1)) : std::nullopt;
        }
        lobby_->set_rules(r);
        rules_ = lobby_->rules();
    };
    // Arriba y abajo: los renglones 2 y 3 tienen dos reglas cada uno (columna 0 y 1); el 4, dos botones.
    const auto step = [&](int by) {
        int at = marked_ < 2 ? marked_ : marked_ < 4 ? 2 + (marked_ - 2) * 2 + column_ : 6;
        at = (at + by + 7) % 7;
        if (at < 2) marked_ = at;
        else if (at < 6) marked_ = 2 + (at - 2) / 2, column_ = (at - 2) % 2;
        else marked_ = 4, column_ = 0;
    };
    switch (key) {
    case Key::up:
    case Key::down: step(key == Key::up ? -1 : 1); break;
    case Key::left:
    case Key::right:
        if (marked_ == 4) column_ = key == Key::left ? 0 : 1;
        else if (host && (marked_ == 2 || marked_ == 3)) change(key == Key::left ? -1 : 1);
        break;
    case Key::confirm:
        message_.clear();
        if (marked_ == 0 && host && !lobby_->rival()) {
            typing_.clear(), place_ = 0;
            editing_ = Editing::rival;
        } else if (marked_ == 1) {
            std::lock_guard<std::mutex> hold(lock_);
            copy_ = own_code();
            if (lobby_->hosting()) write(options_.saves / "online" / kOwnCode, copy_.data(), copy_.size());
            copied_until_ = seconds() + kCopied;
        } else if (host && (marked_ == 2 || marked_ == 3)) change(1);
        else if (marked_ == 4 && column_ == 1) stop("YOU LEFT THE ROOM");
        else if (marked_ == 4 && host) {
            if (lobby_->can_start()) play_lobby(seconds());
            else message_ = lobby_->rival() ? "RIVAL IS NOT READY" : "NO RIVAL YET";
        } else if (marked_ == 4 && lobby_->rival()) lobby_->set_ready(!lobby_->ready());
        break;
    case Key::cancel: break;
    }
}

// --- La conexion -------------------------------------------------------------------------------------------------------------------

void Play::start(Intent intent) {
    session_.reset(), lobby_.reset(), seeker_.reset(), socket_.reset();  // una despedida que quedara
    farewell_ = 0, rejoined_ = 0, again_ = false;
    intent_ = intent;
    marked_ = 4;
    message_.clear();
    std::error_code error;
    if (!start_.empty() || fs::exists(folder() / "start.txt", error)) return begin();
    // Los de ejecutables anteriores no sirven mas (45 MB cada uno).
    std::vector<fs::path> old;
    for (const fs::directory_entry &e : fs::directory_iterator(options_.saves / "online", error))
        if (e.path() != folder() && fs::exists(e.path() / "start.txt", error)) old.push_back(e.path());
    for (const fs::path &path : old) fs::remove_all(path, error);
    fs::create_directories(folder() / "run", error);
    fs::remove(folder() / "run" / "memcard.ps2", error);
    write(folder() / "progress.txt", "0", 1);
    std::string mods;
    for (const std::string &name : options_.mods) mods += (mods.empty() ? "" : ",") + name;
    std::vector<std::string> arguments{"--headless", "--online-prepare", assets::utf8(folder()), "--assets", assets::utf8(options_.assets), "--saves", assets::utf8(folder() / "run"), "--mods", mods};
    if (const char *drawer = std::getenv("SS_RENDERER"); drawer && *drawer) arguments.push_back(std::string("--renderer=") + drawer);  // en el telefono el auxiliar no hereda el entorno
    if (!child_.start(arguments))
        return stop("CANNOT PREPARE");
    std::fprintf(stderr, "[online] preparando el estado comun %s\n", assets::utf8(folder().filename()).c_str());
    stage_ = Stage::preparing;
}

bool Play::load() {
    if (!start_.empty()) return true;
    const std::vector<std::uint8_t> digest = read(folder() / "start.txt");
    start_ = read(folder() / "start.state"), card_ = read(folder() / "start.ps2");
    const char *first = reinterpret_cast<const char *>(digest.data());
    if (digest.size() != 16 || start_.empty() || std::from_chars(first, first + 16, start_digest_, 16).ec != std::errc()) {
        start_.clear();
        std::error_code error;
        fs::remove(folder() / "start.txt", error);  // la proxima se arma de nuevo
        stop("CANNOT PREPARE");
        return false;
    }
    return true;
}

// Con el estado comun listo, lo que se eligio en el menu.
void Play::begin() {
    if (!load()) return;
    const double now = seconds();
    switch (intent_) {
    case Intent::host: return open_room(false);
    case Intent::join: return join_room(*target_, false);
    case Intent::quick: break;
    }
    try {
        socket_ = std::make_unique<net::UdpSocket>(0);
    } catch (const std::exception &e) {
        std::fprintf(stderr, "[online] %s\n", e.what());
        return stop("NO NETWORK");
    }
    seeker_ = std::make_unique<net::Seeker>(*socket_, options_.build, options_.port, now);
    seeker_->also({kLoopback, options_.port});  // otra copia del juego en esta misma PC
    // Un rato al azar: si dos buscan a la vez, el que termina primero abre la sala y el otro la encuentra.
    std::random_device device;
    seek_until_ = now + std::uniform_real_distribution<double>(kSeekLeast, kSeekMost)(device);
    stage_ = Stage::seeking;
    std::fprintf(stderr, "[online] buscando salas en la red local (puerto %u)\n", options_.port);
}

void Play::open_room(bool lan) {
    try {
        socket_ = std::make_unique<net::UdpSocket>(options_.port);
    } catch (const std::exception &e) {
        std::fprintf(stderr, "[online] %s\n", e.what());
        return stop("PORT " + std::to_string(options_.port) + " IN USE");
    }
    lobby_ = std::make_unique<net::Lobby>(*socket_, options_.build, start_digest_, std::nullopt, seconds(), options_.characters);
    lobby_->set_rules(rules_);
    lobby_->answer_lan(lan);
    if (lan) lobby_->seek_rooms(options_.port, std::nullopt);  // por si otro abrio a la vez
    quick_ = lan;
    if (!lan) look_up();
    stage_ = Stage::lobby;
    marked_ = lan ? 4 : 1, column_ = lan ? 1 : 0;
    std::fprintf(stderr, "[online] sala abierta en el puerto %u%s, programa %s, estado %s\n", socket_->port(), lan ? " (QUICK MATCH)" : "", hex(options_.build).c_str(),
                 hex(start_digest_).c_str());
}

void Play::join_room(const net::Address &host, bool quick) {
    if (!socket_) try {
            socket_ = std::make_unique<net::UdpSocket>(0);
        } catch (const std::exception &e) {
            std::fprintf(stderr, "[online] %s\n", e.what());
            return stop("NO NETWORK");
        }
    lobby_ = std::make_unique<net::Lobby>(*socket_, options_.build, start_digest_, host, seconds(), options_.characters);
    quick_ = quick;
    if (quick) lobby_->set_ready(true);
    else if (!private_ip(host.ip)) look_up(), lobby_->look_near(options_.port);  // el anfitrion quiza necesite el codigo de este lado para abrir paso; o esta en la misma casa
    stage_ = Stage::lobby;
    marked_ = 4, column_ = 0;
    std::fprintf(stderr, "[online] uniendose a %s%s, programa %s, estado %s\n", net::text(host).c_str(), quick ? " (QUICK MATCH)" : "", hex(options_.build).c_str(),
                 hex(start_digest_).c_str());
}

// Los nombres de los servidores STUN, una sola vez y en otro hilo: el DNS puede tardar.
void Play::look_up() {
    stun_next_ = 0;
    if (lookup_ && lookup_done() && stun_found() == 0) lookup_.reset();  // el DNS fallo (sin red): se prueba otra vez
    if (lookup_ || options_.stun.empty()) return;
    lookup_ = std::make_shared<Lookup>();
    std::thread([lookup = lookup_, names = options_.stun] {
        std::vector<net::Address> found;
        for (const std::string &name : names)
            if (const auto a = net::resolve(name)) found.push_back(*a);
        std::lock_guard<std::mutex> hold(lookup->lock);
        lookup->found = std::move(found);
        lookup->done = true;
    }).detach();
}

bool Play::lookup_done() const {
    if (!lookup_) return true;
    std::lock_guard<std::mutex> hold(lookup_->lock);
    return lookup_->done;
}

std::size_t Play::stun_found() const {
    if (!lookup_) return 0;
    std::lock_guard<std::mutex> hold(lookup_->lock);
    return lookup_->found.size();
}

// Uno por vez: si el primero no contesta, el siguiente.
void Play::ask_stun(double now) {
    if (quick_ || !lobby_ || !lookup_ || lobby_->public_address() || lobby_->asking()) return;
    std::optional<net::Address> next;
    {
        std::lock_guard<std::mutex> hold(lookup_->lock);
        if (lookup_->done && stun_next_ < lookup_->found.size()) next = lookup_->found[stun_next_++];
    }
    if (next) lobby_->ask(*next, now);
}

void Play::poll_lobby(double now) {
    const std::optional<net::Address> had = lobby_->public_address();
    const bool rival = lobby_->rival();
    lobby_->poll(now);
    ask_stun(now);
    if (had != lobby_->public_address()) std::fprintf(stderr, "[online] codigo de la sala: %s\n", own_code().c_str());
    if (rival != lobby_->rival()) {
        std::fprintf(stderr, "[online] %s\n", lobby_->rival() ? ("en la sala con " + net::text(lobby_->peer())).c_str() : lobby_->left().c_str());
        if (lobby_->rival() && message_ == "CALLING YOUR RIVAL...") message_.clear();
        if (!lobby_->rival()) rejoined_ = 0;  // se fue: queda una sala como cualquiera
    }
    if (rejoined_ > 0 && !lobby_->hosting() && lobby_->stage() == net::Stage::waiting && now - rejoined_ > kComeBack) return stop("YOUR RIVAL LEFT");
    if (lobby_->hosting()) {
        if (quick_ && !lobby_->rival() && lobby_->better_room()) {  // dos abrieron a la vez: esta se va a la otra
            const net::Address other = *lobby_->better_room();
            lobby_.reset(), socket_.reset();
            std::fprintf(stderr, "[online] otra sala abierta a la vez en %s: se une a esa\n", net::text(other).c_str());
            return join_room(other, true);
        }
        if (quick_ && lobby_->can_start()) play_lobby(now);
    } else if (lobby_->stage() == net::Stage::started) play_lobby(now);
    else if (lobby_->stage() == net::Stage::ended) stop(net::describe_lobby(lobby_->end()));
}

// La sala de la pelea que termino: el mismo puerto y el mismo camino entre los dos, asi que no hace falta el codigo. El anfitrion la abre otra vez y el
// otro vuelve a entrar. Los dos confirman de nuevo (READY y START), tambien en QUICK MATCH, y el anfitrion puede cambiar las reglas.
void Play::rejoin() {
    const net::Address peer = session_->peer();
    const bool host = lobby_->hosting();
    session_.reset(), lobby_.reset();  // sin despedida: el otro tambien termino
    again_ = false;
    message_.clear();
    if (host) {
        lobby_ = std::make_unique<net::Lobby>(*socket_, options_.build, start_digest_, std::nullopt, seconds(), options_.characters);
        lobby_->set_rules(rules_);
        lobby_->punch(peer);  // por si el router olvido el camino
        if (!std::exchange(quick_, false)) look_up();
        stage_ = Stage::lobby;
        marked_ = 4, column_ = 0;
        std::fprintf(stderr, "[online] revancha: la sala sigue abierta en el puerto %u\n", socket_->port());
    } else join_room(peer, false);
    rejoined_ = seconds();
}

// La sala empieza: cada lado arma su Session sobre el mismo puerto, con las reglas del anfitrion.
void Play::play_lobby(double now) {
    if (lobby_->hosting()) lobby_->start(now);
    const net::Rules rules = lobby_->rules();
    if (lobby_->hosting()) rules_ = rules;  // las del otro no quedan como propias para la proxima sala
    const std::optional<net::Address> peer = lobby_->hosting() ? std::nullopt : std::optional<net::Address>(lobby_->peer());
    session_ = std::make_unique<net::Session>(*socket_, net::Terms{options_.build, start_digest_, picture_rules()}, peer, now);
    session_->set_delay(rules.delay ? std::optional<std::uint32_t>(*rules.delay) : std::nullopt);
    last_frame_ = std::uint32_t{rules.minutes} * 60u * kFramesPerSecond;
    stage_ = Stage::connecting;
    connecting_since_ = now;
    message_.clear();
    match_rules_ = rules;
    std::fprintf(stderr, "[online] empieza la pelea con %s: retraso %s, limite %u min, %s, revives %u\n", net::text(lobby_->peer()).c_str(),
                 rules.delay ? std::to_string(*rules.delay).c_str() : "auto", rules.minutes, rules.team == 3 ? "3V3" : "1V1", rules.revives);
}

void Play::stop(const std::string &why) {
    child_.stop();
    if (session_) session_->leave();
    if (lobby_) lobby_->leave();
    session_.reset(), lobby_.reset(), seeker_.reset(), socket_.reset();
    stage_ = Stage::idle;
    rejoined_ = 0, again_ = false;
    editing_ = Editing::none;
    message_ = why;
    marked_ = intent_ == Intent::quick ? 0 : intent_ == Intent::host ? 1 : 2;
    std::fprintf(stderr, "[online] %s\n", why.c_str());
}

bool Play::pads(const netplay::Pad &local, netplay::Pad (&pads)[2]) {
    const double now = seconds();
    switch (stage_) {
    case Stage::idle:
        if (session_) {  // el otro todavia puede necesitar los ultimos mandos
            session_->poll(now);
            if (now > farewell_ && again_ && open_) rejoin();
            else if (now > farewell_) session_->leave(), session_.reset(), lobby_.reset(), socket_.reset(), again_ = false;
        }
        return false;
    case Stage::preparing:
        if (!child_.running()) {
            if (child_.result() == 0) begin();
            else stop("CANNOT PREPARE");
        }
        return false;
    case Stage::seeking:
        seeker_->poll(now);
        if (const auto found = seeker_->found()) {
            seeker_.reset();
            join_room(*found, true);
        } else if (now > seek_until_) {
            seeker_.reset(), socket_.reset();
            std::fprintf(stderr, "[online] ninguna sala en la red local: se abre una\n");
            open_room(true);
        }
        return false;
    case Stage::lobby: poll_lobby(now); return false;
    case Stage::connecting:
        session_->poll(now);
        if (lobby_->hosting() && session_->phase() == net::Phase::waiting) {
            lobby_->resend_start(now);
            if (now - connecting_since_ > kStarting) {  // el otro se fue durante STARTING: la Session no lo ve
                stop(net::describe_lobby(net::End::lost));
                return false;
            }
        }
        if (session_->phase() == net::Phase::playing) {
            stage_ = Stage::entering;
            netplay::rest();
        } else if (session_->phase() == net::Phase::ended) stop(net::describe(session_->end()));
        return false;
    case Stage::entering:
    case Stage::leaving:
        netplay::rest();  // el cuadro anterior no servia
        return false;
    case Stage::playing: break;
    }

    if (mode() != kDuelMode) {  // el juego dejo la Batalla de los 1000 Dias
        finish("MATCH FINISHED", true);
        return true;
    }
    if (last_frame_ && frame_ >= last_frame_) {  // el mismo cuadro en los dos lados
        finish("TIME UP", true);
        return true;
    }
    net::Input own = input(local);
    if (!options_.presses.empty()) {
        own = input({});
        for (const ps2::Press &p : options_.presses)
            if (frame_ >= p.frame && frame_ < p.frame + p.frames) own.buttons |= p.buttons;
    }
    if (options_.frames && frame_ >= options_.frames) {
        finish("TEST FINISHED", true);
        return true;
    }
    // Lo que el juego recuerda hasta aca sale de los mandos de los cuadros anteriores: tiene que ser igual en los dos lados.
    if (options_.check && frame_ % options_.check == 0) {
        const std::uint64_t all = netplay::digest();
        std::fprintf(stderr, "[online] cuadro %u: %s\n", frame_, hex(all).c_str());
        session_->digest(frame_, all);
    } else if (frame_ % kDigestEvery == 0) session_->digest(frame_, netplay::quick_digest());
    pressed_ = own.buttons;
    own.covered = netplay::flares_covered();
    session_->press(frame_, own);
    session_->poll(now);
    while (!session_->ready(frame_) && session_->phase() == net::Phase::playing && !ps2::halted()) {
        std::this_thread::sleep_for(std::chrono::microseconds(500));
        const double at = seconds();
        session_->poll(at);
        if (at - now < kNotice) continue;
        if (!waiting_) std::fprintf(stderr, "[online] cuadro %u: sin mandos del otro jugador, se espera hasta %.0f s\n", frame_, net::Session::kTimeout);
        waiting_ = 1 + static_cast<int>(session_->left_to_wait(at));
    }
    const double waited = seconds() - now;
    if (waiting_.exchange(0) && session_->ready(frame_)) std::fprintf(stderr, "[online] cuadro %u: volvio la conexion despues de %.1f s\n", frame_, waited);
    session_->waited(waited);
    longest_ = std::max(longest_, waited), waited_ += waited;
    if (!session_->ready(frame_)) {
        std::string why = net::describe(session_->end());
        if (session_->end() == net::End::desync) std::fprintf(stderr, "[online] DESINCRONIZADO en el cuadro %u\n", session_->desync_frame());
        finish(why);
        return true;
    }
    const std::array<net::Input, 2> both = session_->inputs(frame_);
    pads[0] = pad(both[0]), pads[1] = pad(both[1]);
    netplay::cover_flares(both[0].covered);  // una sola placa decide por las dos: la del anfitrion
    ++frame_;
    return true;
}

// --- Entrar y salir de la pelea ----------------------------------------------------------------------------------------------------

void Play::at_rest() {
    if (stage_ == Stage::entering) enter();
    else if (stage_ == Stage::leaving) leave();
}

void Play::enter() {
    const double began = seconds();
    if (!netplay::keep(own_, true)) return;  // pads() lo pide otra vez
    if (!netplay::lend_card(&card_)) return stop("MEMORY CARD ERROR");
    own_epoch_ = std::exchange(ps2::g_options.rtc_epoch, kClock);
    own_aspect_ = ps2::g_picture_aspect, own_fill_ = ps2::g_picture_fill, own_room_ = ps2::g_picture_room;
    own_sixty_ = std::exchange(ps2::g_options.sixty, true);  // el estado comun se arma a 50; el juego cuenta el tiempo con los cuadros de cada momento
    in_match_ = true;
    netplay::together(true);  // cada placa redondea y contesta a su manera: el juego tiene que leer lo mismo en las dos maquinas
    const std::uint32_t r = session_->terms().rules;
    ps2::g_picture_aspect = std::bit_cast<float>(r & ~3u);
    ps2::g_picture_fill = (r & 1u) != 0, ps2::g_picture_room = (r & 2u) != 0;
    ps2online::g_plain = true;
    ps2online::g_team = match_rules_.team, ps2online::g_revives = match_rules_.revives;
    for (auto &side : ps2online::g_picks)
        for (auto &pick : side) pick = kNoPick;
    if (!netplay::put(start_, true)) return;
    const std::uint64_t digest = netplay::digest();
    frame_ = 0, longest_ = 0, waited_ = 0;
    stage_ = Stage::playing;
    std::fprintf(stderr, "[online] pelea con %s, puerto %d del juego, retraso %u, ping %.0f ms; suma %s%s, %.0f ms en cargar\n", net::text(session_->peer()).c_str(),
                 session_->local_port() + 1, session_->delay(), session_->ping() * 1000, hex(digest).c_str(), digest == start_digest_ ? "" : " (OTRA)", (seconds() - began) * 1000);
}

void Play::returned() {
    if (stage_ == Stage::playing) finish("MATCH FINISHED", true);
}

void Play::finish(const std::string &why, bool again) {
    why_ = why, again_ = again;
    stage_ = Stage::leaving;
    netplay::rest();
}

void Play::leave() {
    if (!netplay::put(own_, true)) return;
    ps2online::g_plain = false;
    ps2online::g_team = 1, ps2online::g_revives = 0;
    for (auto &side : ps2online::g_picks)
        for (auto &pick : side) pick = kNoPick;
    netplay::lend_card(nullptr);
    ps2::g_options.rtc_epoch = own_epoch_;
    ps2::g_picture_aspect = own_aspect_, ps2::g_picture_fill = own_fill_, ps2::g_picture_room = own_room_;
    ps2::g_options.sixty = own_sixty_;
    std::vector<std::uint8_t>().swap(own_);
    in_match_ = false;
    netplay::together(false);
    stage_ = Stage::idle;
    message_ = why_;
    open_ = true;
    marked_ = intent_ == Intent::quick ? 0 : intent_ == Intent::host ? 1 : 2;
    farewell_ = seconds() + kFarewell;
    std::fprintf(stderr, "[online] %s: %u cuadros, espera media %.2f ms, la mas larga %.0f ms, retraso %u\n", why_.c_str(), frame_, frame_ ? waited_ * 1000 / frame_ : 0.0,
                 longest_ * 1000, session_ ? session_->delay() : 0u);
}

}  // namespace online
