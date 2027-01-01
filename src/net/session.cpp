#include "net/session.hpp"

#include "net/bytes.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace net {
namespace {

constexpr std::uint32_t kMagic = 0x4E4F5353;  // "SSON"
// MOD-HOOK: subir kProtocol al cambiar cualquier paquete o los bytes de Input.
constexpr std::uint8_t kProtocol = 2;
constexpr double kGreetEvery = 0.2, kSendEvery = 0.01, kFrame = 1.0 / 60;  // segundos
constexpr std::uint32_t kMostInputs = 64;                              // cuadros de mandos por paquete
constexpr int kMostPackets = 256;                                      // lecturas por poll()
constexpr int kByes = 3;                                               // copias de la despedida, por si alguna se pierde
constexpr int kMostRtt = 5;                                            // segundos; una medida mayor se descarta
constexpr int kMostHashes = 64;                                        // sumas de control guardadas por lado
constexpr int kShrinkAfter = 250;                                      // cuadros (5 s) sobrando retraso antes de bajar uno
constexpr int kForgetLateAfter = 1500;                                 // cuadros (30 s) sin esperar antes de bajar el margen
constexpr double kMoveAfter = 0.5;                                     // segundos de silencio antes de creer que el otro cambió de dirección
constexpr std::uint32_t kMostLate = 4u;                                // margen extra maximo, en cuadros
constexpr double kNoteEvery = 0.25;                                    // segundos entre repeticiones de un texto que no llego

enum Kind : std::uint8_t { hello = 1, welcome, play, bye, note };  // note: desde la 0.2.1; una version anterior lo ignora

class Writer : public ByteWriter {
public:
    explicit Writer(Kind kind) { u32(kMagic), u8(kProtocol), u8(kind); }
    void input(const Input &i) {
        u16(i.buttons);
        for (const std::uint8_t a : i.axes) u8(a);
        u8(i.l2), u8(i.r2), u32(i.covered);
    }
};

class Reader : public ByteReader {
public:
    using ByteReader::ByteReader;
    Input input() {
        Input i;
        i.buttons = u16();
        for (std::uint8_t &a : i.axes) a = u8();
        i.l2 = u8(), i.r2 = u8(), i.covered = u32();
        return i;
    }
};

}

const char *describe(End why) {
    switch (why) {
    case End::none: return "";
    case End::left: return "EL RIVAL SE FUE";
    case End::lost: return "SE CORTÓ LA CONEXIÓN";
    case End::no_room: return "No room found";
    case End::other_build: return "Different game or mods";
    case End::other_state: return "Different game data";
    case End::full: return "The room is full";
    case End::desync: return "PARTIDA DESINCRONIZADA";
    case End::other_characters: return "Different characters";
    }
    return "";
}

Session::Session(Link &link, const Terms &terms, std::optional<Address> peer, double now)
    : link_(link), terms_(terms), hosting_(!peer), phase_(peer ? Phase::joining : Phase::waiting), started_(now), heard_(now) {
    nonce_ = random_id();
    if (peer) peer_ = *peer;
}

void Session::finish(End why) {
    if (phase_ == Phase::ended) return;
    phase_ = Phase::ended;
    end_ = why;
}

void Session::send_end(const Address &to, std::uint32_t id, End why) {
    Writer w(bye);
    w.u32(id), w.u8(static_cast<std::uint8_t>(why));
    link_.send(to, w.out);
}

void Session::leave() {
    if (phase_ == Phase::playing)
        for (int i = 0; i < kByes; ++i) send_end(peer_, id_, End::left);  // sin respuesta: si se pierden los tres, el otro corta por tiempo
    finish(End::none);
}

void Session::send_greeting(double now) {
    if (sent_ >= 0 && now - sent_ < kGreetEvery) return;
    sent_ = now;
    Writer w(hosting_ ? welcome : hello);
    if (hosting_) w.u32(id_);
    w.u32(nonce_), w.u64(terms_.build), w.u64(terms_.state), w.u32(terms_.rules);
    link_.send(peer_, w.out);
}

void Session::send_inputs(double now) {
    if (sent_ >= 0 && now - sent_ < kSendEvery) return;
    sent_ = now;
    Writer w(play);
    w.u32(id_), w.u32(remote_end_);
    w.u32(static_cast<std::uint32_t>(static_cast<std::uint64_t>(now * 1e6)));
    // Su hora, más lo que la tuvimos guardada: al volver, la diferencia es solo el viaje.
    w.u32(their_time_ ? their_time_ + static_cast<std::uint32_t>((now - their_time_at_) * 1e6) : 0);
    const auto hash = own_hashes_.empty() ? std::pair<const std::uint32_t, std::uint64_t>{0, 0} : *own_hashes_.rbegin();
    w.u32(hash.first), w.u64(hash.second);
    const std::uint32_t count = std::min(local_end_ - acked_, kMostInputs);
    w.u32(acked_), w.u8(static_cast<std::uint8_t>(count));
    for (std::uint32_t i = 0; i < count; ++i) w.input(local(acked_ + i));
    link_.send(peer_, w.out);
}

void Session::say(const std::string &text) {
    const std::string cut = text.substr(0, kLongestNote);
    if (cut == said_) return;
    said_ = cut, ++said_number_, said_at_ = -1;
}

void Session::send_note(double now) {
    const bool pending = said_number_ != said_known_ && (said_at_ < 0 || now - said_at_ >= kNoteEvery);
    if (!pending && !note_due_) return;
    note_due_ = false;
    Writer w(note);
    w.u32(id_), w.u32(pending ? said_number_ : 0), w.u32(told_number_);
    const std::string &text = pending ? said_ : std::string();
    w.u8(static_cast<std::uint8_t>(text.size()));
    for (const char c : text) w.u8(static_cast<std::uint8_t>(c));
    if (pending) said_at_ = now;
    link_.send(peer_, w.out);
}

void Session::poll(double now) {
    Address from;
    std::vector<std::uint8_t> data;
    for (int i = 0; i < kMostPackets && phase_ != Phase::ended &&link_.receive(from, data); ++i) receive(from, data, now);
    switch (phase_) {
    case Phase::waiting:
    case Phase::ended: break;
    case Phase::joining:
        if (now - started_ > kJoinTimeout) finish(End::no_room);
        else send_greeting(now);
        break;
    case Phase::playing:
        if (now - heard_ > kTimeout) {
            // Si el corte es de ida sola, el otro todavía nos oye... o nosotros a él: que no espere otro tanto.
            for (int i = 0; i < kByes; ++i) send_end(peer_, id_, End::lost);
            finish(End::lost);
        } else send_inputs(now), send_note(now);
        break;
    }
}

void Session::receive(const Address &from, const std::vector<std::uint8_t> &data, double now) {
    Reader r(data);
    if (r.u32() != kMagic) return;
    const std::uint8_t protocol = r.u8(), kind = r.u8();
    if (!r.ok) return;
    if (protocol != kProtocol) {
        if (hosting_ && kind == hello) send_end(from, 0, End::other_build);
        return;
    }
    if (kind == hello && hosting_) {
        const std::uint32_t nonce = r.u32();
        const std::uint64_t build = r.u64(), state = r.u64();
        (void)r.u32();
        if (!r.complete()) return;
        if (phase_ == Phase::playing) {
            // El mismo de antes que no recibió la bienvenida: se repite. Otro: la sala está ocupada.
            if (from == peer_ && nonce == nonce_ && !remote_end_) sent_ = -1, send_greeting(now);
            else if (from != peer_) send_end(from, nonce, End::full);
            return;
        }
        if (build != terms_.build) return send_end(from, nonce, End::other_build);
        if (state != terms_.state) return send_end(from, nonce, End::other_state);
        peer_ = from;
        id_ = random_id();
        nonce_ = nonce;  // la bienvenida devuelve el número del saludo
        heard_ = now, sent_ = -1;
        send_greeting(now);
        phase_ = Phase::playing;
        return;
    }
    // En plena pelea el otro puede volver de un corte con otra dirección (el router le dio otro puerto, pasó de Wi-Fi a cable): se lo reconoce
    // por el número de la pelea, que solo tienen los dos, y recién cuando la dirección de antes se calló.
    const bool moved = from != peer_;
    if (moved && !(kind == play && phase_ == Phase::playing && now - heard_ > kMoveAfter)) return;
    if (kind == welcome && phase_ == Phase::joining) {
        const std::uint32_t id = r.u32(), nonce = r.u32();
        Terms terms;
        terms.build = r.u64(), terms.state = r.u64(), terms.rules = r.u32();
        if (!r.complete() || nonce != nonce_ || !id) return;
        if (terms.build != terms_.build) return finish(End::other_build);
        if (terms.state != terms_.state) return finish(End::other_state);
        terms_ = terms;
        id_ = id;
        heard_ = now, sent_ = -1;
        phase_ = Phase::playing;
        return;
    }
    if (kind == bye) {
        const std::uint32_t id = r.u32();
        const std::uint8_t why = r.u8();
        if (!r.complete() || why == 0 || why > static_cast<std::uint8_t>(End::other_characters)) return;
        if (phase_ == Phase::playing ? id == id_ : phase_ == Phase::joining && (id == nonce_ || id == 0)) finish(static_cast<End>(why));
        return;
    }
    if (kind == note && phase_ == Phase::playing) {
        if (r.u32() != id_) return;
        const std::uint32_t number = r.u32(), known = r.u32(), size = r.u8();
        std::string text;
        for (std::uint32_t i = 0; i < size && r.ok; ++i) text += static_cast<char>(r.u8());
        if (!r.complete() || size > kLongestNote || known > said_number_) return;
        said_known_ = std::max(said_known_, known);
        if (!number) return;
        if (number > told_number_) told_number_ = number, told_ = text;
        note_due_ = true;  // tambien si ya lo tenia: es que mi aviso se perdio
        return;
    }
    if (kind != play || phase_ != Phase::playing || r.u32() != id_) return;
    const std::uint32_t ack = r.u32(), time = r.u32(), echo = r.u32(), hash_frame = r.u32();
    const std::uint64_t hash = r.u64();
    const std::uint32_t first = r.u32();
    const std::uint32_t count = r.u8();
    if (count > kMostInputs) return;
    std::array<Input, kMostInputs> got;
    for (std::uint32_t i = 0; i < count; ++i) got[i] = r.input();
    if (!r.complete() || ack > local_end_ || first > remote_end_) return;
    if (moved) peer_ = from;
    heard_ = now;
    their_time_ = time, their_time_at_ = now;
    if (echo) {
        const double rtt = static_cast<double>(static_cast<std::uint32_t>(static_cast<std::uint64_t>(now * 1e6)) - echo) * 1e-6;
        if (rtt >= 0 && rtt < kMostRtt) rtt_ =rtt_ ? rtt_ * 0.9 + rtt * 0.1 : rtt;
    }
    acked_ = std::max(acked_, ack);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint32_t frame = first + i;
        if (frame != remote_end_) continue;                       // repetido
        if (frame >= simulated_ + kHistory / 2) break;            // nunca pisa lo que todavía hace falta
        remote_[frame % kHistory] = got[i];
        if (frame < simulated_ && !mistake_ && used_[frame % kHistory] != got[i]) mistake_ = frame;
        ++remote_end_;
    }
    if (hash_frame) {
        their_hashes_[hash_frame] = hash;
        if (their_hashes_.size() > kMostHashes)their_hashes_.erase(their_hashes_.begin());
        compare(hash_frame);
    }
}

void Session::press(std::uint32_t frame, const Input &input) {
    // Cuánto retraso hace falta para que lo del otro llegue a tiempo: medio viaje más un cuadro de margen, menos lo que se adivina.
    if (fixed_delay_) delay_ = std::min(*fixed_delay_, kLargestDelay);
    else {
        const std::uint32_t trip = static_cast<std::uint32_t>(std::ceil(rtt_ / 2 / kFrame)) + 1 + late_;
        const std::uint32_t wanted = std::clamp(trip > guesses_ ? trip - guesses_ : 1u, 1u, kLargestDelay);
        if (wanted > delay_) delay_ = wanted, smooth_ = 0;
        else if (wanted < delay_ && ++smooth_ > kShrinkAfter) --delay_,smooth_ = 0;  // bajar, de a uno cada cinco segundos
        else if (wanted == delay_) smooth_ = 0;
    }
    // Si el retraso subió, se repite lo de ahora; si bajó, este cuadro ya estaba decidido y no se agrega nada.
    while (local_end_ <= frame + delay_ && local_end_ - acked_ < kHistory / 2) local(local_end_++) = input;
}

void Session::waited(double seconds) {
    // Un cuadro entero esperando es que el retraso no alcanzó: se agranda el margen y se lo devuelve despacio.
    // MOD-HOOK: como reacciona el retraso automatico a las esperas (kMostLate, kForgetLateAfter, kShrinkAfter).
    if (seconds > kFrame) late_ = std::min(late_ + 1, kMostLate), calm_ = 0;
    else if (++calm_ > kForgetLateAfter && late_)--late_, calm_ = 0;  // treinta segundos sin esperar
}

double Session::left_to_wait(double now) const { return std::max(0.0, kTimeout - (now - heard_)); }

bool Session::ready(std::uint32_t frame, std::uint32_t guesses) const { return frame < local_end_ && frame < remote_end_ + guesses; }

std::array<Input, 2> Session::inputs(std::uint32_t frame) {
    const Input other = frame < remote_end_ ? remote_[frame % kHistory] : remote_end_ ? remote_[(remote_end_ - 1) % kHistory] : Input{};
    used_[frame % kHistory] = other;
    simulated_ = std::max(simulated_, frame + 1);
    return hosting_ ? std::array{local(frame), other} : std::array{other, local(frame)};
}

std::optional<std::uint32_t> Session::mistake() { return std::exchange(mistake_, std::nullopt); }

void Session::digest(std::uint32_t frame, std::uint64_t hash) {
    if (!frame) return;  // el 0 es "no hay"
    own_hashes_[frame] = hash;
    if (own_hashes_.size() > kMostHashes)own_hashes_.erase(own_hashes_.begin());
    compare(frame);
}

void Session::compare(std::uint32_t frame) {
    const auto own = own_hashes_.find(frame), their = their_hashes_.find(frame);
    if (own == own_hashes_.end() || their == their_hashes_.end() || own->second == their->second || phase_ != Phase::playing) return;
    desync_frame_ = frame;
    for (int i = 0; i < kByes; ++i) send_end(peer_, id_, End::desync);
    finish(End::desync);
}

}
