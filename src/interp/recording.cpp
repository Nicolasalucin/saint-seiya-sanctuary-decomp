#include "recording.hpp"

#include <limits>
#include <sstream>
#include <stdexcept>

namespace interp {

namespace {

constexpr const char *kHeader = "saintseiya-fotos 1";

// Los campos, en un solo orden para escribir y leer.
template <typename S, typename F>
void fields(S &s, F f) {
    f(s.combat), f(s.camera), f(s.camera_mode), f(s.half_fov), f(s.eye.x), f(s.eye.y), f(s.eye.z);
    for (auto &r : s.view)
        for (auto &v : r) f(v);
    for (auto &r : s.projection)
        for (auto &v : r) f(v);
    for (auto &g : s.fighters) {
        f(g.address), f(g.character), f(g.position.x), f(g.position.y), f(g.position.z);
        for (auto &r : g.world)
            for (auto &v : r) f(v);
    }
}

}

Recorder::Recorder(const std::filesystem::path &file) : out_(file) {
    if (!out_) throw std::runtime_error("no se puede escribir la grabación");
    out_.precision(std::numeric_limits<float>::max_digits10);
    out_ << kHeader << "\n";
}

void Recorder::add(std::uint64_t frame, const Snapshot &s) {
    if (!s.valid || s == last_) return;
    last_ = s;
    out_ << frame;
    fields(s, [&](const auto &v) { out_ << ' ' << v; });
    out_ << '\n';
}

std::vector<Recorded> load_recording(const std::filesystem::path &file) {
    std::ifstream in(file);
    std::string line;
    if (!std::getline(in, line) || line != kHeader) throw std::runtime_error("no es una grabación de saintseiya");
    std::vector<Recorded> out;
    while (std::getline(in, line)) {
        std::istringstream text(line);
        Recorded r;
        text >> r.frame;
        fields(r.state, [&](auto &v) { text >> v; });
        if (!text || (!out.empty() && r.frame <= out.back().frame)) throw std::runtime_error("la grabación está dañada en la línea " + std::to_string(out.size() + 2));
        r.state.valid = true;
        out.push_back(r);
    }
    return out;
}

}
