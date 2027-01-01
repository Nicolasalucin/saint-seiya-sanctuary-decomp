// mod.json y mod.toml, el orden y el estado de mods/, los choques, los presets y lo que pasa con un archivo dañado. Todo con archivos inventados aca.
#include "check.hpp"
#include "mods/cascade.hpp"
#include "mods/characters.hpp"
#include "mods/manifest.hpp"
#include "mods/presets.hpp"

#include <algorithm>
#include <fstream>

namespace {

namespace fs = std::filesystem;
using Names = std::vector<std::string>;

void write(const fs::path &file, const std::string &text = "x") {
    fs::create_directories(file.parent_path());
    std::ofstream(file, std::ios::binary) << text;
}
std::string manifest(const std::string &id, const std::string &more = "") {
    return "{\"id\": \"" + id + "\", \"name\": \"Mod " + id + "\", \"version\": \"1.0\", \"author\": \"yo\", \"description\": \"prueba\", \"game_version\": \">=0.9.1\", \"category\": \"audio\"" + more + "}";
}
Names folders(const mods::Catalog &c) {
    Names out;
    for (const mods::Mod &m : c.mods) out.push_back(m.folder);
    return out;
}
bool said(const Names &notes, const std::string &what) {
    return std::ranges::any_of(notes, [&](const std::string &n) { return n.find(what) != std::string::npos; });
}

void json() {
    std::string why;
    const auto fine = mods::parse_json("\xEF\xBB\xBF{\"a\": [1, -2.5e1, true, null], \"b\": {\"c\": \"\\u00f1\\n\\ud83d\\ude00\"}}\n", why);
    CHECK(fine && fine->find("a")->list.size() == 4 && fine->find("a")->list[1].number == -25 && fine->find("b")->find("c")->text == "\xC3\xB1\n\xF0\x9F\x98\x80");
    CHECK(!fine || (!fine->find("z") && fine->find("a")->list[3].is(mods::Json::Kind::null)));
    for (const char *bad : {"", "{", "{\"a\":1,}", "{\"a\" 1}", "{'a':1}", "[1 2]", "{\"a\":1} x", "\"sin cerrar", "{\"a\":01x}", "{\"a\":1,\"a\":2}", "\"\\x\"", "\"\\ud800\"", "nulo", "-", "1.", "{\"a\":\"C:\\mods\"}"})
        CHECK(!mods::parse_json(bad, why) && !why.empty());
    CHECK(!mods::parse_json("{\n\"a\": 1,\n\"b\": ?\n}", why) && why.starts_with("línea 3"));
    CHECK(!mods::parse_json(std::string(5000, '['), why));  // no se cuelga ni agota la pila
    const std::string odd = "a\"\\\n\x01ñ";
    CHECK(mods::parse_json(mods::json_text(odd), why)->text == odd);
}

void toml() {
    std::string why;
    const auto t = mods::parse_toml("\xEF\xBB\xBF# un mod\r\nid = \"oro\"\r\npriority = 1_50 # comentario\nfactor = -2.5\nenabled = true\nfeatures = [\n  \"textures\", # una\n  'material_maps',\n]\n[autor]\nnombre = \"\\u00d1u\\t\\\"x\\\"\"\n", why);
    CHECK(t && t->find("id")->text == "oro" && t->find("priority")->number == 150 && t->find("factor")->number == -2.5 && t->find("enabled")->boolean);
    CHECK(!t || (t->find("features")->list.size() == 2 && t->find("features")->list[1].text == "material_maps" && t->find("autor")->find("nombre")->text == "\xC3\x91u\t\"x\""));
    for (const char *bad : {"a", "a =", "a = 1 2", "a = \"sin cerrar", "a = 1\na = 2", "= 1", "a = [1, 2", "a = [1 2]", "[tabla", "[[lista]]", "a.b = 1", "a = 2026-12-31", "a = nada", "a = \"\"\"x\"\"\"", "[t]\n[t]"})
        CHECK(!mods::parse_toml(bad, why) && !why.empty());
    CHECK(!mods::parse_toml("a = 1\nb = 2\nc ?", why) && why.starts_with("línea 3"));
    CHECK(!mods::parse_toml("a = " + std::string(5000, '['), why));  // no se cuelga ni agota la pila
    // Cortado en cualquier parte no lee fuera del texto
    const std::string whole = "id = \"a\"\nx = [ \"b\", 'c' ]\n[t]\nn = 1.5\n";
    for (std::size_t n = 0; n <= whole.size(); ++n) mods::parse_toml(whole.substr(0, n), why);
}

void versions() {
    CHECK(mods::version_fits("0.9.1", ">=0.9.1") == true && mods::version_fits("0.9.1", ">=0.9.2") == false && mods::version_fits("0.10.0", ">=0.9.1") == true);
    CHECK(mods::version_fits("0.9.1", ">=0.9, <1.0") == true && mods::version_fits("0.9.1", "0.9.1") == true && mods::version_fits("0.9.1", ">0.9.1") == false && mods::version_fits("1.0", ">= 0.9 <1.0") == false);
    for (const char *bad : {"", "ultima", ">=", "=>0.9", ">=0..9", ">=1.2.3.4", ">=9999999"}) CHECK(!mods::version_fits("0.9.1", bad));
}

void manifests() {
    std::string why;
    const auto m = mods::parse_manifest(manifest("mi_mod", ", \"priority\": 300, \"requires_renderer\": [\"Vulkan\", \"dx12\"], \"locks_resolution_1x\": true, \"online_safe\": false, \"provides\": [\"shaders\"], \"conflict_group\": \"brillo\", \"extra\": 1"), why);
    CHECK(m && m->priority == 300 && m->renderers == Names({"vulkan", "d3d12"}) && m->locks_1x && !m->online_safe && m->provides == Names({"shaders"}) && m->conflict_group == "brillo");
    const auto plain = mods::parse_manifest(manifest("a", ", \"requires_renderer\": [\"any\"]"), why);
    CHECK(plain && plain->priority == 100 && plain->renderers.empty() && !plain->locks_1x && plain->online_safe);
    const auto refused = [&](const std::string &text, const std::string &with) { return !mods::parse_manifest(text, why) && why.find(with) != std::string::npos; };
    CHECK(refused("[]", "{") && refused("{}", "falta id") && refused(manifest("con espacio"), "id") && refused(manifest("../afuera"), "id"));
    CHECK(refused(manifest("a", ", \"priority\": 1001"), "priority") && refused(manifest("a", ", \"priority\": 1.5"), "priority") && refused(manifest("a", ", \"priority\": \"alta\""), "priority"));
    CHECK(refused(manifest("a", ", \"requires_renderer\": [\"metal\"]"), "metal") && refused(manifest("a", ", \"requires_renderer\": \"vulkan\""), "lista") && refused(manifest("a", ", \"online_safe\": \"no\""), "online_safe"));

    // Alcanza con id, name y version; el resto se puede dejar afuera
    const auto brief = mods::parse_manifest("{\"id\": \"b\", \"name\": \"B\", \"version\": \"1\"}", why);
    CHECK(brief && brief->author.empty() && brief->game_version.empty() && brief->priority == 100 && !brief->enabled && brief->features.empty() && mods::blocked({"b", *brief, "", true}, "gl1").empty());
    CHECK(refused("{\"id\": \"b\", \"name\": \"B\"}", "falta version") && refused("{\"id\": \"b\", \"version\": \"1\"}", "falta name") && refused(manifest("a", ", \"enabled\": 1"), "enabled") && refused(manifest("a", ", \"features\": \"textures\""), "features"));

    // features no impide cargar nada: dice lo que con esta API no se va a ver y lo que nadie conoce
    const auto rich = mods::parse_manifest(manifest("a", ", \"enabled\": true, \"features\": [\"textures\", \"Material_Maps\", \"soundtrack\", \"hologramas\"]"), why);
    CHECK(rich && rich->enabled && rich->features.size() == 4);
    const std::string card = mods::limits(*rich, "vulkan"), gl = mods::limits(*rich, "opengl");
    CHECK(card.find("Material_Maps") == std::string::npos && card.find("hologramas") != std::string::npos && mods::limits(*rich, "auto") == card && mods::limits(*rich, "dx12") == card);
    CHECK(gl.starts_with("Material_Maps: solo con Vulkan o Direct3D 12") && gl.find("textures") == std::string::npos && gl.find("soundtrack") == std::string::npos && gl.find("hologramas") != std::string::npos);
    CHECK(mods::limits(*plain, "gl1").empty());

    // Vulkan y Direct3D 12: con GL 1.1 se apaga; con auto sirve porque sirven los dos
    CHECK(mods::renderer_fits(*m, "auto") && mods::renderer_fits(*m, "vulkan") && mods::renderer_fits(*m, "dx12"));
    CHECK(!mods::renderer_fits(*m, "gl1") && !mods::renderer_fits(*m, "opengl") && !mods::renderer_fits(*m, "gdi") && mods::renderer_fits(*plain, "gl1"));
    CHECK(mods::renderer_names(*m) == "Vulkan o Direct3D 12");
}

void catalog(const fs::path &work) {
    const fs::path dir = work / "lista";
    write(dir / "alta" / "mod.json", manifest("alta", ", \"priority\": 500"));
    write(dir / "baja" / "mod.json", manifest("baja", ", \"priority\": 10"));
    write(dir / "media" / "mod.json", manifest("media", ", \"requires_renderer\": [\"vulkan\", \"d3d12\"]"));
    write(dir / "rota" / "mod.json", "{\"id\": \"rota\",");
    write(dir / "vacia" / "mod.json", "");
    write(dir / "copia" / "mod.json", manifest("ALTA"));
    write(dir / "futura" / "mod.json", "{\"id\": \"futura\", \"name\": \"F\", \"version\": \"1\", \"author\": \"a\", \"description\": \"d\", \"game_version\": \">=2.0\", \"category\": \"audio\"}");
    fs::create_directories(dir / "carpeta" / "mod.json");  // una carpeta con ese nombre
    write(dir / "Vieja" / "x.ogg"), write(dir / ".oculta" / "mod.json", manifest("oculta")), write(dir / "suelto.txt");

    // Sin configuracion: todo apagado, menos lo que ya nombraba el ini
    mods::Catalog c = mods::scan(dir, std::nullopt, {"Vieja", "MEDIA"});
    CHECK(c.legacy == Names({"Vieja"}) && c.config_ok && c.mods.size() == 8);
    CHECK(c.find("alta")->problem.empty() && c.find("copia")->problem.find("ya lo usa la carpeta alta") != std::string::npos);
    CHECK(!c.find("rota")->problem.empty() && !c.find("vacia")->problem.empty() && !c.find("carpeta")->problem.empty() && c.find("media")->enabled && !c.find("baja")->enabled);
    Names notes;
    CHECK(mods::active(c, "auto", {"Vieja", "MEDIA"}, &notes) == Names({"media", "Vieja"}) && said(notes, "rota: no se carga") && !said(notes, "baja"));
    CHECK(mods::active(c, "gl1", {"Vieja", "MEDIA"}, &notes) == Names({"Vieja"}) && said(notes, "media: no se carga, requiere Vulkan o Direct3D 12"));

    // El orden y el estado del jugador mandan; lo que no nombra entra por su prioridad y no mueve al resto
    const std::string mine = "{\"version\": 1, \"mods\": [{\"id\": \"baja\", \"enabled\": true}, {\"id\": \"no_esta\", \"enabled\": true}, {\"id\": \"media\", \"enabled\": false}, {\"id\": 7}, {\"id\": \"futura\", \"enabled\": true}]}";
    fs::remove_all(dir / "copia");
    c = mods::scan(dir, mine, {"MEDIA"});
    CHECK(folders(c) == Names({"alta", "baja", "media", "futura", "carpeta", "rota", "vacia"}));
    notes.clear();
    CHECK(mods::active(c, "auto", {"MEDIA"}, &notes) == Names({"baja"}) && said(notes, "futura: no se carga, pide la versión >=2.0"));  // apagar en el launcher le gana al ini
    const std::string saved = mods::config_text(c, mine);
    CHECK(saved.find("no_esta") != std::string::npos && saved.find("rota") == std::string::npos);
    const mods::Catalog again = mods::scan(dir, saved, {});
    CHECK(folders(again) == folders(c) && again.find("baja")->enabled && !again.find("media")->enabled && mods::config_text(again, saved) == saved);

    // mods_config.json roto o ausente: se avisa y vale lo de siempre
    for (const char *bad : {"", "{\"mods\": [", "[]", "{\"mods\": 3}"}) {
        const mods::Catalog b = mods::scan(dir, std::string(bad), {"media"});
        CHECK(!b.config_ok && !b.notes.empty() && mods::active(b, "auto", {"media"}) == Names({"media"}));
    }
    CHECK(mods::scan_with(dir, work / "no_esta.json", {}).config_ok && mods::scan(work / "no_esta", std::nullopt, {}).mods.empty());
    CHECK(mods::active(mods::scan(work / "no_esta", std::nullopt, {"A", "b"}), "gl1", {"A", "b"}) == Names({"A", "b"}));  // sin mod.json, exactamente lo del ini
}

void short_manifest(const fs::path &work) {
    const fs::path dir = work / "toml";
    write(dir / "oro" / "mod.toml", "id = \"oro\"\nname = \"Oro\"\nversion = \"1.0\"\npriority = 700\nenabled = true\nfeatures = [\"material_maps\"]\n");
    write(dir / "dos" / "mod.toml", "id = 7"), write(dir / "dos" / "mod.json", manifest("dos", ", \"enabled\": true"));  // con los dos vale mod.json
    write(dir / "mal" / "mod.toml", "id = "), write(dir / "nada" / "mod.toml", ""), write(dir / "suelto" / "IMG" / "A.png");
    write(dir / "pack.ZIP"), write(dir / "otra.7z");
    CHECK(mods::manifest_file(dir / "oro") == dir / "oro" / "mod.toml" && mods::manifest_file(dir / "dos") == dir / "dos" / "mod.json" && mods::manifest_file(dir / "suelto").empty());
    // `enabled` es como empieza; el jugador manda despues
    mods::Catalog c = mods::scan(dir, std::nullopt, {"suelto"});
    CHECK(folders(c) == Names({"oro", "dos", "mal", "nada"}) && c.legacy == Names({"suelto"}) && c.find("mal")->problem.starts_with("mod.toml: línea 1") && !c.find("nada")->problem.empty());
    CHECK(c.notes.size() == 1 && said(c.notes, "pack.ZIP: está comprimido"));
    Names notes;
    CHECK(mods::active(c, "vulkan", {"suelto"}, &notes) == Names({"oro", "dos", "suelto"}) && !said(notes, "oro"));
    CHECK(mods::active(c, "opengl", {"suelto"}, &notes) == Names({"oro", "dos", "suelto"}) && said(notes, "oro: material_maps: solo con Vulkan"));  // avisa y se carga igual
    c = mods::scan(dir, "{\"mods\": [{\"id\": \"dos\", \"enabled\": true}, {\"id\": \"oro\", \"enabled\": false}]}", {"oro"});
    CHECK(mods::active(c, "vulkan", {}) == Names({"dos"}) && folders(c)[0] == "dos");
}

void clashes(const fs::path &work) {
    CHECK(mods::target_of("audio/VOZ/Uno.ogg") == "voz/uno.adx" && mods::target_of("DATA/AFSDATA/VOZ/UNO.ADX") == "voz/uno.adx" && mods::target_of("VOZ/UNO.ADX.flac") == "voz/uno.adx");
    CHECK(mods::target_of("textures/TITLE/A.png") == "title/a.png" && mods::target_of("mod.json").empty() && mods::target_of("LEEME.txt").empty() && mods::target_of("audio/VOZ/nota.md").empty());
    CHECK(mods::target_of("config/graphics.json") == "config/graphics.json" && mods::target_of("plugins/x.dll").empty() && mods::target_of("VOZ_LATINA").empty());
    CHECK(mods::target_of("mod.toml").empty() && mods::target_of("bgm/tema.ogg").empty() && mods::target_of("BGM/tracks.json").empty() && mods::target_of("textures/IMG/A_m.png") == "img/a_m.png");
    const fs::path dir = work / "choques";
    write(dir / "a" / "mod.json", manifest("a", ", \"priority\": 200")), write(dir / "b" / "mod.json", manifest("b")), write(dir / "c" / "mod.json", manifest("c", ", \"conflict_group\": \"hud\"")),
        write(dir / "d" / "mod.json", manifest("d", ", \"conflict_group\": \"HUD\""));
    write(dir / "a" / "audio" / "VOZ" / "UNO.ogg"), write(dir / "b" / "VOZ" / "uno.wav"), write(dir / "b" / "audio" / "VOZ" / "DOS.wav");
    const mods::Catalog c = mods::scan(dir, std::nullopt, {"a", "b", "c", "d"});
    const auto x = mods::conflicts(dir, c, "auto");
    CHECK(x.size() == 4 && x.at(0).find("gana este") != std::string::npos && x.at(1).find("Mod a") != std::string::npos && x.at(2).find("grupo") != std::string::npos);
    CHECK(mods::conflicts(dir, mods::scan(dir, std::nullopt, {"a", "c"}), "auto").empty());
}

void overlay(const fs::path &work) {
    const fs::path game = work / "game", dir = work / "capas";
    const std::string adx("\x80\x00\x00\x20", 4), text = "FJF\x01 textos";
    const std::vector<mods::GameFile> files = {{"VOZ/UNO.ADX", game / "uno"}, {"VOZ/DOS.ADX", game / "dos"}, {"VOZ/TRES.ADX", game / "tres"}, {"TITLE/MSG.BIN", game / "msg"}, {"IMG/A.TPL", game / "a"}, {"DATA/V.SFD", game / "v"}};
    for (const auto &f : files) write(f.path, f.key.ends_with(".ADX") ? adx : f.key.ends_with(".BIN") ? text : "original");
    write(dir / "a" / "mod.json", manifest("a")), write(dir / "b" / "mod.json", manifest("b"));
    write(dir / "a" / "audio" / "VOZ" / "UNO.ogg", "roto"), write(dir / "b" / "audio" / "VOZ" / "UNO.wav", "RIFF");
    write(dir / "a" / "audio" / "VOZ" / "DOS.ADX", "roto"), write(dir / "b" / "audio" / "VOZ" / "DOS.ADX", adx + "b");
    write(dir / "a" / "VOZ" / "TRES.ADX", ""), write(dir / "b" / "VOZ" / "OTRO.ADX", adx);
    write(dir / "a" / "text" / "TITLE" / "MSG.BIN", "FJF a"), write(dir / "b" / "text" / "TITLE" / "MSG.BIN", "FJF b");
    write(dir / "a" / "textures" / "IMG" / "A.png"), write(dir / "b" / "textures" / "IMG" / "A.png");
    write(dir / "b" / "video" / "DATA" / "V.SFD", "no es video");
    write(dir / "a" / "config" / "VOZ" / "UNO.ADX", adx), write(dir / "a" / "plugins" / "x.dll");

    const mods::Plan ab = mods::plan(files, dir, {"a", "b"}), ba = mods::plan(files, dir, {"b", "a"}), only = mods::plan(files, dir, {"b"});
    CHECK(ab.files.at("title/msg.bin") == dir / "a" / "text" / "TITLE" / "MSG.BIN" && ba.files.at("title/msg.bin") == dir / "b" / "text" / "TITLE" / "MSG.BIN" && only.files.at("title/msg.bin") == ba.files.at("title/msg.bin"));
    CHECK(ab.sounds.size() == 1 && ab.sounds[0].file == dir / "a" / "audio" / "VOZ" / "UNO.ogg" && ab.sounds[0].next == std::vector<fs::path>({dir / "b" / "audio" / "VOZ" / "UNO.wav"}));
    CHECK(ba.sounds.size() == 1 && ba.sounds[0].file.extension() == ".wav");
    CHECK(ab.files.at("voz/dos.adx") == dir / "b" / "audio" / "VOZ" / "DOS.ADX");  // el de a no es un ADX: el siguiente
    CHECK(!ab.files.contains("voz/tres.adx") && !ab.files.contains("data/v.sfd") && said(ab.notes, "voz/tres.adx: no se usa, vacio"));  // vacio y sin otro: el del juego
    CHECK(ab.pictures.size() == 1 && ab.pictures[0].next.size() == 1 && said(only.notes, "voz/otro.adx: el juego no tiene"));
    CHECK(!said(ab.notes, "x.dll") && !said(ab.notes, "mod.json"));
    CHECK(mods::plan(files, dir, {}).empty());

    // Los mapas de material (_m, _r, _e): cada uno del mod de mas prioridad que lo trae, con imagen propia o sobre la del juego
    const std::vector<mods::GameFile> images = {{"IMG/A.TPL", game / "a"}, {"IMG/B.TPL", game / "b"}, {"IMG/B_m.TPL", game / "bm"}, {"IMG/C.BIN", game / "c"}};
    for (const auto &f : images) write(f.path, "original");
    write(dir / "m1" / "mod.toml", "id = \"m1\"\nname = \"m1\"\nversion = \"1\"\n"), write(dir / "m2" / "mod.json", manifest("m2")), write(dir / "m3" / "mod.json", manifest("m3"));
    write(dir / "m1" / "textures" / "IMG" / "A_M.png"), write(dir / "m1" / "textures" / "IMG" / "C.BIN.4_e.png"), write(dir / "m1" / "IMG" / "nadie_r.png");
    write(dir / "m2" / "textures" / "IMG" / "A.png"), write(dir / "m2" / "textures" / "IMG" / "A_m.png"), write(dir / "m2" / "textures" / "IMG" / "A_r.png"), write(dir / "m2" / "textures" / "IMG" / "B_m.png");
    write(dir / "m3" / "textures" / "IMG" / "A.TPL", "original de otro");  // el archivo entero
    const auto seen = [](const mods::Plan &p, const std::string &key, std::size_t index) -> const mods::Plan::Picture * {
        const auto it = std::ranges::find_if(p.pictures, [&](const auto &x) { return x.key == key && x.index == index; });
        return it == p.pictures.end() ? nullptr : &*it;
    };
    const fs::path one = dir / "m1" / "textures" / "IMG", other = dir / "m2" / "textures" / "IMG";
    const mods::Plan maps = mods::plan(images, dir, {"m1", "m2"});
    const auto *const a = seen(maps, "IMG/A.TPL", 0), *const c4 = seen(maps, "IMG/C.BIN", 4), *const bm = seen(maps, "IMG/B_m.TPL", 0);
    CHECK(a && a->png == other / "A.png" && a->maps[0] == one / "A_M.png" && a->maps[1] == other / "A_r.png" && a->maps[2].empty());
    CHECK(c4 && c4->png.empty() && c4->maps[2] == one / "C.BIN.4_e.png" && c4->maps[0].empty());  // solo un mapa, sobre la imagen del juego
    CHECK(bm && bm->png == other / "B_m.png" && !seen(maps, "IMG/B.TPL", 0) && maps.pictures.size() == 3);  // un archivo del juego que se llama asi es una imagen
    CHECK(said(maps.notes, "nadie_r.png") && mods::plan(images, dir, {"m3", "m2"}).pictures.size() == 1 && !seen(mods::plan(images, dir, {"m3", "m1", "m2"}), "IMG/A.TPL", 0));  // tapados por el archivo entero
    const mods::Plan kept = mods::plan(images, dir, {"m2", "m3"});
    CHECK(seen(kept, "IMG/A.TPL", 0) && seen(kept, "IMG/A.TPL", 0)->source == dir / "m3" / "textures" / "IMG" / "A.TPL" && !seen(kept, "IMG/A.TPL", 0)->maps[1].empty());

    // Sin mod.json no cambia nada de la v0.9: las carpetas por tipo no significan nada y lo dañado no se mira
    write(dir / "v09" / "audio" / "VOZ" / "UNO.wav"), write(dir / "v09" / "VOZ" / "TRES.ADX", "");
    const mods::Plan old = mods::plan(files, dir, {"v09"});
    CHECK(old.sounds.empty() && old.files.contains("voz/tres.adx") && said(old.notes, "audio/voz/uno.wav: el juego no tiene"));
}

void presets(const fs::path &work) {
    mods::Preset p;
    Names notes;
    mods::read_preset("{\"comentario\": \"x\", \"sangre\": true, \"brillo_intensidad\": 40, \"escala\": \"9x\", \"danio_armaduras\": 1, \"fps\": 3}", "a", p, notes);
    mods::read_preset("{\"sangre\": false, \"escala\": \"2x\", \"brillo_intensidad\": 101, \"danio_intensidad\": 55, \"disco_en_ram_mb\": 256}", "b", p, notes);
    CHECK(p.blood == 2u && p.sheen_percent == 40u && p.damage_percent == 55u && p.scale == "2x" && !p.damage && !p.sheen && p.disc_ram_mb == 256 && notes.size() == 4);
    notes.clear();
    mods::read_preset("{\"sangre\": ", "c", p, notes);
    CHECK(notes.size() == 1 && notes[0].starts_with("c: no se usa"));

    // sangre: 0, 1 o 2; true y false son los valores de antes
    for (const auto &[value, level] : {std::pair<const char *, int>{"0", 0}, {"1", 1}, {"2", 2}, {"false", 0}, {"true", 2}, {"3", -1}, {"1.5", -1}, {"-1", -1}, {"\"si\"", -1}}) {
        mods::Preset red;
        notes.clear();
        mods::read_preset(std::string("{\"sangre\": ") + value + "}", "d", red, notes);
        CHECK(level < 0 ? !red.blood && notes.size() == 1 : red.blood == static_cast<std::uint32_t>(level) && notes.empty());
    }

    // La imagen final de los graficos mejorados: el primer mod que fija cada numero manda; sin ninguno, el motor no recibe nada
    mods::Preset look;
    notes.clear();
    CHECK(mods::look_text(look).empty() && mods::numbers_text(look).empty());
    mods::read_preset("{\"bloom\": 0.5, \"contraste\": 1.6, \"parametros\": [1, -2.5, 0, 1000]}", "a", look, notes);
    mods::read_preset("{\"bloom\": 1, \"contraste\": 1.1, \"saturacion\": -1, \"tonos\": \"si\", \"parametros\": [1, 2]}", "b", look, notes);
    CHECK(mods::look_text(look) == "0.5 1.1 1 0" && mods::numbers_text(look) == "1 -2.5 0 1000" && notes.size() == 4);
    mods::read_preset("{\"tonos\": 1, \"saturacion\": 0, \"parametros\": [9, 9, 9, 9]}", "c", look, notes);
    CHECK(mods::look_text(look) == "0.5 1.1 0 1" && mods::numbers_text(look) == "1 -2.5 0 1000" && notes.size() == 4);

    std::vector<mods::BbaScript> s;
    std::string why;
    const std::string good = "{\"version\": 1, \"attacks\": [{\"character\": 10, \"attack\": 2, \"beats\": [{\"at\": 214, \"damage\": 44, \"marks\": 64}, {\"at\": 373.5, \"damage\": 64, \"marks\": 64}]}]}";
    CHECK(mods::read_bba(good, s, why) && mods::bba_table(s) == "10,2,214:44:64|373.5:64:64");
    const auto refused = [&](std::string text, const std::string &a, const std::string &b) { return text.replace(text.find(a), a.size(), b), !mods::read_bba(text, s, why) && !why.empty(); };
    CHECK(refused(good, "373.5", "200") && refused(good, "\"damage\": 44", "\"damage\": 64") && refused(good, "\"character\": 10", "\"character\": 60") && refused(good, "\"attack\": 2", "\"attack\": 3"));
    CHECK(refused(good, "{\"at\": 373.5, \"damage\": 64, \"marks\": 64}", "{\"at\": 373.5, \"damage\": 60, \"marks\": 64}") && refused(good, "attacks", "otra") && s.size() == 1);

    // Los colores de un Big Bang Attack: lo que falta queda de fabrica, y un valor malo tira el archivo entero
    std::vector<mods::BbaPalette> dye;
    const std::string dyes = "{\"attacks\": [{\"character\": 0, \"color\": \"#FF3030\", \"core\": \"#fff0d0\", \"dark\": \"#200000\"}, {\"character\": 23, \"attack\": 2, \"color\": \"#40ffb0\", \"strength\": 0}]}";
    CHECK(mods::read_palettes(dyes, dye, why) && dye.size() == 2 && mods::palette_table(dye) == "0,*,fff0d0,FF3030,200000,100;23,2,,40ffb0,,0" && mods::palette_table({}).empty());
    const auto bad = [&](std::string text, const std::string &a, const std::string &b) { return text.replace(text.find(a), a.size(), b), !mods::read_palettes(text, dye, why) && !why.empty() && dye.size() == 2; };
    CHECK(bad(dyes, "23", "24") && bad(dyes, "\"character\": 0, ", "") && bad(dyes, "\"attack\": 2", "\"attack\": 3") && bad(dyes, "\"attack\": 2", "\"attack\": -1") && bad(dyes, "\"strength\": 0", "\"strength\": 101"));
    CHECK(bad(dyes, "#FF3030", "FF3030") && bad(dyes, "#FF3030", "#FF303") && bad(dyes, "#FF3030", "#FF303g") && bad(dyes, "\"#fff0d0\"", "7") && bad(dyes, "attacks", "otra") && bad(dyes, "}]}", "}"));

    const fs::path dir = work / "extras";
    write(dir / "a" / "mod.json", manifest("a", ", \"locks_resolution_1x\": true, \"online_safe\": false"));
    write(dir / "a" / "config" / "graphics.json", "{\"brillo_armaduras\": true, \"escala\": \"4x\"}"), write(dir / "a" / "config" / "bba_timings.json", good), write(dir / "a" / "config" / "bba_palettes.json", dyes), write(dir / "a" / "shaders" / "blit.wgsl"), write(dir / "a" / "plugins" / "x.dll");
    write(dir / "b" / "mod.json", manifest("b")), write(dir / "b" / "config" / "performance.json", "{\"efectos_ligeros\": true, \"brillo_armaduras\": false}"), write(dir / "b" / "config" / "bba_timings.json", "{"), write(dir / "b" / "config" / "bba_palettes.json", "{\"attacks\": [{\"character\": 0, \"color\": \"#111111\"}]}"), write(dir / "b" / "latino" / "3.bin");
    write(dir / "b" / "shaders" / "blit.wgsl"), write(dir / "viejo" / "config" / "graphics.json", "{\"sangre\": true}");
    const std::string who = "id = 3\nnormal = impacto 1 1 0 0\n", other = "id = 3\nnormal = impacto 2 2 0 0\n";
    write(dir / "a" / "config" / "characters" / "shun.ini", who), write(dir / "b" / "config" / "characters" / "otro.ini", other);
    const mods::Extras e = mods::read_extras(dir, {"a", "b", "viejo"});
    CHECK(e.preset.sheen == true && e.preset.scale == "1x" && e.preset.particles == "menos" && !e.preset.blood);  // el candado de 1x le gana a la escala del mismo mod
    CHECK(e.bba.size() == 1 && e.screens.size() == 2 && e.gs_shaders.empty() && e.latino == dir / "b" / "latino" && e.online_unsafe == Names({"Mod a"}));
    CHECK(said(e.notes, "a/plugins") && said(e.notes, "b/config/bba_timings.json: no se usa") && e.characters.size() == 2);
    CHECK(e.palettes.size() == 3 && e.palettes[0].color == "111111" && e.palettes[1].color == "FF3030" && !said(e.notes, "bba_palettes"));  // el de mas prioridad, al final
    const auto table = [&](std::vector<fs::path> list) { return mods::read_characters(list).table; };
    CHECK(table(e.characters) == table({dir / "a" / "config" / "characters"}) && table({e.characters[1], e.characters[0]}) == table({e.characters[1]}) && table(e.characters) != table({e.characters[1]}));
    // gs.wgsl imita al GS: con --renderer=native no se usa y se dice; con los otros dibujadores, igual que siempre
    Names told;
    const std::vector<fs::path> imitations = {dir / "a" / "shaders" / "gs.wgsl", dir / "b" / "shaders" / "gs.wgsl"};
    CHECK(mods::gs_shaders_for("", imitations, told) == imitations && mods::gs_shaders_for("ref", imitations, told) == imitations && mods::gs_shaders_for("fast", imitations, told) == imitations && told.empty());
    CHECK(mods::gs_shaders_for("native", imitations, told).empty() && told.size() == 2 && told[0].starts_with("a/shaders/gs.wgsl: no se usa con --renderer=native"));
    CHECK(mods::gs_shaders_for("native", {}, told).empty() && told.size() == 2);
    const mods::Extras none = mods::read_extras(dir, {});
    CHECK(none.notes.empty() && none.bba.empty() && !none.preset.scale && none.latino.empty() && mods::read_characters(std::vector<fs::path>{}).table.empty());
}

}  // namespace

int main(int argc, char **argv) {
    const fs::path work = argc > 1 ? argv[1] : "manifest_test";
    fs::remove_all(work);
    json(), toml(), versions(), manifests(), catalog(work), short_manifest(work), clashes(work), overlay(work), presets(work);
    return finish();
}
