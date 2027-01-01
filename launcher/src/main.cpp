// launcher.exe: la ventana para jugar. La primera vez pide la ISO del juego (arrastrándola o con un botón), la verifica y la instala con
// saintseiya.exe; después muestra Jugar y tres pestañas (Video, Audio y Mods, Controles) que se guardan en saves/saintseiya.ini.
//   launcher                  abre la ventana
//   launcher --install <iso>  instala sin ventana, con el mismo camino que la ventana (para pruebas); el avance sale por la salida estándar
#include <SDL.h>
#include <SDL_syswm.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <system_error>

#include "child_process.h"
#include "core.h"
#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"
#include "imgui_internal.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#endif

using namespace launcher;

namespace {

const char *const kTitle = "Saint Seiya: The Sanctuary";
const std::string kWindowTitle = std::string(kTitle) + " - " + mods::kReleaseName;

constexpr float kToggleHeightRatio = 0.85f;  // alto del interruptor respecto del alto de un control
constexpr float kToggleWidthRatio = 1.9f;    // ancho del interruptor respecto de su alto
constexpr float kPanelMaxWidth = 560.0f;     // píxeles: recuadro de la ISO y barra de avance
constexpr int kPanelMargin = 80;             // píxeles: lo que ese ancho deja libre en ventanas angostas
constexpr int kChildPollMs = 50;             // cada cuánto se lee la salida del proceso hijo
constexpr int kKeysPerColumn = 8;            // botones por tabla en Controles (dos tablas)

// MOD-HOOK: colores del texto (acento dorado, apagado, error, correcto); el dorado de los botones está repetido como ImVec4 más abajo.
const ImVec4 kGold(0.93f, 0.74f, 0.30f, 1), kDim(0.62f, 0.64f, 0.70f, 1), kBad(0.95f, 0.45f, 0.40f, 1), kGood(0.40f, 0.85f, 0.50f, 1);
ImFont *g_big = nullptr, *g_mid = nullptr;

fs::path program_folder() {
    char *base = SDL_GetBasePath();
    fs::path p = base ? from_utf8(base) : fs::current_path();
    SDL_free(base);
    return p;
}

// Devuelve vacío si el archivo no existe.
std::string read_text(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), {});
}

bool write_text(const fs::path &p, const std::string &text) {
    std::error_code error;
    fs::create_directories(p.parent_path(), error);
    const fs::path temp = fs::path(p).concat(".nuevo");
    {
        std::ofstream out(temp, std::ios::binary | std::ios::trunc);
        if (!(out << text)) return false;
    }
    fs::rename(temp, p, error);
    return !error;
}

#ifdef _WIN32
std::string pick_iso(SDL_Window *window) {
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    HWND owner = SDL_GetWindowWMInfo(window, &info) ? info.info.win.window : nullptr;
    wchar_t file[4096] = L"";
    OPENFILENAMEW o{};
    o.lStructSize = sizeof o;
    o.hwndOwner = owner;
    o.lpstrFilter = L"Imagen de disco (*.iso)\0*.iso\0Todos los archivos\0*.*\0";
    o.lpstrFile = file;
    o.nMaxFile = sizeof file / sizeof file[0];
    o.lpstrTitle = L"Seleccionar ISO (SLES_532.01)";
    o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&o)) return {};
    return utf8(fs::path(file));
}
#else
std::string pick_iso(SDL_Window *) { return {}; }  // fuera de Windows: arrastrar la ISO a la ventana
#endif

// ---- Piezas de la interfaz ----

// Una fila de opción: el nombre a la izquierda, el control alineado a la derecha.
void row_label(const char *label, const char *hint = nullptr) {
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    if (hint) {
        ImGui::SameLine();
        ImGui::TextColored(kDim, "%s", hint);
    }
}

// Botones pegados, uno elegido (como un interruptor de varias posiciones).
bool segmented(const char *id, int &value, const std::vector<std::string> &labels, float width) {
    ImGui::PushID(id);
    bool changed = false;
    const float each = (width - ImGui::GetStyle().ItemSpacing.x * 0) / static_cast<float>(labels.size());
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
    for (size_t i = 0; i < labels.size(); ++i) {
        if (i) ImGui::SameLine();
        const bool on = value == static_cast<int>(i);
        ImGui::PushStyleColor(ImGuiCol_Button, on ? ImVec4(0.80f, 0.60f, 0.20f, 1) : ImVec4(0.18f, 0.19f, 0.23f, 1));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, on ? ImVec4(0.88f, 0.68f, 0.26f, 1) : ImVec4(0.25f, 0.26f, 0.31f, 1));
        ImGui::PushStyleColor(ImGuiCol_Text, on ? ImVec4(0.08f, 0.07f, 0.05f, 1) : ImVec4(0.88f, 0.89f, 0.92f, 1));
        ImGui::PushID(static_cast<int>(i));
        if (ImGui::Button(labels[i].c_str(), ImVec2(each, 0)) && !on) value = static_cast<int>(i), changed = true;
        ImGui::PopID();
        ImGui::PopStyleColor(3);
    }
    ImGui::PopStyleVar();
    ImGui::PopID();
    return changed;
}

// Interruptor redondo.
bool toggle(const char *id, bool &value) {
    const float h = ImGui::GetFrameHeight() * kToggleHeightRatio, w = h * kToggleWidthRatio;
    const ImVec2 at = ImGui::GetCursorScreenPos();
    const float dy = (ImGui::GetFrameHeight() - h) * 0.5f;
    bool changed = false;
    if (ImGui::InvisibleButton(id, ImVec2(w, ImGui::GetFrameHeight()))) value = !value, changed = true;
    const bool hover = ImGui::IsItemHovered();
    ImDrawList *d = ImGui::GetWindowDrawList();
    const ImU32 back = ImGui::GetColorU32(value ? (hover ? ImVec4(0.88f, 0.68f, 0.26f, 1) : ImVec4(0.80f, 0.60f, 0.20f, 1)) : (hover ? ImVec4(0.32f, 0.33f, 0.38f, 1) : ImVec4(0.25f, 0.26f, 0.31f, 1)));
    d->AddRectFilled(ImVec2(at.x, at.y + dy), ImVec2(at.x + w, at.y + dy + h), back, h * 0.5f);
    const float r = h * 0.5f - 3;
    d->AddCircleFilled(ImVec2(value ? at.x + w - r - 3 : at.x + r + 3, at.y + dy + h * 0.5f), r, IM_COL32(245, 245, 245, 255));
    return changed;
}

// Una fila con un interruptor a la derecha.
bool toggle_row(const char *label, const char *hint, bool &value, float right) {
    ImGui::PushID(label);
    row_label(label);
    ImGui::SameLine(right - ImGui::GetFrameHeight() * kToggleHeightRatio * kToggleWidthRatio);
    const bool changed = toggle("##t", value);
    if (hint) ImGui::TextColored(kDim, "%s", hint);
    ImGui::PopID();
    return changed;
}

void centered_text(const char *text, ImFont *font = nullptr, ImVec4 color = ImVec4(1, 1, 1, 1)) {
    if (font) ImGui::PushFont(font);
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - ImGui::CalcTextSize(text).x) * 0.5f);
    ImGui::TextColored(color, "%s", text);
    if (font) ImGui::PopFont();
}

void setup_style() {
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr;  // la ventana no guarda imgui.ini al lado del programa
    io.LogFilename = nullptr;
    ImFontConfig config;
    config.OversampleH = 2;
    const ImWchar *latin = io.Fonts->GetGlyphRangesDefault();  // incluye las letras con tilde y la ñ
    // MOD-HOOK: fuentes y tamaños (px) de la ventana; si falta la regular se usa la incorporada de ImGui.
#ifdef _WIN32
    const char *regular = "C:\\Windows\\Fonts\\segoeui.ttf", *bold = "C:\\Windows\\Fonts\\seguisb.ttf";
#else
    const char *regular = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", *bold = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf";
#endif
    std::error_code error;
    if (fs::is_regular_file(regular, error)) {
        io.Fonts->AddFontFromFileTTF(regular, 19.0f, &config, latin);
        const char *title = fs::is_regular_file(bold, error) ? bold : regular;
        g_mid = io.Fonts->AddFontFromFileTTF(title, 24.0f, &config, latin);
        g_big = io.Fonts->AddFontFromFileTTF(title, 40.0f, &config, latin);
    } else {
        ImFontConfig scaled;
        scaled.SizePixels = 16;
        io.Fonts->AddFontDefault(&scaled);
        scaled.SizePixels = 22;
        g_mid = io.Fonts->AddFontDefault(&scaled);
        scaled.SizePixels = 32;
        g_big = io.Fonts->AddFontDefault(&scaled);
    }
    ImGuiStyle &s = ImGui::GetStyle();
    ImGui::StyleColorsDark(&s);
    s.WindowPadding = ImVec2(28, 22);
    s.FramePadding = ImVec2(14, 8);
    s.ItemSpacing = ImVec2(10, 12);
    s.WindowRounding = 0;
    s.FrameRounding = 8;
    s.GrabRounding = 8;
    s.TabRounding = 8;
    s.ChildRounding = 10;
    s.WindowBorderSize = 0;
    s.FrameBorderSize = 0;
    s.TabBarBorderSize = 0;
    ImVec4 *c = s.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0.075f, 0.08f, 0.10f, 1);
    c[ImGuiCol_ChildBg] = ImVec4(0.11f, 0.115f, 0.14f, 1);
    c[ImGuiCol_Text] = ImVec4(0.92f, 0.93f, 0.95f, 1);
    c[ImGuiCol_Button] = ImVec4(0.18f, 0.19f, 0.23f, 1);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.25f, 0.26f, 0.31f, 1);
    c[ImGuiCol_ButtonActive] = ImVec4(0.30f, 0.31f, 0.37f, 1);
    c[ImGuiCol_Tab] = ImVec4(0.11f, 0.115f, 0.14f, 1);
    c[ImGuiCol_TabHovered] = ImVec4(0.25f, 0.26f, 0.31f, 1);
    c[ImGuiCol_TabSelected] = ImVec4(0.20f, 0.21f, 0.26f, 1);
    c[ImGuiCol_TabSelectedOverline] = kGold;
    c[ImGuiCol_PlotHistogram] = kGold;
    c[ImGuiCol_FrameBg] = ImVec4(0.16f, 0.17f, 0.21f, 1);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(1, 1, 1, 0.03f);
    c[ImGuiCol_TableBorderLight] = ImVec4(1, 1, 1, 0.06f);
    c[ImGuiCol_Separator] = ImVec4(1, 1, 1, 0.08f);
}

// ---- La aplicación ----

enum class Screen { setup, installing, main };

struct App {
    fs::path home;
    SDL_Window *window = nullptr;
    Screen screen = Screen::setup;
    Process child;
    bool playing = false;
    std::ofstream game_log;
    // Instalación
    int percent = 0;
    bool verified = false;
    std::string problem, last_problem;
    // Opciones
    Options options, saved;
    std::vector<std::string> folders;
    ModList mods;
    std::string advice;  // lo que el juego dice de la última pelea (saves/ahorro.txt)
    std::string notice;  // un aviso bajo las pestañas (por ejemplo, al volver del juego con un error)
    std::string capturing;  // botón esperando una tecla
    std::string key_message;

    void load() {
        options = saved = read_options(read_text(ini_path(home)));
        advice = read_text(home / "saves" / "ahorro.txt");
        folders = mod_folders(home);
        mods = read_mods(home, options);
    }
    // El orden y el estado de los mods con mod.json, antes que el ini: si el ini los nombraba, su estado pasa a mods_config.json.
    void save_mod_list() {
        if (!save_mods(home, mods.catalog)) notice = "No se pudo guardar la lista de mods en la carpeta saves.";
        mods = read_mods(home, options);
    }
    void open_mods_folder() {
        std::error_code error;
        fs::create_directories(home / "mods", error);
#ifdef _WIN32
        if (reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", (home / "mods").c_str(), nullptr, nullptr, SW_SHOWNORMAL)) <= 32) notice = "No se pudo abrir la carpeta mods.";
#else
        if (SDL_OpenURL(("file://" + utf8(home / "mods")).c_str()) != 0) notice = "No se pudo abrir la carpeta mods.";
#endif
    }
    void save() {
        save_mod_list();
        folders = mod_folders(home);
        const std::string ini = read_text(ini_path(home));
        const std::string text = write_options(ini, options, folders);
        if (text != ini && !write_text(ini_path(home), text)) notice = "No se pudieron guardar las opciones en la carpeta saves.";
        saved = options;
    }

    void start_install(const std::string &iso) {
        problem.clear();
        std::error_code error;
        if (!fs::is_regular_file(game_exe(home), error)) {
            problem = "Falta saintseiya.exe en la carpeta del programa: volvé a descomprimir el paquete completo.";
            return;
        }
        if (!fs::is_regular_file(from_utf8(iso), error)) {
            problem = "No se encuentra ese archivo.";
            return;
        }
        if (!looks_like_iso(from_utf8(iso))) {
            problem = "Ese archivo no es una imagen .iso.";
            return;
        }
        if (const std::string e = child.start(install_command(home, from_utf8(iso))); !e.empty()) {
            problem = "No se pudo iniciar la instalación: " + e;
            return;
        }
        percent = 0, verified = false, last_problem.clear();
        screen = Screen::installing;
    }

    // Lee la salida de la instalación; true al terminar.
    bool follow_install() {
        for (const std::string &line : child.take_lines()) {
            if (const auto p = install_percent(line)) percent = *p;
            else if (line.find("coinciden") != std::string::npos) verified = true;
            else if (const std::string what = install_problem(line); !what.empty()) last_problem = what;
        }
        if (child.running()) return false;
        for (const std::string &line : child.take_lines())
            if (const std::string what = install_problem(line); !what.empty()) last_problem = what;
        if (child.exit_code() == 0 && installed(home)) {
            screen = Screen::main;
            load();
        } else {
            screen = Screen::setup;
            problem = last_problem.empty() ? "La instalación no terminó (código " + std::to_string(child.exit_code()) + ")." : last_problem;
        }
        return true;
    }

    void play() {
        save();
        notice.clear();
        std::error_code error;
        fs::create_directories(home / "saves", error);
        game_log.open(home / "saves" / "saintseiya.log", std::ios::binary | std::ios::trunc);
        if (const std::string e = child.start(play_command(home)); !e.empty()) {
            notice = "No se pudo abrir el juego: " + e;
            return;
        }
        playing = true;
        SDL_HideWindow(window);  // el proceso sigue vivo para leer la salida del juego
    }

    // Mientras se juega: la salida del juego va a saves/saintseiya.log. Al cerrarse, vuelve la ventana.
    void follow_game() {
        for (const std::string &line : child.take_lines()) game_log << line << "\n";
        if (child.running()) return;
        for (const std::string &line : child.take_lines()) game_log << line << "\n";
        game_log.close();
        playing = false;
        if (child.exit_code() != 0) notice = "El juego se cerró con un error (código " + std::to_string(child.exit_code()) + "). Los detalles quedan en saves/saintseiya.log.";
        load();  // las teclas F del juego pueden haber cambiado opciones
        SDL_ShowWindow(window);
        SDL_RaiseWindow(window);
    }
};

void draw_setup(App &app) {
    const ImVec2 size = ImGui::GetWindowSize();
    ImGui::SetCursorPosY(size.y * 0.13f);
    centered_text("SAINT SEIYA", g_big, kGold);
    centered_text("The Sanctuary", g_mid);
    ImGui::Dummy(ImVec2(0, 10));
    centered_text("Para empezar, elegí tu copia del juego (PS2 europea, SLES-53201).", nullptr, kDim);
    centered_text("Se verifica y se instala una sola vez; después la ISO ya no hace falta.", nullptr, kDim);
    ImGui::Dummy(ImVec2(0, 14));

    // El recuadro para soltar la ISO
    const float bw = std::min(kPanelMaxWidth, size.x - kPanelMargin), bh = 170;
    ImGui::SetCursorPosX((size.x - bw) * 0.5f);
    const ImVec2 at = ImGui::GetCursorScreenPos();
    ImDrawList *d = ImGui::GetWindowDrawList();
    d->AddRectFilled(at, ImVec2(at.x + bw, at.y + bh), IM_COL32(28, 30, 37, 255), 14);
    const ImU32 edge = ImGui::GetColorU32(ImVec4(kGold.x, kGold.y, kGold.z, 0.55f));
    for (float x = at.x + 14; x < at.x + bw - 14; x += 14) {  // borde punteado
        d->AddLine(ImVec2(x, at.y), ImVec2(std::min(x + 7, at.x + bw - 14), at.y), edge, 2);
        d->AddLine(ImVec2(x, at.y + bh), ImVec2(std::min(x + 7, at.x + bw - 14), at.y + bh), edge, 2);
    }
    for (float y = at.y + 14; y < at.y + bh - 14; y += 14) {
        d->AddLine(ImVec2(at.x, y), ImVec2(at.x, std::min(y + 7, at.y + bh - 14)), edge, 2);
        d->AddLine(ImVec2(at.x + bw, y), ImVec2(at.x + bw, std::min(y + 7, at.y + bh - 14)), edge, 2);
    }
    const char *drop = "Arrastrá la imagen .iso acá";
    ImGui::PushFont(g_mid);
    const ImVec2 ts = ImGui::CalcTextSize(drop);
    d->AddText(g_mid, g_mid->FontSize, ImVec2(at.x + (bw - ts.x) * 0.5f, at.y + 34), ImGui::GetColorU32(ImVec4(1, 1, 1, 0.9f)), drop);
    ImGui::PopFont();
    const char *orr = "o";
    d->AddText(ImVec2(at.x + (bw - ImGui::CalcTextSize(orr).x) * 0.5f, at.y + 72), ImGui::GetColorU32(kDim), orr);
    const char *pick = "Seleccionar ISO (SLES_532.01)";
    const float pw = ImGui::CalcTextSize(pick).x + 40;
    ImGui::SetCursorScreenPos(ImVec2(at.x + (bw - pw) * 0.5f, at.y + 106));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.80f, 0.60f, 0.20f, 1));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.88f, 0.68f, 0.26f, 1));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.72f, 0.54f, 0.18f, 1));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.08f, 0.07f, 0.05f, 1));
    if (ImGui::Button(pick, ImVec2(pw, 0)))
        if (const std::string iso = pick_iso(app.window); !iso.empty()) app.start_install(iso);
    ImGui::PopStyleColor(4);
    ImGui::SetCursorScreenPos(ImVec2(at.x, at.y + bh + 18));
    if (!app.problem.empty()) {
        ImGui::SetCursorPosX((size.x - bw) * 0.5f);
        ImGui::PushTextWrapPos((size.x + bw) * 0.5f);
        ImGui::TextColored(kBad, "%s", app.problem.c_str());
        ImGui::PopTextWrapPos();
    }
}

void draw_installing(App &app) {
    const ImVec2 size = ImGui::GetWindowSize();
    ImGui::SetCursorPosY(size.y * 0.22f);
    centered_text("SAINT SEIYA", g_big, kGold);
    centered_text("The Sanctuary", g_mid);
    ImGui::Dummy(ImVec2(0, 28));
    const std::string what = !app.verified && app.percent == 0 ? "Verificando el disco (SHA-256, SHA-1 y MD5)…" : "Instalando los archivos del juego…";
    centered_text(what.c_str());
    const float bw = std::min(kPanelMaxWidth, size.x - kPanelMargin);
    ImGui::SetCursorPosX((size.x - bw) * 0.5f);
    char label[16];
    std::snprintf(label, sizeof label, "%d %%", app.percent);
    ImGui::ProgressBar(app.percent / 100.0f, ImVec2(bw, 26), label);
    if (app.verified) centered_text("Disco verificado: es la copia original.", nullptr, kGood);
    ImGui::Dummy(ImVec2(0, 10));
    ImGui::SetCursorPosX((size.x - 140) * 0.5f);
    if (ImGui::Button("Cancelar", ImVec2(140, 0))) {
        app.child.stop();
        app.screen = Screen::setup;
        app.problem = "Instalación cancelada.";
    }
}

void tab_video(App &app, float right) {
    Options &o = app.options;
    const float cw = 380, cx = right - cw;
    if (const Advice a = read_advice(app.advice, o.saving); !a.saving.empty())
        ImGui::TextColored(kGold, "La última pelea se vio a unas %d imágenes por segundo: probá Ahorro %s.", a.pictures, a.saving == "medio" ? "Medio" : "Máximo");
    int mode = o.fullscreen ? 1 : 0;
    row_label("Modo");
    ImGui::SameLine(cx);
    if (segmented("modo", mode, {"Ventana", "Pantalla completa"}, cw)) o.fullscreen = mode == 1;
    int wide = o.wide ? 1 : 0;
    row_label("Relación de aspecto");
    ImGui::SameLine(cx);
    if (segmented("aspecto", wide, {"4:3 Original", "16:9 Panorámico"}, cw)) o.wide = wide == 1;
    std::vector<std::string> scales = {"1x Nativa", "2x", "3x", "4x"};
    int scale = 0;
    for (int i = 0; i < 4; ++i)
        if (o.scale == kScales[i]) scale = i;
    if (o.scale == "1.5x") scales.insert(scales.begin() + 1, "1.5x"), scale = 1;
    row_label("Resolución interna");
    ImGui::SameLine(cx);
    if (segmented("escala", scale, scales, cw)) o.scale = scales[scale] == "1x Nativa" ? "1x" : scales[scale];
    int speed = o.sixty ? 1 : 0;
    row_label("Velocidad");
    ImGui::SameLine(cx);
    if (segmented("velocidad", speed, {"50 FPS Original", "60 FPS"}, cw)) o.sixty = speed == 1;
    // MOD-HOOK: las imagenes por segundo que se buscan; valores, etiquetas y lo que acepta read_options van juntos.
    static const char *const kGoals[] = {"auto", "60", "50", "25"};
    int goal = o.goal == kGoals[1] ? 1 : o.goal == kGoals[2] ? 2 : o.goal == kGoals[3] ? 3 : 0;
    row_label("FPS objetivo");
    ImGui::SameLine(cx);
    if (segmented("objetivo", goal, {"Auto", "60", "50", "25"}, cw)) o.goal = kGoals[goal];
    // MOD-HOOK: renderizadores ofrecidos; valores, etiquetas, el tope 6 del bucle y lo que acepta read_options van juntos.
    static const char *const kRenderers[] = {"auto", "vulkan", "dx12", "opengl", "gl2", "gl1"};
    int renderer = 0;
    for (int i = 0; i < 6; ++i)
        if (o.renderer == kRenderers[i]) renderer = i;
    row_label("Renderizador");
    ImGui::SameLine(cx);
    if (segmented("graficos", renderer, {"Auto", "Vulkan", "DX12", "GL 3.3", "GL 2.1", "GL 1.1"}, cw)) o.renderer = kRenderers[renderer];
    // MOD-HOOK: pasos del juego por segundo; valores, etiquetas y lo que acepta read_options van juntos.
    static const char *const kSteps[] = {"auto", "50", "60"};
    int steps = o.steps == kSteps[1] ? 1 : o.steps == kSteps[2] ? 2 : 0;
    row_label("Pasos por segundo");
    ImGui::SameLine(cx);
    if (segmented("frecuencia", steps, {"Auto", "50 (Europa)", "60 (Japón)"}, cw)) o.steps = kSteps[steps];
    // MOD-HOOK: el ahorro para una PC vieja; valores, etiquetas y lo que acepta read_options van juntos.
    static const char *const kSavings[] = {"auto", "no", "medio", "maximo"};
    int saving = o.saving == kSavings[1] ? 1 : o.saving == kSavings[2] ? 2 : o.saving == kSavings[3] ? 3 : 0;
    row_label("Ahorro (PC vieja)");
    ImGui::SameLine(cx);
    if (segmented("ahorro", saving, {"Auto", "No", "Medio", "Máximo"}, cw)) o.saving = kSavings[saving];
    // MOD-HOOK: cuantas particulas se dibujan; valores, etiquetas y lo que acepta read_options van juntos.
    static const char *const kParticles[] = {"auto", "todas", "menos", "pocas"};
    int particles = o.particles == kParticles[1] ? 1 : o.particles == kParticles[2] ? 2 : o.particles == kParticles[3] ? 3 : 0;
    row_label("Partículas");
    ImGui::SameLine(cx);
    if (segmented("particulas", particles, {"Auto", "Todas", "Menos", "Pocas"}, cw)) o.particles = kParticles[particles];
    ImGui::Separator();
    toggle_row("Mostrar contador de FPS", nullptr, o.fps_counter, right);
    toggle_row("Saltear imágenes si la PC no llega", nullptr, o.skip_pictures, right);
    ImGui::Dummy(ImVec2(0, 4));
    ImGui::TextColored(kDim, "Más resolución pide más placa; menos partículas, menos trabajo. En el juego: F11 pantalla completa, F10 aspecto.");
    ImGui::TextColored(kDim, "Renderizador Auto: Vulkan o Direct3D 12; si la placa no los tiene, OpenGL 3.3, 2.1 o 1.1 (PS2 fiel).");
    ImGui::TextColored(kDim, "Pasos Auto: 60 con Vulkan o Direct3D 12, 50 con OpenGL. La velocidad es la misma; con 60 responde antes.");
    ImGui::TextColored(kDim, "Ahorro (con OpenGL): Medio achica la imagen a 3/4; Máximo, a la mitad y busca 25 por segundo. Los dos bajan las partículas.");
}

void tab_look(App &app, float right) {
    Options &o = app.options;
    const float cw = 380, cx = right - cw;
    const bool by_card = o.renderer == "auto" || o.renderer == "vulkan" || o.renderer == "dx12";
    const auto percent_row = [&](const char *label, const char *id, int &value, bool on) {
        ImGui::BeginDisabled(!on);
        row_label(label);
        ImGui::SameLine(cx);
        ImGui::SetNextItemWidth(cw);
        ImGui::SliderInt(id, &value, 0, 100, "%d %%", ImGuiSliderFlags_AlwaysClamp);
        ImGui::EndDisabled();
    };
    const bool plainly = o.renderer == "opengl" || o.renderer == "gl2" || o.renderer == "gl1";  // daño y sangre en su versión económica; sin brillo
    ImGui::BeginDisabled(!by_card && !plainly);
    int look = faithful(o) ? 0 : 1;
    row_label("Aspecto");
    ImGui::SameLine(cx);
    if (segmented("aspecto_armaduras", look, {"PS2 fiel", "Mejorado"}, cw)) choose_look(o, look == 1);
    ImGui::PushTextWrapPos(right);
    ImGui::TextColored(kGold, "Al cambiar el aspecto, también para volver a «PS2 fiel», cerrá el juego y volvé a abrirlo.");
    ImGui::TextColored(kDim, "%s", by_card ? "Vale con cualquier resolución interna." : plainly ? "Con OpenGL, daño y sangre en versión económica y sin brillo." : "Mejorado necesita Vulkan o Direct3D 12.");
    ImGui::PopTextWrapPos();
    ImGui::Separator();
    ImGui::BeginDisabled(!by_card);
    toggle_row("Brillo de las armaduras", nullptr, o.armor_sheen, right);
    percent_row("Intensidad del brillo", "##brillo", o.sheen_percent, o.armor_sheen);
    ImGui::EndDisabled();
    toggle_row("Daño de las armaduras", "Desgaste, grietas, marcas de los golpes y pedazos que se sueltan.", o.armor_damage, right);
    percent_row("Intensidad del daño", "##danio", o.damage_percent, o.armor_damage);
    ImGui::BeginDisabled(faithful(o));
    row_label("Sangre");
    ImGui::SameLine(cx);
    segmented("sangre", o.blood, {"No", "Sutil", "Intensa"}, cw);
    ImGui::PushTextWrapPos(right);
    ImGui::TextColored(kDim, "Heridas y gotas de sangre en los golpes fuertes, el Big Bang Attack y cuando la armadura está rota.");
    ImGui::PopTextWrapPos();
    ImGui::EndDisabled();
    ImGui::BeginDisabled(!by_card || !o.armor_sheen);
    toggle_row("Colores del Big Bang Attack", "La luz de cada ataque con el color de su personaje. Va con el brillo.", o.bba_colors, right);
    ImGui::EndDisabled();
    ImGui::EndDisabled();
}

// Los mods con mod.json: uno por fila, el de más prioridad arriba.
void mod_rows(App &app, float right) {
    std::vector<mods::Mod> &list = app.mods.catalog.mods;
    if (ImGui::Button("Abrir carpeta mods")) app.open_mods_folder();
    ImGui::SameLine();
    if (ImGui::Button("Actualizar lista")) app.load();
    ImGui::SameLine();
    ImGui::AlignTextToFramePadding();
    ImGui::TextColored(kDim, list.empty() ? "Soltá ahí la carpeta de un mod y actualizá la lista." : "Si dos mods cambian lo mismo, gana el de arriba.");
    for (const std::string &note : app.mods.catalog.notes) ImGui::TextColored(kBad, "%s", note.c_str());
    int move = 0;
    std::size_t moved = 0;
    bool changed = false;
    const float h = ImGui::GetFrameHeight(), tw = h * kToggleHeightRatio * kToggleWidthRatio, gap = ImGui::GetStyle().ItemSpacing.x;
    for (std::size_t i = 0; i < list.size(); ++i) {
        mods::Mod &m = list[i];
        const ModState state = mod_state(app.mods, i, app.options.renderer);
        const bool usable = state.kind != ModState::broken;
        ImGui::PushID(static_cast<int>(i));
        const float wrap = right - tw - (h + 4) * 2 - gap * 3;
        ImGui::BeginGroup();
        ImGui::PushTextWrapPos(wrap);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted((m.info.name + (m.info.version.empty() ? "" : "  " + m.info.version) + (m.info.category.empty() ? "" : "  ·  " + m.info.category)).c_str());
        const ImVec4 color = state.kind == ModState::ready ? kGood : state.kind == ModState::off ? kDim : state.kind == ModState::broken ? kBad : kGold;
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        ImGui::TextUnformatted((state.text + (m.enabled && usable && !m.info.online_safe ? "  ·  Apaga ONLINE" : "") + (usable && m.info.locks_1x ? "  ·  Resolución interna en 1x" : "")).c_str());
        ImGui::PopStyleColor();
        ImGui::PopTextWrapPos();
        ImGui::EndGroup();
        if (ImGui::IsItemHovered() && !m.info.description.empty()) {
            ImGui::BeginTooltip();
            ImGui::PushTextWrapPos(460);
            ImGui::TextUnformatted((m.info.description + "\n" + m.info.author + "  ·  mods/" + m.folder).c_str());
            ImGui::PopTextWrapPos();
            ImGui::EndTooltip();
        }
        if (usable) {
            ImGui::SameLine(right - tw - (h + 4) * 2 - gap * 2);
            ImGui::BeginDisabled(i == 0);
            if (ImGui::ArrowButton("##sube", ImGuiDir_Up)) move = -1, moved = i;
            ImGui::EndDisabled();
            ImGui::SameLine(0, 4);
            ImGui::BeginDisabled(i + 1 == list.size() || !list[i + 1].problem.empty());
            if (ImGui::ArrowButton("##baja", ImGuiDir_Down)) move = 1, moved = i;
            ImGui::EndDisabled();
            ImGui::SameLine(right - tw);
            changed = toggle("##usa", m.enabled) || changed;
        }
        ImGui::PopID();
    }
    if (move) move_mod(app.mods.catalog, moved, move);
    if (move || changed) app.save_mod_list();
}

void tab_audio(App &app, float right) {
    Options &o = app.options;
    toggle_row("Audio HD", "Mezcla de sonido de mayor calidad.", o.audio_hd, right);
    ImGui::Separator();
    mod_rows(app, right);
    if (app.folders.empty()) return;
    ImGui::Separator();
    ImGui::TextColored(kDim, "Carpetas sin mod.json (formato de la v0.9):");
    bool has_textures = false;
    std::string others;
    for (const std::string &name : app.folders) {
        std::string l = name;
        for (char &c : l) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (l == kTexturesMod) has_textures = true;
        else others += (others.empty() ? "" : ", ") + name;
    }
    ImGui::BeginDisabled(!has_textures);
    toggle_row("Texturas personalizadas", has_textures ? "Usa las imágenes de la carpeta mods/textures." : "No hay una carpeta mods/textures.", o.textures, right);
    ImGui::EndDisabled();
    ImGui::Separator();
    const std::string found = others.empty() ? std::string("No hay otros mods en la carpeta mods.") : "Encontrados: " + others;
    ImGui::BeginDisabled(others.empty());
    toggle_row("Audio y subtítulos personalizados", found.c_str(), o.mods, right);
    ImGui::EndDisabled();
}

void tab_controls(App &app, float right) {
    Options &o = app.options;
    // El mando
    std::string pad;
    for (int i = 0; i < SDL_NumJoysticks() && pad.empty(); ++i)
        if (SDL_IsGameController(i)) {
            const char *name = SDL_GameControllerNameForIndex(i);
            pad = name && *name ? name : "Mando";
        }
    const ImVec2 at = ImGui::GetCursorScreenPos();
    const float h = ImGui::GetFrameHeight();
    ImGui::GetWindowDrawList()->AddCircleFilled(ImVec2(at.x + 7, at.y + h * 0.5f), 6, ImGui::GetColorU32(pad.empty() ? kDim : kGood));
    ImGui::SetCursorScreenPos(ImVec2(at.x + 22, at.y));
    ImGui::AlignTextToFramePadding();
    if (pad.empty()) ImGui::TextColored(kDim, "Sin mando conectado: el jugador 1 usa el teclado.");
    else ImGui::Text("Mando conectado: %s", pad.c_str());
    toggle_row("Jugador 2 en teclado", "Con un mando conectado, el mando es el jugador 1 y el teclado, el jugador 2.", o.keyboard_p2, right);
    ImGui::Separator();

    // Las teclas, en dos tablas de ocho
    // MOD-HOOK: las tablas indexan kButtons de 0 a 2 * kKeysPerColumn - 1; si cambia la cantidad de botones hay que ajustar esto.
    const float half = (right - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
    for (int part = 0; part < 2; ++part) {
        if (part) ImGui::SameLine();
        ImGui::PushID(part);
        if (ImGui::BeginTable("teclas", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH, ImVec2(half, 0))) {
            ImGui::TableSetupColumn("Botón", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Tecla", ImGuiTableColumnFlags_WidthFixed, 150);
            for (int i = part * kKeysPerColumn; i < part * kKeysPerColumn + kKeysPerColumn; ++i) {
                const KeyButton &b = kButtons[i];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::TextUnformatted(b.label);
                ImGui::TableNextColumn();
                const bool waiting = app.capturing == b.id;
                const std::string text = waiting ? "Pulsá una tecla…" : key_of(o, b.id);
                ImGui::PushID(b.id);
                if (waiting) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.80f, 0.60f, 0.20f, 1)), ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.08f, 0.07f, 0.05f, 1));
                if (ImGui::Button(text.c_str(), ImVec2(-1, 0))) app.capturing = waiting ? std::string() : b.id, app.key_message.clear();
                if (waiting) ImGui::PopStyleColor(2);
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
        ImGui::PopID();
    }
    if (!app.key_message.empty()) ImGui::TextColored(kBad, "%s", app.key_message.c_str());
    else ImGui::TextColored(kDim, "Palanca izquierda: W A S D. Hacé clic en una tecla para cambiarla (Escape cancela).");
    ImGui::BeginDisabled(o.keys.empty());
    if (ImGui::Button("Restablecer teclas")) o.keys.clear(), app.capturing.clear();
    ImGui::EndDisabled();
}

void draw_main(App &app) {
    const ImVec2 size = ImGui::GetWindowSize();
    const ImGuiStyle &st = ImGui::GetStyle();
    ImGui::PushFont(g_big);
    ImGui::TextColored(kGold, "SAINT SEIYA");
    ImGui::PopFont();
    ImGui::SameLine();
    ImGui::PushFont(g_mid);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 14);
    ImGui::TextUnformatted("The Sanctuary");
    ImGui::PopFont();

    const float play_h = 64, inner = size.x - st.WindowPadding.x * 2;
    const float body_h = size.y - ImGui::GetCursorPosY() - play_h - st.WindowPadding.y - st.ItemSpacing.y * 2;
    if (ImGui::BeginChild("cuerpo", ImVec2(inner, body_h), ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground)) {
        // MOD-HOOK: pestañas de la pantalla principal y su orden; cada una dibuja con una función tab_*.
        if (ImGui::BeginTabBar("pestanas")) {
            const float right = inner - 8 - st.ScrollbarSize;  // lugar para la barra: sin esto tapa los botones
            if (ImGui::BeginTabItem("  Video  ")) {
                ImGui::Dummy(ImVec2(0, 4));
                tab_video(app, right);
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("  Gráficos mejorados  ")) {
                ImGui::Dummy(ImVec2(0, 4));
                tab_look(app, right);
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("  Audio y Mods  ")) {
                ImGui::Dummy(ImVec2(0, 4));
                tab_audio(app, right);
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("  Controles  ")) {
                ImGui::Dummy(ImVec2(0, 4));
                tab_controls(app, right);
                ImGui::EndTabItem();
            } else if (!app.capturing.empty()) {
                app.capturing.clear();
            }
            ImGui::EndTabBar();
        }
    }
    ImGui::EndChild();

    if (!app.notice.empty()) {
        ImGui::SetCursorPosY(size.y - play_h - st.WindowPadding.y - ImGui::GetTextLineHeight() - 8);
        ImGui::TextColored(kBad, "%s", app.notice.c_str());
    }
    ImGui::SetCursorPosY(size.y - play_h - st.WindowPadding.y);
    ImGui::PushFont(g_mid);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.80f, 0.60f, 0.20f, 1));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.88f, 0.68f, 0.26f, 1));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.72f, 0.54f, 0.18f, 1));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.08f, 0.07f, 0.05f, 1));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 12);
    if (ImGui::Button("JUGAR", ImVec2(inner, play_h))) app.play();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(4);
    ImGui::PopFont();
}

// Sin ventana: lo mismo que el botón de la primera vez, con el avance en la salida estándar.
int install_without_window(const fs::path &home, const std::string &iso) {
    App app;
    app.home = home;
    app.start_install(iso);
    if (app.screen != Screen::installing) return std::printf("error: %s\n", app.problem.c_str()), 1;
    int shown = -1;
    for (;;) {
        const bool done = app.follow_install();
        if (app.percent != shown && app.percent % 10 == 0) std::printf("avance: %d %%\n", shown = app.percent), std::fflush(stdout);
        if (done) break;
        SDL_Delay(kChildPollMs);
    }
    if (app.screen != Screen::main) return std::printf("error: %s\n", app.problem.c_str()), 1;
    std::printf("instalado%s\n", app.verified ? " (sha256, sha1 y md5 verificados)" : "");
    return 0;
}

}  // namespace

int main(int argc, char **argv) {
    const fs::path home = program_folder();
    if (argc == 3 && std::strcmp(argv[1], "--install") == 0) return install_without_window(home, argv[2]);

    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    // MOD-HOOK: tamaño inicial de la ventana (px); el mínimo se fija más abajo.
    SDL_Window *window = SDL_CreateWindow(kWindowTitle.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 900, 700, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_Renderer *renderer = window ? SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED) : nullptr;
    if (!renderer && window) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, kTitle, SDL_GetError(), window);
        return 1;
    }
    SDL_SetWindowMinimumSize(window, 820, 580);
    SDL_Rect room{};  // en una pantalla chica, que entre entera: abajo esta el boton de jugar
    int top = 0, left = 0, bottom = 0, right = 0;
    SDL_GetWindowBordersSize(window, &top, &left, &bottom, &right);
    if (SDL_GetDisplayUsableBounds(SDL_GetWindowDisplayIndex(window), &room) == 0 && (room.w < 900 + left + right || room.h < 700 + top + bottom)) {
        const int w = std::max(820, std::min(900, room.w - left - right)), h = std::max(580, std::min(700, room.h - top - bottom));
        SDL_SetWindowSize(window, w, h);
        SDL_SetWindowPosition(window, room.x + left + std::max(0, room.w - left - right - w) / 2, room.y + top + std::max(0, room.h - top - bottom - h) / 2);
    }
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    setup_style();
    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    App app;
    app.home = home;
    app.window = window;
    if (installed(home)) app.screen = Screen::main, app.load();

    for (bool quit = false; !quit;) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT && !app.playing) quit = true;
            if (e.type == SDL_DROPFILE) {
                if (app.screen == Screen::setup) app.start_install(e.drop.file);
                SDL_free(e.drop.file);
                continue;
            }
            if (e.type == SDL_KEYDOWN && !app.capturing.empty()) {  // la tecla va al botón, no a la interfaz
                const std::string name = SDL_GetScancodeName(e.key.keysym.scancode);
                if (e.key.keysym.scancode == SDL_SCANCODE_ESCAPE) app.capturing.clear();
                else if (!name.empty() && assign_key(app.options, app.capturing, name)) app.capturing.clear(), app.key_message.clear();
                else app.key_message = "«" + name + "» la usa el juego para otra cosa; elegí otra tecla.";
                continue;
            }
            if (e.type == SDL_KEYUP && !app.capturing.empty()) continue;
            ImGui_ImplSDL2_ProcessEvent(&e);
        }
        if (app.playing) {
            app.follow_game();
            SDL_Delay(kChildPollMs);
            continue;
        }
        if (app.screen == Screen::installing) app.follow_install();
        if (app.screen == Screen::main && app.options != app.saved) app.save();

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        const ImGuiViewport *view = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(view->WorkPos);
        ImGui::SetNextWindowSize(view->WorkSize);
        ImGui::Begin("##launcher", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus);
        switch (app.screen) {
            case Screen::setup: draw_setup(app); break;
            case Screen::installing: draw_installing(app); break;
            case Screen::main: draw_main(app); break;
        }
        ImGui::End();
        ImGui::Render();
        SDL_SetRenderDrawColor(renderer, 19, 20, 26, 255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
        if (app.screen != Screen::installing && !(SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS)) SDL_Delay(30);  // sin foco, liviano
    }
    if (app.screen == Screen::installing) app.child.stop();
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
