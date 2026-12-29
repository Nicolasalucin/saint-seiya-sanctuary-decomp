// Lo que se dicen el menu de duelos del juego (online_menu.inc, en el hilo del juego) y quien maneja el modo online (src/online).
// Sin panel el juego es el original, ni una lectura de mas.
#pragma once

#include <atomic>
#include <cstdint>
#include <vector>

namespace ps2online {

enum class Key { up, down, left, right, confirm, cancel };

// Lo que se ve: con el submenu cerrado, los cuatro modos de siempre y ONLINE; abierto, sus renglones en las mismas placas.
struct View {
    // MOD-HOOK: cantidad de renglones del menu; online_menu.inc dimensiona con esto las placas y sus imagenes.
    static constexpr int kRows = 5;
    bool open = false;
    int marked = 0;
    unsigned steady = 1u << 3;  // los renglones que no se apagan aunque no esten marcados: informan y tienen que leerse
    const std::vector<std::uint8_t> *rows[kRows] = {};  // imagenes TIM listas, del panel; nullptr: sin placa
};

// Todo se llama en el hilo del juego.
class Panel {
public:
    virtual ~Panel() = default;
    virtual View view() = 0;                                    // una vez por imagen
    virtual const std::vector<std::uint8_t> &plaque() = 0;      // la de ONLINE
    virtual void open() = 0;
    virtual void key(Key key) = 0;                              // con el submenu abierto
    virtual bool playing() = 0;                                 // hay una pelea online: el menu es el original
    virtual void returned() = 0;                                // y el juego volvio al menu de duelos: la pelea termino
};

inline std::atomic<Panel *> g_panel{nullptr};

// Todo con el codigo traducido, sin reemplazos: las funciones limpias guardan sus variables en corrutinas de la PC, fuera de la memoria del juego,
// y un estado tomado en medio de una no se puede retomar en otra maquina. Los enganches de pantalla ancha y del menu siguen.
inline std::atomic<bool> g_plain{false};

// Las reglas de Team Battle de la pelea online en curso (las pone src/online al entrar y las quita al salir; team_battle.inc las lee):
// luchadores por jugador (1 o 3) y resurrecciones por jugador (0 a 3). Fuera de una pelea online, 1 y 0: el juego original.
inline std::atomic<std::uint8_t> g_team{1}, g_revives{0};
// Los 3 personajes de cada lado en orden (la seleccion los anota; 255 = sin elegir, el relevo sale del plantel).
inline std::atomic<std::uint16_t> g_picks[2][3] = {{255, 255, 255}, {255, 255, 255}};

// Avisa los personajes de los dos equipos apenas se conocen (3V3), para traer sus archivos antes del relevo. Lo pone el programa; nulo, nada.
inline void (*g_expect_fighter)(unsigned id) = nullptr;

}  // namespace ps2online
