#include "net/lobby.hpp"

#include "net/bytes.hpp"

#include <algorithm>
#include <random>

namespace net {
namespace {

constexpr std::uint32_t kMagic = 0x424C5353;  // "SSLB": nunca se confunde con Session ("SSON") ni con STUN
// MOD-HOOK: subir kVersion al cambiar cualquier paquete; kAuto es el byte de "retraso segun el ping".
constexpr std::uint8_t kVersion = 3, kAuto = 0xFF;  // 2: room y go llevan tambien team y revives
constexpr int kMostPackets = 256;                   // lecturas por poll(): una inundacion no traba el cuadro
constexpr int kByes = 3;                            // copias de la despedida, por si alguna se pierde
constexpr int kMostRtt = 5;                         // segundos; una medida mayor se descarta

// seek: busqueda por difusion. offer: la sala la contesta. join: quien se une, cada kEvery. room: el anfitrion, cada kEvery.
// punch: para abrir el NAT del anfitrion hacia el otro, no se contesta. go: empieza la pelea. leave: se fue.
// near: por difusion, quien se une pregunta si la sala de ese codigo esta en su red local. here: el anfitrion de esa sala, y ninguno mas, contesta.
enum Kind : std::uint8_t { k_seek = 1, k_offer, k_join, k_room, k_punch, k_go, k_leave, k_near, k_here };

class Writer : public ByteWriter {
public:
    explicit Writer(Kind kind) { u32(kMagic), u8(kVersion), u8(kind); }
};

std::uint32_t stamp(double now) {  // la hora en microsegundos; 0 queda para "no se sabe"
    const auto v = static_cast<std::uint32_t>(static_cast<std::uint64_t>(now * 1e6));
    return v ? v : 1;
}

std::uint8_t delay_byte(const std::optional<std::uint8_t> &delay) { return delay ? std::min(*delay, kMostDelay) : kAuto; }

std::optional<std::uint8_t> delay_of(std::uint8_t v) {
    if (v == kAuto) return std::nullopt;
    return std::min(v, kMostDelay);
}

}  // namespace

Rules sane(Rules r) {
    if (r.delay) r.delay = std::min(*r.delay, kMostDelay);
    r.team = r.team == 3 ? 3 : 1;
    r.revives = std::min(r.revives, kMostRevives);
    return r;
}

const char *describe_lobby(End why) {
    switch (why) {
    case End::none: return "";
    case End::left: return "EL RIVAL SE FUE";
    case End::lost: return "SE CORTÓ LA CONEXIÓN";
    case End::no_room: return "NO ROOM FOUND";
    case End::other_build: return "OTHER GAME OR MODS";
    case End::other_state: return "OTHER GAME DATA";
    case End::full: return "ROOM IS FULL";
    case End::desync: return "PARTIDA DESINCRONIZADA";
    case End::other_characters: return "OTHER CHARACTERS";
    }
    return "";
}

Lobby::Lobby(Link &link, std::uint64_t build, std::uint64_t state, std::optional<Address> host, double now, std::uint64_t characters)
    : link_(link), build_(build), state_(state), characters_(characters), hosting_(!host), stage_(Stage::waiting), started_(now), heard_(now) {
    if (host) peer_ = wanted_ = *host, nonce_ = random_id();
    else room_id_ = random_id();
}

void Lobby::set_rules(const Rules &rules) {
    if (!hosting_ || stage_ == Stage::started || stage_ == Stage::ended) return;
    const Rules r = sane(rules);
    if (r == rules_) return;
    rules_ = r;
    sent_ = -1;  // que el otro lo vea ya
}

void Lobby::ask(const Address &stun, double now) {
    stun_ = stun, public_.reset();
    asks_ = 0, asked_ = -1;
    std::random_device device;
    for (auto &b : stun_id_) b = static_cast<std::uint8_t>(device());
    poll(now);
}

void Lobby::send_bye(const Address &to, std::uint32_t nonce, End why) {
    Writer w(k_leave);
    w.u32(nonce), w.u8(static_cast<std::uint8_t>(why));
    link_.send(to, w.out);
}

void Lobby::leave() {
    if (stage_ == Stage::ended) return;
    if (hosting_ ? rival() : true)
        for (int i = 0; i < kByes; ++i) send_bye(peer_, nonce_, End::left);  // sin respuesta: si se pierden, el otro corta por tiempo
    stage_ = Stage::ended, end_ = End::none;
}

void Lobby::drop(const std::string &why) {  // anfitrion: el otro se fue; la sala sigue abierta
    left_ = why;
    stage_ = Stage::waiting;
    peer_ = {}, nonce_ = 0;
    rival_ready_ = false, rtt_ = 0, their_time_ = 0, sent_ = -1;
}

void Lobby::heard(std::uint32_t time, std::uint32_t echo, double now) {
    heard_ = now;
    their_time_ = time, their_time_at_ = now;
    if (!echo) return;
    const double rtt = static_cast<double>(stamp(now) - echo) * 1e-6;
    // Promedio suavizado: cada medida nueva pesa 1/5.
    if (rtt >= 0 && rtt < kMostRtt) rtt_ =rtt_ ? rtt_ * 0.8 + rtt * 0.2 : rtt;
}

void Lobby::send_join(double now) {
    if (sent_ >= 0 && now - sent_ < kEvery) return;
    sent_ = now;
    Writer w(k_join);
    w.u32(nonce_), w.u64(build_), w.u64(state_), w.u64(characters_), w.u8(ready_ ? 1 : 0);
    w.u32(stamp(now)), w.u32(their_time_ ? their_time_ + static_cast<std::uint32_t>((now - their_time_at_) * 1e6) : 0);
    link_.send(peer_, w.out);
}

void Lobby::send_room(double now) {
    if (sent_ >= 0 && now - sent_ < kEvery) return;
    sent_ = now;
    Writer w(k_room);
    w.u32(nonce_), w.u8(0), w.u8(delay_byte(rules_.delay)), w.u8(rules_.minutes), w.u8(rules_.team), w.u8(rules_.revives);
    w.u32(stamp(now)), w.u32(their_time_ ? their_time_ + static_cast<std::uint32_t>((now - their_time_at_) * 1e6) : 0);
    link_.send(peer_, w.out);
}

void Lobby::start(double now) {
    if (!can_start()) return;
    stage_ = Stage::started;
    sent_ = -1;
    resend_start(now);
}

void Lobby::resend_start(double now) {
    if (!hosting_ || stage_ != Stage::started || (sent_ >= 0 && now - sent_ < kEvery)) return;
    sent_ = now;
    Writer w(k_go);
    w.u32(nonce_), w.u8(delay_byte(rules_.delay)), w.u8(rules_.minutes), w.u8(rules_.team), w.u8(rules_.revives);
    link_.send(peer_, w.out);
}

void Lobby::poll(double now) {
    if (stage_ == Stage::ended || stage_ == Stage::started) return;  // empezada, el puerto es de la Session
    Address from;
    std::vector<std::uint8_t> data;
    for (int i = 0; i < kMostPackets && stage_ != Stage::ended &&stage_ != Stage::started && link_.receive(from, data); ++i)
        receive(from, data, now);
    if (stage_ == Stage::ended || stage_ == Stage::started) return;

    if (stun_ && !public_ && asks_ < kAsks && (asked_ < 0 || now - asked_ >= kAskEvery)) {
        asked_ = now, ++asks_;
        link_.send(*stun_, stun_request(stun_id_));
    }
    // Una sala que espera sin mandar nada pierde su lugar en el router en uno o dos minutos y el codigo deja de servir: se vuelve a preguntar.
    if (hosting_ && stage_ == Stage::waiting && public_ && now - asked_ >= kKeepOpen) {
        asked_ = now;
        link_.send(*stun_, stun_request(stun_id_));
    }
    if (hosting_) {
        if (stage_ == Stage::joined) {
            if (now - heard_ > kTimeout) drop(describe_lobby(End::lost));
            else send_room(now);
        } else if (lan_ && seek_port_ && (sought_ < 0 || now - sought_ >= Seeker::kEvery)) {
            sought_ = now;
            Writer w(k_seek);
            w.u32(room_id_), w.u64(build_);
            link_.send({kBroadcast.ip, seek_port_}, w.out);
            if (seek_extra_) link_.send(*seek_extra_, w.out);
        }
        if (stage_ == Stage::waiting && punch_ && (punched_ < 0 || now - punched_ >= kPunchEvery)) {
            punched_ = now;
            Writer w(k_punch);
            link_.send(*punch_, w.out);
        }
        return;
    }
    if (stage_ == Stage::waiting && now - started_ > kJoinTimeout) {
        stage_ = Stage::ended, end_ = End::no_room;
        return;
    }
    if (stage_ == Stage::joined && now - heard_ > kTimeout) {
        stage_ = Stage::ended, end_ = End::lost;
        return;
    }
    if (stage_ == Stage::waiting && near_port_ && (sought_ < 0 || now - sought_ >= Seeker::kEvery)) {
        sought_ = now;
        Writer w(k_near);
        w.u32(nonce_), w.u32(wanted_.ip), w.u16(wanted_.port);
        link_.send({kBroadcast.ip, near_port_}, w.out);
    }
    send_join(now);
}

void Lobby::receive(const Address &from, const std::vector<std::uint8_t> &data, double now) {
    if (is_stun(data)) {
        if (stun_ && from == *stun_)
            if (const auto seen = stun_answer(data, stun_id_)) public_ = seen;  // puede cambiar mientras la sala espera
        return;
    }
    ByteReader r(data);
    if (r.u32() != kMagic) return;
    const std::uint8_t version = r.u8(), kind = r.u8();
    if (!r.ok) return;
    if (version != kVersion) {  // otra version del programa: se le avisa a quien quiere entrar, lo demas se ignora
        if (hosting_ && kind == k_join) send_bye(from, 0, End::other_build);
        return;
    }

    if (hosting_) {
        if (kind == k_seek) {
            const std::uint32_t nonce = r.u32();
            const std::uint64_t build = r.u64();
            if (!r.complete() || !lan_ || stage_ != Stage::waiting || build != build_ || nonce == room_id_) return;
            Writer w(k_offer);
            w.u32(nonce), w.u64(build_), w.u32(room_id_);
            link_.send(from, w.out);
            return;
        }
        if (kind == k_offer) {  // contesta otra sala a la busqueda de esta (seek_rooms)
            const std::uint32_t nonce = r.u32();
            const std::uint64_t build = r.u64();
            const std::uint32_t theirs = r.u32();
            if (r.complete() && lan_ && stage_ == Stage::waiting && nonce == room_id_ && build == build_ && theirs != room_id_ && room_id_ < theirs && !better_)
                better_ = from;
            return;
        }
        if (kind == k_near) {
            const std::uint32_t nonce = r.u32();
            Address wanted;
            wanted.ip = r.u32(), wanted.port = r.u16();
            if (!r.complete() || !nonce || stage_ != Stage::waiting || !public_ || wanted != *public_) return;
            Writer w(k_here);
            w.u32(nonce);
            link_.send(from, w.out);
            return;
        }
        if (kind == k_join) {
            const std::uint32_t nonce = r.u32();
            const std::uint64_t build = r.u64(), state = r.u64(), characters = r.u64();
            const std::uint8_t ready = r.u8();
            const std::uint32_t time = r.u32(), echo = r.u32();
            if (!r.complete() || !nonce || ready > 1) return;
            if (stage_ == Stage::joined) {
                if (from != peer_ || nonce != nonce_) return send_bye(from, nonce, End::full);
                rival_ready_ = ready;
                heard(time, echo, now);
                return;
            }
            if (build != build_) return send_bye(from, nonce, End::other_build);
            if (characters != characters_) return send_bye(from, nonce, End::other_characters);
            if (state != state_) return send_bye(from, nonce, End::other_state);
            peer_ = from, nonce_ = nonce;
            stage_ = Stage::joined;
            left_.clear();
            rival_ready_ = ready;
            rtt_ = 0;
            heard(time, echo, now);
            sent_ = -1;
            send_room(now);
            return;
        }
        if (kind == k_leave && stage_ == Stage::joined && from == peer_) {
            const std::uint32_t nonce = r.u32();
            (void)r.u8();
            if (r.complete() && nonce == nonce_) drop(describe_lobby(End::left));
        }
        return;
    }

    if (kind == k_here) {
        const std::uint32_t nonce = r.u32();
        if (r.complete() && nonce == nonce_ && stage_ == Stage::waiting && near_port_) peer_ = from, near_port_ = 0, sent_ = -1;
        return;
    }
    if (from != peer_) {
        // Una PC con cable y Wi-Fi en la misma red contesta por la placa que Windows elige, que puede no ser la que se llamo. Se la reconoce por el
        // numero del pedido, que solo conocen los dos, y desde ahi se le habla a esa direccion.
        ByteReader asked = r;
        if (stage_ != Stage::waiting || (kind != k_room && kind != k_go && kind != k_leave) || asked.u32() != nonce_ || !asked.ok) return;
        peer_ = from;
    }
    if (kind == k_room) {
        const std::uint32_t nonce = r.u32();
        const std::uint8_t why = r.u8(), delay = r.u8(), minutes = r.u8(), team = r.u8(), revives = r.u8();
        const std::uint32_t time = r.u32(), echo = r.u32();
        if (!r.complete() || nonce != nonce_ || why != 0) return;
        rules_ = sane({delay_of(delay), minutes, team, revives});
        stage_ = Stage::joined;
        heard(time, echo, now);
        return;
    }
    if (kind == k_go && (stage_ == Stage::joined || stage_ == Stage::waiting)) {  // si se perdio el k_room, el k_go igual vale
        const std::uint32_t nonce = r.u32();
        const std::uint8_t delay = r.u8(), minutes = r.u8(), team = r.u8(), revives = r.u8();
        if (!r.complete() || nonce != nonce_) return;
        rules_ = sane({delay_of(delay), minutes, team, revives});
        stage_ = Stage::started;
        return;
    }
    if (kind == k_leave) {
        const std::uint32_t nonce = r.u32();
        const std::uint8_t why = r.u8();
        if (!r.complete() || why == 0 || why > static_cast<std::uint8_t>(End::other_characters)) return;
        if (nonce == nonce_ || (nonce == 0 && stage_ == Stage::waiting)) stage_ = Stage::ended, end_ = static_cast<End>(why);
    }
}

Seeker::Seeker(Link &link, std::uint64_t build, std::uint16_t port, double now)
    : link_(link), build_(build), port_(port), nonce_(random_id()) {
    poll(now);
}

void Seeker::poll(double now) {
    Address from;
    std::vector<std::uint8_t> data;
    for (int i = 0; i < kMostPackets && link_.receive(from, data); ++i) {
        ByteReader r(data);
        if (r.u32() != kMagic || r.u8() != kVersion || r.u8() != k_offer) continue;
        const std::uint32_t nonce = r.u32();
        const std::uint64_t build = r.u64();
        (void)r.u32();  // el numero de la sala que contesta
        if (r.complete() && nonce == nonce_ && build == build_ && !found_) found_ = from;
    }
    if (found_ || (sent_ >= 0 && now - sent_ < kEvery)) return;
    sent_ = now;
    Writer w(k_seek);
    w.u32(nonce_), w.u64(build_);
    link_.send({kBroadcast.ip, port_}, w.out);
    if (extra_) link_.send(*extra_, w.out);
}

}  // namespace net
