// La sala antes de la pelea: quien crea y quien se une se ven, miden la latencia, el anfitrion elige las reglas y empieza cuando el otro
// esta listo. Recien ahi cada uno arma su Session (session.hpp) sobre el mismo puerto. Como Session, no conoce el reloj ni la red: las
// pruebas le ponen una de mentira (tests/native/net_test.cpp).
//
// Sin servidor: la sala se encuentra por su codigo (code.hpp), que es la direccion; STUN dice cual es la publica; y si el NAT del
// anfitrion no deja entrar a un desconocido, el anfitrion escribe el codigo del otro y le manda paquetes para abrirle paso (punch).
// En la red local, Seeker busca salas abiertas por difusion (Quick Match).
#pragma once

#include "net/session.hpp"
#include "net/stun.hpp"

#include <optional>

namespace net {

struct Rules {
    std::optional<std::uint8_t> delay;  // cuadros de la pelea (1/60 de segundo), 0 a kMostDelay; vacio: cada lado segun su ping
    std::uint8_t minutes = 0;           // la sesion termina a los tantos minutos (desde la seleccion de personaje); 0: sin limite
    std::uint8_t team = 1;              // luchadores por jugador: 1 (1V1) o 3 (3V3, relevos; F-0171)
    std::uint8_t revives = 0;           // resurrecciones por jugador (una bolsa por lado), 0 (OFF) a kMostRevives
    friend bool operator==(const Rules &, const Rules &) = default;
};
// MOD-HOOK: topes de las reglas; subirlos amplia lo que el anfitrion puede elegir (cambiar tambien Lobby::kVersion en lobby.cpp).
inline constexpr std::uint8_t kMostDelay = 8, kMostRevives = 3;
// Lleva team a 1 o 3 y revives a 0..kMostRevives.
Rules sane(Rules r);

enum class Stage { waiting, joined, started, ended };

class Lobby {
public:
    // En segundos (kAsks es una cantidad de intentos STUN). MOD-HOOK: paciencia y frecuencia de envios de la sala.
    static constexpr double kEvery = 0.25, kTimeout = 6.0, kJoinTimeout = 60.0, kPunchEvery = 0.5, kAskEvery = 1.0, kKeepOpen = 15.0;
    static constexpr int kAsks = 5;

    // `host` vacio: crea la sala. Con direccion: se une a esa. `characters`: el resumen de mods/characters (0 sin ninguno). Va aparte de `build`
    // para que quien no tiene los mismos lea OTHER CHARACTERS en vez de no encontrar la sala.
    Lobby(Link &link, std::uint64_t build, std::uint64_t state, std::optional<Address> host, double now, std::uint64_t characters = 0);

    void poll(double now);  // recibe y contesta; llamarlo seguido
    void leave();           // avisa y termina

    bool hosting() const { return hosting_; }
    Stage stage() const { return stage_; }
    End end() const { return end_; }
    bool rival() const { return stage_ == Stage::joined || stage_ == Stage::started; }
    const Address &peer() const { return peer_; }  // el otro: para quien se une, el anfitrion
    double ping() const { return rtt_; }            // segundos, ida y vuelta; 0 si no se sabe
    const Rules &rules() const { return rules_; }
    bool rival_ready() const { return rival_ready_; }
    bool ready() const { return ready_; }
    std::string left() const { return left_; }     // anfitrion: por que se fue el ultimo que estuvo; vacio si nadie

    void set_ready(bool on) { ready_ = on; }        // quien se une
    void set_rules(const Rules &rules);             // anfitrion; el otro las ve en el proximo paquete
    bool can_start() const { return hosting_ && stage_ == Stage::joined && rival_ready_; }
    void start(double now);                         // anfitrion: pasa a started y avisa; quien se une pasa al recibirlo
    void resend_start(double now);                  // anfitrion, mientras su Session espera: solo envia, no lee

    void answer_lan(bool on) { lan_ = on; }         // anfitrion: contestar a las busquedas de Seeker
    // Anfitrion de Quick Match: mientras espera, busca tambien otras salas abiertas en `port` (y en `extra`). Si dos abrieron a la vez,
    // la de numero mas bajo tiene que irse a la otra: better_room() dice a cual.
    void seek_rooms(std::uint16_t port, std::optional<Address> extra) { seek_port_ = port, seek_extra_ = extra; }
    std::optional<Address> better_room() const { return better_; }
    void ask(const Address &stun, double now);      // preguntar la direccion publica de este puerto
    std::optional<Address> public_address() const { return public_; }
    bool asking() const { return stun_ && !public_ && asks_ < kAsks; }
    // Quien se une: preguntar tambien por esa misma sala en la red local. Con los dos detras del mismo router, el codigo lleva la direccion publica
    // y muchos routers no dejan volver a entrar por ahi.
    void look_near(std::uint16_t port) { near_port_ = port; }
    void punch(std::optional<Address> to) { punch_ = to, punched_ = -1; }  // anfitrion

private:
    void receive(const Address &from, const std::vector<std::uint8_t> &data, double now);
    void send_join(double now);
    void send_room(double now);
    void send_bye(const Address &to, std::uint32_t nonce, End why);
    void heard(std::uint32_t time, std::uint32_t echo, double now);
    void drop(const std::string &why);

    Link &link_;
    std::uint64_t build_, state_, characters_;
    bool hosting_;
    Stage stage_;
    End end_ = End::none;
    Address peer_{};
    std::uint32_t nonce_ = 0;  // de quien se une; el anfitrion guarda el del suyo
    double started_, heard_, sent_ = -1;
    std::uint32_t their_time_ = 0;
    double their_time_at_ = 0, rtt_ = 0;
    Rules rules_;
    bool ready_ = false, rival_ready_ = false, lan_ = false;
    std::string left_;
    std::optional<Address> punch_, stun_, public_, seek_extra_, better_;
    std::uint32_t room_id_ = 0;  // anfitrion: para desempatar dos salas de Quick Match
    Address wanted_{};           // quien se une: la direccion que dice el codigo
    std::uint16_t seek_port_ = 0, near_port_ = 0;
    double sought_ = -1;
    double punched_ = -1, asked_ = -1;
    int asks_ = 0;
    StunId stun_id_{};
};

// Quick Match en la red local: pregunta por difusion al puerto de las salas y se queda con la primera abierta del mismo juego.
class Seeker {
public:
    static constexpr double kEvery = 0.5;
    Seeker(Link &link, std::uint64_t build, std::uint16_t port, double now);
    void poll(double now);
    std::optional<Address> found() const { return found_; }
    void also(const Address &to) { extra_ = to; }  // otra direccion a la que preguntar (las pruebas, 127.0.0.1)

private:
    Link &link_;
    std::uint64_t build_;
    std::uint16_t port_;
    std::uint32_t nonce_;
    double sent_ = -1;
    std::optional<Address> found_, extra_;
};

const char *describe_lobby(End why);  // corto y en mayusculas, para las placas

}  // namespace net
