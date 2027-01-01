// Lo de src/platform que no necesita ventana ni mando.
#include "app/fps_goal.hpp"
#include "platform/sound_queue.hpp"
#include "app/pacer.hpp"
#include "app/saving_advice.hpp"
#include "app/settings.hpp"
#include "check.hpp"
#include "platform/entry.hpp"
#include "platform/platform.hpp"

#include <algorithm>
#include <cmath>

namespace {

// El regulador del ritmo con equipos inventados: cada refresco cuesta `cost` segundos de trabajo.
void the_pace() {
    constexpr double kPeriod = 0.02;
    struct Device {
        app::Pacer pacer;
        double now = 1;
        app::Pacer::Step last;
        void run(double cost, int refreshes, int most) {
            for (int i = 0; i < refreshes; ++i) now += cost, last = pacer.step(now, kPeriod, most), now = std::max(now, last.until);
        }
    };
    Device fast;
    fast.run(0.019, 1, 4);
    const double from = fast.now;
    fast.run(0.019, 500, 4);
    CHECK(fast.last.follow == 0 && std::abs(fast.now - from - 500 * kPeriod) < 1e-6);  // llega: nunca saltea y un refresco dura lo que dura
    fast.run(0.5, 1, 4);
    CHECK(fast.last.follow == 0 && fast.last.late == 0);           // una carga: se cuenta desde ahi, sin correr despues
    const double after = fast.now;
    fast.run(0.005, 100, 4);
    CHECK(fast.last.follow == 0 && std::abs(fast.now - after - 100 * kPeriod) < 1e-6);
    Device off;
    off.run(0.045, 300, 0);
    CHECK(off.last.follow == 0 && off.last.late == 0);  // con «Saltear imagenes: No» va lento y no se acumula nada
    Device slow;
    slow.run(0.045, 3, 4);
    CHECK(slow.last.follow == 0);  // un par de refrescos tarde no alcanzan
    slow.run(0.045, 60, 4);
    double least = 99;
    int follow = 99;
    for (int i = 0; i < 400; ++i) slow.run(i % 4 == 0 ? 0.09 : 0.005, 1, 4), least = std::min(least, slow.last.late), follow = std::min(follow, slow.last.follow);
    CHECK(follow == 4 && least > 0.5);  // no llega nunca: el atraso no se borra, asi que no vuelve a hacer todas las imagenes
    slow.run(0.005, 12, 4);
    CHECK(slow.last.follow == 4 && slow.last.late < 0.5);  // aflojo: alcanza al reloj en unos refrescos
    slow.run(0.005, 260, 4);
    CHECK(slow.last.follow == 0);                          // y a los cinco segundos vuelve a lo normal
    // Equipos que no llegan por poco: sin saltear van a 42, 45 y 48 pasos por segundo; salteando les sobra un poco. Antes quedaban en camara lenta para siempre.
    for (const double cost : {1 / 42.0, 1 / 45.0, 1 / 48.0}) {
        Device near;
        near.run(cost, 300, 0);
        CHECK(near.last.follow == 0);
        bool held = false;  // como Follow: el juego espera desde un refresco de atraso hasta quedar a menos de medio
        int steps = 0, kept = 0;
        const auto play = [&](double seconds) {
            for (const double begin = near.now; near.now < begin + seconds; ++steps) {
                held = near.last.follow && near.last.late >= (held ? 0.5 : 1.0);
                near.run(held ? 0.012 : cost, 1, 4);
                kept += near.last.follow == 4;
            }
        };
        play(8);
        CHECK(near.last.follow == 4);
        steps = kept = 0;
        play(20);
        CHECK(std::abs(steps - 1000) <= 2 && kept == steps);  // a su velocidad, y sin ir y venir
    }
    // Un tiron cada dos segundos y medio (una carga, una pausa del telefono) no es un equipo lento.
    Device hiccup;
    for (int i = 0; i < 12; ++i) {
        hiccup.run(0.2, 1, 4), hiccup.run(0.005, 125, 4);
        CHECK(hiccup.last.follow == 0);
    }
}

}  // namespace

// Un tiron mas largo que lo que hay en cola: antes, un chasquido por tramo hasta alcanzar el reloj; ahora, un silencio.
static void the_sound_queue() {
    using platform::SoundQueue;
    using Do = SoundQueue::Do;
    // Un equipo con una cola de verdad: suena 1 ms por ms. `speed`: cuanto sonido hace el juego por ms.
    struct Device {
        SoundQueue queue;
        double waiting = 0, silent = 0;
        int drops = 0;
        void pass(double ms) { silent += std::max(0.0, ms - waiting), waiting = std::max(0.0, waiting - ms); }
        void give(double ms) {
            const double held = queue.held_ms();
            const Do what = queue.take(waiting, ms);
            if (what == Do::Play) waiting += held + ms;
            drops += what == Do::Drop;
        }
    };
    Device even;
    for (int i = 0; i < 3; ++i) even.give(20);
    for (int i = 0; i < 1000; ++i) even.pass(20), even.give(20);
    CHECK(even.queue.dry() == 0 && even.silent == 0 && even.drops == 0 && std::abs(even.waiting - 60) < 1e-6);  // si el juego va a su paso no se toca nada
    Device stuck = even;
    stuck.pass(150);  // se trabo 150 ms con 60 en cola
    for (int i = 0; i < 50; ++i) stuck.give(20), stuck.pass(20);
    CHECK(stuck.queue.dry() == 1 && std::abs(stuck.silent - 130) < 1e-6 && stuck.queue.held_ms() == 0);  // los 90 que faltaron y los 40 de juntar: una sola vez
    Device slow;  // un equipo que no llega: hace 18 ms de sonido cada 20
    for (int i = 0; i < 1000; ++i) slow.give(18), slow.pass(20);
    CHECK(slow.queue.dry() < 50 && slow.queue.dry() > 10);  // antes, mil
    Device ahead;
    for (int i = 0; i < 100; ++i) ahead.give(20);
    CHECK(ahead.waiting >= SoundQueue::kMostMs && ahead.waiting < SoundQueue::kMostMs + 20 && ahead.drops > 80 && ahead.queue.dry() == 0);  // adelantado: se tira, no se atrasa
    SoundQueue first;
    CHECK(first.take(0, 20) == Do::Play && first.dry() == 0);  // lo primero que suena no es un corte
    CHECK(first.take(0, 100) == Do::Play && first.dry() == 1 && first.held_ms() == 0);  // un tramo largo alcanza solo
}

static void windows() {  // la ventana entra en la pantalla sin perder la proporcion
    using platform::WindowSize;
    using platform::fit_window;
    CHECK((fit_window({1280, 720}, {1904, 1001}) == WindowSize{1280, 720}));  // en 1080p entra: queda como se pidio
    CHECK((fit_window({1280, 720}, {1264, 633}) == WindowSize{1120, 630}));   // pantalla de 1280x720 con barra de tareas
    CHECK((fit_window({1280, 720}, {1350, 689}) == WindowSize{1216, 684}));   // 1366x768
    CHECK((fit_window({960, 720}, {1264, 633}) == WindowSize{844, 633}));     // 4:3
    CHECK((fit_window({1280, 720}, {0, 0}) == WindowSize{1280, 720}));        // sin dato de la pantalla
    CHECK((fit_window({1280, 720}, {10, 5}) == WindowSize{1280, 720}));       // una pantalla imposible
    for (int w = 320; w < 2000; w += 37)
        for (int h = 200; h < 1400; h += 41) {
            const WindowSize s = fit_window({1280, 720}, {w, h});
            CHECK(s.width * 9 == s.height * 16 && s.width <= 1280 && s.width <= w && s.height <= h);
        }
}

int platform_main(int, char **) {
    the_sound_queue();
    windows();
    using namespace platform;
    the_pace();
    CHECK(app::most_refreshes("", true) == 6 && app::most_refreshes("", false) == 0 && app::most_refreshes("0", true) == 0 && app::most_refreshes("3", false) == 3 && app::most_refreshes("99", true) == 8);
    CHECK(parse_backend("auto") == Backend::automatic && parse_backend("opengl") == Backend::opengl && parse_backend("gdi") == Backend::gdi && parse_backend("gl1") == Backend::gl1 && parse_backend("gl2") == Backend::gl2);
    CHECK(parse_backend("vulkan") == Backend::vulkan && parse_backend("d3d12") == Backend::dx12 && parse_backend("gl") == Backend::opengl);
    CHECK(!parse_backend("metal") && !parse_backend(""));
    CHECK(axis_byte(0) == 0x80 && axis_byte(3500) == 0x80 && axis_byte(-3500) == 0x80);
    CHECK(axis_byte(32767) == 0xFF && axis_byte(-32768) == 0x00);
    CHECK(axis_byte(3600) == 0x80 && axis_byte(18133) == 0xC0 && axis_byte(-18133) == 0x40);
    for (int v = -32768; v < 32767; ++v)
        if (axis_byte(v) > axis_byte(v + 1)) CHECK(!"axis_byte tiene que crecer");
    // Opciones: ida y vuelta, y lo que no se entiende no cambia nada.
    for (const bool full : {true, false})
        for (const app::Aspect aspect : {app::Aspect::wide, app::Aspect::classic, app::Aspect::fit})
            for (const app::Menus menus : {app::Menus::fill, app::Menus::classic})
                for (const Backend backend : {Backend::automatic, Backend::opengl, Backend::vulkan, Backend::dx12, Backend::gdi, Backend::gl1, Backend::gl2}) {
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
    // fps_objetivo: el ini, y que `auto` solo baja en telefonos, con OpenGL y sin placa.
    for (const char *name : {"auto", "60", "50", "25"}) {
        app::Settings s;
        s.goal = *app::parse_goal(name);
        problems.clear();
        CHECK(app::goal_name(s.goal) == std::string(name) && app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
    }
    problems.clear();
    CHECK(app::parse_settings("fps_objetivo = 30\n", problems).goal == app::Goal::automatic && problems.size() == 1 && app::Settings{}.goal == app::Goal::automatic);
    for (const char *const name : {"auto", "no", "medio", "maximo"}) {  // ahorro
        app::Settings s;
        s.saving = *app::parse_saving(name);
        problems.clear();
        CHECK(app::saving_name(s.saving) == std::string(name) && app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
    }
    CHECK(!app::parse_saving("mucho") && app::Settings{}.saving == app::Saving::automatic);
    CHECK(app::particles_with(app::Saving::medium, app::Particles::automatic) == app::Particles::fewer && app::particles_with(app::Saving::most, app::Particles::automatic) == app::Particles::few);
    CHECK(app::particles_with(app::Saving::most, app::Particles::all) == app::Particles::all && app::particles_with(app::Saving::automatic, app::Particles::automatic) == app::Particles::automatic);
    CHECK(app::goal_with(app::Saving::most, app::Goal::automatic) == app::Goal::fps25 && app::goal_with(app::Saving::most, app::Goal::fps50) == app::Goal::fps50);
    CHECK(app::goal_with(app::Saving::medium, app::Goal::automatic) == app::Goal::automatic);
    {  // la recomendacion: solo con 20 segundos de pelea, y nunca si anduvo fluida o ya se ahorra todo
        const auto after = [](double seconds, double shown, double speed, int level) {
            app::SavingAdvice a;
            for (double t = 0; t < seconds; t += 5) a.look(5, shown, speed);
            return a.text(level);
        };
        CHECK(after(15, 12, 0.8, 0).empty() && after(20, 12, 0.8, 0) == "sugerido = medio\nimagenes = 12\n" && after(20, 12, 0.8, 1) == "sugerido = maximo\nimagenes = 12\n");
        CHECK(after(60, 12, 0.8, 2).empty() && after(60, 25, 1, 0).empty() && after(60, 50, 0.99, 1).empty());
        CHECK(after(60, 40, 0.9, 0) == "sugerido = medio\nimagenes = 40\n");  // muchas imagenes, pero el juego va lento
    }
    CHECK(app::goal_follows(app::Goal::automatic, "gl3", false) && app::goal_follows(app::Goal::automatic, "gles2", false) && app::goal_follows(app::Goal::automatic, "vulkan", true));
    CHECK((app::kPhone || (!app::goal_follows(app::Goal::automatic, "vulkan", false) && !app::goal_follows(app::Goal::automatic, "d3d12", false))) && !app::goal_follows(app::Goal::fps60, "gl2", false));
    {
        // Un equipo que da 35: baja a los 4 s, ni antes ni despues, y se queda (la placa no tiene lugar) los diez minutos siguientes.
        app::FpsGoal slow;
        int at = 0, changes = 0;
        for (int s = 1; s <= 600; ++s)
            if (slow.look({1, slow.light() ? 25.0 : 35.0, 17, true, false, false}, 50)) ++changes, at = at ? at : s;
        CHECK(at == 4 && changes == 1 && slow.light());
        // Uno que llega con tirones sueltos de uno o dos segundos no baja nunca; y una carga, con la imagen quieta medio minuto, tampoco cuenta.
        app::FpsGoal fine;
        changes = 0;
        for (int s = 1; s <= 600; ++s) changes += fine.look({1, s % 10 < 2 ? 30.0 : 56.0, 12, true, false, false}, 50);
        for (int s = 1; s <= 30; ++s) changes += fine.look({1, 1, 0, false, false, false}, 50);
        CHECK(!changes && !fine.light());
        // Con la placa libre vuelve a los 15 s. Si al volver no alcanza otra vez (el freno era otro), espera cada vez mas: en media hora, pocos cambios.
        app::FpsGoal tries;
        std::vector<int> when;
        for (int s = 1; s <= 1800; ++s)
            if (tries.look({1, tries.light() ? 25.0 : 35.0, 6, true, false, false}, 50)) when.push_back(s);
        CHECK(when.size() >= 4 && when[0] == 4 && when[1] == 19 && when[2] == 23 && when[3] == 53 && when.size() <= 18);
        // Con el juego atrasado contra el reloj no sube por mas que la placa este libre; al cambiar de escena si, para probar de nuevo.
        app::FpsGoal scene;
        for (int s = 1; s <= 200; ++s) scene.look({1, 20, 3, true, true, false}, 50);
        CHECK(scene.light() && scene.look({1, 20, 3, true, true, true}, 50) && !scene.light());
        // Las 25 son solo de la pelea: ni en los menus, ni en la carga que la arma (fase 0), ni en una partida ONLINE.
        CHECK(!app::fighting(false, 1) && !app::fighting(true, 0) && !app::fighting(true, 0x10000) && app::fighting(true, 1) && app::fighting(true, 2) && app::fighting(true, 4));
        CHECK(app::least_refreshes(true, true, false) == 2 && !app::least_refreshes(true, false, false) && !app::least_refreshes(true, true, true) && !app::least_refreshes(false, true, false));
        CHECK(app::most_pictures(true, true, false, false) == 25 && app::most_pictures(true, false, false, true) == 30 && app::most_pictures(false, true, false, false) == 50 && app::most_pictures(false, true, false, true) == 60);
        CHECK(app::most_pictures(false, false, true, false) == 50 && app::most_pictures(false, false, false, false) == 0);
        // Y nada de eso toca los pasos del juego: el reloj da los mismos con cualquier objetivo.
        app::Pacer pacer;
        double now = 0;
        int steps = 0;
        for (; now < 60; ++steps) now = std::max(now + 0.004, pacer.step(now, 0.02, 6).until);
        CHECK(std::abs(steps - 3000) <= 3);
        CHECK(app::lateness(0.2, true) == 1.0 && app::lateness(3.0, true) == 3.0 && app::lateness(0.2, false) == 0.2);
    }
    // Frecuencia: `auto` de fabrica, tambien con un ini que no la nombra; el ini manda en los dos sentidos y otro numero no vale.
    problems.clear();
    CHECK(app::Settings{}.hz == 0 && app::parse_settings("", problems).hz == 0 && app::parse_settings("pantalla = ventana\n", problems).hz == 0 && problems.empty());
    CHECK(app::parse_settings("frecuencia = 60\nfrecuencia = auto\n", problems) == app::Settings{} && app::parse_settings(app::settings_text({}), problems).hz == 0 && problems.empty());
    for (const std::uint32_t hz : {50u, 60u}) {
        app::Settings s;
        s.hz = hz;
        CHECK(app::parse_settings("frecuencia = " + std::to_string(hz) + "\n", problems).hz == hz && app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
    }
    CHECK(app::parse_settings("frecuencia = 59\n", problems).hz == 0 && problems.size() == 1);
    // Con `auto`, 60 solo en una PC donde native dibuja con Vulkan o Direct3D 12 y una placa; los OpenGL, los equipos sin placa y los otros dibujadores, a 50. Lo elegido manda siempre.
    for (const char *api : {"", "vulkan", "d3d12", "gl3", "gl2", "gl1", "gles3", "gles2", "gles1"})
        for (const bool by_processor : {false, true}) {
            const bool modern = !app::kPhone && !by_processor && (std::string_view(api) == "vulkan" || std::string_view(api) == "d3d12");
            CHECK(app::steps_per_second(0, api, by_processor) == (modern ? 60u : 50u) && app::steps_per_second(50, api, by_processor) == 50 && app::steps_per_second(60, api, by_processor) == 60);
        }
    // Un solo dibujador para el jugador: las claves de cuando habia dos se leen sin aviso, no cambian nada y no se vuelven a escribir. Un valor que nunca existio se avisa.
    problems.clear();
    CHECK(app::parse_settings("dibujador = clasico\ndibujador = nuevo\ndibujador = auto\nmezcla_en_placa = si\n", problems) == app::Settings{} && problems.empty());
    CHECK(app::settings_text({}).find("dibujador") == std::string::npos && app::settings_text({}).find("mezcla_en_placa") == std::string::npos);
    CHECK(app::parse_settings("dibujador = ref\n", problems) == app::Settings{} && problems.size() == 1);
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
        s.fps_counter = s.audio_hd = s.keyboard_p2 = true, s.particles = app::Particles::few;
        s.keys = {{"cruz", "Space"}, {"start", "Escape"}};
        problems.clear();
        CHECK(app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
        problems.clear();
        const app::Settings bad = app::parse_settings("tecla_cruz = NoExiste\ntecla_volar = K\ncontador_fps = tal vez\n", problems);
        CHECK(bad == app::Settings{} && problems.size() == 3);
        problems.clear();
        CHECK(app::parse_settings("efectos_ligeros = si\n", problems).particles == app::Particles::fewer && app::parse_settings("particulas = menos\n", problems).particles == app::Particles::fewer && problems.empty());
        CHECK(app::parse_settings("particulas = ninguna\n", problems).particles == app::Particles::automatic && problems.size() == 1);
        problems.clear();
        const app::Settings music = app::parse_settings("pista = disco:B25\nbgm_show_all = 1\nsaltar_imagenes = no\n", problems), plain = app::parse_settings("", problems);
        CHECK(music.track == "disco:B25" && music.all_tracks && !music.skip_pictures && plain.track == "escenario" && !plain.all_tracks && plain.skip_pictures && problems.empty());
        CHECK(app::parse_settings(app::settings_text(music), problems) == music && app::parse_settings("bgm_show_all = si\n", problems).all_tracks && !app::parse_settings("bgm_show_all = 0\n", problems).all_tracks && problems.empty());
        // Qué se le pide al dibujador: lo elegido siempre gana; `auto` mira la memoria solo en un teléfono y deja el resto a la placa.
        CHECK(app::Settings{}.particles == app::Particles::automatic && app::parse_particles("auto") == app::Particles::automatic && app::parse_particles("todas") == app::Particles::all && !app::parse_particles("0"));
        using std::string;
        CHECK(app::particles_variable(app::Particles::automatic, true, 1440) == string("1") && app::particles_variable(app::Particles::automatic, true, 3700) == string("auto"));
        CHECK(app::particles_variable(app::Particles::automatic, false, 1024) == string("auto") && app::particles_variable(app::Particles::automatic, true, 0) == string("auto"));
        CHECK(app::particles_variable(app::Particles::all, true, 1440) == string("0") && app::particles_variable(app::Particles::fewer, false, 32000) == string("1") && app::particles_variable(app::Particles::few, true, 8000) == string("2"));
        CHECK(platform::ram_mb() > 512);
        CHECK(platform::key_button("cruz") == 4 && platform::key_button("volar") == -1 && platform::known_key("Left Shift") && !platform::known_key(""));
    }
    // Graficos mejorados: apagado de fabrica, cada interruptor por su lado, y lo que se le pide al runtime.
    {
        CHECK(app::Settings{}.blood == 2 && app::armor_switches(app::Settings{}).empty() && app::armor_switches(app::Settings{}, true).empty());  // la sangre sola no enciende nada
        for (int bits = 1; bits < 8; ++bits) {
            app::Settings s;
            s.armor_sheen = bits & 1, s.armor_damage = bits & 2, s.blood = bits & 4 ? 1 : 0, s.armor_sheen_percent = 35, s.armor_damage_percent = 60;
            problems.clear();
            CHECK(app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
            std::map<std::string, std::string> set;
            for (const auto &[name, value] : app::armor_switches(s)) set[name] = value;
            if (!(bits & 3)) {
                CHECK(set.empty());
                continue;
            }
            CHECK(set["PS2_GPU_HW"] == "1" && set.count("PS2_ARMOR_SHEEN") == (bits & 1 ? 1u : 0u) && set.count("PS2_ARMOR_DAMAGE") == (bits & 2 ? 1u : 0u) && (bits & 4 ? set["PS2_BBA_BLOOD"] == "1" : !set.count("PS2_BBA_BLOOD")));
            CHECK(set["PS2_ARMOR_FINE"] == "1" && set.count("PS2_ARMOR_DAMAGE_AMOUNT") == set.count("PS2_ARMOR_DAMAGE") && (!(bits & 2) || set["PS2_ARMOR_DAMAGE_AMOUNT"] == "60"));
            CHECK(set.count("PS2_ARMOR_SHEEN_AMOUNT") == set.count("PS2_ARMOR_SHEEN") && (!(bits & 1) || set["PS2_ARMOR_SHEEN_AMOUNT"] == "35"));
        }
        // Con --renderer=native las armaduras se piden igual, pero no la forma de dibujar de los otros
        {
            app::Settings s;
            CHECK(app::armor_switches(s, true).empty());
            s.armor_sheen = s.armor_damage = true;
            std::map<std::string, std::string> set;
            for (const auto &[name, value] : app::armor_switches(s, true)) set[name] = value;
            CHECK(set["PS2_ARMOR_FINE"] == "1" && set["PS2_ARMOR_SHEEN"] == "1" && set["PS2_ARMOR_DAMAGE"] == "1" && set["PS2_BBA_BLOOD"] == "2");
            CHECK(!set.count("PS2_GPU_HW") && !set.count("PS2_NATIVE_RENDER") && !set.count("PS2_NATIVE_VIF") && !set.count("PS2_NATIVE_MALLAS") && !set.count("PS2_INTERP_GPU"));
        }
        // sangre = 0, 1 o 2, y los valores de antes; uno raro se avisa y queda el de fabrica
        for (const auto &[value, level] : {std::pair<const char *, std::uint32_t>{"0", 0}, {"1", 1}, {"2", 2}, {"no", 0}, {"si", 2}, {"sí", 2}}) {
            problems.clear();
            const app::Settings s = app::parse_settings(std::string("danio_armaduras = si\nsangre = ") + value + "\npista = azar\n", problems);
            CHECK(s.blood == level && s.armor_damage && s.track == "azar" && problems.empty());
            CHECK(app::settings_text(s).find("\nsangre = " + std::to_string(level) + "\n") != std::string::npos && app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
        }
        for (const char *value : {"3", "-1", "01", "mucha", ""}) {
            problems.clear();
            CHECK(app::parse_settings(std::string("sangre = ") + value + "\n", problems) == app::Settings{} && problems.size() == 1);
        }
        // Los colores del Big Bang Attack van con el brillo, prendidos de fabrica; al runtime se le dice solo cuando no van
        for (const bool sheen : {false, true})
            for (const bool colours : {false, true}) {
                app::Settings s;
                s.armor_sheen = sheen, s.armor_damage = true, s.bba_colors = colours;
                problems.clear();
                CHECK(app::parse_settings(app::settings_text(s), problems) == s && problems.empty());
                std::map<std::string, std::string> set;
                for (const auto &[name, value] : app::armor_switches(s, true)) set[name] = value;
                CHECK(sheen && !colours ? set["PS2_BBA_COLOURS"] == "0" : !set.count("PS2_BBA_COLOURS"));
            }
        CHECK(app::Settings{}.bba_colors && !app::parse_settings("bba_colores = no\n", problems).bba_colors);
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
    // auto: en la PC, lo mismo que 16:9; en un teléfono largo (20:9) suma los costados solo en la pelea, y uno casi cuadrado queda en 4:3
    CHECK(near(app::picture_aspect(app::Aspect::fit, 2400, 1080, true), 20 / 9.0f) && near(app::picture_aspect(app::Aspect::fit, 2400, 1080), app::kPhone ? 16 / 9.0f : 20 / 9.0f));
    CHECK(near(app::picture_aspect(app::Aspect::wide, 2400, 1080, true), app::kPhone ? 16 / 9.0f : 20 / 9.0f) && near(app::picture_aspect(app::Aspect::fit, 2208, 1840, true), 4 / 3.0f));
    const double from = seconds();
    sleep_until(from + 0.02);
    const double slept = seconds() - from;
    CHECK(slept >= 0.02 && slept < 0.2);
    sleep_until(from);  // ya pasó: vuelve enseguida
    CHECK(seconds() - from < 0.25);
    CHECK(std::filesystem::is_directory(program_folder()));
    return finish();
}
