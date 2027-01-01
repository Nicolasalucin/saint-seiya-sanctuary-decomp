// El modo online de «Batalla de los 1000 Dias»: une el submenu del juego (src/overrides/online_menu.hpp), la sesion por UDP (src/net) y la
// maquina (ps2/netplay.hpp). Todo corre en el hilo del juego, menos lo marcado.
//
// El submenu: QUICK MATCH (busca una sala en la red local y si no hay, abre una), LOBBY (abre una sala con codigo), JOIN (se une con un
// codigo o una direccion) y BACK. En la sala (net/lobby.hpp) se ven los dos jugadores con su ping, el codigo para copiar y las reglas;
// el anfitrion empieza cuando el otro esta listo.
//
// Los dos lados juegan desde el mismo estado: la seleccion de personaje de "1P vs 2P". Cada PC arma el suyo una vez, con otro proceso de
// este programa que llega hasta ahi sin ventana, con una memory card vacia y la hora fija (Prepare), y lo guarda. Por la red solo van mandos y
// sumas de control. Al terminar vuelven el estado y la memory card del jugador.
#pragma once

#include "net/lobby.hpp"
#include "net/session.hpp"
#include "online/art.hpp"
#include "online/process.hpp"
#include "overrides/online_menu.hpp"

#include "ps2/netplay.hpp"
#include "ps2/system.hpp"

#include <atomic>
#include <deque>
#include <filesystem>
#include <map>
#include <memory>
#include <mutex>
#include <string>

namespace online {

// MOD-HOOK: puerto UDP de las salas; Quick Match solo encuentra salas en este mismo puerto.
inline constexpr std::uint16_t kDefaultPort = 47201;

// Corre en el proceso aparte: llega a la seleccion de personaje y deja el estado en `folder`.
class Prepare final : public ps2::netplay::Host {
public:
    explicit Prepare(std::filesystem::path folder);  // ya con ps2::g_options puesto; agrega la entrada programada, la hora y la memory card
    bool pads(const ps2::netplay::Pad &local, ps2::netplay::Pad (&pads)[2]) override;
    void at_rest() override;
    bool done() const { return done_; }

private:
    std::filesystem::path folder_;
    bool done_ = false;
};

struct Options {
    std::filesystem::path saves, assets;
    std::uint64_t build = 0;       // de build_id()
    std::uint64_t characters = 0;  // de mods::read_characters(): los dos tienen que tener los mismos
    std::vector<std::string> mods;  // las carpetas de mods/ activas, para el proceso aparte
    std::uint16_t port = kDefaultPort;
    std::optional<std::uint32_t> delay;  // cuadros de la pelea; vacio: segun el ping. La regla con que abre la sala
    std::uint8_t team = 1, revives = 0;  // y las de Team Battle: 1 o 3 luchadores por jugador, 0 a 3 resurrecciones
    std::string address;                 // lo ultimo que se escribio en JOIN: un codigo o una direccion
    bool shares = false;                 // copiar el codigo abre ademas la lista de aplicaciones para mandarlo (telefono)
    // MOD-HOOK: servidores STUN, "nombre:puerto"; se prueban en este orden.
    std::vector<std::string> stun = {"stun.l.google.com:19302", "stun.cloudflare.com:3478"};  // para saber la direccion publica; vacio: solo red local
    // Para pruebas:
    std::vector<ps2::Press> presses;  // por cuadro de la pelea; si hay, el mando no cuenta
    std::uint32_t check = 0;          // cada cuantos cuadros se compara y anota toda la memoria; 0: solo la suma rapida
    std::uint32_t frames = 0;         // dejar la pelea en este cuadro; 0: no
};

// Del programa del disco, los mods y la version de este protocolo: con otro cualquiera de los tres la pelea no seria la misma.
std::uint64_t build_id(const std::vector<std::uint8_t> &program, const std::filesystem::path &assets, std::uint64_t mods);

class Play final : public ps2online::Panel, public ps2::netplay::Host {
public:
    Play(Options options, Art art);
    ~Play() override;

    ps2online::View view() override;
    const std::vector<std::uint8_t> &plaque() override { return plaque_; }
    void open() override;
    void key(ps2online::Key key) override;
    bool playing() override { return stage_ == Stage::playing || stage_ == Stage::entering; }
    void returned() override;

    bool pads(const ps2::netplay::Pad &local, ps2::netplay::Pad (&pads)[2]) override;
    void at_rest() override;

    // La musica elegida, por fuera de la pelea: el anfitrion dice cual suena y el otro la escucha, si la tiene. pressed(): los botones de este jugador en la pelea.
    bool hosting() const { return session_ && session_->hosting(); }
    void say(const std::string &text) { if (session_) session_->say(text); }
    std::string told() const { return session_ ? session_->told() : std::string(); }
    std::uint16_t pressed() const { return pressed_; }

    // Desde el hilo de la ventana:
    void type(const std::string &text);  // lo escrito (o pegado); '\b' borra
    bool typing() const { return typing_now_; }  // se esta escribiendo un codigo: las letras no son botones
    bool shares() const { return options_.shares; }
    std::string take_copy();             // lo que hay que poner en el portapapeles; vacio: nada
    bool take_wish();                    // se abrio JOIN: si el portapapeles tiene el codigo de una sala, offer() lo deja escrito
    void offer(std::string_view text);   // puede ser un mensaje entero con el codigo adentro
    bool in_match() const { return in_match_; }  // el aspecto es el de la sala: no se toca
    std::string address() const;         // lo ultimo que se escribio en JOIN
    bool on_network() const { const Stage s = stage_; return s != Stage::idle && s != Stage::preparing; }  // hay sala o pelea: el telefono pide Wi-Fi sin demora
    int waiting() const { return waiting_; }  // la pelea esta detenida esperando los mandos del otro: segundos que quedan; 0: no

private:
    enum class Stage { idle, preparing, seeking, lobby, connecting, entering, playing, leaving };
    enum class Intent { quick, host, join };
    enum class Editing { none, join, rival };  // que se escribe: a quien unirse, o el codigo del otro para abrirle paso
    struct Lookup;                             // los servidores STUN, resueltos en otro hilo

    std::filesystem::path folder() const;
    void start(Intent intent);
    bool load();
    void begin();
    void open_room(bool lan);
    void join_room(const net::Address &host, bool quick);
    void poll_lobby(double now);
    void ask_stun(double now);
    void look_up();
    bool lookup_done() const;
    std::size_t stun_found() const;
    void play_lobby(double now);
    void stop(const std::string &why);
    void finish(const std::string &why, bool again = false);  // de la pelea al menu; `again`: los dos la terminan en este cuadro y despues vuelven a la sala
    void rejoin();                        // REVANCHA: los mismos dos, en la misma sala y con las mismas reglas a la vista
    void enter();
    void leave();
    void edit(ps2online::Key key);
    void room_key(ps2online::Key key);
    void menu_view(ps2online::View &v);
    void room_view(ps2online::View &v);
    std::string status() const;
    std::string own_code() const;
    const std::vector<std::uint8_t> *words(const std::string &text, Tone tone, int bright = -1);
    const std::vector<std::uint8_t> *labels(const std::vector<Label> &labels);
    bool busy() const { return stage_ != Stage::idle; }

    Options options_;
    Art art_;
    std::vector<std::uint8_t> plaque_;
    std::map<std::string, std::vector<std::uint8_t>> made_;

    bool open_ = false;
    Editing editing_ = Editing::none;
    int marked_ = 0, column_ = 0;  // en la sala, el ultimo renglon tiene dos botones
    std::size_t place_ = 0;        // el caracter que se edita
    std::string typing_, message_;
    std::string filled_;  // lo que JOIN trajo escrito
    std::atomic<bool> typing_now_{false};

    std::atomic<bool> in_match_{false};
    std::atomic<int> waiting_{0};
    std::atomic<Stage> stage_{Stage::idle};
    Intent intent_ = Intent::host;
    std::optional<net::Address> target_;  // a quien unirse
    bool quick_ = false;                  // la sala es de QUICK MATCH: sin STUN, y se empieza sola
    Process child_;
    std::unique_ptr<net::UdpSocket> socket_;
    std::unique_ptr<net::Seeker> seeker_;
    std::unique_ptr<net::Lobby> lobby_;
    std::unique_ptr<net::Session> session_;
    bool again_ = false;                  // la pelea termino bien: hay revancha
    double rejoined_ = 0;                 // cuando se volvio a la sala; 0: esta sala no viene de una pelea
    std::shared_ptr<Lookup> lookup_;
    std::size_t stun_next_ = 0;
    double seek_until_ = 0, copied_until_ = 0, farewell_ = 0, connecting_since_ = 0;  // hasta cuando seguir contestando despues de una pelea terminada
    net::Rules rules_;                                          // las que elige el anfitrion; las de la pelea, al empezar
    net::Rules match_rules_;                                    // las de la pelea en curso (del anfitrion)
    std::vector<std::uint8_t> start_, card_, own_;              // el estado comun, su memory card, y el estado del jugador
    std::uint64_t start_digest_ = 0, own_epoch_ = 0;
    float own_aspect_ = 0;
    bool own_fill_ = false;
    bool own_room_ = false;
    bool own_sixty_ = false;
    std::uint32_t frame_ = 0, last_frame_ = 0;  // last_frame_: el limite de tiempo, en cuadros; 0 sin limite
    std::uint16_t pressed_ = 0;
    double longest_ = 0, waited_ = 0;
    std::string why_;

    mutable std::mutex lock_;  // lo que sigue lo comparte el hilo de la ventana
    std::deque<char> typed_;
    std::string address_, copy_, offered_;
    bool wish_ = false;
};

}  // namespace online
