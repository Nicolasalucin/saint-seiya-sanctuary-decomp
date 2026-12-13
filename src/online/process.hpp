// Otro proceso de este mismo programa, sin ventana y con prioridad baja.
#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace online {

class Process {
public:
    Process() = default;
    ~Process() { stop(); }
    Process(const Process &) = delete;
    Process &operator=(const Process &) = delete;
    bool start(const std::vector<std::string> &arguments);  // en UTF-8, sin el programa
    bool running();
    int result() const { return result_; }  // cuando termino; -1 si no se sabe
    void stop();

private:
    std::intptr_t handle_ = 0;
    int result_ = -1;
};

std::filesystem::path this_program();

}  // namespace online
