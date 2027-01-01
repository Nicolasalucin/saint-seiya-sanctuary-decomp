// Si conviene ahorrar más, por cómo anduvo la pelea (ahorro en saintseiya.ini). El juego no cambia nada solo: deja lo que vio en saves/ahorro.txt y la próxima vez el menú del
// teléfono o el launcher lo proponen. Sin reloj ni ventana: lo prueba tests/native/platform_test.cpp.
#pragma once

#include "app/settings.hpp"

#include <cmath>
#include <optional>
#include <string>

namespace app {

class SavingAdvice {
public:
    // MOD-HOOK: cuándo se dice que no alcanza: menos de kFew imágenes por segundo o menos de kSlow de la velocidad del juego, en kEnough segundos de pelea.
    static constexpr double kEnough = 20, kFew = 21, kSlow = 0.95;

    // Un tramo peleando: cuánto duró, las imágenes por segundo que se vieron y qué parte de su velocidad llevó el juego (1: toda).
    void look(double seconds, double shown, double speed) { seconds_ += seconds, shown_ += shown * seconds, speed_ += speed * seconds; }

    // Lo que va en el archivo; vacío: todavía no se sabe o anduvo bien. `level`: lo que ya se ahorra, de 0 a 2 (ps2::native_saving()).
    std::string text(int level) const {
        if (seconds_ < kEnough) return {};
        const double shown = shown_ / seconds_, speed = speed_ / seconds_;
        if (level >= 2 || (shown >= kFew && speed >= kSlow)) return {};
        return std::string("sugerido = ") + saving_name(level == 1 ? Saving::most : Saving::medium) + "\nimagenes = " + std::to_string(std::lround(shown)) + "\n";
    }
    bool known() const { return seconds_ >= kEnough; }

private:
    double seconds_ = 0, shown_ = 0, speed_ = 0;
};

}  // namespace app
