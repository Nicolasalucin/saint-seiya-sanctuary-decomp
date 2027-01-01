// La música que elige el jugador (src/music): la lista de pistas del disco y de los mods, qué suena en cada pantalla, las repeticiones, los fundidos y el ONLINE. Todo con sonidos
// y archivos inventados.
#include "app/track_bar.hpp"
#include "assets/iso9660.hpp"
#include "check.hpp"
#include "music/jukebox.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <tuple>

namespace fs = std::filesystem;
using namespace music;

namespace {

void write(const fs::path &file, const std::string &text) {
    fs::create_directories(file.parent_path());
    std::ofstream(file, std::ios::binary) << text;
}

// Una pista inventada: un valor fijo por lado, para saber cuál es la que suena y cuán fuerte.
Sound steady(std::int16_t value, std::uint32_t frames = kRate * 2) {
    Sound s;
    s.samples.assign(std::size_t{frames} * 2, value);
    s.loop_end = frames;
    return s;
}

void the_list(const fs::path &dir) {
    const fs::path bgm = dir / "BGM";
    for (const char *name : {"B01.ADX", "B02.ADX", "B50.ADX", "B05.ADX", "B09.ADX", "B25.ADX", "B53.ADX", "BGM_45.ADX", "J100.ADX", "B14HOLIDAY.ADX", "nota.txt"}) write(bgm / name, "x");
    const std::vector<Track> disc = disc_tracks(bgm, {{"data/afsdata/bgm/b25.adx", dir / "otra.adx"}});
    // Primero la música de verdad, con las de los escenarios adelante; después lo demás, que no se ve en la lista.
    CHECK(disc.size() == 10 && disc[0].id == "disco:B09" && disc[0].title == "Tauro, Leo y Escorpio" && disc[1].id == "disco:B53" && disc[2].id == "disco:B25");
    for (std::size_t i = 0; i < disc.size(); ++i) CHECK(disc[i].listed == (i < 3) && disc[i].draws == (i < 3));
    const auto of = [&](const std::string &id) { return *std::find_if(disc.begin(), disc.end(), [&](const Track &t) { return t.id == id; }); };
    CHECK(of("disco:B25").file == dir / "otra.adx" && of("disco:B25").title == "Tema 25" && of("disco:B09").file == bgm / "B09.ADX");  // lo que cambia un mod suena cambiado
    CHECK(of("disco:B05").title == "Tema 05" && of("disco:BGM_45").title == "Escena 45" && of("disco:J100").title == "Fanfarria 100" && of("disco:B01").title == "Menú" && of("disco:B14HOLIDAY").title == "B14HOLIDAY");
    // Los títulos que pone el jugador.
    std::vector<std::string> said;
    std::vector<Track> own = disc;
    rename_tracks(own, dir / "bgm_titulos.json", said);
    CHECK(said.empty() && own[2].title == "Tema 25");  // sin archivo, nada
    write(dir / "bgm_titulos.json", R"({"b25": "Mi favorita", "disco:B05": "Corta", "B99": "no está", "B53": 7, "B09": ""})");
    rename_tracks(own, dir / "bgm_titulos.json", said);
    CHECK(said.empty() && own[2].title == "Mi favorita" && own[2].id == "disco:B25" && own[0].title == "Tauro, Leo y Escorpio" && own[1].title == "Capricornio, Acuario y Piscis");
    CHECK(std::any_of(own.begin(), own.end(), [](const Track &t) { return t.id == "disco:B05" && t.title == "Corta" && !t.listed; }));
    write(dir / "bgm_titulos.json", "[1, 2]");
    rename_tracks(own, dir / "bgm_titulos.json", said);
    CHECK(said.size() == 1 && said[0].find("bgm_titulos.json") != std::string::npos && own[2].title == "Mi favorita");
    CHECK(disc_tracks(dir / "no esta").empty());

    std::vector<std::string> notes;
    CHECK(mod_tracks(dir / "nada", "nada", notes).empty() && notes.empty());
    // Sin tracks.json: cada sonido es una pista
    const fs::path loose = dir / "suelto";
    write(loose / "bgm/02_Mi tema.ogg", "x"), write(loose / assets::path_of("bgm/01-Señal.flac"), "x"), write(loose / "bgm/leeme.txt", "x");
    std::vector<Track> t = mod_tracks(loose, "mi-mod", notes);
    CHECK(notes.empty() && t.size() == 2 && t[0].title == "01-Señal" && t[0].id == "mi-mod:01-Se--al" && t[1].id == "mi-mod:02_Mi tema" && t[1].title == "02 Mi tema" && t[1].draws && t[1].volume == 0);
    // Con tracks.json: lo que está mal se dice y no se lleva puesto al resto
    const fs::path mod = dir / "mod";
    for (const char *name : {"uno.ogg", "dos.wav", "tres.mp3"}) write(mod / "bgm" / name, "x");
    write(dir / "afuera.ogg", "x");
    write(mod / "bgm/tracks.json", R"({"tracks": [
        {"id": "uno", "title": "El primero", "file": "uno.ogg", "loop_start": 1.5, "loop_end": 60, "volume": 0.8},
        {"file": "dos.wav"},
        {"id": "uno", "file": "dos.wav"},
        {"id": "tres", "file": "tres.mp3"},
        {"id": "cuatro", "file": "no esta.ogg"},
        {"id": "cinco", "file": "../../afuera.ogg"},
        {"id": "seis, siete", "file": "uno.ogg"},
        {"id": "ocho", "file": "uno.ogg", "volume": 9},
        {"id": "nueve", "file": "uno.ogg", "loop_start": 30, "loop_end": 20},
        7
    ]})");
    t = mod_tracks(mod, "m", notes);
    CHECK(t.size() == 2 && notes.size() == 8);
    CHECK(t[0].id == "m:uno" && t[0].title == "El primero" && t[0].loop_start == 1.5 && t[0].loop_end == 60 && t[0].volume == 0.8 && t[1].id == "m:dos" && t[1].title == "dos");
    notes.clear();
    std::string lots = "a";
    for (int i = 0; i < 60; ++i) lots += "\xC3\xB1";  // 121 bytes: el corte a 80 no puede partir una letra
    write(mod / "bgm/tracks.json", "[{\"file\": \"uno.ogg\", \"title\": \"" + lots + "\"}]");
    t = mod_tracks(mod, "m", notes);
    CHECK(t.size() == 1 && t[0].title == lots.substr(0, 79) && notes.empty());
    write(mod / "bgm/tracks.json", R"([{"file": "uno.ogg"}])");
    CHECK(mod_tracks(mod, "m", notes).size() == 1 && notes.empty());  // la lista sola también vale
    write(mod / "bgm/tracks.json", "{\"tracks\": 3}");
    CHECK(mod_tracks(mod, "m", notes).empty() && notes.size() == 1);
    write(mod / "bgm/tracks.json", "esto no es json");
    CHECK(mod_tracks(mod, "m", notes).empty() && notes.size() == 2);
}

void where_it_is() {
    using Where = Scene::Where;
    CHECK(of_a_fight(70) && of_a_fight(49) && of_a_fight(64) && of_a_fight(101) && of_a_fight(106));
    for (const std::uint32_t file : {0u, 48u, 53u, 61u, kMenu, kSelection, kTitle, 107u, 210u}) CHECK(!of_a_fight(file));
    const auto during = [](Scene &s, bool screen, std::uint32_t file, int loud, double seconds) {
        for (int i = 0; i < static_cast<int>(seconds * kRate / kPiece); ++i) s.step(screen, file, loud);
        return s.where();
    };
    const auto is = [](const Scene &s, int loud) { return std::abs(s.loud() - static_cast<float>(loud) / 255) < 0.001f; };
    Scene s;
    CHECK(s.step(false, 70, 200) == Where::elsewhere && s.step(false, kMenu, 200) == Where::elsewhere);  // una pelea a la que no se llegó eligiendo escenario (historia) queda como es
    CHECK(s.step(false, kSelection, 81) == Where::elsewhere);                                              // la selección de personajes lleva la misma música y no es la de escenario
    CHECK(s.step(true, kSelection, 40) == Where::choosing && s.step(true, kSelection, 81) == Where::choosing && is(s, 81));
    CHECK(during(s, false, kSelection, 81, 1.0) == Where::leaving && during(s, false, kSelection, 81, 1.0) == Where::elsewhere);  // volvió atrás: su música sigue igual
    s.step(true, kSelection, 81);
    CHECK(during(s, false, kSelection, 81, 0.5) == Where::leaving && during(s, false, kSelection, 30, 4) == Where::leaving && is(s, 81));  // eligió: se va apagando y la pista no
    CHECK(during(s, false, 0, 0, 30) == Where::leaving && is(s, 81));
    CHECK(s.step(false, 745, 200) == Where::leaving);  // (una voz no llega acá, pero no rompe nada)
    CHECK(s.step(false, 70, 8) == Where::fight && is(s, 81) && during(s, false, 70, 72, 0.4) == Where::fight && is(s, 81));  // la de la pelea entra subiendo
    CHECK(during(s, false, 70, 72, 0.3) == Where::fight && is(s, 72) && s.step(false, 70, 40) == Where::fight && is(s, 40));  // llegó: desde ahí se la sigue
    CHECK(s.step(false, 0, 0) == Where::silent && s.step(false, 70, 255) == Where::fight && is(s, 255));                       // revivir y seguir
    CHECK(s.step(false, 322, 255) == Where::silent && s.step(false, 70, 255) == Where::fight);                                 // una escena en el medio
    CHECK(s.step(false, kMenu, 255) == Where::elsewhere && s.step(false, 70, 255) == Where::elsewhere);                        // al menú: se terminó
    s.step(true, kSelection, 81), s.step(false, kSelection, 60);
    CHECK(s.where() == Where::leaving && s.step(false, kMenu, 100) == Where::elsewhere);  // no hubo pelea
    s.step(true, kSelection, 81), s.step(false, kSelection, 60);
    CHECK(during(s, false, 0, 0, 100) == Where::leaving && during(s, false, 0, 0, 30) == Where::elsewhere);  // dos minutos sin que empiece nada
    s.step(true, kSelection, 81);
    CHECK(s.step(false, 70, 100) == Where::fight && is(s, 100));  // directo a la pelea, y más fuerte
}

void the_points() {
    Track t;
    t.volume = 1;
    Sound s = steady(1000, kRate * 10);
    settle(s, t);
    CHECK(s.loop_start == 0 && s.loop_end == kRate * 10 && s.level == 1);
    settle(s, t, kRate, kRate * 5);
    CHECK(s.loop_start == kRate && s.loop_end == kRate * 5);
    t.loop_start = 2.5, t.loop_end = 7;
    settle(s, t, kRate, kRate * 5);
    CHECK(s.loop_start == kRate * 5 / 2 && s.loop_end == kRate * 7);  // los del mod mandan
    t.loop_start = 9.99, t.loop_end = 0;
    settle(s, t);
    CHECK(s.loop_start == 0 && s.loop_end == kRate * 10);  // no queda casi nada: entera
    t = {};
    Sound loud = steady(30000), soft = steady(300), none = steady(0);
    settle(loud, t), settle(soft, t), settle(none, t);
    CHECK(loud.level < 0.5f && loud.level > 0.1f && soft.level == 2 && none.level == 1);  // al nivel de la música del disco, sin pasarse
}

struct Player {
    std::vector<Track> tracks;
    std::unique_ptr<Jukebox> box;
    std::int16_t out[kPiece][2] = {};
    float keep[2] = {1, 1};
    bool own = false;
    explicit Player(const std::string &chosen, std::uint32_t seed = 7) {
        for (int i = 0; i < 4; ++i) tracks.push_back({"m:" + std::to_string(i), "Pista " + std::to_string(i), {}, 0, 0, 1, i < 3});
        tracks.push_back({"m:rota", "Rota", {}, 0, 0, 1, false});
        box = std::make_unique<Jukebox>(tracks, [](const Track &t, std::string &why) -> std::shared_ptr<const Sound> {
            if (t.id == "m:rota") return why = "archivo cortado", nullptr;
            auto s = std::make_shared<Sound>(steady(static_cast<std::int16_t>((t.id.back() - '0' + 1) * 4000)));
            return s;
        }, chosen, seed);
    }
    // screen: la selección de escenario en pantalla; file 0: el juego no mezcla nada
    void run(bool screen, std::uint32_t file, int loud, int pieces) {
        for (int i = 0; i < pieces; ++i) {
            keep[0] = keep[1] = 1;
            const std::int16_t before = out[kPiece - 1][0];
            const bool had = own;
            box->screen(screen);
            if (file) box->mixed(file, loud, keep);
            own = box->play(out);
            if (!own) std::fill_n(&out[0][0], kPiece * 2, std::int16_t{0});
            CHECK(keep[0] >= 0 && keep[0] <= 1 && keep[1] >= 0 && keep[1] <= 1);
            if (own && had) CHECK(std::abs(out[0][0] - before) < 200);  // sin golpes entre tramo y tramo
            for (unsigned k = 1; own && k < kPiece; ++k) CHECK(std::abs(out[k][0] - out[k - 1][0]) < 200 && out[k][0] == out[k][1]);
        }
    }
    void choose(int loud = 255) {  // en la selección de escenario, hasta que el hilo lea la pista y termine el fundido
        for (int i = 0; i < 12; ++i) run(true, kSelection, loud, 3), std::this_thread::sleep_for(std::chrono::milliseconds(15));
        run(true, kSelection, loud, 60);
    }
    int level() const { return own ? out[kPiece - 1][0] : 0; }
};
bool near(int a, int b) { return std::abs(a - b) <= 2; }

void what_sounds() {
    {
        Player p("escenario");
        CHECK(p.box->chosen() == "escenario");
        p.run(false, kSelection, 255, 5);
        CHECK(!p.own && !p.box->bar().shown);
        p.box->move(1);  // fuera de la selección de escenario no hace nada
        CHECK(p.box->chosen() == "escenario");
        p.run(true, kSelection, 255, 5);
        CHECK(!p.own && p.box->bar().shown && p.box->bar().title == "Por defecto (escenario)" && p.box->bar().place == "1/7" && !p.box->bar().fixed);
        p.box->move(2);
        CHECK(p.box->chosen() == "m:0" && p.box->bar().title == "Pista 0" && p.box->bar().place == "3/7");
        p.choose();
        CHECK(p.own && near(p.level(), 4000) && p.keep[1] == 0);  // la del juego se fue y suena la elegida
        p.box->move(1), p.choose();
        CHECK(near(p.level(), 8000));
        p.run(false, kSelection, 60, 20); CHECK(near(p.level(), 8000) && !p.box->bar().shown);  // confirmó: el juego baja su música, la pista sigue
        p.run(false, 0, 0, 500); CHECK(near(p.level(), 8000));                                  // y sigue mientras carga, sin que el juego mezcle nada
        p.run(false, 70, 128, 200); CHECK(near(p.level(), 8000 * 128 / 255) && p.keep[1] == 0);  // la pelea: tan fuerte como la suya
        p.run(false, 70, 0, 200); CHECK(p.level() == 0 && p.keep[1] == 0);
        p.run(false, 70, 255, 200); CHECK(near(p.level(), 8000));
        p.run(false, 0, 0, 200); CHECK(p.level() == 0);                       // el juego la cortó
        p.run(false, 322, 255, 200); CHECK(!p.own && p.keep[1] == 1);         // una escena: la suya
        p.run(false, 70, 255, 200); CHECK(near(p.level(), 8000));
        p.run(false, kMenu, 255, 200); CHECK(!p.own && p.keep[1] == 1);       // de vuelta en el menú, todo como siempre
        p.run(false, 70, 255, 200); CHECK(!p.own && p.keep[1] == 1);          // la historia no se toca
        p.choose(), p.run(false, kSelection, 255, 400);
        CHECK(!p.own && p.keep[1] == 1);  // volvió atrás desde la selección de escenario: la del juego
        p.run(true, kSelection, 255, 1), p.box->move(-3);
        CHECK(p.box->chosen() == "escenario");
        p.choose(); CHECK(!p.own);
        p.box->move(-1); CHECK(p.box->chosen() == "m:rota");  // da la vuelta
        p.choose();
        CHECK(!p.own && p.keep[1] == 1 && p.box->bar().note == "Rota: archivo cortado");  // no se pudo leer: queda la del juego y se dice
    }
    {
        Player p("azar", 11);
        int drawn[4] = {}, last = 0;
        for (int i = 0; i < 6; ++i) {
            p.run(false, kMenu, 255, 60), p.choose();
            const int n = (p.level() + 2) / 4000;
            CHECK(n >= 1 && n <= 3 && n != last);  // nunca dos veces seguidas la misma, ni una que no entra en el sorteo
            if (n < 0 || n > 3) break;
            ++drawn[n], last = n;
            CHECK(p.box->bar().title == "Aleatorio: Pista " + std::to_string(n - 1) && p.box->chosen() == "azar" && p.box->sent() == "m:" + std::to_string(n - 1));
        }
        CHECK(drawn[1] + drawn[2] + drawn[3] == 6);
    }
    CHECK(Player("m:3").box->chosen() == "m:3" && Player("no esta").box->chosen() == "escenario" && Player("").box->chosen() == "escenario");
    {
        // Una pista que no está en la lista: la barra no pasa por ella, pero si el ini (o el anfitrión) la nombra, suena.
        std::vector<Track> tracks = {{"d:escena", "Escena", {}, 0, 0, 1, false, false}, {"d:a", "A", {}, 0, 0, 1}, {"d:corte", "Corte", {}, 0, 0, 1, false, false}, {"d:b", "B", {}, 0, 0, 1}};
        const auto read = [](const Track &, std::string &) { return std::make_shared<const Sound>(steady(1000)); };
        const auto open = [](Jukebox &box) { std::int16_t out[kPiece][2]; float keep[2]; box.screen(true), box.mixed(kSelection, 255, keep), box.play(out); };
        Jukebox box(tracks, read, "escenario", 1);
        open(box);
        std::string road;
        for (int i = 0; i < 5; ++i) road += box.chosen() + " " + box.bar().place + "; ", box.move(1);
        CHECK(box.shown() == 2 && road == "escenario 1/4; azar 2/4; d:a 3/4; d:b 4/4; escenario 1/4; ");
        for (const auto &[steps, to] : {std::pair{1, "escenario"}, {-1, "d:b"}}) {
            Jukebox hidden(tracks, read, "d:corte", 1);
            open(hidden);
            CHECK(hidden.chosen() == "d:corte" && hidden.bar().title == "Corte" && hidden.bar().place.empty() && hidden.sent() == "d:corte");
            hidden.move(steps);
            CHECK(hidden.chosen() == to);
        }
        Jukebox guest(tracks, read, "escenario", 1);
        guest.role(Role::guest), open(guest), guest.heard("d:escena");
        CHECK(guest.bar().title == "Escena — elige el anfitrión" && guest.bar().note.empty());
    }
}

void the_buttons() {
    constexpr std::uint16_t kL2 = 1u << 8, kR2 = 1u << 9, kL1 = 1u << 10, kR1 = 1u << 11, kCross = 1u << 14;
    app::TrackKeys k;
    const auto hold = [&](std::uint16_t buttons, int frames) {
        int all = 0;
        for (int i = 0; i < frames; ++i) all += k.step(buttons, 50);
        return all;
    };
    CHECK(hold(0, 10) == 0 && hold(kR1, 1) == 1 && hold(kR1, 20) == 0 && hold(0, 1) == 0 && hold(kL1, 5) == -1 && hold(kL1 | kCross, 5) == 0);  // otro boton no la mueve ni corta
    CHECK(hold(0, 1) == 0 && hold(kR2, 3) == 10 && hold(kR2 | kR1, 3) == 1 && hold(0, 1) == 0 && hold(kL2, 1) == -10 && hold(0, 5) == 0);
    CHECK(hold(kR1, 21 + 6 * 5) == 6);  // sostenido: a los 0,4 s empieza a repetir, unas ocho por segundo
    CHECK(hold(0, 1) == 0 && hold(kL1 | kR1, 60) == 0);
}

void between_two() {
    Player host("m:2"), guest("m:0");
    host.box->role(Role::host), guest.box->role(Role::guest);
    host.run(true, kSelection, 255, 1), guest.run(true, kSelection, 255, 1);
    CHECK(host.box->sent() == "m:2" && guest.box->sent().empty() && guest.box->bar().title == "Por defecto (escenario) — elige el anfitrión" && guest.box->bar().fixed);
    guest.box->move(1), guest.box->heard(host.box->sent());
    guest.choose();
    CHECK(near(guest.level(), 12000) && guest.box->bar().title == "Pista 2 — elige el anfitrión");  // la del anfitrión, y no la propia
    guest.box->heard("otro-mod:Tema 9");
    guest.choose();
    CHECK(!guest.own && guest.keep[1] == 1 && guest.box->bar().note == "No tenés \"Tema 9\": suena la del escenario");  // le falta: la de siempre, con aviso
    guest.run(false, kSelection, 20, 3), guest.run(false, 0, 0, 20);
    CHECK(guest.box->bar().shown && guest.box->bar().fixed);
    guest.run(false, 70, 255, 1000);
    CHECK(!guest.own && guest.keep[1] == 1 && !guest.box->bar().shown);  // y el aviso se va solo
    guest.box->heard(""), guest.run(false, 70, 255, 5); CHECK(!guest.own);
    guest.box->role(Role::alone);
    guest.run(false, kMenu, 255, 5), guest.choose();
    CHECK(near(guest.level(), 4000) && guest.box->chosen() == "m:0");  // al salir vuelve la suya
}

// ---- la franja, con imágenes inventadas del mismo tamaño que las del menú ----------------------------------------------------------------------------
using Bytes = std::vector<std::uint8_t>;
void put(Bytes &b, std::size_t at, std::uint32_t v, int bytes) {
    for (int i = 0; i < bytes; ++i) b[at + static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(v >> 8 * i);
}
// Un archivo de `count` imágenes; `size`: la medida de cada una y el tono (rojo, verde, azul) con el que está pintada entera.
struct Drawn { std::uint32_t width, height, kind; std::array<std::uint8_t, 3> color; };
Bytes pictures(std::size_t count, const std::map<std::size_t, Drawn> &drawn, const Drawn &other) {
    Bytes b(8 + count * 4);
    put(b, 4, static_cast<std::uint32_t>(count), 2);
    for (std::size_t i = 0; i < count; ++i) {
        const auto found = drawn.find(i);
        const Drawn &d = found == drawn.end() ? other : found->second;
        const std::uint32_t pixels = d.width * d.height / (d.kind == 5 ? 1 : 2), colors = d.kind == 5 ? 1024 : 64;
        const std::size_t at = b.size();
        put(b, 8 + i * 4, static_cast<std::uint32_t>(at), 4);
        b.resize(at + 16 + 48 + pixels + colors);
        b[at] = 'T', b[at + 1] = 'I', b[at + 2] = 'M', b[at + 3] = '2', b[at + 35] = static_cast<std::uint8_t>(d.kind);
        put(b, at + 16, 48 + pixels + colors, 4), put(b, at + 20, colors, 4), put(b, at + 24, pixels, 4), put(b, at + 28, 48, 2), put(b, at + 36, d.width, 2), put(b, at + 38, d.height, 2);
        for (std::uint32_t k = 0; k < colors / 4; ++k)
            for (int c = 0; c < 4; ++c) b[at + 64 + pixels + k * 4 + static_cast<std::size_t>(c)] = c == 3 ? 0x80 : d.color[static_cast<std::size_t>(c)];
    }
    return b;
}
void the_strip() {
    const online::Art art(pictures(111, {{0, {328, 32, 5, {9, 9, 9}}}, {4, {328, 32, 5, {9, 9, 9}}}, {70, {288, 64, 5, {40, 60, 80}}}, {97, {224, 64, 5, {90, 100, 110}}}, {110, {24, 24, 5, {250, 200, 60}}}}, {8, 8, 5, {0, 0, 0}}),
                          pictures(121, {}, {16, 24, 4, {0, 0, 0}}));
    const auto red = [](std::uint32_t p) { return static_cast<int>(p & 255); };
    const auto blue = [](std::uint32_t p) { return static_cast<int>(p >> 16 & 255); };
    // Columnas con algo de este color, de `from` a `to`: las flechas (ámbar) y las letras claras.
    struct Seen { int first = -1, last = -1; };
    const auto look = [&](const std::vector<std::uint32_t> &p, int width, int from, int to, const auto &is) {
        Seen s;
        for (int x = from; x < to; ++x)
            for (std::size_t y = 0; y < p.size() / static_cast<std::size_t>(width); ++y)
                if (is(p[y * static_cast<std::size_t>(width) + static_cast<std::size_t>(x)])) { s.first = s.first < 0 ? x : s.first, s.last = x; break; }
        return s;
    };
    const auto amber = [&](std::uint32_t p) { return red(p) > 240 && blue(p) > 50 && blue(p) < 75; };
    const auto pale = [&](std::uint32_t p) { return red(p) > 235 && blue(p) > 140; };
    for (const auto &[w, h] : {std::pair{941, 48}, {705, 36}, {1411, 72}, {313, 20}, {2822, 143}}) {
        const auto p = art.strip(w, h, {"♪ Casa de Aries", "3/18", "L1", "R1", true}), again = art.strip(w, h, {"♪ Casa de Aries", "3/18", "L1", "R1", true});
        CHECK(p.size() == static_cast<std::size_t>(w) * static_cast<std::size_t>(h) && p == again);
        CHECK(std::all_of(p.begin(), p.end(), [](std::uint32_t c) { return c >> 24 == 255; }));  // tapa lo que tiene debajo
        const Seen left = look(p, w, 0, w / 2, amber), right = look(p, w, w / 2, w, amber), title = look(p, w, w / 4, w * 3 / 4, pale);
        CHECK(left.first > w / 40 && left.last < w / 5 && right.first > w * 4 / 5 && right.last < w - w / 40);                    // una flecha de cada lado, adentro del marco
        CHECK(std::abs(left.first + right.last - w) <= 3 + h / 24);                                                                         // espejadas
        CHECK(title.first > w / 3 && title.last < w * 2 / 3 && std::abs(title.first + title.last - w) < h);                       // el título, en el medio
    }
    // Sin botones, las flechas van a las puntas; fija, no hay flechas ni lugar.
    const auto bare = art.strip(941, 48, {"Un tema", "4/18", "", "", true}), with = art.strip(941, 48, {"Un tema", "4/18", "Espacio", "Retroceso", true}), fixed = art.strip(941, 48, {"Un tema", "", "", "", false});
    CHECK(look(bare, 941, 0, 470, amber).first < look(with, 941, 0, 470, amber).first && look(fixed, 941, 0, 941, amber).first < 0);
    // Un título que no entra se angosta y se corta: no pisa la flecha ni el lugar.
    std::string lots;
    for (int i = 0; i < 30; ++i) lots += "Título largo ";
    const auto cut = art.strip(941, 48, {lots, "123/175", "L1", "R1", true});
    const Seen words = look(cut, 941, 100, 940, pale);
    CHECK(words.first > 70 && words.last < 850 && look(cut, 941, 0, 470, amber).last < 80);
    // La franja va abajo, centrada, al ancho de la imagen de 4:3, y nunca se sale.
    music::Bar bar{true, false, "Casa de Aries", "3/18", ""};
    for (const auto &[w, h, aspect] : {std::tuple{1280u, 720u, 16.0f / 9}, {960u, 720u, 4.0f / 3}, {2560u, 1080u, 21.0f / 9}, {720u, 720u, 4.0f / 3}, {640u, 360u, 16.0f / 9}})
        for (const bool touch : {false, true}) {
            const app::BarPicture b = app::bar_picture(art, bar, w, h, aspect, "Q", "E", touch);
            CHECK(b.rgba.size() == std::size_t{b.width} * b.height && b.x + b.width <= w && b.y + b.height <= h && std::abs(static_cast<int>(2 * b.x + b.width) - static_cast<int>(w)) <= 1);
            const float high = std::min(static_cast<float>(h), static_cast<float>(w) / aspect), bottom = (static_cast<float>(h) + high) / 2;
            CHECK(static_cast<float>(b.width) <= high * 4 / 3 && static_cast<float>(b.y + b.height) <= bottom + 1 && static_cast<float>(b.y) > bottom - high * 0.0925f);  // entra en el lugar libre: 32 + 15 de 512 filas
        }
    CHECK(app::bar_picture(art, bar, 0, 720, 1.3f, "", "").rgba.empty());
}

}  // namespace

int main(int argc, char **argv) {
    const fs::path dir = argc > 1 ? argv[1] : "music_test";
    std::error_code error;
    fs::remove_all(dir, error);
    the_list(dir);
    where_it_is();
    the_points();
    what_sounds();
    the_buttons();
    between_two();
    the_strip();
    return finish();
}
