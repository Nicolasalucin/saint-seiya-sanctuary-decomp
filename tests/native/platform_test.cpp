// Lo de src/platform que no necesita ventana ni mando.
#include "app/settings.hpp"
#include "check.hpp"
#include "platform/entry.hpp"
#include "platform/platform.hpp"

#include <algorithm>

int platform_main(int, char **) {
    using namespace platform;
    CHECK(parse_backend("auto") == Backend::automatic && parse_backend("opengl") == Backend::opengl && parse_backend("gdi") == Backend::gdi && parse_backend("gl1") == Backend::gl1);
    CHECK(parse_backend("vulkan") == Backend::vulkan && parse_backend("d3d12") == Backend::dx12 && parse_backend("gl") == Backend::opengl);
    CHECK(!parse_backend("metal") && !parse_backend(""));
    CHECK(axis_byte(0) == 0x80 && axis_byte(3500) == 0x80 && axis_byte(-3500) == 0x80);
    CHECK(axis_byte(32767) == 0xFF && axis_byte(-32768) == 0x00);
    CHECK(axis_byte(3600) == 0x80 && axis_byte(18133) == 0xC0 && axis_byte(-18133) == 0x40);
    for (int v = -32768; v < 32767; ++v)
        if (axis_byte(v) > axis_byte(v + 1)) CHECK(!"axis_byte tiene que crecer");
    // Opciones: ida y vuelta, y lo que no se entiende no cambia nada.
    for (const bool full : {true, false})
        for (const app::Aspect aspect : {app::Aspect::wide, app::Aspect::classic})
            for (const app::Menus menus : {app::Menus::fill, app::Menus::classic})
                for (const Backend backend : {Backend::automatic, Backend::opengl, Backend::vulkan, Backend::dx12, Backend::gdi, Backend::gl1}) {
                    std::vector<std::string> problems;
                    const app::Settings s{full, aspect, menus, backend};
                    CHECK(app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
                }
    std::vector<std::string> problems;
    CHECK((app::parse_settings("", problems) == app::Settings{true, app::Aspect::wide, app::Menus::fill, Backend::automatic}) && problems.empty());
    const app::Settings odd = app::parse_settings("pantalla=ventana\r\n aspecto = 21:9\nvolumen = 3\nmenus = 16:9\n# nota\naspecto\n", problems);
    CHECK(!odd.fullscreen && odd.aspect == app::Aspect::wide && odd.menus == app::Menus::fill && problems.size() == 4);
    // Un ini de antes de que existiera la opción de los menús.
    problems.clear();
    CHECK((app::parse_settings("pantalla = ventana\naspecto = 4:3\ngraficos = auto\n", problems) == app::Settings{false, app::Aspect::classic, app::Menus::fill, Backend::automatic}) && problems.empty());
    // Interpolación y límite de FPS (Etapa 1).
    for (const bool smooth : {true, false})
        for (const char *name : {"vsync", "50", "60", "120", "144", "ilimitado"}) {
            app::Settings s;
            s.interpolation = smooth, s.limit = *app::parse_limit(name);
            problems.clear();
            CHECK(app::limit_name(s.limit) == std::string(name) && app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
        }
    problems.clear();
    CHECK(app::parse_settings("limite_fps = 75\ninterpolacion = quizas\n", problems) == app::Settings{} && problems.size() == 2);
    for (const char *name : {"1x", "1.5x", "2x", "3x", "4x"}) {
        app::Settings s;
        s.scale = *app::parse_scale(name);
        problems.clear();
        CHECK(app::scale_name(s.scale) == std::string(name) && app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
    }
    CHECK(!app::parse_scale("5x") && app::scale_code(app::Scale::x1) == 1 && app::scale_code(app::Scale::x1_5) == 21 && app::scale_code(app::Scale::x2) == 2 &&
          app::scale_code(app::Scale::x3) == 3 && app::scale_code(app::Scale::x4) == 4);
    // Lo que arma launcher.exe: contador, audio HD, segundo jugador en teclado y teclas del jugador 1 (nombres de SDL).
    {
        app::Settings s;
        s.fps_counter = s.audio_hd = s.light_particles = s.keyboard_p2 = true;
        s.keys = {{"cruz", "Space"}, {"start", "Escape"}};
        problems.clear();
        CHECK(app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
        problems.clear();
        const app::Settings bad = app::parse_settings("tecla_cruz = NoExiste\ntecla_volar = K\ncontador_fps = tal vez\n", problems);
        CHECK(bad == app::Settings{} && problems.size() == 3);
        CHECK(platform::key_button("cruz") == 4 && platform::key_button("volar") == -1 && platform::known_key("Left Shift") && !platform::known_key(""));
    }
    // Graficos mejorados: apagado de fabrica, cada interruptor por su lado, y lo que se le pide al runtime.
    {
        CHECK(app::armor_switches(app::Settings{}).empty());
        for (int bits = 1; bits < 8; ++bits) {
            app::Settings s;
            s.armor_sheen = bits & 1, s.armor_damage = bits & 2, s.blood = bits & 4, s.armor_sheen_percent = 35, s.armor_damage_percent = 60;
            problems.clear();
            CHECK(app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
            std::map<std::string, std::string> set;
            for (const auto &[name, value] : app::armor_switches(s)) set[name] = value;
            CHECK(set["PS2_GPU_HW"] == "1" && set.count("PS2_ARMOR_SHEEN") == (bits & 1 ? 1u : 0u) && set.count("PS2_ARMOR_DAMAGE") == (bits & 2 ? 1u : 0u) && set.count("PS2_BBA_BLOOD") == (bits & 4 ? 1u : 0u));
            CHECK(set["PS2_ARMOR_FINE"] == "1" && set.count("PS2_ARMOR_DAMAGE_AMOUNT") == set.count("PS2_ARMOR_DAMAGE") && (!(bits & 2) || set["PS2_ARMOR_DAMAGE_AMOUNT"] == "60"));
            CHECK(set.count("PS2_ARMOR_SHEEN_AMOUNT") == set.count("PS2_ARMOR_SHEEN") && (!(bits & 1) || set["PS2_ARMOR_SHEEN_AMOUNT"] == "35"));
        }
        // Mezcla en placa: apagada de fabrica, y sola no enciende nada (PS2 fiel queda igual).
        app::Settings mix;
        CHECK(!mix.card_mix);
        mix.card_mix = true;
        CHECK(app::armor_switches(mix).empty());
        mix.armor_sheen = true;
        problems.clear();
        CHECK(app::parse_settings(app::settings_text(mix), problems) == mix && problems.empty());
        const auto asked = [](const app::Settings &s) { return std::ranges::count(app::armor_switches(s), std::pair<std::string, std::string>("PS2_INTERP_GPU", "1")); };
        CHECK(asked(mix) == 1);
        mix.card_mix = false;
        CHECK(asked(mix) == 0);
        problems.clear();
        CHECK(app::parse_settings("brillo_intensidad = 101\ndanio_intensidad = x\nbrillo_armaduras = 1\nsangre =\n", problems) == app::Settings{} && problems.size() == 4);
        CHECK(app::parse_percent("0") == 0u && app::parse_percent("100") == 100u && !app::parse_percent("-1") && !app::parse_percent("5%"));
    }
    // La imagen: nítida por omisión (también en un ini de antes de la opción), y los bits de ps2/video.hpp.
    CHECK(app::Settings{}.look == app::Look::sharp && app::look_code(app::Look::sharp) == 4 && app::look_code(app::Look::pixels) == 0 && app::look_code(app::Look::soft) == 2);
    for (const char *name : {"nitida", "pixeles", "suave"}) {
        app::Settings s;
        s.look = *app::parse_look(name);
        problems.clear();
        CHECK(app::look_name(s.look) == std::string(name) && app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
    }
    CHECK(!app::parse_look("sharp") && app::next_look(app::Look::soft) == app::Look::sharp && app::next_look(app::Look::sharp) == app::Look::pixels);
    // La sala: puerto, retraso y direccion.
    CHECK(app::parse_port("1") == 1 && app::parse_port("65535") == 65535);
    for (const char *bad : {"", "0", "65536", "-1", "47201x", "99999999999999999999"}) CHECK(!app::parse_port(bad));
    CHECK(app::parse_delay("auto") && !*app::parse_delay("auto") && **app::parse_delay("0") == 0 && **app::parse_delay("8") == 8);
    for (const char *bad : {"", "9", "12", "-1", "2 cuadros"}) CHECK(!app::parse_delay(bad));
    for (const bool fixed : {false, true}) {
        app::Settings s;
        s.online_port = 5000, s.online_address = "192.168.0.7:5001";
        if (fixed) s.online_delay = 3;
        problems.clear();
        CHECK(app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
    }
    problems.clear();
    CHECK(app::parse_settings("online_puerto = 0\nonline_retraso = 40\nonline_direccion =\n", problems) == app::Settings{} && problems.size() == 3);
    // Los mods: nombres de carpetas, en orden de prioridad.
    {
        app::Settings s;
        s.mods = {"DoblajeLatino", "Texturas HD"};
        problems.clear();
        CHECK(app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
        CHECK(app::parse_settings("mods =\n", problems).mods.empty() && problems.empty());
        CHECK((app::parse_settings("mods = Uno, ../fuera\n", problems).mods == std::vector<std::string>{"Uno"}) && problems.size() == 1);
    }
    CHECK(app::next_limit(app::Limit::vsync) == app::Limit::fps50 && app::next_limit(app::Limit::unlimited) == app::Limit::vsync);
    CHECK(app::limit_rate(app::Limit::vsync, 75) == 75 && app::limit_rate(app::Limit::vsync, 0) == 60 && app::limit_rate(app::Limit::fps144, 60) == 144 && app::limit_rate(app::Limit::unlimited, 60) == 0);
    const auto near = [](float a, float b) { return a > b - 1e-4f && a < b + 1e-4f; };
    CHECK(near(app::picture_aspect(app::Aspect::wide, 1920, 1080), 16 / 9.0f) && near(app::picture_aspect(app::Aspect::wide, 1920, 1200), 1.6f));
    CHECK(near(app::picture_aspect(app::Aspect::wide, 640, 480), 4 / 3.0f) && near(app::picture_aspect(app::Aspect::wide, 600, 900), 4 / 3.0f));
    CHECK(near(app::picture_aspect(app::Aspect::wide, 5120, 1440), 21 / 9.0f) && near(app::picture_aspect(app::Aspect::wide, 0, 0), 4 / 3.0f));
    CHECK(near(app::picture_aspect(app::Aspect::classic, 1920, 1080), 4 / 3.0f));
    const double from = seconds();
    sleep_until(from + 0.02);
    const double slept = seconds() - from;
    CHECK(slept >= 0.02 && slept < 0.2);
    sleep_until(from);  // ya pasó: vuelve enseguida
    CHECK(seconds() - from < 0.25);
    CHECK(std::filesystem::is_directory(program_folder()));
    return finish();
}
