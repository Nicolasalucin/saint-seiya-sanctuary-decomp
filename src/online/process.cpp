#include "online/process.hpp"

#include "assets/install.hpp"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif defined(__ANDROID__)
#include "platform/android.hpp"
#else
#include <csignal>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
extern char **environ;
#endif

namespace online {

#ifdef _WIN32

std::filesystem::path this_program() {
    std::wstring name(32768, L'\0');
    name.resize(GetModuleFileNameW(nullptr, name.data(), static_cast<DWORD>(name.size())));
    return name;
}

namespace {
// Como lo separa el propio Windows (CommandLineToArgvW): las barras solo se doblan antes de una comilla.
void quote(std::wstring &line, const std::wstring &argument) {
    line += L" \"";
    std::size_t slashes = 0;
    for (const wchar_t c : argument) {
        if (c == L'"') line.append(slashes + 1, L'\\');
        slashes = c == L'\\' ? slashes + 1 : 0;
        line += c;
    }
    line.append(slashes, L'\\');
    line += L'"';
}
}

// El hijo corre sin ventana y con prioridad baja, para no frenar al juego mientras prepara el estado.
bool Process::start(const std::vector<std::string> &arguments) {
    stop();
    const std::wstring program = this_program().wstring();
    std::wstring line = L"\"" + program + L"\"";
    for (const std::string &a : arguments) quote(line, assets::path_of(a).wstring());
    STARTUPINFOW how{};
    how.cb = sizeof how;
    PROCESS_INFORMATION made{};
    if (!CreateProcessW(program.c_str(), line.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS, nullptr, nullptr, &how, &made)) return false;
    CloseHandle(made.hThread);
    handle_ = reinterpret_cast<std::intptr_t>(made.hProcess);
    result_ = -1;
    return true;
}

bool Process::running() {
    if (!handle_) return false;
    const HANDLE process = reinterpret_cast<HANDLE>(handle_);
    if (WaitForSingleObject(process, 0) == WAIT_TIMEOUT) return true;
    DWORD code = 0;
    result_ = GetExitCodeProcess(process, &code) ? static_cast<int>(code) : -1;
    CloseHandle(process);
    handle_ = 0;
    return false;
}

void Process::stop() {
    if (!running()) return;
    const HANDLE process = reinterpret_cast<HANDLE>(handle_);
    TerminateProcess(process, 1);
    WaitForSingleObject(process, 2000);  // ms
    CloseHandle(process);
    handle_ = 0;
}

#elif defined(__ANDROID__)

// Una app no puede abrir un ejecutable propio: el auxiliar es un servicio en otro proceso (android/.../PreparaService.java).
std::filesystem::path this_program() { return platform::android::package(); }

namespace {
std::filesystem::path g_done;  // lo ultimo que escribe el auxiliar cuando le sale bien
}

bool Process::start(const std::vector<std::string> &arguments) {
    stop();
    for (std::size_t i = 0; i + 1 < arguments.size(); ++i)
        if (arguments[i] == "--online-prepare") g_done = assets::path_of(arguments[i + 1]) / "start.txt";
    if (!platform::android::helper_start(arguments)) return false;
    handle_ = 1;
    result_ = -1;
    return true;
}

bool Process::running() {
    if (!handle_) return false;
    std::error_code error;
    const bool ready = std::filesystem::exists(g_done, error);
    if (!ready && platform::android::helper_running()) return true;
    platform::android::helper_stop();
    result_ = std::filesystem::exists(g_done, error) ? 0 : 1;
    handle_ = 0;
    return false;
}

void Process::stop() {
    if (!running()) return;
    platform::android::helper_stop();
    handle_ = 0;
}

#else

std::filesystem::path this_program() {
#ifdef __APPLE__
    std::uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    std::string name(size, '\0');
    if (_NSGetExecutablePath(name.data(), &size) != 0) return {};
    return name.c_str();
#else
    std::error_code error;
    return std::filesystem::read_symlink("/proc/self/exe", error);
#endif
}

bool Process::start(const std::vector<std::string> &arguments) {
    stop();
    std::vector<std::string> all{this_program().string()};
    all.insert(all.end(), arguments.begin(), arguments.end());
    std::vector<char *> raw;
    for (std::string &a : all) raw.push_back(a.data());
    raw.push_back(nullptr);
    pid_t made = 0;
    if (posix_spawn(&made, raw[0], nullptr, nullptr, raw.data(), environ) != 0) return false;
    handle_ = made;
    result_ = -1;
    return true;
}

bool Process::running() {
    if (!handle_) return false;
    int status = 0;
    const pid_t got = waitpid(static_cast<pid_t>(handle_), &status, WNOHANG);
    if (got == 0) return true;
    result_ = got > 0 && WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    handle_ = 0;
    return false;
}

void Process::stop() {
    if (!running()) return;
    kill(static_cast<pid_t>(handle_), SIGTERM);
    waitpid(static_cast<pid_t>(handle_), nullptr, 0);
    handle_ = 0;
}

#endif

}  // namespace online
