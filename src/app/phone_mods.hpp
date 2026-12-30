// Los mods desde el menu del telefono, que esta en Java y habla en renglones: la lista y los cambios de cada interruptor. Los cambios valen al volver a abrir el juego.
#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace app {

// asked: "" para la lista, "si <carpeta>" y "no <carpeta>" para encender y apagar, "sube <carpeta>" para darle prioridad sobre el de arriba.
// Devuelve la lista que queda, un mod por renglon separado con tabuladores: carpeta, si o no, nombre, detalle, motivo por el que no carga.
// `names` es la clave mods del ini (las carpetas sin mod.json); la cambia si hace falta.
std::string phone_mods(const std::filesystem::path &mods, const std::filesystem::path &config, std::vector<std::string> &names, const std::string &asked);

}
