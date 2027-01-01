#include "android.hpp"

#include "entry.hpp"

#include <SDL3/SDL.h>

#include <android/log.h>
#include <android/native_window.h>
#include <jni.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <set>
#include <sstream>
#include <thread>
#include <utility>
#include <vector>

#ifdef PS2_PGO_GEN
extern "C" {
int __llvm_profile_write_file(void);
void __llvm_profile_set_filename(const char *);
}
#endif

namespace platform::android {

namespace {

JavaVM *g_vm = nullptr;
jclass g_activity = nullptr;  // referencia global a JuegoActivity
std::filesystem::path g_files, g_package;
std::atomic<std::uint32_t> g_buttons{0};
std::atomic<std::uint32_t> g_stick{0};  // x en la mitad baja, y en la alta
std::atomic<bool> g_logging{false};
std::atomic<std::uint64_t> g_logged{0};
int g_log_pipe = -1;
std::atomic<int> g_turn{0};
std::atomic<bool> g_menu{false};
std::mutex g_options_lock, g_mods_lock;
std::function<std::string(const std::string &)> g_mods;
std::string g_asked, g_told;

// El entorno de Java para el hilo que llama; los del juego no nacen en Java.
struct Env {
    JNIEnv *env = nullptr;
    bool attached = false;
    Env() {
        if (!g_vm) return;
        if (g_vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK) attached = g_vm->AttachCurrentThread(&env, nullptr) == JNI_OK;
    }
    ~Env() {
        if (!env) return;
        if (env->ExceptionCheck()) env->ExceptionDescribe(), env->ExceptionClear();
        if (attached) g_vm->DetachCurrentThread();
    }
    Env(const Env &) = delete;
    Env &operator=(const Env &) = delete;
    explicit operator bool() const { return env && g_activity; }
    JNIEnv *operator->() const { return env; }
};

std::string text(JNIEnv *env, jstring s) {
    const char *c = env->GetStringUTFChars(s, nullptr);
    std::string out = c ? c : "";
    if (c) env->ReleaseStringUTFChars(s, c);
    return out;
}

void set_folders(JNIEnv *env, jstring files, jstring package) {
    g_files = text(env, files), g_package = text(env, package);
    std::error_code error;
    std::filesystem::create_directories(g_files, error);
    std::filesystem::current_path(g_files, error);
    setenv("HOME", g_files.c_str(), 1);
    setenv("TMPDIR", g_files.c_str(), 1);
}

bool call_bool(const char *name, bool missing) {
    const Env env;
    if (!env) return missing;
    const jmethodID m = env->GetStaticMethodID(g_activity, name, "()Z");
    return m ? env->CallStaticBooleanMethod(g_activity, m) == JNI_TRUE : missing;
}

void call_void(const char *name) {
    const Env env;
    if (!env) return;
    if (const jmethodID m = env->GetStaticMethodID(g_activity, name, "()V")) env->CallStaticVoidMethod(g_activity, m);
}

}  // namespace

const std::filesystem::path &files() { return g_files; }
std::filesystem::path card_programs(const std::filesystem::path &folder, bool enhanced) {
    const std::filesystem::path file = folder / (enhanced ? "programas_mejorado.txt" : "programas_placa.txt");
    std::string shipped, own;
    std::size_t size = 0;
    if (void *data = SDL_LoadFile(enhanced ? "programas_mejorado.txt" : "programas.txt", &size)) {
        shipped.assign(static_cast<const char *>(data), size);
        SDL_free(data);
    }
    if (std::ifstream in(file, std::ios::binary); in) own.assign(std::istreambuf_iterator<char>(in), {});
    // El primer renglon dice como estan escritos: con otra version, los propios ya no sirven.
    const auto head = [](const std::string &text) { return text.substr(0, text.find('\n')); };
    std::string all = shipped.empty() ? "# 1\n" : shipped;
    if (head(own) == head(all)) {
        std::set<std::string> have;
        std::istringstream first(all), second(own);
        for (std::string line; std::getline(first, line);) have.insert(line);
        for (std::string line; std::getline(second, line);)
            if (have.insert(line).second) all += line + '\n';
    }
    if (all != own) std::ofstream(file, std::ios::binary) << all;
    return file;
}

const std::filesystem::path &package() { return g_package; }

void touch(Pad &pad) {
    const std::uint32_t buttons = g_buttons.load(std::memory_order_relaxed), stick = g_stick.load(std::memory_order_relaxed);
    pad.buttons |= static_cast<std::uint16_t>(buttons);
    if (buttons & 1u << 8) pad.l2 = 255;
    if (buttons & 1u << 9) pad.r2 = 255;
    const int x = static_cast<std::int16_t>(stick & 0xFFFFu), y = static_cast<std::int16_t>(stick >> 16);
    if (x) pad.axes[2] = axis_byte(x);
    if (y) pad.axes[3] = axis_byte(y);
}

bool menu_open() { return g_menu.load(std::memory_order_relaxed); }
void on_mods(std::function<std::string(const std::string &)> call) {
    const std::lock_guard<std::mutex> hold(g_mods_lock);
    g_mods = std::move(call);
}
int turn() { return g_turn.load(std::memory_order_relaxed); }
std::string take_options() {
    const std::lock_guard<std::mutex> hold(g_options_lock);
    return std::exchange(g_asked, {});
}
void ask_options(const std::string &line) {
    const std::lock_guard<std::mutex> hold(g_options_lock);
    g_asked += line + '\n';
}
void tell_options(const std::string &what) {
    const std::lock_guard<std::mutex> hold(g_options_lock);
    g_told = what;
}

void share(const std::string &code) {
    const Env env;
    if (!env) return;
    const jmethodID m = env->GetStaticMethodID(g_activity, "comparte", "(Ljava/lang/String;)V");
    if (!m) return;
    const jstring s = env->NewStringUTF(code.c_str());
    env->CallStaticVoidMethod(g_activity, m, s);
    env->DeleteLocalRef(s);
}

void notice(const std::string &what) {
    const Env env;
    if (!env) return;
    const jmethodID m = env->GetStaticMethodID(g_activity, "cartel", "(Ljava/lang/String;)V");
    if (!m) return;
    const jstring s = env->NewStringUTF(what.c_str());
    env->CallStaticVoidMethod(g_activity, m, s);
    env->DeleteLocalRef(s);
}

std::mutex g_track_lock;
std::function<void(int)> g_track;
void on_track(std::function<void(int)> call) {
    const std::lock_guard<std::mutex> hold(g_track_lock);
    g_track = std::move(call);
}
void track_bar(const std::vector<std::uint32_t> &rgba, const Place &p, bool fixed) {
    const Env env;
    if (!env) return;
    const jmethodID m = env->GetStaticMethodID(g_activity, "pista", "(Ljava/nio/ByteBuffer;[IZ)V");
    if (!m) return;
    const jobject bytes = rgba.empty() ? nullptr : env->NewDirectByteBuffer(const_cast<std::uint32_t *>(rgba.data()), static_cast<jlong>(rgba.size() * 4));  // Java la copia antes de volver
    const jint place[6] = {static_cast<jint>(p.width), static_cast<jint>(p.height), static_cast<jint>(p.x), static_cast<jint>(p.y), static_cast<jint>(p.screen_width), static_cast<jint>(p.screen_height)};
    const jintArray where = env->NewIntArray(6);
    if (where) {
        env->SetIntArrayRegion(where, 0, 6, place);
        env->CallStaticVoidMethod(g_activity, m, bytes, where, static_cast<jboolean>(fixed));
        env->DeleteLocalRef(where);
    }
    if (bytes) env->DeleteLocalRef(bytes);
}

void fast_network(bool on) {
    static bool now = false;
    if (on == now) return;
    const Env env;
    if (!env) return;
    const jmethodID m = env->GetStaticMethodID(g_activity, "redRapida", "(Z)V");
    if (!m) return;
    env->CallStaticVoidMethod(g_activity, m, static_cast<jboolean>(on));
    now = on;
}

void progress(const std::string &what, double done) {
    const Env env;
    if (!env) return;
    const jmethodID m = env->GetStaticMethodID(g_activity, "progreso", "(Ljava/lang/String;I)V");
    if (!m) return;
    const jstring s = env->NewStringUTF(what.c_str());
    env->CallStaticVoidMethod(g_activity, m, s, static_cast<jint>(done < 0 ? -1 : std::clamp(done, 0.0, 1.0) * 1000));
    env->DeleteLocalRef(s);
}

void leave() { call_void("cierra"); }

bool helper_start(const std::vector<std::string> &arguments) {
    const Env env;
    if (!env) return false;
    const jmethodID m = env->GetStaticMethodID(g_activity, "auxiliarEmpieza", "([Ljava/lang/String;)Z");
    if (!m) return false;
    const jclass string = env->FindClass("java/lang/String");
    const jobjectArray list = env->NewObjectArray(static_cast<jsize>(arguments.size()), string, nullptr);
    for (std::size_t i = 0; i < arguments.size(); ++i) {
        const jstring s = env->NewStringUTF(arguments[i].c_str());
        env->SetObjectArrayElement(list, static_cast<jsize>(i), s);
        env->DeleteLocalRef(s);
    }
    const bool started = env->CallStaticBooleanMethod(g_activity, m, list) == JNI_TRUE;
    env->DeleteLocalRef(list);
    env->DeleteLocalRef(string);
    return started;
}

bool helper_running() { return call_bool("auxiliarSigue", false); }
void helper_stop() { call_void("auxiliarCorta"); }

void log_to(const std::filesystem::path &file) {
    if (g_logging.exchange(true)) return;
    std::error_code error;
    std::filesystem::create_directories(file.parent_path(), error);
    int ends[2];
    if (pipe(ends) != 0) return;
    std::FILE *out = std::fopen(file.c_str(), "w");
    dup2(ends[1], STDERR_FILENO);
    dup2(ends[1], STDOUT_FILENO);
    close(ends[1]);
    g_log_pipe = ends[0];
    std::setvbuf(stderr, nullptr, _IOLBF, 1024);
    std::setvbuf(stdout, nullptr, _IOLBF, 1024);
    std::thread([out] {
        std::string line;
        char bytes[2048];
        for (ssize_t n; (n = read(g_log_pipe, bytes, sizeof bytes)) > 0;) {
            if (out) std::fwrite(bytes, 1, static_cast<std::size_t>(n), out), std::fflush(out);
            for (ssize_t i = 0; i < n; ++i) {
                if (bytes[i] != '\n') line += bytes[i];
                if (bytes[i] == '\n' || line.size() > 900) __android_log_write(ANDROID_LOG_INFO, "SaintSeiya", line.c_str()), line.clear();
            }
            g_logged += static_cast<std::uint64_t>(n);
        }
    }).detach();
}

bool drawable(void *window) { return window && ANativeWindow_getWidth(static_cast<ANativeWindow *>(window)) > 0; }

void log_flush() {
    std::fflush(nullptr);
    if (g_log_pipe < 0) return;
    for (std::uint64_t seen = ~0ull; seen != g_logged.load(); std::this_thread::sleep_for(std::chrono::milliseconds(40))) seen = g_logged.load();
}

void on_background(std::function<void(bool)> call) {
    static std::function<void(bool)> kept;
    static std::mutex lock;
    {
        const std::lock_guard<std::mutex> hold(lock);
        kept = std::move(call);
    }
    // Con un vigia y no con la cola: SDL frena este hilo dentro de poll() antes de que la cola se lea.
    static const bool watching = SDL_AddEventWatch(
        [](void *, SDL_Event *e) {
            const std::lock_guard<std::mutex> hold(lock);
            if (kept && e->type == SDL_EVENT_WILL_ENTER_BACKGROUND) kept(true);
            if (kept && e->type == SDL_EVENT_DID_ENTER_FOREGROUND) kept(false);
            return true;
        },
        nullptr);
    (void)watching;
}

}  // namespace platform::android

using namespace platform::android;

extern "C" JNIEXPORT void JNICALL Java_com_nicolasalucin_saintseiya_JuegoActivity_nativePrepara(JNIEnv *env, jclass activity, jstring files, jstring package) {
    env->GetJavaVM(&g_vm);
    if (!g_activity) g_activity = static_cast<jclass>(env->NewGlobalRef(activity));
    set_folders(env, files, package);
}

extern "C" JNIEXPORT void JNICALL Java_com_nicolasalucin_saintseiya_JuegoActivity_nativeMando(JNIEnv *, jclass, jint buttons, jint x, jint y) {
    g_buttons.store(static_cast<std::uint32_t>(buttons), std::memory_order_relaxed);
    g_stick.store((static_cast<std::uint32_t>(y) & 0xFFFFu) << 16 | (static_cast<std::uint32_t>(x) & 0xFFFFu), std::memory_order_relaxed);
}

extern "C" JNIEXPORT void JNICALL Java_com_nicolasalucin_saintseiya_JuegoActivity_nativePista(JNIEnv *, jclass, jint steps) {
    const std::lock_guard<std::mutex> hold(g_track_lock);
    if (g_track) g_track(steps);
}

extern "C" JNIEXPORT void JNICALL Java_com_nicolasalucin_saintseiya_JuegoActivity_nativePantalla(JNIEnv *, jclass, jint turn) {
    g_turn.store(turn, std::memory_order_relaxed);
}

extern "C" JNIEXPORT void JNICALL Java_com_nicolasalucin_saintseiya_JuegoActivity_nativeMenu(JNIEnv *, jclass, jboolean open) {
    g_menu.store(open == JNI_TRUE, std::memory_order_relaxed);
}

extern "C" JNIEXPORT jstring JNICALL Java_com_nicolasalucin_saintseiya_JuegoActivity_nativeMods(JNIEnv *env, jclass, jstring asked) {
    const std::string what = text(env, asked);
    const std::lock_guard<std::mutex> hold(g_mods_lock);
    return env->NewStringUTF(g_mods ? g_mods(what).c_str() : "");
}

extern "C" JNIEXPORT void JNICALL Java_com_nicolasalucin_saintseiya_JuegoActivity_nativePide(JNIEnv *env, jclass, jstring line) {
    ask_options(text(env, line));
}

extern "C" JNIEXPORT jstring JNICALL Java_com_nicolasalucin_saintseiya_JuegoActivity_nativeOpciones(JNIEnv *env, jclass) {
    const std::lock_guard<std::mutex> hold(g_options_lock);
    return env->NewStringUTF(g_told.c_str());
}

// El proceso auxiliar: el mismo programa con sus argumentos, sin SDL ni ventana. No vuelve (platform_main termina el proceso).
extern "C" JNIEXPORT void JNICALL Java_com_nicolasalucin_saintseiya_PreparaService_nativeAuxiliar(JNIEnv *env, jclass, jstring files, jstring package, jobjectArray list) {
    set_folders(env, files, package);
    std::vector<std::string> all{"saintseiya"};
    for (jsize i = 0; i < env->GetArrayLength(list); ++i) {
        const jstring s = static_cast<jstring>(env->GetObjectArrayElement(list, i));
        all.push_back(text(env, s));
        env->DeleteLocalRef(s);
    }
    std::vector<char *> raw;
    for (std::string &a : all) raw.push_back(a.data());
    raw.push_back(nullptr);
    platform_main(static_cast<int>(all.size()), raw.data());
}

namespace platform::android {
void tell_threads(std::uint64_t steps) {
    static std::map<std::string, std::uint64_t> before;  // "hilo#numero": nanosegundos de procesador
    static std::uint64_t steps_before = 0;
    std::vector<std::pair<double, std::string>> spent;
    std::error_code error;
    const double passed = static_cast<double>(steps - steps_before);
    for (const auto &task : std::filesystem::directory_iterator("/proc/self/task", error)) {
        std::string name;
        std::uint64_t used = 0;
        std::getline(std::ifstream(task.path() / "comm"), name);
        std::ifstream(task.path() / "schedstat") >> used;
        std::uint64_t &last = before[name + "#" + task.path().filename().string()];
        if (last && passed > 0) spent.emplace_back(static_cast<double>(used - last) / 1e6 / passed, name);
        last = used;
    }
    std::sort(spent.rbegin(), spent.rend());
    std::string line;
    for (std::size_t i = 0; i < std::min<std::size_t>(spent.size(), 9); ++i) {
        char part[64];
        std::snprintf(part, sizeof part, "%s%s %.2f", i ? ", " : "", spent[i].second.c_str(), spent[i].first);
        line += part;
    }
    if (!line.empty()) std::fprintf(stderr, "[hilos] %.0f pasos, ms por paso: %s\n", passed, line.c_str());
    steps_before = steps;
}
}

#ifdef PS2_PGO_GEN
namespace platform::android {
void write_profile() {
    static const std::string name = (files() / "perfil.profraw").string();
    __llvm_profile_set_filename(name.c_str());
    __llvm_profile_write_file();
}
}
#endif
