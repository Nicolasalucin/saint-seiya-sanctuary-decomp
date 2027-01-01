// La música que eligió el jugador: qué suena en cada momento y qué dice la barra de la selección de escenario. No conoce el juego, la ventana ni la red: le llega si esa pantalla
// está abierta, qué archivo de música toca el juego y cuán fuerte, y contesta con lo que hay que oír. Nada de esto vuelve al juego: una partida en línea no depende de la pista.
#pragma once

#include "music/tracks.hpp"

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <random>
#include <string>
#include <thread>
#include <vector>

namespace music {

constexpr unsigned kPiece = 256;  // muestras de cada lado por llamada
constexpr int kRate = 48000;

struct Sound {  // una pista lista para sonar: dos lados intercalados, a 48000 Hz
    std::vector<std::int16_t> samples;
    std::uint32_t loop_start = 0, loop_end = 0;  // en muestras de cada lado
    float level = 1;
    std::uint32_t frames() const { return static_cast<std::uint32_t>(samples.size() / 2); }
};
// Los puntos de repetición y el nivel: los de la pista mandan sobre los del archivo (en muestras; end 0: no trae). Con volume 0, se la lleva al nivel de la música del disco.
void settle(Sound &sound, const Track &track, std::uint32_t start = 0, std::uint32_t end = 0);

// Dónde está el juego. Un paso cada kPiece muestras (187 por segundo).
class Scene {
public:
    // elsewhere: menús, historia, título. choosing: la selección de escenario. leaving: se cerró esa pantalla y carga la pelea (la pista sigue). fight: la pelea.
    // silent: la pelea sin su música (la cortó el juego, o suena la de una escena): la pista espera donde quedó.
    enum class Where { elsewhere, choosing, leaving, fight, silent };
    // screen: la selección de escenario está en pantalla. file y loud: la música que toca el juego, 0 si ninguna, y cuán fuerte (0 a 255).
    Where step(bool screen, std::uint32_t file, int loud);
    Where where() const { return where_; }
    float loud() const { return loud_; }  // de 0 a 1: cuán fuerte va la pista elegida

private:
    Where where_ = Where::elsewhere;
    std::uint32_t held_ = 0, still_ = 0;  // tramos: en este lugar; sin que suba la música de la pelea
    float loud_ = 0, top_ = 0;
    bool sure_ = false;    // leaving: el juego bajó la música de la selección, así que se eligió escenario
    bool caught_ = false;  // la música de la pelea ya llegó a su volumen: desde ahí la pista lo sigue
};

enum class Role { alone, host, guest };  // ONLINE: elige el anfitrión

struct Bar {
    bool shown = false, fixed = false;  // fixed: no la cambia este jugador
    std::string title, place, note;
    friend bool operator==(const Bar &, const Bar &) = default;
};

class Jukebox {
public:
    // Lee una pista entera; corre en un hilo propio. Vacío, con el motivo en `why`, si no se puede.
    using Decode = std::function<std::shared_ptr<const Sound>(const Track &track, std::string &why)>;
    // chosen: "escenario", "azar" o el id de una pista; una que ya no está vale como "escenario". Las pistas sin `listed` van al final y la barra no pasa por ellas.
    Jukebox(std::vector<Track> tracks, Decode decode, const std::string &chosen, std::uint32_t seed);
    ~Jukebox();
    Jukebox(const Jukebox &) = delete;
    Jukebox &operator=(const Jukebox &) = delete;

    // Desde el hilo que emula:
    void screen(bool open) { screen_.store(open, std::memory_order_relaxed); }  // una vez por cuadro: si la selección de escenario está en pantalla
    // El juego mezcla un tramo de su sonido con el archivo de música `file` (0: ninguno). `keep`: cuánto se oye de esa música al empezar y al terminar el tramo (1: toda).
    void mixed(std::uint32_t file, int loud, float (&keep)[2]);
    // Las kPiece muestras que siguen de la pista elegida; false: nada. Se llama siempre, también mientras el juego no mezcla nada.
    bool play(std::int16_t (&out)[kPiece][2]);

    // Desde cualquier hilo:
    void move(int steps);        // en la selección de escenario: derecha o izquierda; da la vuelta
    std::string chosen() const;  // para el ini
    Bar bar() const;
    const std::vector<Track> &tracks() const { return tracks_; }
    std::size_t shown() const { return shown_; }  // las que recorre la barra

    void role(Role role);          // al entrar y al salir de una pelea ONLINE
    std::string sent() const;      // lo que el anfitrión le cuenta al otro: el id de lo que suena, o "" si es la del escenario
    void heard(const std::string &id);  // lo que contó el anfitrión

private:
    static constexpr int kStage = -2, kDraw = -1;  // los dos primeros lugares de la barra; de 0 en más, las pistas
    struct Voice {
        std::shared_ptr<const Sound> sound;
        std::uint32_t at = 0;
        float gain = 0, target = 0;
    };
    int find(const std::string &id) const;
    int now() const;     // la pista que tiene que sonar, o kStage
    void draw();
    void want();         // le pide al hilo la que falta
    void work();
    void add(Voice &voice, float (&mix)[kPiece][2]);

    const std::vector<Track> tracks_;
    const std::size_t shown_;  // cuántas de ellas recorre la barra: las primeras
    const Decode decode_;
    mutable std::mutex lock_;
    std::condition_variable wake_;
    std::thread thread_;
    bool stop_ = false;
    int choice_ = kStage, drawn_ = kStage;
    Role role_ = Role::alone;
    std::string told_;      // guest: lo último que contó el anfitrión
    int told_place_ = kStage;
    int wanted_ = kStage, ready_ = kStage, broken_ = kStage;  // broken_: la última que no se pudo leer
    std::shared_ptr<const Sound> sound_;  // la de ready_
    std::string note_;
    std::atomic<bool> screen_{false};
    Scene scene_;
    Scene::Where before_ = Scene::Where::elsewhere;
    std::uint32_t file_ = 0, quiet_ = 0;  // lo último que mezcló el juego y hace cuántos tramos
    int file_loud_ = 0;
    Voice front_, back_;    // la que suena y la que se va
    int playing_ = kStage;  // la de front_
    float loud_ = 0, keep_ = 1, keep_target_ = 1;
    std::uint64_t pieces_ = 0, note_until_ = 0;
    std::mt19937 random_;
};

}  // namespace music
