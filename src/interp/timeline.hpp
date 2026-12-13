// De las fotos del hilo del juego a lo que se dibuja en cualquier instante. Un hilo escribe y otro lee.
#pragma once

#include "snapshot.hpp"

#include <mutex>

namespace interp {

struct Frame {
    bool valid = false;
    bool moving = false;  // salió de mezclar dos estados distintos
    float alpha = 1;      // 0: estado anterior; 1: el actual
    Snapshot state;
};

struct Stats {
    std::uint64_t pushed = 0;   // fotos recibidas
    std::uint64_t updates = 0;  // las que traían un estado nuevo
    std::uint64_t cuts = 0;     // estados que no se mezclan con el anterior
    double step = 0;            // duración del último paso, en segundos
};

// ¿Es otra toma? Cambió el combate, la cámara, su modo o un luchador, o saltó más de lo que se mueve en un paso.
bool is_cut(const Snapshot &a, const Snapshot &b);
Snapshot blend(const Snapshot &a, const Snapshot &b, float t);

class Timeline {
public:
    static constexpr double kLongestStep = 0.1;  // segundos; más que eso es una pausa o una carga, no un paso

    // `now`: segundos del reloj con el que después se llama a at().
    void push(const Snapshot &s, double now);
    // El estado para dibujar en `now`. Va un paso atrás: cuando llega un estado nuevo empieza a moverse hacia él.
    Frame at(double now) const;
    Stats stats() const;

private:
    mutable std::mutex lock_;
    Snapshot previous_, current_;
    double since_ = 0;        // cuándo llegó current_
    double step_ = 0;         // cuánto tarda el paso de previous_ a current_
    bool joined_ = false;     // previous_ y current_ se pueden mezclar
    Stats stats_;
};

}
