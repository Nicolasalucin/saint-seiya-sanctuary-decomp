// Pruebas del núcleo del launcher, sin datos del juego: comillas, el ini que comparte con el juego, teclas, mods y la salida de la instalación.
#include <cstdio>
#include <filesystem>
#include <fstream>

#include "../src/core.h"

using namespace launcher;

static int failures = 0;
#define CHECK(cond)                                                               \
    do {                                                                          \
        if (!(cond)) {                                                            \
            std::fprintf(stderr, "FALLA %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++failures;                                                           \
        }                                                                         \
    } while (0)

static bool contains(const std::string &text, const std::string &part) { return text.find(part) != std::string::npos; }

int main() {
    // Comillas de Windows (CommandLineToArgvW)
    CHECK(quote_windows("abc") == "abc");
    CHECK(quote_windows("") == "\"\"");
    CHECK(quote_windows("a b") == "\"a b\"");
    CHECK(quote_windows("C:\\Juegos\\Saint Seiya\\") == "\"C:\\Juegos\\Saint Seiya\\\\\"");
    CHECK(quote_windows("di \"hola\"") == "\"di \\\"hola\\\"\"");
    CHECK(quote_posix("a'b") == "'a'\\''b'");

    // Opciones por omisión: las del juego
    const Options none = read_options("");
    CHECK(none.fullscreen && none.wide && none.scale == "1x" && none.sixty && !none.fps_counter && !none.audio_hd && none.particles == "auto" && none.textures && none.mods && !none.keyboard_p2 && none.keys.empty());

    // Un ini como el que escribe el juego, con líneas que el launcher no toca
    const std::string game_ini =
        "# Opciones de saintseiya.\r\npantalla = ventana\r\naspecto = 4:3\r\nmenus = clasico\r\ninterpolacion = si\r\nlimite_fps = vsync\r\nescala = 1.5x\r\n"
        "imagen = pixeles\r\nonline_puerto = 47999\r\nmods = DoblajeLatino\r\ncontador_fps = no\r\ntecla_cruz = Space\r\ntecla_circulo = L\r\n";
    Options o = read_options(game_ini);
    CHECK(!o.fullscreen && !o.wide && o.scale == "1.5x" && o.sixty && o.mods && !o.textures);
    CHECK(o.keys.size() == 1 && o.keys.at("cruz") == "Space");  // circulo = L es la de fábrica: no cuenta

    // Sin cambios: solo se reescribe la lista de mods (y las teclas, al final); vsync y 1.5x quedan como estaban
    const std::vector<std::string> folders = {"DoblajeLatino", "textures"};
    std::string out = write_options(game_ini, o, folders);
    CHECK(contains(out, "limite_fps = vsync\n") && contains(out, "escala = 1.5x\n") && contains(out, "imagen = pixeles\n") && contains(out, "online_puerto = 47999\n"));
    CHECK(contains(out, "mods = DoblajeLatino\n") && contains(out, "tecla_cruz = Space\n") && !contains(out, "tecla_circulo"));
    CHECK(contains(out, "# Opciones de saintseiya.\n") && !contains(out, "\r"));
    CHECK(read_options(out) == o);

    // Cambios: 50 FPS, 3x, 16:9, contador, audio HD, texturas, segundo jugador en teclado
    o.sixty = false, o.scale = "3x", o.wide = true, o.fps_counter = o.audio_hd = o.textures = o.keyboard_p2 = true, o.particles = "pocas";
    out = write_options(game_ini, o, folders);
    CHECK(contains(out, "interpolacion = no\n") && contains(out, "limite_fps = vsync\n") && contains(out, "escala = 3x\n") && contains(out, "aspecto = 16:9\n"));
    CHECK(contains(out, "contador_fps = si\n") && contains(out, "audio_hd = si\n") && contains(out, "particulas = pocas\n") && contains(out, "teclado_2p = si\n"));
    CHECK(contains(out, "mods = DoblajeLatino, textures\n"));
    CHECK(read_options(out) == o);
    CHECK(read_options("").skip_pictures && !read_options("saltar_imagenes = no\n").skip_pictures && read_options("saltar_imagenes = quizas\n").skip_pictures);
    {
        // Lo que el launcher no conoce o no toca queda como estaba: la pista que se eligió en el juego, por ejemplo.
        const std::string before = "pista = mi-mod:Tema 1\nsaltar_imagenes = auto\nonline_retraso = 4\n";
        Options slow = read_options(before);
        slow.skip_pictures = false;
        const std::string after = write_options(before, slow, {});
        CHECK(contains(after, "pista = mi-mod:Tema 1\n") && contains(after, "saltar_imagenes = no\n") && contains(after, "online_retraso = 4\n") && !read_options(after).skip_pictures);
    }
    CHECK(read_options("").goal == "auto" && read_options("fps_objetivo = 25\n").goal == "25" && read_options("fps_objetivo = 30\n").goal == "auto");
    {
        Options light = read_options("fps_objetivo = auto\npista = azar\n");
        light.goal = "25";
        const std::string after = write_options("fps_objetivo = auto\npista = azar\n", light, {});
        CHECK(contains(after, "fps_objetivo = 25\n") && contains(after, "pista = azar\n") && read_options(after).goal == "25");
    }
    CHECK(read_options("").saving == "auto" && read_options("ahorro = medio\n").saving == "medio" && read_options("ahorro = mucho\n").saving == "auto");
    {
        Options old = read_options("ahorro = auto\npista = azar\n");
        old.saving = "maximo";
        const std::string after = write_options("ahorro = auto\npista = azar\n", old, {});
        CHECK(contains(after, "ahorro = maximo\n") && contains(after, "pista = azar\n") && read_options(after).saving == "maximo");
        const std::string note = "sugerido = medio\nimagenes = 12\n";  // saves/ahorro.txt
        CHECK(read_advice(note, "auto").saving == "medio" && read_advice(note, "auto").pictures == 12 && read_advice("", "auto").saving.empty() && read_advice("sugerido = todo\n", "auto").saving.empty());
        CHECK(read_advice(note, "medio").saving.empty() && read_advice(note, "maximo").saving.empty() && read_advice(note, "no").saving.empty() && read_advice("sugerido = maximo\n", "medio").saving == "maximo");
    }
    CHECK(read_options("efectos_ligeros = si\n").particles == "menos" && read_options("particulas = ninguna\n").particles == "auto" && read_options("particulas = todas\n").particles == "todas" && read_options("aspecto = auto\n").wide);
    // Volver a 60 FPS pone el límite en 60
    o.sixty = true;
    out = write_options(out, o, folders);
    CHECK(contains(out, "interpolacion = si\n") && contains(out, "limite_fps = 60\n"));
    // Sin interruptores de mods: lista vacía; un ini nuevo recibe solo lo que cambia y los mods
    o.textures = o.mods = false;
    CHECK(contains(write_options(out, o, folders), "mods = \n"));
    const std::string fresh = write_options("", Options{}, folders);
    CHECK(fresh == "mods = DoblajeLatino, textures\n");
    CHECK(write_options("", Options{}, {}) == "mods = \n");
    // Renderizador: graficos = auto|vulkan|dx12|opengl; lo desconocido queda en auto
    CHECK(none.renderer == "auto" && read_options("graficos = dx12\n").renderer == "dx12" && read_options("graficos = metal\n").renderer == "auto");
    Options gl;
    gl.renderer = "opengl";
    CHECK(contains(write_options("graficos = auto\n", gl, {}), "graficos = opengl\n") && !contains(write_options("", Options{}, {}), "graficos"));
    // Un solo dibujador: la clave de antes no cuenta y no se toca. Los pasos por segundo si se eligen (frecuencia), y GDI, que era del procesador, vale como OpenGL 1.1.
    CHECK(read_options("dibujador = clasico\nmezcla_en_placa = si\n") == none && contains(write_options("dibujador = clasico\n", none, {}), "dibujador = clasico\n") && !contains(write_options("", none, {}), "dibujador"));
    CHECK(none.steps == "auto" && read_options("frecuencia = 60\n").steps == "60" && read_options("frecuencia = 50\n").steps == "50" && read_options("frecuencia = 59\n").steps == "auto");
    Options paced;
    paced.steps = "60";
    CHECK(paced != Options{} && contains(write_options("frecuencia = auto\n", paced, {}), "frecuencia = 60\n") && contains(write_options("", paced, {}), "frecuencia = 60\n") && !contains(write_options("", Options{}, {}), "frecuencia"));
    CHECK(read_options("graficos = gdi\n").renderer == "gl1" && read_options("graficos = gl2\n").renderer == "gl2" && contains(write_options("graficos = gdi\n", read_options("graficos = gdi\n"), {}), "graficos = gdi\n"));
    // Graficos mejorados: dos interruptores sueltos, las intensidades y la sangre; sin cambios no se escribe nada, y no toca la lista de mods
    CHECK(!none.armor_sheen && !none.armor_damage && none.blood == 2 && none.sheen_percent == 100);
    Options look = read_options("brillo_armaduras = si\nbrillo_intensidad = 40\nmods = DoblajeLatino\n");
    CHECK(look.armor_sheen && !look.armor_damage && look.blood == 2 && look.sheen_percent == 40 && look.mods);
    look.blood = 1, look.sheen_percent = 55;
    const std::string shone = write_options("brillo_armaduras = si\nbrillo_intensidad = 40\nmods = DoblajeLatino\n", look, folders);
    CHECK(contains(shone, "sangre = 1\n") && contains(shone, "brillo_intensidad = 55\n") && contains(shone, "mods = DoblajeLatino\n") && !contains(shone, "danio_armaduras"));
    CHECK(read_options(shone) == look && read_options("brillo_intensidad = 101\n").sheen_percent == 100);
    // sangre: 0, 1 o 2; los valores de antes se leen, no se tocan si nadie los cambia, y lo demas del archivo queda igual
    for (const auto &[value, level] : {std::pair<const char *, int>{"0", 0}, {"1", 1}, {"2", 2}, {"no", 0}, {"si", 2}, {"sí", 2}, {"3", 2}, {"01", 2}, {"-1", 2}, {"mucha", 2}, {"", 2}})
        CHECK(read_options(std::string("sangre = ") + value + "\n").blood == level);
    {
        const std::string before = "mods =\ndanio_armaduras = si\nsangre = si\npista = azar\nonline_retraso = 4\n";
        Options red = read_options(before);
        CHECK(red.blood == 2 && contains(write_options(before, red, {}), "sangre = si\n"));
        red.blood = 0;
        const std::string after = write_options(before, red, {});
        CHECK(contains(after, "danio_armaduras = si\nsangre = 0\npista = azar\nonline_retraso = 4\n") && !contains(after, "sangre = si") && read_options(after) == red);
    }
    CHECK(faithful(read_options("sangre = 2\n")) && !faithful(read_options("danio_armaduras = si\nsangre = 0\n")));
    CHECK(none.bba_colors && !contains(shone, "bba_colores"));
    Options dull = look;
    dull.bba_colors = false;
    CHECK(dull != look && contains(write_options(shone, dull, folders), "bba_colores = no\n") && read_options(write_options(shone, dull, folders)) == dull && !read_options("bba_colores = no\n").bba_colors);
    // El selector: de fabrica «PS2 fiel»; «Mejorado» enciende brillo, danio y sangre, y al volver no queda nada encendido
    Options chosen;
    CHECK(faithful(chosen) && !faithful(look));
    choose_look(chosen, true);
    CHECK(!faithful(chosen) && chosen.armor_sheen && chosen.armor_damage && chosen.blood == 2 && chosen.sheen_percent == 70 && chosen.damage_percent == 100);
    chosen.sheen_percent = 45, chosen.damage_percent = 60, chosen.blood = 1;
    const Options mine = chosen;
    choose_look(chosen, true);
    CHECK(chosen == mine && read_options(write_options("", chosen, folders)) == chosen);
    choose_look(chosen, false);
    CHECK(chosen.blood == 0 && faithful(chosen) && faithful(read_options(write_options(write_options("", mine, folders), chosen, folders))));
    // Con la lista de mods vacía en el archivo, los dos interruptores quedan apagados
    const Options off = read_options("mods =\n");
    CHECK(!off.textures && !off.mods);

    // Mods: las texturas al final; sin carpeta, nada
    Options m;
    CHECK((active_mods(m, {"Alfa", "Textures", "Zeta"}) == std::vector<std::string>{"Alfa", "Zeta", "Textures"}));
    m.mods = false;
    CHECK((active_mods(m, {"Alfa", "textures"}) == std::vector<std::string>{"textures"}));

    // Teclas: reservadas, intercambio y vuelta a las de fábrica
    Options k;
    CHECK(key_of(k, "cruz") == "K" && key_of(k, "start") == "Return" && key_of(k, "nada").empty());
    for (const char *r : {"F6", "F11", "Escape", "W", "a", "Left Alt", "Right Alt", ""}) CHECK(reserved_key(r));
    CHECK(!reserved_key("F5") && !reserved_key("Space") && !reserved_key("K"));
    CHECK(!assign_key(k, "cruz", "W") && !assign_key(k, "volar", "Space") && k.keys.empty());
    CHECK(assign_key(k, "cruz", "Space") && key_of(k, "cruz") == "Space" && k.keys.size() == 1);
    CHECK(assign_key(k, "cruz", "L") && key_of(k, "cruz") == "L" && key_of(k, "circulo") == "Space");  // se intercambian
    CHECK(assign_key(k, "circulo", "L") && key_of(k, "circulo") == "L" && key_of(k, "cruz") == "Space");
    CHECK(assign_key(k, "cruz", "K") && k.keys.empty());  // todo de fábrica otra vez
    CHECK(assign_key(k, "start", "Space") && assign_key(k, "select", "Space") && key_of(k, "start") == "Backspace" && key_of(k, "select") == "Space");
    for (const KeyButton &b : kButtons) CHECK(!reserved_key(b.key));
    // Cada tecla, en un solo botón
    for (const KeyButton &a : kButtons)
        for (const KeyButton &b : kButtons) CHECK(&a == &b || key_of(k, a.id) != key_of(k, b.id));

    // La salida de la instalación
    CHECK(install_percent("[assets] instalando: 42 %") == 42 && install_percent("[assets] instalando: 100 %") == 100);
    CHECK(!install_percent("[assets] instalando: x %") && !install_percent("algo") && !install_percent("[assets] instalando: 1000 %"));
    CHECK(install_problem("[assets] la imagen es de otro disco (volumen X; se espera SLES_53201)") == "la imagen es de otro disco (volumen X; se espera SLES_53201)");
    CHECK(install_problem("[assets] SLES_532.01: sha256, sha1 y md5 coinciden").empty() && install_problem("[assets] instalando: 3 %").empty());
    CHECK(install_problem("[assets] falta assets: se instala desde juego.iso").empty() && install_problem("[mods] algo").empty());
    CHECK(looks_like_iso("juego.ISO") && looks_like_iso("a/b.iso") && !looks_like_iso("juego.bin"));

    // Órdenes: sin argumentos para jugar; la de instalar no lleva nada de desarrollo
    const fs::path home = fs::temp_directory_path() / "ss_launcher_core_test";
    const Command play = play_command(home), inst = install_command(home, home / "Mi juego.iso");
    CHECK(play.args.empty() && play.cwd == utf8(home) && contains(play.exe, "saintseiya"));
    CHECK((inst.args == std::vector<std::string>{"--headless", "--install-only", "--iso", utf8(home / "Mi juego.iso")}));

    // La carpeta del programa
    std::error_code error;
    fs::remove_all(home, error);
    fs::create_directories(home / "mods" / "Zeta");
    fs::create_directories(home / "mods" / "alfa");
    fs::create_directories(home / "mods" / ".oculta");
    std::ofstream(home / "mods" / "suelto.txt") << "x";
    CHECK((mod_folders(home) == std::vector<std::string>{"alfa", "Zeta"}));
    CHECK(!installed(home));
    fs::create_directories(home / "assets");
    std::ofstream(home / "assets" / "disc_manifest.tsv") << "x";
    CHECK(installed(home) && ini_path(home) == home / "saves" / "saintseiya.ini");

    // Mods con mod.json: orden, estado y avisos; los de siempre siguen por el ini
    const auto manifest = [&](const char *id, const std::string &more) {
        fs::create_directories(home / "mods" / id);
        std::ofstream(home / "mods" / id / "mod.json") << "{\"id\": \"" << id << "\", \"name\": \"" << id << "\", \"version\": \"1\", \"author\": \"a\", \"description\": \"d\", \"game_version\": \">=0.9.1\", \"category\": \"audio\"" << more << "}";
    };
    CHECK(save_mods(home, read_mods(home, Options{}).catalog) && !fs::exists(mods_config_path(home)));  // sin mods con mod.json no se escribe nada
    manifest("uno", ", \"requires_renderer\": [\"vulkan\", \"d3d12\"]"), manifest("dos", "");
    fs::create_directories(home / "mods" / "roto");
    std::ofstream(home / "mods" / "roto" / "mod.json") << "{";
    for (const char *m : {"uno", "dos"}) fs::create_directories(home / "mods" / m / "config"), std::ofstream(home / "mods" / m / "config" / "graphics.json") << "{}";
    CHECK((mod_folders(home) == std::vector<std::string>{"alfa", "Zeta"}));
    fs::create_directories(home / "saves");
    std::ofstream(ini_path(home)) << "mods = alfa, uno\n";
    Options picked;
    ModList list = read_mods(home, picked);
    CHECK(list.catalog.mods.size() == 3 && list.catalog.mods[0].folder == "dos" && !list.catalog.mods[0].enabled && list.catalog.mods[1].enabled);  // el ini ya usaba «uno»
    CHECK(mod_state(list, 0, "auto").kind == ModState::off && mod_state(list, 1, "auto").kind == ModState::ready && mod_state(list, 2, "auto").kind == ModState::broken);
    CHECK(mod_state(list, 1, "gl1").kind == ModState::blocked && contains(mod_state(list, 1, "gl1").text, "Requiere Vulkan o Direct3D 12"));
    move_mod(list.catalog, 0, 1), move_mod(list.catalog, 0, -1), move_mod(list.catalog, 1, 1);  // la segunda y la tercera no mueven nada
    list.catalog.mods[1].enabled = true;
    CHECK(save_mods(home, list.catalog) && fs::exists(mods_config_path(home)));
    std::ofstream(ini_path(home)) << "mods = alfa\n";
    list = read_mods(home, picked);
    CHECK(list.catalog.mods[0].folder == "uno" && list.catalog.mods[0].enabled && list.catalog.mods[1].enabled);
    CHECK(mod_state(list, 0, "auto").kind == ModState::clash && contains(mod_state(list, 1, "auto").text, "Conflicto"));
    picked.renderer = "gl1";
    list = read_mods(home, picked);
    CHECK(mod_state(list, 0, "gl1").kind == ModState::blocked && mod_state(list, 1, "gl1").kind == ModState::ready);  // el que no carga tampoco choca
    std::ofstream(mods_config_path(home)) << "{roto";
    list = read_mods(home, Options{});
    CHECK(!list.catalog.config_ok && !list.catalog.notes.empty() && list.catalog.mods.size() == 3);
    fs::remove_all(home, error);

    if (failures) std::fprintf(stderr, "%d fallas\n", failures);
    else std::printf("core: todo bien\n");
    return failures ? 1 : 0;
}
