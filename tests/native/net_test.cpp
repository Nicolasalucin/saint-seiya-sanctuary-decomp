// La sesión de red y la sala con un reloj y una red de mentira (pérdidas, desorden, retraso) y, al final, con UDP de verdad en 127.0.0.1.
#include "check.hpp"
#include "net/code.hpp"
#include "net/lobby.hpp"
#include "net/session.hpp"
#include "net/stun.hpp"

#include <chrono>
#include <deque>
#include <thread>

namespace {

using namespace net;

// Dos extremos y lo que hay entre medio.
struct Wire {
    struct Mail {
        double at;
        Address from, to;
        std::vector<std::uint8_t> data;
    };
    std::vector<Mail> mail;
    std::mt19937 rng{7};
    double now = 0, trip = 0.03, jitter = 0.01, loss = 0;
    std::size_t sent = 0;
    std::uniform_real_distribution<double> one{0, 1};
};

struct End2 final : Link {
    End2(Wire &w, Address a) : wire(w), self(a) {}
    Wire &wire;
    Address self;
    void send(const Address &to, std::span<const std::uint8_t> data) override {
        ++wire.sent;
        if (wire.one(wire.rng) < wire.loss) return;
        wire.mail.push_back({wire.now + wire.trip + wire.jitter * wire.one(wire.rng), self, to, {data.begin(), data.end()}});
    }
    bool receive(Address &from, std::vector<std::uint8_t> &data) override {
        for (std::size_t i = 0; i < wire.mail.size(); ++i)
            if ((wire.mail[i].to == self || (wire.mail[i].to == Address{kBroadcast.ip, self.port} && wire.mail[i].from != self)) && wire.mail[i].at <= wire.now) {
                from = wire.mail[i].from, data = wire.mail[i].data;
                wire.mail.erase(wire.mail.begin() + static_cast<std::ptrdiff_t>(i));
                return true;
            }
        return false;
    }
};

const Address kHost{0x0A000001, 47201}, kGuest{0x0A000002, 50000}, kOther{0x0A000003, 50001};
const Terms kTerms{11, 22, 3};

// Un "juego": su estado depende de todos los mandos anteriores, así que un solo mando distinto lo cambia para siempre.
struct Toy {
    std::uint64_t state = 1;
    void step(const std::array<Input, 2> &in) {
        for (const Input &i : in) state = (state ^ (i.buttons + i.axes[0] * 65536ull + i.l2 * 16777216ull)) * 0x100000001B3ull + 5;
    }
};

struct Player {
    Session session;
    std::mt19937 rng;
    Toy toy;
    std::uint32_t frame = 0;
    std::uint32_t guesses = 0, redone = 0;
    std::vector<Toy> before;  // el estado antes de cada cuadro
    std::uint32_t told = 0;
    double next = 0;
    bool pressed = false;
    void run(double now, std::uint32_t frames) {
        session.poll(now);
        if (session.phase() != Phase::playing || frame >= frames || now < next) return;
        if (!pressed) {
            Input in;
            in.buttons = static_cast<std::uint16_t>(rng() % 7 ? 0 : rng()), in.axes[0] = static_cast<std::uint8_t>(rng() % 3 * 100), in.l2 = static_cast<std::uint8_t>(rng() & 1);
            session.press(frame, in);
            pressed = true;
        }
        if (!session.ready(frame, guesses)) return;
        if (const auto wrong = session.mistake()) {
            toy = before[*wrong];
            for (std::uint32_t f = *wrong; f < frame; ++f) before[f] = toy, toy.step(session.inputs(f)), ++redone;
        }
        before.push_back(toy);
        toy.step(session.inputs(frame));
        ++frame, next = now + 0.02, pressed = false;
        // Solo se compara lo que ya no puede cambiar.
        while (told + 32 < frame && told + 32 <= session.confirmed() && !wrong_pending()) told += 32, session.digest(told, before[told].state);
    }
    bool wrong_pending() {
        const auto wrong = session.mistake();
        if (!wrong) return false;
        toy = before[*wrong];
        for (std::uint32_t f = *wrong; f < frame; ++f) before[f] = toy, toy.step(session.inputs(f)), ++redone;
        return false;
    }
};

struct Match {
    Wire wire;
    End2 a{wire, kHost}, b{wire, kGuest};
    Player host, guest;
    explicit Match(Terms other = kTerms) : host{Session(a, kTerms, std::nullopt, 0), std::mt19937(1), {}, 0, 0, 0, {}, 0, 0, false}, guest{Session(b, other, kHost, 0), std::mt19937(2), {}, 0, 0, 0, {}, 0, 0, false} {}
    double play(std::uint32_t frames, double limit = 120) {
        while (wire.now < limit && (host.frame < frames || guest.frame < frames)) {
            wire.now += 0.002;
            host.run(wire.now, frames), guest.run(wire.now, frames);
            if (host.session.phase() == Phase::ended && guest.session.phase() == Phase::ended) break;
        }
        return wire.now;
    }
};

void addresses() {
    CHECK(parse_address("127.0.0.1", 9) == (Address{0x7F000001, 9}));
    CHECK(parse_address("192.168.0.10:47201", 9) == (Address{0xC0A8000A, 47201}));
    for (const char *bad : {"", "1.2.3", "1.2.3.4.5", "256.1.1.1", "1.2.3.4:", "1.2.3.4:70000", "1.2.3.4:0", "0.0.0.0", "a.b.c.d", "1.2.3.4 ", "-1.2.3.4", "1..2.3"}) CHECK(!parse_address(bad, 9));
    CHECK(text({0xC0A8000A, 47201}) == "192.168.0.10:47201");
}

void lockstep() {
    Match m;
    m.wire.loss = 0.2;
    const double took = m.play(1500);
    CHECK(m.host.frame == 1500 && m.guest.frame == 1500);
    CHECK(m.host.toy.state == m.guest.toy.state && m.host.toy.state != 1);
    CHECK(m.host.session.phase() == Phase::playing && m.guest.session.phase() == Phase::playing);
    CHECK(m.host.session.local_port() == 0 && m.guest.session.local_port() == 1);
    CHECK(m.guest.session.terms().rules == 3);
    CHECK(took < 36);  // 30 s de juego: con 20 % de pérdida casi no se espera
    CHECK(m.host.session.ping() > 0.055 && m.host.session.ping() < 0.1);
    std::printf("con 30-40 ms de viaje y 20 %% de perdida: %.1f s para 30 s de juego, retraso %u cuadros, ping %.0f ms\n", took, m.host.session.delay(), m.host.session.ping() * 1000);
}

void rollback() {
    Match m;
    m.wire.loss = 0.1, m.wire.trip = 0.06;
    m.host.guesses = m.guest.guesses = 4;
    m.host.session.set_guesses(4), m.guest.session.set_guesses(4);
    const double took = m.play(1500);
    // Los últimos cuadros pueden seguir siendo adivinados: se dejan llegar los mandos que faltan.
    for (int i = 0; i < 500; ++i) m.wire.now += 0.002, m.host.session.poll(m.wire.now), m.guest.session.poll(m.wire.now);
    m.host.wrong_pending(), m.guest.wrong_pending();
    CHECK(m.host.frame == 1500 && m.guest.frame == 1500);
    CHECK(m.host.toy.state == m.guest.toy.state);
    CHECK(m.host.redone > 0 && m.guest.redone > 0);
    CHECK(m.host.told > 1000 && m.host.session.phase() == Phase::playing);
    CHECK(took < 36 && m.host.session.delay() <= 4);
    std::printf("con rollback de 4, 60-70 ms de viaje y 10 %% de perdida: %.1f s, retraso %u, %u cuadros repetidos\n", took, m.host.session.delay(), m.host.redone);
}

// La pista de musica: un texto al margen de los mandos. Llega con perdidas, vale el ultimo, no cambia la pelea y se deja de mandar cuando el otro lo tiene.
void notes() {
    Match m;
    m.wire.loss = 0.3;
    m.host.session.say("disco:B110");
    m.play(100);
    m.host.session.say("mi-mod:tema 1"), m.host.session.say("mi-mod:tema 2");
    m.play(200);
    CHECK(m.guest.session.told() == "mi-mod:tema 2" && m.host.session.told().empty());
    m.host.session.say(""), m.guest.session.say("hola");
    m.play(400);
    CHECK(m.guest.session.told().empty() && m.host.session.told() == "hola");
    CHECK(m.host.toy.state == m.guest.toy.state && m.host.frame == 400 && m.guest.frame == 400);
    m.wire.loss = 0;
    for (int i = 0; i < 1000; ++i) m.wire.now += 0.002, m.host.session.poll(m.wire.now), m.guest.session.poll(m.wire.now);
    std::size_t extra = 0;
    const std::size_t before = m.wire.sent;
    for (int i = 0; i < 1000; ++i) {
        m.wire.now += 0.002, m.host.session.poll(m.wire.now), m.guest.session.poll(m.wire.now);
        for (const Wire::Mail &mail : m.wire.mail) extra += mail.data.size() > 5 && mail.data[5] == 5;
    }
    CHECK(m.wire.sent > before && extra == 0);
    // Uno que no es de la pelea, uno cortado y uno mas largo que lo permitido no hacen nada.
    Match h;
    h.play(50);
    h.host.session.say(std::string(500, 'a')), h.play(100);
    CHECK(h.guest.session.told() == std::string(Session::kLongestNote, 'a'));
}

void refusals() {
    Match build({12, 22, 3});
    build.play(10, 5);
    CHECK(build.guest.session.end() == End::other_build && build.host.session.phase() == Phase::waiting);
    Match state({11, 23, 3});
    state.play(10, 5);
    CHECK(state.guest.session.end() == End::other_state);

    Match m;
    m.play(50);
    End2 c{m.wire, kOther};
    Session third(c, kTerms, kHost, m.wire.now);
    for (int i = 0; i < 100; ++i) m.wire.now += 0.01, third.poll(m.wire.now), m.host.session.poll(m.wire.now), m.guest.session.poll(m.wire.now);
    CHECK(third.end() == End::full && m.host.session.phase() == Phase::playing);
}

void endings() {
    Match m;
    m.play(50);
    m.guest.session.leave();
    CHECK(m.guest.session.phase() == Phase::ended);
    for (int i = 0; i < 50; ++i) m.wire.now += 0.01, m.host.session.poll(m.wire.now);
    CHECK(m.host.session.end() == End::left);

    Match cut;
    cut.play(50);
    cut.wire.loss = 1.1;
    cut.play(5000, 30);
    CHECK(cut.host.session.end() == End::lost && cut.guest.session.end() == End::lost);

    // Un corte más corto que el margen: la pelea sigue donde estaba y las dos quedan iguales.
    Match blink;
    blink.play(100);
    blink.wire.loss = 1.1;
    blink.play(1000, blink.wire.now + Session::kTimeout - 2);
    CHECK(blink.host.frame < 130 && blink.host.session.left_to_wait(blink.wire.now) < 3 && blink.host.session.left_to_wait(blink.wire.now) > 0);
    blink.wire.loss = 0;
    blink.play(1000);
    CHECK(blink.host.frame == 1000 && blink.guest.frame == 1000 && blink.host.toy.state == blink.guest.toy.state);

    // Vuelve del corte con otro puerto: el anfitrión lo reconoce por el número de la pelea y le contesta ahí.
    Match moved;
    moved.play(100);
    moved.b.self = kOther;
    moved.play(1000);
    CHECK(moved.host.session.peer() == kOther && moved.host.frame == 1000 && moved.guest.frame == 1000 && moved.host.toy.state == moved.guest.toy.state);

    // Corte de un solo sentido: el que no oye termina por tiempo y el otro se entera enseguida, sin esperar otro tanto.
    Match half;
    half.play(100);
    const double cut_at = half.wire.now;
    while (half.wire.now < cut_at + 40 && (half.host.session.phase() == Phase::playing || half.guest.session.phase() == Phase::playing)) {
        half.wire.now += 0.002;
        std::erase_if(half.wire.mail, [](const Wire::Mail &m) { return m.to == kHost; });  // al anfitrión no le llega nada
        half.host.run(half.wire.now, 5000), half.guest.run(half.wire.now, 5000);
    }
    CHECK(half.host.session.end() == End::lost && half.guest.session.end() == End::lost && half.wire.now - cut_at < Session::kTimeout + 1);
    CHECK(std::string(describe(End::lost)) == "SE CORTÓ LA CONEXIÓN" && std::string(describe(End::desync)) == "PARTIDA DESINCRONIZADA");

    Match split;
    split.play(100);
    split.host.toy.state ^= 1;
    split.play(5000, 30);
    CHECK(split.host.session.end() == End::desync && split.guest.session.end() == End::desync);

    Wire nobody;
    End2 alone{nobody, kGuest};
    Session s(alone, kTerms, kHost, 0);
    for (double t = 0; t < 130; t += 0.1) nobody.now = t, s.poll(t);
    CHECK(s.end() == End::no_room);
}

// Basura, paquetes cortados y paquetes buenos con bytes cambiados: ni se cae ni se corta la partida.
void hostile() {
    Match m;
    m.play(50);
    std::mt19937 rng(3);
    End2 c{m.wire, kOther};
    std::vector<std::uint8_t> last;
    for (int i = 0; i < 20000; ++i) {
        std::vector<std::uint8_t> data(rng() % 80);
        for (auto &b : data) b = static_cast<std::uint8_t>(rng());
        if (data.size() > 6 && i % 2) data[0] = 0x53, data[1] = 0x53, data[2] = 0x4F, data[3] = 0x4E, data[4] = 1, data[5] = static_cast<std::uint8_t>(rng() % 6);
        (i % 3 ? static_cast<Link &>(c) : static_cast<Link &>(m.b)).send(kHost, data);
        if (i % 100 == 0) m.wire.now += 0.05, m.host.session.poll(m.wire.now), m.guest.session.poll(m.wire.now);
    }
    CHECK(m.host.session.phase() == Phase::playing);
    m.play(400);
    CHECK(m.host.frame == 400 && m.guest.frame == 400 && m.host.toy.state == m.guest.toy.state);
}

double clock_now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

void loopback() {
    UdpSocket a(0), b(0);
    CHECK(a.port() && b.port() && a.port() != b.port());
    CHECK_THROWS("puerto UDP", UdpSocket again(a.port()));
    const double start = clock_now();
    Player host{Session(a, kTerms, std::nullopt, start), std::mt19937(1), {}, 0, 0, 0, {}, 0, 0, false};
    Player guest{Session(b, kTerms, Address{0x7F000001, a.port()}, start), std::mt19937(2), {}, 0, 0, 0, {}, 0, 0, false};
    while (clock_now() - start < 20 && (host.frame < 150 || guest.frame < 150)) {
        host.run(clock_now(), 150), guest.run(clock_now(), 150);
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    CHECK(host.frame == 150 && guest.frame == 150 && host.toy.state == guest.toy.state);
    guest.session.leave();
    for (int i = 0; i < 200 && host.session.phase() != Phase::ended; ++i) host.session.poll(clock_now()), std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(host.session.end() == End::left);
}

void codes() {
    const Address a{0xC0A8000A, 47201};
    const std::string code = room_code(a);
    CHECK(code.size() == kCodeLength + 2 && code[4] == '-' && code[9] == '-');
    CHECK(parse_room_code(code) == a);
    std::string lower = code, plain;
    for (char &c : lower) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    for (const char c : code) if (c != '-') plain += c, plain += ' ';
    CHECK(parse_room_code(lower) == a && parse_room_code(plain) == a);
    std::string look_alike = room_code({0x0A000001, 1});  // empieza con 0: con O tambien entra
    CHECK(look_alike[0] == '0');
    look_alike[0] = 'O';
    CHECK(parse_room_code(look_alike) == (Address{0x0A000001, 1}));
    std::mt19937 rng(5);
    int changed = 0, caught = 0;
    for (int i = 0; i < 2000; ++i) {
        const Address r{rng() | 1, static_cast<std::uint16_t>(rng() | 1)};
        const std::string c = room_code(r);
        CHECK(parse_room_code(c) == r);
        std::string bad = c;
        const std::size_t at = rng() % c.size();
        if (bad[at] == '-') continue;
        bad[at] = "0123456789ABCDEFGHJKMNPQRSTVWXYZ"[rng() % 32];
        if (bad == c) continue;
        ++changed, caught += !parse_room_code(bad) || *parse_room_code(bad) != r;
    }
    CHECK(caught * 100 >= changed * 95);  // se escapa solo un 0 cambiado por Z o al reves
    for (const char *bad : {"", "HELLO", "C1A0-00A0-QHB", "C1A0-00A0-QH", "C1A0-00A0-QHBX", "U000-0000-000", "8000-0000-000", "0000-0000-000"}) CHECK(!parse_room_code(bad));
    CHECK(parse_target("192.168.0.10", 47201) == a && parse_target(code, 9) == a && parse_target("10.0.0.1:5", 9) == (Address{0x0A000001, 5}));
    CHECK(!parse_target("", 9) && !parse_target("NOT-A-CODE", 9));
    std::printf("codigo de 192.168.0.10:47201: %s; %d de %d cambios de un caracter detectados\n", code.c_str(), caught, changed);
}

std::vector<std::uint8_t> stun_reply(std::uint16_t type, const StunId &id, std::uint16_t attribute, const Address &a, bool xored) {
    std::vector<std::uint8_t> d = {static_cast<std::uint8_t>(type >> 8), static_cast<std::uint8_t>(type), 0, 12, 0x21, 0x12, 0xA4, 0x42};
    d.insert(d.end(), id.begin(), id.end());
    const std::uint16_t port = xored ? a.port ^ 0x2112 : a.port;
    const std::uint32_t ip = xored ? a.ip ^ 0x2112A442 : a.ip;
    for (const std::uint8_t b : {static_cast<std::uint8_t>(attribute >> 8), static_cast<std::uint8_t>(attribute), std::uint8_t{0}, std::uint8_t{8}, std::uint8_t{0}, std::uint8_t{1},
                                 static_cast<std::uint8_t>(port >> 8), static_cast<std::uint8_t>(port), static_cast<std::uint8_t>(ip >> 24), static_cast<std::uint8_t>(ip >> 16),
                                 static_cast<std::uint8_t>(ip >> 8), static_cast<std::uint8_t>(ip)})
        d.push_back(b);
    return d;
}

void stun() {
    StunId id{}, other{};
    for (std::size_t i = 0; i < id.size(); ++i) id[i] = static_cast<std::uint8_t>(i + 1), other[i] = static_cast<std::uint8_t>(i + 2);
    const auto ask = stun_request(id);
    CHECK(ask.size() == 20 && is_stun(ask) && ask[0] == 0 && ask[1] == 1 && ask[2] == 0 && ask[3] == 0 && ask[8] == 1);
    const Address seen{0xC6336401, 40000};  // 198.51.100.1, de documentacion
    CHECK(stun_answer(stun_reply(0x0101, id, 0x0020, seen, true), id) == seen);
    CHECK(stun_answer(stun_reply(0x0101, id, 0x0001, seen, false), id) == seen);
    CHECK(!stun_answer(stun_reply(0x0101, other, 0x0020, seen, true), id));
    CHECK(!stun_answer(stun_reply(0x0111, id, 0x0020, seen, true), id));
    const auto good = stun_reply(0x0101, id, 0x0020, seen, true);
    for (std::size_t n = 0; n < good.size(); ++n) CHECK(!stun_answer({good.begin(), good.begin() + static_cast<std::ptrdiff_t>(n)}, id));
    std::mt19937 rng(9);
    for (int i = 0; i < 5000; ++i) {
        auto d = good;
        d[8 + 12 + rng() % 12] = static_cast<std::uint8_t>(rng());
        d[2 + rng() % 2] = static_cast<std::uint8_t>(rng() & 0x3C);
        (void)stun_answer(d, id);  // que no se caiga
    }

    // La sala le pregunta a un servidor de mentira, por el mismo puerto.
    Wire wire;
    const Address server{0x08080808, 3478};
    End2 a{wire, kHost}, s{wire, server}, liar{wire, kOther};
    Lobby host(a, 11, 22, std::nullopt, 0);
    host.ask(server, 0);
    CHECK(host.asking() && !host.public_address());
    StunId heard{};
    Address from;
    std::vector<std::uint8_t> data;
    for (int i = 0; i < 200 && !host.public_address(); ++i) {
        wire.now += 0.01;
        while (s.receive(from, data))
            if (is_stun(data) && data.size() == 20) {
                std::copy(data.begin() + 8, data.end(), heard.begin());
                liar.send(kHost, stun_reply(0x0101, heard, 0x0020, {0x01020304, 9}, true));  // de otro lado: no vale
                s.send(from, stun_reply(0x0101, heard, 0x0020, seen, true));
            }
        host.poll(wire.now);
    }
    CHECK(host.public_address() == seen && !host.asking());

    Wire mute;
    End2 lonely{mute, kHost};
    Lobby nobody(lonely, 11, 22, std::nullopt, 0);
    nobody.ask(server, 0);
    for (double t = 0; t < 10; t += 0.1) mute.now = t, nobody.poll(t);
    CHECK(!nobody.asking() && !nobody.public_address() && mute.sent == static_cast<std::size_t>(Lobby::kAsks));
}

// Anfitrion y quien se une, en la red de mentira.
struct Room {
    Wire wire;
    End2 a{wire, kHost}, b{wire, kGuest};
    Lobby host, guest;
    explicit Room(std::uint64_t build = 11, std::uint64_t state = 22, std::uint64_t characters = 0) : host(a, 11, 22, std::nullopt, 0), guest(b, build, state, kHost, 0, characters) {}
    void run(double seconds) {
        for (const double end = wire.now + seconds; wire.now < end;) wire.now += 0.01, host.poll(wire.now), guest.poll(wire.now);
    }
};

void lobby() {
    Room r;
    r.wire.trip = 0.04, r.wire.loss = 0.2;
    r.run(2);
    CHECK(r.host.stage() == Stage::joined && r.guest.stage() == Stage::joined && r.host.rival() && r.guest.rival());
    CHECK(r.host.peer() == kGuest && r.guest.peer() == kHost && r.host.hosting() && !r.guest.hosting());
    CHECK(r.host.ping() > 0.075 && r.host.ping() < 0.13 && r.guest.ping() > 0.075 && r.guest.ping() < 0.13);
    CHECK(!r.host.can_start() && !r.guest.can_start());
    r.host.set_rules({4, 10});
    r.run(1);
    CHECK(r.guest.rules() == (Rules{4, 10}));
    r.host.set_rules({2, 3, 3, 2});  // 3V3 con 2 revividas (F-0171)
    r.run(1);
    CHECK(r.guest.rules() == (Rules{2, 3, 3, 2}));
    r.host.set_rules({2, 3, 7, 9});  // valores fuera de rango: 1V1 y el maximo de revividas
    r.run(1);
    CHECK(r.host.rules() == (Rules{2, 3, 1, kMostRevives}) && r.guest.rules() == r.host.rules());
    CHECK(sane({std::nullopt, 0, 3, 0}) == (Rules{std::nullopt, 0, 3, 0}) && sane({1, 0, 0, 1}).team == 1);
    r.host.set_rules({std::nullopt, 0});
    r.run(1);
    CHECK(!r.guest.rules().delay && r.guest.rules().minutes == 0 && r.guest.rules().team == 1 && r.guest.rules().revives == 0);
    r.guest.set_rules({1, 1});  // quien se une no elige
    r.host.set_rules({20, 5});
    r.run(1);
    CHECK(r.host.rules() == (Rules{kMostDelay, 5}) && r.guest.rules() == r.host.rules());
    r.guest.set_ready(true);
    r.run(1);
    CHECK(r.host.rival_ready() && r.host.can_start());
    r.host.start(r.wire.now);
    CHECK(r.host.stage() == Stage::started);
    r.host.set_rules({0, 0});
    CHECK(r.host.rules() == (Rules{kMostDelay, 5}));  // empezada, ya no cambia

    // Cada uno arma su Session sobre el mismo puerto; el anfitrion repite el aviso mientras espera.
    const double now = r.wire.now;
    Player host{Session(r.a, kTerms, std::nullopt, now), std::mt19937(1), {}, 0, 0, 0, {}, 0, 0, false};
    std::optional<Player> guest;
    while (r.wire.now < now + 60 && (!guest || host.frame < 150 || guest->frame < 150)) {
        r.wire.now += 0.002;
        if (host.session.phase() == Phase::waiting) r.host.resend_start(r.wire.now);
        if (!guest) {
            r.guest.poll(r.wire.now);
            if (r.guest.stage() == Stage::started) {
                guest.emplace(Player{Session(r.b, kTerms, r.guest.peer(), r.wire.now), std::mt19937(2), {}, 0, 0, 0, {}, 0, 0, false});
                guest->session.set_delay(*r.guest.rules().delay);
                host.session.set_delay(*r.host.rules().delay);
            }
        }
        host.run(r.wire.now, 150);
        if (guest) guest->run(r.wire.now, 150);
    }
    CHECK(guest && r.guest.rules() == r.host.rules());
    CHECK(guest && host.frame == 150 && guest->frame == 150 && host.toy.state == guest->toy.state);
    CHECK(guest && host.session.delay() == kMostDelay && guest->session.delay() == kMostDelay);
    std::printf("sala con 80-100 ms de ida y vuelta y 20 %% de perdida: ping %.0f ms, la pelea empieza y juega 150 cuadros\n", r.host.ping() * 1000);
}

void lobby_refusals() {
    Room build(12, 22);
    build.run(2);
    CHECK(build.guest.stage() == Stage::ended && build.guest.end() == End::other_build && build.host.stage() == Stage::waiting);
    CHECK(std::string(describe_lobby(End::other_build)) == "OTHER GAME OR MODS");
    Room state(11, 23);
    state.run(2);
    CHECK(state.guest.end() == End::other_state && state.host.stage() == Stage::waiting);
    Room characters(11, 22, 33);  // otro mods/characters: se avisa antes de empezar
    characters.run(2);
    CHECK(characters.guest.end() == End::other_characters && characters.host.stage() == Stage::waiting);
    CHECK(std::string(describe_lobby(End::other_characters)) == "OTHER CHARACTERS" && std::string(describe(End::other_characters)) == "Different characters");

    Room r;
    r.run(1);
    End2 c{r.wire, kOther};
    Lobby third(c, 11, 22, kHost, r.wire.now);
    for (int i = 0; i < 100; ++i) r.wire.now += 0.01, third.poll(r.wire.now), r.host.poll(r.wire.now), r.guest.poll(r.wire.now);
    CHECK(third.end() == End::full && r.host.stage() == Stage::joined && r.host.peer() == kGuest && r.guest.stage() == Stage::joined);

    // Otra version del programa: se entera en vez de esperar.
    std::vector<std::uint8_t> future = {0x53, 0x53, 0x4C, 0x42, 9, 3, 1, 2, 3, 4};
    Wire w;
    End2 h{w, kHost}, g{w, kGuest};
    Lobby host(h, 11, 22, std::nullopt, 0);
    g.send(kHost, future);
    w.now = 1, host.poll(1);
    w.now = 2;
    Address from;
    std::vector<std::uint8_t> data;
    CHECK(g.receive(from, data) && from == kHost && data.size() == 11 && data[5] == 7 && data[10] == static_cast<std::uint8_t>(End::other_build));
}

void lobby_endings() {
    Room r;
    r.run(1);
    r.guest.leave();
    CHECK(r.guest.stage() == Stage::ended && r.guest.end() == End::none);
    r.run(0.5);
    CHECK(r.host.stage() == Stage::waiting && r.host.left() == "EL RIVAL SE FUE" && !r.host.rival_ready() && r.host.ping() == 0);
    End2 c{r.wire, kOther};
    Lobby next(c, 11, 22, kHost, r.wire.now);
    for (int i = 0; i < 100; ++i) r.wire.now += 0.01, next.poll(r.wire.now), r.host.poll(r.wire.now);
    CHECK(next.stage() == Stage::joined && r.host.peer() == kOther && r.host.left().empty());

    Room gone;
    gone.run(1);
    gone.host.leave();
    gone.run(0.5);
    CHECK(gone.guest.stage() == Stage::ended && gone.guest.end() == End::left);

    Room cut;
    cut.run(1);
    cut.wire.loss = 1.1;
    cut.run(Lobby::kTimeout + 1);
    CHECK(cut.host.stage() == Stage::waiting && cut.host.left() == "SE CORTÓ LA CONEXIÓN" && cut.guest.end() == End::lost);

    Wire nobody;
    End2 alone{nobody, kGuest};
    Lobby l(alone, 11, 22, kHost, 0);
    for (double t = 0; t < Lobby::kJoinTimeout + 1; t += 0.1) nobody.now = t, l.poll(t);
    CHECK(l.end() == End::no_room && describe_lobby(End::no_room) == std::string("NO ROOM FOUND"));

    // El anfitrion abre su NAT hacia el codigo del otro; mientras tiene a alguien, no.
    Wire w;
    End2 h{w, kHost}, far{w, kOther};
    Lobby host(h, 11, 22, std::nullopt, 0);
    host.punch(kOther);
    for (double t = 0; t < 2.05; t += 0.05) w.now = t, host.poll(t);
    Address from;
    std::vector<std::uint8_t> data;
    int punches = 0;
    while (far.receive(from, data)) punches += from == kHost;
    CHECK(punches >= 4 && punches <= 5);
}

void quick_match() {
    Wire w;
    End2 h{w, kHost}, s{w, kGuest};
    Lobby host(h, 11, 22, std::nullopt, 0);
    Seeker seeker(s, 11, kHost.port, 0);
    for (double t = 0; t < 2; t += 0.05) w.now = t, host.poll(t), seeker.poll(t);
    CHECK(!seeker.found());  // la sala no contesta si no se le pide
    host.answer_lan(true);
    for (double t = 2; t < 4 && !seeker.found(); t += 0.05) w.now = t, host.poll(t), seeker.poll(t);
    CHECK(seeker.found() == kHost);

    End2 o{w, kOther};
    Seeker other_game(o, 99, kHost.port, w.now);
    for (int i = 0; i < 60; ++i) w.now += 0.05, host.poll(w.now), other_game.poll(w.now);
    CHECK(!other_game.found());

    Lobby guest(s, 11, 22, *seeker.found(), w.now);
    for (int i = 0; i < 60; ++i) w.now += 0.05, host.poll(w.now), guest.poll(w.now);
    CHECK(host.stage() == Stage::joined);
    Wire w2;
    End2 h2{w2, kHost}, o2{w2, kOther}, g2{w2, kGuest};
    Lobby full(h2, 11, 22, std::nullopt, 0);
    full.answer_lan(true);
    Lobby in(g2, 11, 22, kHost, 0);
    for (int i = 0; i < 40; ++i) w2.now += 0.05, full.poll(w2.now), in.poll(w2.now);
    Seeker late(o2, 11, kHost.port, w2.now);
    for (int i = 0; i < 60; ++i) w2.now += 0.05, full.poll(w2.now), in.poll(w2.now), late.poll(w2.now);
    CHECK(full.stage() == Stage::joined && !late.found());  // ocupada: ya no se ofrece
}

// El anfitrion tiene dos placas en la misma red (cable y Wi-Fi): recibe por una y contesta por la otra. Se entra igual, se empieza igual y el rechazo
// tambien llega; pero una respuesta con otro numero, o una de cualquiera cuando ya se entro, no cuentan.
struct TwoCards final : Link {
    TwoCards(Wire &w, Address in, Address out) : door(w, in), way(w, out) {}
    End2 door, way;
    void send(const Address &to, std::span<const std::uint8_t> data) override { way.send(to, data); }
    bool receive(Address &from, std::vector<std::uint8_t> &data) override { return door.receive(from, data); }
};

void two_cards() {
    const Address kWay{0x0A000009, 47201};
    Wire w;
    TwoCards h{w, kHost, kWay};
    End2 g{w, kGuest};
    Lobby host(h, 11, 22, std::nullopt, 0), guest(g, 11, 22, kHost, 0);
    for (int i = 0; i < 40; ++i) w.now += 0.05, host.poll(w.now), guest.poll(w.now);
    CHECK(host.stage() == Stage::joined && guest.stage() == Stage::joined && guest.peer() == kWay);

    Wire w2;
    TwoCards h2{w2, kHost, kWay};
    End2 g2{w2, kGuest};
    Lobby other(h2, 11, 23, std::nullopt, 0), refused(g2, 11, 22, kHost, 0);
    for (int i = 0; i < 40; ++i) w2.now += 0.05, other.poll(w2.now), refused.poll(w2.now);
    CHECK(refused.stage() == Stage::ended && refused.end() == End::other_state);

    Wire w3;  // otra sala, en otra direccion, contesta a un pedido que no es este
    End2 nobody{w3, kOther}, g3{w3, kGuest}, x{w3, {0x0A00000A, 50003}};
    Lobby stranger(nobody, 11, 22, std::nullopt, 0), asks(x, 11, 22, kOther, 0), waits(g3, 11, 22, kHost, 0);
    for (int i = 0; i < 20; ++i) {
        w3.now += 0.05, stranger.poll(w3.now), asks.poll(w3.now), waits.poll(w3.now);
        for (Wire::Mail &m : w3.mail)
            if (m.from == kOther) m.to = kGuest;  // le llega lo que era para el otro
    }
    CHECK(waits.stage() == Stage::waiting && waits.peer() == kHost);
}

// Revancha: tres peleas seguidas por los mismos dos extremos, sin otro codigo. Cada lado vuelve a la sala cuando le toca (primero uno, despues el
// otro), con mensajes de la pelea y de la sala anteriores todavia en camino, y el anfitrion cambia las reglas antes de empezar.
void rematches() {
    for (const double late : {-1.5, 0.0, 1.5}) {  // segundos que el anfitrion tarda mas que el otro
        Wire w;
        w.trip = 0.04, w.loss = 0.2;
        End2 a{w, kHost}, b{w, kGuest};
        std::uint64_t last = 0;
        for (std::uint8_t round = 0; round < 3; ++round) {
            const Rules rules{round, 5, static_cast<std::uint8_t>(round == 1 ? 3 : 1), round};
            const double host_at = w.now + (round ? std::max(late, 0.0) : 0), guest_at = w.now + (round ? std::max(-late, 0.0) : 0), limit = w.now + 90;
            std::optional<Lobby> host, guest;
            std::optional<Player> one, two;
            const std::uint32_t frames = 150 + 40u * round;
            while (w.now < limit && !(one && two && one->frame >= frames && two->frame >= frames)) {
                w.now += 0.002;
                if (!host && w.now >= host_at) {
                    host.emplace(a, 11, 22, std::nullopt, w.now);
                    host->set_rules(rules);
                    if (round) host->punch(kGuest);
                }
                if (!guest && w.now >= guest_at) guest.emplace(b, 11, 22, kHost, w.now), guest->set_ready(true);
                if (host && !one) {
                    host->poll(w.now);
                    if (host->can_start()) host->start(w.now), one.emplace(Player{Session(a, kTerms, std::nullopt, w.now), std::mt19937(round + 1u), {}, 0, 0, 0, {}, 0, 0, false}), one->session.set_delay(round);
                } else if (one && one->session.phase() == Phase::waiting) host->resend_start(w.now);
                if (guest && !two) {
                    guest->poll(w.now);
                    if (guest->stage() == Stage::started) two.emplace(Player{Session(b, kTerms, guest->peer(), w.now), std::mt19937(round + 9u), {}, 0, 0, 0, {}, 0, 0, false}), two->session.set_delay(*guest->rules().delay);
                }
                if (one) one->run(w.now, frames);
                if (two) two->run(w.now, frames);
            }
            CHECK(one && two && one->frame == frames && two->frame == frames && one->toy.state == two->toy.state);
            CHECK(guest && guest->rules() == rules);
            CHECK(one && one->session.phase() == Phase::playing && one->toy.state != last);
            if (one) last = one->toy.state;
        }
    }
}

// Una sala abierta un rato largo: vuelve a preguntar su direccion para que el router no la olvide, y si cambio, el codigo nuevo es el bueno.
void kept_open() {
    const Address server{0x08080808, 3478};
    Wire w;
    End2 h{w, kHost}, s{w, server};
    Lobby host(h, 11, 22, std::nullopt, 0);
    host.ask(server, 0);
    int asked = 0;
    double last = 0, longest = 0;
    Address from, seen{0xC6336401, 40000};
    std::vector<std::uint8_t> data;
    while (w.now < 200) {
        w.now += 0.05;
        while (s.receive(from, data)) {
            StunId id{};
            std::copy(data.begin() + 8, data.end(), id.begin());
            longest = std::max(longest, w.now - last), last = w.now, ++asked;
            if (w.now > 100) seen.port = 40007;
            s.send(from, stun_reply(0x0101, id, 0x0020, seen, true));
        }
        host.poll(w.now);
        if (w.now > 1 && w.now < 99) CHECK(host.public_address() == (Address{0xC6336401, 40000}));
    }
    CHECK(asked >= 12 && asked <= 15 && longest < 16);
    CHECK(host.public_address() == seen && seen.port == 40007);
}

// Los dos detras del mismo router y un codigo con la direccion publica, por la que no se puede volver a entrar: la sala contesta en la red local.
// Otra sala de la misma red, con otro codigo, no se mete.
void same_house() {
    const Address server{0x08080808, 3478}, kStreet{0xC6336401, 40000}, kOtherStreet{0xC6336401, 40001}, kNeighbour{0x0A000005, 47201};
    for (const bool open : {true, false}) {
        Wire w;
        End2 h{w, kHost}, n{w, kNeighbour}, g{w, kGuest}, s{w, server};
        std::optional<Lobby> host;
        if (open) host.emplace(h, 11, 22, std::nullopt, 0), host->ask(server, 0);
        Lobby other(n, 11, 22, std::nullopt, 0), guest(g, 11, 22, kStreet, 0);
        other.ask(server, 0);
        guest.look_near(47201);
        Address from;
        std::vector<std::uint8_t> data;
        while (w.now < 5) {
            w.now += 0.01;
            while (s.receive(from, data)) {
                StunId id{};
                std::copy(data.begin() + 8, data.end(), id.begin());
                s.send(from, stun_reply(0x0101, id, 0x0020, from == kHost ? kStreet : kOtherStreet, true));
            }
            if (host) host->poll(w.now);
            other.poll(w.now), guest.poll(w.now);
        }
        CHECK(other.public_address() == kOtherStreet && other.stage() == Stage::waiting);
        CHECK(open ? guest.stage() == Stage::joined && guest.peer() == kHost && host->peer() == kGuest : guest.stage() == Stage::waiting);
    }
}

// Dos Quick Match que abren sala a la vez en la red local: una sola se va a la otra. Y si se pierde el unico k_room, el k_go igual
// hace empezar al que se unio (antes quedaba esperando y el anfitrion en STARTING para siempre).
void quick_match_races() {
    const Address kHost2{0x0A000004, 47201};
    for (int round = 0; round < 20; ++round) {
        Wire w;
        End2 a{w, kHost}, b{w, kHost2};
        Lobby one(a, 11, 22, std::nullopt, 0), two(b, 11, 22, std::nullopt, 0);
        for (Lobby *l : {&one, &two}) l->answer_lan(true), l->seek_rooms(47201, std::nullopt);
        for (double t = 0; t < 3; t += 0.05) w.now = t, one.poll(t), two.poll(t);
        CHECK(!!one.better_room() != !!two.better_room());
        CHECK(one.better_room() ? *one.better_room() == kHost2 : two.better_room() == kHost);
    }
    Wire w;
    End2 h{w, kHost}, g{w, kGuest};
    Lobby host(h, 11, 22, std::nullopt, 0);
    host.answer_lan(true);
    Lobby guest(g, 11, 22, kHost, 0);
    guest.set_ready(true);
    double t = 0;
    for (; t < 2 && !host.can_start(); t += 0.05) w.now = t, guest.poll(t), host.poll(t);
    CHECK(host.can_start());
    std::erase_if(w.mail, [](const Wire::Mail &m) { return m.to == kGuest; });  // el k_room no llega
    host.start(t);
    CHECK(guest.stage() == Stage::waiting);
    for (int i = 0; i < 40 && guest.stage() != Stage::started; ++i) t += 0.05, w.now = t, guest.poll(t), host.resend_start(t);
    CHECK(guest.stage() == Stage::started);
}

// Basura y paquetes de sala con bytes cambiados, de un tercero y con la direccion del otro: la sala sigue.
void lobby_hostile() {
    Room r;
    r.run(1);
    std::mt19937 rng(4);
    End2 c{r.wire, kOther};
    for (int i = 0; i < 20000; ++i) {
        std::vector<std::uint8_t> data(rng() % 60);
        for (auto &b : data) b = static_cast<std::uint8_t>(rng());
        if (data.size() > 6 && i % 2) data[0] = 0x53, data[1] = 0x53, data[2] = 0x4C, data[3] = 0x42, data[4] = 1, data[5] = static_cast<std::uint8_t>(rng() % 8);
        (i % 3 ? static_cast<Link &>(c) : static_cast<Link &>(r.b)).send(i % 5 ? kHost : kGuest, data);
        if (i % 100 == 0) r.run(0.05);
    }
    r.run(1);
    CHECK(r.host.stage() == Stage::joined && r.guest.stage() == Stage::joined && r.host.peer() == kGuest);
    CHECK(r.host.rules() == Rules{} && r.guest.rules() == Rules{});
}

void lobby_loopback() {
    UdpSocket a(0), b(0), finder(0);
    const double start = clock_now();
    Lobby host(a, 11, 22, std::nullopt, start);
    host.answer_lan(true);
    Seeker seeker(finder, 11, a.port(), start);
    seeker.also({0x7F000001, a.port()});  // la difusion puede no volver al mismo equipo
    while (clock_now() - start < 5 && !seeker.found()) host.poll(clock_now()), seeker.poll(clock_now()), std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(seeker.found() && seeker.found()->port == a.port());

    const std::string code = room_code({0x7F000001, a.port()});
    Lobby guest(b, 11, 22, parse_target(code, 47201), start);
    guest.set_ready(true);
    while (clock_now() - start < 10 && !host.can_start()) host.poll(clock_now()), guest.poll(clock_now()), std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(host.can_start() && guest.stage() == Stage::joined);
    host.set_rules({2, 0});
    for (int i = 0; i < 400 && guest.rules() != host.rules(); ++i) host.poll(clock_now()), guest.poll(clock_now()), std::this_thread::sleep_for(std::chrono::milliseconds(1));
    host.start(clock_now());
    Player p1{Session(a, kTerms, std::nullopt, clock_now()), std::mt19937(1), {}, 0, 0, 0, {}, 0, 0, false};
    std::optional<Player> p2;
    while (clock_now() - start < 30 && (!p2 || p1.frame < 150 || p2->frame < 150)) {
        if (p1.session.phase() == Phase::waiting) host.resend_start(clock_now());
        if (!p2) {
            guest.poll(clock_now());
            if (guest.stage() == Stage::started) p2.emplace(Player{Session(b, kTerms, guest.peer(), clock_now()), std::mt19937(2), {}, 0, 0, 0, {}, 0, 0, false});
        }
        p1.run(clock_now(), 150);
        if (p2) p2->run(clock_now(), 150);
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    CHECK(p2 && guest.rules() == (Rules{2, 0}));
    CHECK(p2 && p1.frame == 150 && p2->frame == 150 && p1.toy.state == p2->toy.state);
    std::printf("sala en 127.0.0.1 por codigo %s: ping %.1f ms, 150 cuadros jugados\n", code.c_str(), host.ping() * 1000);
}

}

int main() {
    addresses();
    lockstep();
    rollback();
    notes();
    refusals();
    endings();
    hostile();
    loopback();
    codes();
    stun();
    lobby();
    lobby_refusals();
    lobby_endings();
    quick_match();
    quick_match_races();
    two_cards();
    rematches();
    same_house();
    kept_open();
    lobby_hostile();
    lobby_loopback();
    return finish();
}
