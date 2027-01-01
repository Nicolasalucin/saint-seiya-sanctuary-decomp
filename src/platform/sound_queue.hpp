// Que se hace con cada tramo de sonido que llega, segun cuanto falta por sonar. Sin SDL ni reloj: lo prueba tests/native/platform_test.cpp.
#pragma once

#include <cstdint>

namespace platform {

// Cuando el juego se traba mas de lo que hay en cola (una carga en un telefono), lo que llega despues cae en una cola vacia: dura lo que dura y se corta otra vez, tramo tras
// tramo, hasta que el juego alcanza su reloj. Un tiron de 150 ms sonaba como quince chasquidos. Ahora se junta kRefillMs antes de volver a sonar: un solo silencio.
class SoundQueue {
public:
    // MOD-HOOK: cuanto se junta antes de volver a sonar, y cuanto sonido puede esperar antes de tirar lo que llega (el juego viene adelantado).
    static constexpr double kRefillMs = 60, kMostMs = 250;
    explicit SoundQueue(double refill_ms = kRefillMs) : refill_ms_(refill_ms) {}
    enum class Do { Drop, Hold, Play };  // tirarlo; guardarlo con lo que ya se guarda; mandarlo, despues de lo guardado

    Do take(double waiting_ms, double new_ms) {
        if (held_ms_ <= 0) {
            if (waiting_ms >= kMostMs) return Do::Drop;
            if (!started_ || waiting_ms > 0) return started_ = true, Do::Play;
            ++dry_;
        }
        held_ms_ += new_ms;
        if (held_ms_ < refill_ms_) return Do::Hold;
        held_ms_ = 0;
        return Do::Play;
    }
    double held_ms() const { return held_ms_; }
    std::uint64_t dry() const { return dry_; }  // veces que se vacio: silencios que se oyeron

private:
    bool started_ = false;
    double refill_ms_, held_ms_ = 0;
    std::uint64_t dry_ = 0;
};

}  // namespace platform
