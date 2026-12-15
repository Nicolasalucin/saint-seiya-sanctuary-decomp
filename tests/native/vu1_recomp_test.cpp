// Golden masters de los microprogramas de VU1: corre cada captura mp_<clave>_{first,kick}.bin (SS_VU1_CAPTURE_DIR) en el VU1 de este build
// (los programas compilados del juego, o el intérprete con PS2_VU_INTERPRET) y compara lo que envía por XGKICK, la memoria de datos
// y los registros que deja. También falla si no corrió el backend pedido (un programa sin compilar cae en silencio al intérprete).
// Tags GIF y enteros: exactos. Flotantes: tolerancia relativa 1e-5; en memoria y registros no se sabe el tipo de cada palabra, así
// que solo se tolera en las magnitudes de 2^-27 a 2^31 (fuera quedan enteros chicos, direcciones y la mayoría de las palabras de tag).
//   vu1_recomp_test <carpeta>     sale con 77 (omitida) si no hay capturas: llevan datos del juego y no están en el repo
#include "ps2/cpu.hpp"
#include "ps2/os.hpp"
#include "ps2/system.hpp"
#include "ps2/vu_harness.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

void register_generated_vu();

namespace harness = ps2::vu::harness;

namespace {

std::uint32_t word_at(const std::uint8_t *p) {
    std::uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}

// Los dos son flotantes de magnitud verosímil y se parecen; si no, igualdad.
bool close_floats(std::uint32_t a, std::uint32_t b) {
    if (a == b) return true;
    const auto plausible = [](std::uint32_t v) { return (v >> 23 & 0xFFu) >= 0x64u && (v >> 23 & 0xFFu) <= 0x9Eu; };
    if (!plausible(a) || !plausible(b)) return false;
    float x, y;
    std::memcpy(&x, &a, 4);
    std::memcpy(&y, &b, 4);
    return std::fabs(x - y) <= 1e-5f * std::max(std::fabs(x), std::fabs(y));
}

bool same_memory(const std::vector<std::uint8_t> &a, const std::vector<std::uint8_t> &b, std::size_t &where) {
    for (where = 0; where + 4 <= a.size(); where += 4)
        if (!close_floats(word_at(a.data() + where), word_at(b.data() + where))) return false;
    return a.size() == b.size();
}

// Los registros que un arranque deja para el siguiente: el primero que difiere, o vacío.
std::string different_register(const ps2::Vu0Regs &a, const ps2::Vu0Regs &b) {
    const auto same_vector = [](const ps2::Reg128 &x, const ps2::Reg128 &y) {
        std::uint8_t p[16], q[16];
        std::memcpy(p, &x, 16);
        std::memcpy(q, &y, 16);
        for (int w = 0; w < 4; ++w)
            if (!close_floats(word_at(p + w * 4), word_at(q + w * 4))) return false;
        return true;
    };
    for (int n = 0; n < 32; ++n)
        if (!same_vector(a.vf[n], b.vf[n])) return "VF" + std::to_string(n);
    if (!same_vector(a.acc, b.acc)) return "ACC";
    for (int n = 0; n < 16; ++n)
        if (a.vi[n] != b.vi[n]) return "VI" + std::to_string(n);
    if (!close_floats(a.q, b.q)) return "Q";
    if (!close_floats(a.p, b.p)) return "P";
    if (!close_floats(a.i, b.i)) return "I";
    if (a.r != b.r) return "R";
    if (a.mac != b.mac) return "MAC";
    if (a.status != b.status) return "status";
    if (a.clip != b.clip) return "clip";
    if (a.cmsar0 != b.cmsar0) return "CMSAR0";
    if (a.tpc != b.tpc) return "TPC";
    return {};
}

// Un paquete XGKICK: se recorren sus tags como el GIF y solo se tolera en las palabras que un descriptor declara flotantes (ST y la Q
// de REGLIST). El resto, tags incluidos, igual bit a bit.
bool same_packet(const std::vector<std::uint8_t> &a, const std::vector<std::uint8_t> &b, std::size_t &where) {
    where = 0;
    if (a.size() != b.size()) return false;
    std::vector<bool> is_float(a.size() / 4, false);
    for (std::size_t at = 0; at + 16 <= a.size();) {
        std::uint64_t tag, regs;
        std::memcpy(&tag, a.data() + at, 8);
        std::memcpy(&regs, a.data() + at + 8, 8);
        at += 16;
        const std::uint32_t nloop = static_cast<std::uint32_t>(tag) & 0x7FFFu;
        const std::uint32_t flg = static_cast<std::uint32_t>(tag >> 58) & 3u;
        std::uint32_t nreg = static_cast<std::uint32_t>(tag >> 60) & 0xFu;
        if (!nreg) nreg = 16;
        if (flg == 0) {  // PACKED: un quadword por registro
            for (std::uint32_t i = 0; i < nloop * nreg && at + 16 <= a.size(); ++i, at += 16)
                if ((regs >> (4 * (i % nreg)) & 0xF) == 0x2)  // ST: S, T, Q
                    for (int w = 0; w < 3; ++w) is_float[at / 4 + w] = true;
        } else if (flg == 1) {  // REGLIST: 64 bits por registro
            const std::size_t end = at + (static_cast<std::size_t>(nloop) * nreg + 1) / 2 * 16;
            for (std::uint32_t i = 0; i < nloop * nreg && at + 8 <= a.size(); ++i, at += 8) {
                const std::uint64_t reg = regs >> (4 * (i % nreg)) & 0xF;
                if (reg == 0x2) is_float[at / 4] = is_float[at / 4 + 1] = true;
                if (reg == 0x1) is_float[at / 4 + 1] = true;  // RGBAQ: la Q
            }
            at = end;
        } else {
            at += static_cast<std::size_t>(nloop) * 16;
        }
    }
    for (std::size_t w = 0; w < is_float.size(); ++w) {
        where = w * 4;
        const std::uint32_t x = word_at(a.data() + where), y = word_at(b.data() + where);
        if (is_float[w] ? !close_floats(x, y) : x != y) return false;
    }
    return true;
}

}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::fprintf(stderr, "uso: vu1_recomp_test <carpeta de capturas>\n");
        return 2;
    }
    std::vector<std::filesystem::path> files;
    std::error_code error;
    for (const auto &e : std::filesystem::directory_iterator(ps2::os::path(argv[1]), error))
        if (const std::string name = ps2::os::utf8(e.path().filename()); name.starts_with("mp_") && name.ends_with(".bin")) files.push_back(e.path());
    if (files.empty()) {
        std::printf("sin capturas en %s: prueba omitida\n", argv[1]);
        return 77;
    }
    std::sort(files.begin(), files.end());
    register_generated_vu();
    const bool interpreter = std::getenv("PS2_VU_INTERPRET") != nullptr;
    unsigned failed = 0, silent = 0;
    for (const auto &file : files) {
        const std::string name = ps2::os::utf8(file.filename());
        harness::Snapshot want;
        if (!harness::load(ps2::os::utf8(file), want)) {
            std::printf("FALLA %s: archivo ilegible\n", name.c_str());
            ++failed;
            continue;
        }
        const std::uint64_t before = ps2::vu1_interpreted_calls();
        const harness::Snapshot got = harness::replay(want);
        const bool interpreted = ps2::vu1_interpreted_calls() != before;
        std::size_t where = 0;
        std::string why;
        if (got.kicks.size() != want.kicks.size()) why = "XGKICK: " + std::to_string(got.kicks.size()) + " en vez de " + std::to_string(want.kicks.size());
        for (std::size_t k = 0; why.empty() && k < want.kicks.size(); ++k)
            if (!same_packet(want.kicks[k], got.kicks[k], where)) why = "XGKICK " + std::to_string(k) + " distinto en el byte " + std::to_string(where);
        if (why.empty() && !same_memory(want.data_after, got.data_after, where)) why = "memoria de datos distinta en el byte " + std::to_string(where);
        if (why.empty())
            if (const std::string reg = different_register(want.regs_after, got.regs_after); !reg.empty()) why = "registro " + reg + " distinto";
        if (why.empty() && interpreted != interpreter) why = interpreted ? "pasó por el intérprete (sin programa compilado)" : "no corrió el intérprete";
        if (want.kicks.empty()) ++silent;
        if (!why.empty()) {
            std::printf("FALLA %s (entrada 0x%04X): %s\n", name.c_str(), want.entry & 16383u, why.c_str());
            ++failed;
        }
    }
    std::printf("vu1_recomp_test: %zu capturas, %u fallan, %u sin XGKICK en la captura\n", files.size(), failed, silent);
    return failed ? 1 : 0;
}
