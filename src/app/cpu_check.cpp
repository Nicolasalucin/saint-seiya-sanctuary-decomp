// saintseiya.exe se compila con AVX2 (scripts/cxx.sh del runtime). En una CPU que no lo tiene, Windows lo cerraba con 0xC000001D
// (-1073741795) sin decir por que (issue #1). Esto corre antes que cualquier otro codigo del programa: en esa CPU abre
// saintseiya_sse41.exe, que es el mismo juego compilado con SSE4.1, y sale con su mismo codigo; si no puede, lo explica.
// CMakeLists.txt compila este archivo SIN las opciones del juego y con SS_CPU = "avx2" o "sse4.1": no puede usar nada del resto.
#include <cpuid.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <iterator>
#ifdef _WIN32
#include <windows.h>
#endif

namespace {

constexpr bool kNeedsAvx2 = sizeof(SS_CPU) == sizeof("avx2");

bool cpu_is_enough() {
    // PS2_CPU_CHECK es para las pruebas: «sse41» contesta como una CPU sin AVX2 y «none» como una sin ninguna de las dos.
    if (const char *forced = std::getenv("PS2_CPU_CHECK")) {
        if (!std::strcmp(forced, "none")) return false;
        if (!std::strcmp(forced, "sse41")) return !kNeedsAvx2;
    }
    __builtin_cpu_init();
    return __builtin_cpu_supports(SS_CPU);  // con AVX2 tambien mira que el sistema guarde los registros de 256 bits
}

void cpu_name(char (&name)[49]) {
    // La marca del procesador son 48 bytes: hojas CPUID 0x80000002..4, cuatro registros de 32 bits cada una.
    unsigned r[12] = {};
    for (unsigned i = 0; i < 3; ++i) __get_cpuid(0x80000002u + i, &r[i * 4], &r[i * 4 + 1], &r[i * 4 + 2], &r[i * 4 + 3]);
    std::memcpy(name, r, 48);
    name[48] = 0;
}

#ifdef _WIN32
constexpr DWORD kMaxPathChars = 32768;  // limite de una ruta larga de Windows, en wchar_t
wchar_t g_other[kMaxPathChars];

// Abre el otro ejecutable con los mismos argumentos y las mismas salidas, espera y sale con su codigo. Vuelve solo si no pudo.
void run_other() {
    const DWORD size = GetModuleFileNameW(nullptr, g_other, kMaxPathChars);
    wchar_t *const name = size && size < kMaxPathChars ? std::wcsrchr(g_other, L'\\') : nullptr;
    // MOD-HOOK: nombre del ejecutable de reserva, junto a este; debe coincidir con el que genera la compilacion.
    constexpr wchar_t kOther[] = L"saintseiya_sse41.exe";
    if (!name || name + 1 + std::size(kOther) > g_other + kMaxPathChars) return;
    std::wcscpy(name + 1, kOther);
    if (GetFileAttributesW(g_other) == INVALID_FILE_ATTRIBUTES) return;
    STARTUPINFOW how{};
    GetStartupInfoW(&how);
    PROCESS_INFORMATION made{};
    // En un grupo que se cierra con este proceso: si el launcher corta este, el juego no queda suelto.
    const HANDLE job = CreateJobObjectW(nullptr, nullptr);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limit{};
    limit.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (job) SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limit, sizeof limit);
    if (!CreateProcessW(g_other, GetCommandLineW(), nullptr, nullptr, TRUE, CREATE_SUSPENDED, nullptr, nullptr, &how, &made)) return;
    if (job) AssignProcessToJobObject(job, made.hProcess);
    AllowSetForegroundWindow(made.dwProcessId);
    ResumeThread(made.hThread);
    WaitForSingleObject(made.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(made.hProcess, &code);
    std::_Exit(static_cast<int>(code));
}
#endif

// 101 es la primera prioridad libre: antes que los objetos globales del juego, que ya pueden traer AVX.
__attribute__((constructor(101))) void check_cpu() {
    if (cpu_is_enough()) return;
#ifdef _WIN32
    if (kNeedsAvx2) run_other();
#endif
    char name[49];
    cpu_name(name);
    const char *const what = kNeedsAvx2 ? "AVX2" : "SSE4.1";
    // Con el prefijo [assets], el launcher muestra la linea cuando falla la instalacion (install_problem).
    std::fprintf(stderr, "[assets] este procesador (%s) no tiene %s, que el juego necesita / this CPU has no %s, which the game requires\n", name, what, what);
    std::fflush(stderr);
#ifdef _WIN32
    if (!std::wcsstr(GetCommandLineW(), L"--headless")) {
        wchar_t text[512];
        std::swprintf(text, 512, L"Este procesador no tiene %hs, que el juego necesita.\nThis CPU has no %hs, which the game requires.\n\nCPU: %hs", what, what, name);
        MessageBoxW(nullptr, text, L"Saint Seiya: The Sanctuary", MB_OK | MB_ICONERROR);
    }
#endif
    std::_Exit(1);
}

}
