// Una pelea 1 contra 1 entre dos copias del juego que parten del mismo estado: lo único que viaja son los mandos, un cuadro de video por vez.
// No conoce el juego, el reloj ni la red: todo le llega de afuera, y así se prueba con pérdidas y retrasos (tests/native/net_test.cpp).
#pragma once

#include "net/socket.hpp"

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <random>
#include <string>

namespace net {

struct Input {  // lo que hace falta de un mando, ya redondeado: los dos lados ven los mismos bytes
    std::uint16_t buttons = 0;
    std::array<std::uint8_t, 4> axes{128, 128, 128, 128};
    std::uint8_t l2 = 0, r2 = 0;
    std::uint32_t covered = 0;  // que destellos estan tapados segun la placa de este lado (un bit cada uno); los dos usan los del anfitrion
    friend bool operator==(const Input &, const Input &) = default;
};

// Lo que los dos tienen que tener igual. `rules` lo elige quien crea la sala (aspecto, idioma...).
struct Terms {
    std::uint64_t build = 0;  // del programa y del disco
    std::uint64_t state = 0;  // del estado de partida
    std::uint32_t rules = 0;
};

enum class Phase { waiting, joining, playing, ended };
enum class End { none, left, lost, no_room, other_build, other_state, full, desync, other_characters };

class Session {
public:
    static constexpr std::uint32_t kHistory = 256;       // cuadros que se recuerdan
    // MOD-HOOK: tope del retraso de entrada; mas alto tolera peor conexion a costa de respuesta.
    static constexpr std::uint32_t kLargestDelay = 12;   // en cuadros de la pelea
    // MOD-HOOK: segundos sin noticias antes de dar la pelea por perdida (kTimeout) o la sala por inexistente (kJoinTimeout).
    static constexpr double kTimeout = 12.0, kJoinTimeout = 120.0;  // el otro puede estar armando la sala por primera vez

    // `peer` vacío: crea la sala y espera. Con dirección: se une. El puerto 0 del juego es siempre de quien crea la sala.
    Session(Link &link, const Terms &terms, std::optional<Address> peer, double now);

    void poll(double now);   // recibe y contesta; llamarlo seguido, también mientras se espera
    void leave();            // avisa y termina
    Phase phase() const { return phase_; }
    End end() const { return end_; }
    bool hosting() const { return hosting_; }
    int local_port() const { return hosting_ ? 0 : 1; }
    const Terms &terms() const { return terms_; }        // las de la sala, una vez jugando
    const Address &peer() const { return peer_; }
    double ping() const { return rtt_; }                 // segundos, ida y vuelta; 0 si no se sabe
    double left_to_wait(double now) const;               // segundos que quedan, sin noticias del otro, antes de End::lost

    // Un cuadro: primero press() con lo que marca el mando ahora, después ready() hasta que dé true (poll() mientras tanto) y los inputs.
    void press(std::uint32_t frame, const Input &local);
    // Se puede simular `frame` adivinando a lo sumo `guesses` cuadros del otro lado.
    bool ready(std::uint32_t frame, std::uint32_t guesses = 0) const;
    std::array<Input, 2> inputs(std::uint32_t frame);    // por puerto del juego. Lo adivinado es lo último que se supo
    std::optional<std::uint32_t> mistake();              // el primer cuadro simulado con algo mal adivinado; se olvida al devolverlo
    std::uint32_t confirmed() const { return remote_end_; }  // los cuadros menores que este son definitivos
    std::uint32_t delay() const { return delay_; }
    void set_delay(std::optional<std::uint32_t> frames) { fixed_delay_ = frames; }  // vacío: según el ping
    void set_guesses(std::uint32_t frames) { guesses_ = frames; }                   // con rollback hace falta menos retraso
    void waited(double seconds);                         // cuánto se esperó en este cuadro

    // Un texto corto para el otro, al margen de la pelea (la pista de musica que suena): nadie lo espera y no cambia ningun cuadro. Se repite hasta que llega; vale el ultimo.
    static constexpr std::size_t kLongestNote = 200;  // bytes
    void say(const std::string &text);
    const std::string &told() const { return told_; }

    void digest(std::uint32_t frame, std::uint64_t hash);  // de un cuadro definitivo; si el otro tuvo otro valor, termina con End::desync
    std::uint32_t desync_frame() const { return desync_frame_; }

private:
    void finish(End why);
    void receive(const Address &from, const std::vector<std::uint8_t> &data, double now);
    void send_greeting(double now);
    void send_inputs(double now);
    void send_note(double now);
    void send_end(const Address &to, std::uint32_t id, End why);
    void compare(std::uint32_t frame);
    Input &local(std::uint32_t frame) { return local_[frame % kHistory]; }

    Link &link_;
    Terms terms_;
    Address peer_{};
    bool hosting_;
    Phase phase_;
    End end_ = End::none;
    std::uint32_t id_ = 0, nonce_ = 0;
    double started_, heard_, sent_ = -1;
    std::uint32_t their_time_ = 0;
    double their_time_at_ = 0;
    double rtt_ = 0;

    std::array<Input, kHistory> local_{}, remote_{}, used_{};
    std::uint32_t local_end_ = 0;      // cuadros propios ya decididos
    std::uint32_t remote_end_ = 0;     // cuadros del otro recibidos, sin huecos
    std::uint32_t acked_ = 0;          // cuadros propios que el otro ya tiene
    std::uint32_t simulated_ = 0;      // cuadros pedidos con inputs()
    std::optional<std::uint32_t> mistake_;
    std::uint32_t delay_ = 2, guesses_ = 0;
    std::optional<std::uint32_t> fixed_delay_;
    std::uint32_t smooth_ = 0, late_ = 0, calm_ = 0;

    std::string said_, told_;
    std::uint32_t said_number_ = 0, said_known_ = 0, told_number_ = 0;  // cuantos textos dije, cual tiene el otro y cual es el ultimo suyo
    double said_at_ = -1;
    bool note_due_ = false;  // falta avisarle que llego

    std::map<std::uint32_t, std::uint64_t> own_hashes_, their_hashes_;
    std::uint32_t desync_frame_ = 0;
};

const char *describe(End why);  // corto, para la pantalla del juego; como terminó una pelea va en español

}
