#pragma once
// Lee una traza del GS y dice quién pidió cada cosa (ss_gs_replay --inspect). Sólo mira datos: no dibuja ni conoce al juego.
#include "ps2/gs_trace.hpp"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace perf {

namespace tf = ps2::gs::trace_file;

// Lo que se sabe de un mensaje después de leer sus paquetes GIF.
struct Row {
    std::uint32_t event = 0;    // Trace::events
    std::string kind;           // malla, dibujo, subida, registros, cuadro, presenta...
    std::uint64_t frame = 0, tex0 = 0;  // FRAME y TEX0 del contexto que usó el dibujo; 0 si no dibuja
    bool textured = false;
    std::uint32_t vertices = 0, image_bytes = 0, palettes = 0;  // palettes: escrituras de TEX0/TEX2 que piden cargar la paleta
    std::uint64_t bitbltbuf = 0, trxreg = 0;                    // de la última subida
};

// Una escritura en un registro del GS, para --event.
struct Write {
    std::uint8_t address = 0;
    std::uint64_t value = 0;
};

// Recorre los mensajes en orden: los registros del GS duran de uno a otro.
class Reader {
public:
    explicit Reader(const tf::Trace &trace) : trace_(trace) { regs_[0x1A] = 1; }
    Row next(std::uint32_t event, std::vector<Write> *writes = nullptr);  // hay que llamarla con todos los eventos, desde el 0
    std::uint64_t reg(std::uint8_t address) const { return regs_[address & 0x7F]; }

private:
    struct Path {
        std::uint32_t loops = 0, regs = 0, format = 0, at = 0;  // format: 0 PACKED, 1 REGLIST, 2 IMAGE; at: dato dentro del tag
        std::uint64_t names = 0;
        bool active = false;
    };
    void packet(Path &p, const std::uint8_t *data, std::uint32_t qwc, Row &row, std::vector<Write> *writes);
    void write(std::uint8_t address, std::uint64_t value, bool draws, Row &row, std::vector<Write> *writes);
    const tf::Trace &trace_;
    Path paths_[4];
    std::uint64_t regs_[128] = {};
};

const char *register_name(std::uint8_t address);  // "TEX0_1"; "?" si no existe
std::string register_fields(std::uint8_t address, std::uint64_t value);
const char *format_name(std::uint32_t psm);

using StepName = std::function<const char *(std::uint32_t)>;

// Los tres modos, como texto listo para imprimir. `seen` es una vuelta entera de la traza por el dibujador (replay::look).
std::string summary(const tf::Trace &trace, const std::vector<tf::Seen> &seen, const StepName &step_name, std::uint32_t draw_step, std::size_t top = 8);
std::string frame_list(const tf::Trace &trace, std::uint32_t frame, std::string &why);  // el número de la consola, o el de la imagen dentro de la traza
std::string event_detail(const tf::Trace &trace, std::uint32_t frame, std::uint32_t seq, std::string &why);

}  // namespace perf
