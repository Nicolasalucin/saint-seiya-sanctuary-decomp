// Cuantas imagenes por segundo se buscan (fps_objetivo) y, con `auto`, cuando conviene una cada dos pasos del juego en lugar de las intermedias. La simulacion no se entera: sigue a
// 50 o 60 pasos por segundo y mide sola cuantos pasaron desde su imagen anterior (ps2/pace.hpp, Follow). Sin reloj ni ventana: lo prueba tests/native/platform_test.cpp.
#pragma once

#include <algorithm>
#include <cstdint>

namespace app {

class FpsGoal {
public:
    // Lo que se vio en el ultimo tramo (un segundo, mas o menos).
    struct Seen {
        double seconds = 1;   // cuanto duro
        double shown = 0;     // imagenes por segundo en la pantalla
        double cost_ms = 0;   // lo que cuesta una imagen del juego a la placa (0: no se sabe)
        bool making = true;   // el juego esta haciendo imagenes: ni una carga ni una pantalla quieta
        bool late = false;    // el juego viene atrasado contra el reloj
        bool scene = false;   // empezo o termino una pelea
    };
    // MOD-HOOK: cuando se baja a 25 (menos de kLow imagenes por segundo durante kLowFor segundos) y cuando se vuelve a subir: con la placa libre (una imagen del juego y las
    // intermedias entran en kRoom del tiempo) durante kClearFor segundos, o al cambiar de escena.
    static constexpr double kLow = 41, kLowFor = 4, kRoom = 0.65, kClearFor = 6, kFirstWait = 15, kLongestWait = 600, kSceneWait = 3;

    bool light() const { return light_; }

    // `full`: las que se buscan cuando alcanza (50 o 60). Devuelve si cambio.
    bool look(const Seen &s, double full) {
        since_ += s.seconds;
        if (light_) {
            const bool room = !s.late && s.cost_ms > 0 && s.cost_ms * full <= 1000 * kRoom;
            clear_ = room && s.making ? clear_ + s.seconds : room ? clear_ : 0;
            if (s.scene && since_ >= kSceneWait) return wait_ = kFirstWait, change(false);
            return clear_ >= kClearFor && since_ >= wait_ && change(false);
        }
        if (s.scene) slow_ = 0;
        if (s.making) slow_ = s.shown < kLow ? slow_ + s.seconds : std::max(0.0, slow_ - 2 * s.seconds);
        if (slow_ < kLowFor) return false;
        // Se probo hace poco y no alcanzo: la proxima vez se espera el doble, para no ir y venir.
        wait_ = tried_ && since_ < 2 * kFirstWait ? std::min(2 * wait_, kLongestWait) : kFirstWait;
        return change(true);
    }

private:
    bool change(bool light) {
        if (!light) tried_ = true;
        light_ = light, slow_ = clear_ = since_ = 0;
        return true;
    }
    bool light_ = false, tried_ = false;
    double slow_ = 0, clear_ = 0, since_ = 0, wait_ = kFirstWait;
};

// Una imagen cada dos pasos es solo de la pelea. Las pantallas de carga avanzan de a una imagen: frenadas, la que arma la pelea desde Dueling tardaba 10 s en lugar de 5 (F-0308).
// `phase`: la primera palabra del combate (combate::fase): 0 mientras se carga; de 1 en adelante, pelea, cinematicas y pose final.
inline bool fighting(bool has_fight, std::uint32_t phase) { return has_fight && (phase & 0xFFFFu) != 0; }
// Refrescos por imagen, como minimo (0: las que haga el juego). En una partida ONLINE nunca: los dos lados tienen que ver los mismos.
inline int least_refreshes(bool light, bool fight, bool match) { return light && fight && !match ? 2 : 0; }
// Imagenes por segundo en la pantalla, como mucho (0: las que diga limite_fps): con `even` (25 en la pelea), una cada dos pasos; con 50, y con 25 fuera de la pelea, una por paso.
inline double most_pictures(bool even, bool up_to_steps, bool goal_50, bool sixty) { return even ? (sixty ? 30.0 : 25.0) : goal_50 ? 50.0 : up_to_steps ? (sixty ? 60.0 : 50.0) : 0.0; }

// El atraso que se le cuenta al juego: con una imagen terminada esperando a la placa, la siguiente se tiraria despues de costarle al procesador lo que una buena. Contado como un
// refresco de atraso, el juego espera (Follow) hasta que la placa tome la que esta lista. Solo importa en un equipo que ya viene salteando.
inline double lateness(double late, bool pile_up) { return pile_up ? std::max(late, 1.0) : late; }

}  // namespace app
