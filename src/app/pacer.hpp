// El ritmo del juego contra el reloj de verdad, sin reloj ni ventana: hasta cuando esperar en cada refresco y que hacer si el equipo no llega. Lo usa Pace (main.cpp) y lo
// prueba tests/native/platform_test.cpp con equipos inventados (F-0290).
#pragma once

#include <algorithm>

namespace app {

class Pacer {
public:
    struct Step {
        double until = 0;  // el juego sigue a esta hora; si ya paso, sigue enseguida
        int follow = 0;    // refrescos por imagen, como mucho, que el juego puede saltear ahora; 0: hace todas sus imagenes
        double late = 0;   // cuantos refrescos va atrasado
    };
    // `most`: lo que se deja saltear a un equipo que no llega (0 o 1: nada). Un tiron suelto o una carga no alcanzan: tiene que venir atrasado seguido.
    int following(int most) const { return most > 1 && behind_ >= kSlow ? most : 0; }

    // Un refresco termino a la hora `now`; dura `period`. En segundos.
    Step step(double now, double period, int most) {
        const int follow = following(most);
        const double allowed = follow ? 2.0 * follow : 2.0;  // lo que se deja recuperar corriendo
        const bool tardy = next_ > 0 && now > next_ + 2 * period;
        behind_ = std::clamp(tardy ? follow ? kMost : behind_ + 5 : behind_ - 1, 0, kMost);
        lost_ = std::max(0, lost_ - 1);
        if (next_ > 0 && now < next_ + allowed * period) {
            next_ += period;
            return {next_, follow, (now - next_) / period};
        }
        // Mas atras que eso no se recupera. Una carga: se cuenta desde aca. Un equipo que no llega nunca: queda en lo mas atrasado que se permite, asi sigue haciendo
        // menos imagenes (contado desde cero volveria a hacerlas todas y a atrasarse).
        const double kept = follow ? allowed - 1 : 0;
        // Y un equipo que no llega por poco (42 a 49 pasos en lugar de 50) esta casi siempre a tiempo de lo que se le perdona: se lo conoce porque hay que perdonarle cada tanto.
        if (next_ > 0 && !follow && (lost_ += kLostOnce) >= kLostOften) behind_ = kMost, lost_ = 0;
        next_ = now - kept * period;
        return {next_, follow, kept};
    }

private:
    // MOD-HOOK: cuanto atraso seguido hace falta para empezar a saltear (unos 6 refrescos muy tarde en poco tiempo, o tiempo perdonado varias veces con menos de dos segundos
    // entre una y otra) y cuanto tarda en dejar de hacerlo (5 segundos a tiempo).
    static constexpr int kSlow = 25, kMost = 250, kLostOnce = 100, kLostOften = 250;
    double next_ = 0;
    int behind_ = 0;  // sube con cada refresco que llega muy tarde y baja con los demas
    int lost_ = 0;    // sube cada vez que hay que contar desde cero y baja con cada refresco
};

}  // namespace app
