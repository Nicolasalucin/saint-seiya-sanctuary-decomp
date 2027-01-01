// Lo que en Android no da SDL: la carpeta de la app, los controles tactiles, el ciclo de vida, el avance y el proceso auxiliar de ONLINE.
// Del otro lado: android/java/com/nicolasalucin/saintseiya. Solo se compila en Android.
#pragma once

#include "platform.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace platform::android {

const std::filesystem::path &files();    // getExternalFilesDir: assets, saves, mods; la unica carpeta que se toca
const std::filesystem::path &package();  // el .apk instalado
// Los programas de la placa que el juego va a pedir, para armarlos al abrir: los del .apk (assets/programas.txt) y los que este telefono pidio de mas.
// Devuelve el archivo que los junta, dentro de `folder`; el motor le suma los nuevos. Solo con ventana: los del .apk los lee SDL.
std::filesystem::path card_programs(const std::filesystem::path &folder, bool enhanced);
bool drawable(void *window);              // la superficie sigue ahi: una llamada que entra se la lleva
void touch(Pad &pad);                    // suma los controles de la pantalla
int turn();               // cuartos de vuelta de la pantalla respecto de como la hizo el fabricante (Display.getRotation)
// El menu esta del lado de Java y habla en renglones de saintseiya.ini ("clave = valor"): lo que pidio desde la ultima vez, y lo que rige ahora.
std::string take_options();
void ask_options(const std::string &line);  // como si lo pidiera el menu
void tell_options(const std::string &text);
bool menu_open();  // el menu del telefono esta abierto: el juego espera, salvo en una partida ONLINE
void on_mods(std::function<std::string(const std::string &asked)> call);  // la pantalla de mods (src/app/phone_mods.hpp), en el hilo del menu
void share(const std::string &code);   // la lista de aplicaciones para mandarle el codigo de la sala a alguien
void notice(const std::string &text);  // un cartel arriba a la izquierda; vacio lo saca
// La barra de la musica en la seleccion de escenario, con dos botones; sin titulo se va. detail: el lugar en la lista o un aviso. fixed: sin botones (elige el otro).
struct Place { std::uint32_t width = 0, height = 0, x = 0, y = 0, screen_width = 0, screen_height = 0; };  // de una imagen en una pantalla de ese tamaño
void track_bar(const std::vector<std::uint32_t> &rgba, const Place &place, bool fixed);  // vacía: no se muestra
void on_track(std::function<void(int steps)> call);  // los botones de la barra, en el hilo del menu
void progress(const std::string &text, double done);  // de 0 a 1; negativo lo saca
void fast_network(bool on);              // Wi-Fi sin ahorro de energia mientras hay sala o pelea ONLINE; repetirlo no cuesta
void leave();                            // cierra la actividad: despues de esto el proceso termina

bool helper_start(const std::vector<std::string> &arguments);
bool helper_running();
void helper_stop();

void log_to(const std::filesystem::path &file);  // los mensajes, al archivo y a logcat
void log_flush();
void tell_threads(std::uint64_t steps);  // con PS2_TELEMETRY: cuanto procesador gasto cada hilo por paso del juego desde la vez anterior
#ifdef PS2_PGO_GEN
void write_profile();  // solo en la compilacion que mide (tools/android/perfil.sh): lo contado hasta ahora, a files()/perfil.profraw
#endif

// `away` se llama en el hilo de la ventana: true cuando la app pasa a segundo plano (la superficie se va a perder), false al volver.
void on_background(std::function<void(bool away)> call);

}
