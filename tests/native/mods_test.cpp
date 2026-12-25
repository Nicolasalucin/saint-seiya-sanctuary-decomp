// La cascada mods/ -> assets/, los nombres, las imagenes y los sonidos. Todo con archivos inventados aca.
#include "check.hpp"
#include "mods/adx.hpp"
#include "mods/cascade.hpp"
#include "mods/characters.hpp"
#include "mods/flac.hpp"
#include "mods/image.hpp"
#include "mods/swdm.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <fstream>

namespace {

namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;

void write(const fs::path &file, const Bytes &bytes = {1}) {
    fs::create_directories(file.parent_path());
    std::ofstream(file, std::ios::binary).write(reinterpret_cast<const char *>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
}
void put(Bytes &b, std::size_t at, std::uint32_t v, int n) {
    for (int k = 0; k < n; ++k) b[at + static_cast<std::size_t>(k)] = static_cast<std::uint8_t>(v >> (8 * k));
}

// Una TIM2 de 256 colores: el pixel i vale i, y el color i es i en rojo (con los grupos de la paleta cambiados, como en el juego).
Bytes tim(std::uint32_t w, std::uint32_t h) {
    Bytes b(64 + w * h + 1024);
    std::copy_n("TIM2", 4, b.begin());
    put(b, 16, static_cast<std::uint32_t>(48 + w * h + 1024), 4), put(b, 20, 1024, 4), put(b, 24, w * h, 4), put(b, 28, 48, 2), put(b, 30, 256, 2);
    b[34] = 3, b[35] = 5;
    put(b, 36, w, 2), put(b, 38, h, 2);
    for (std::uint32_t i = 0; i < w * h; ++i) b[64 + i] = static_cast<std::uint8_t>(i);
    for (std::uint32_t i = 0; i < 256; ++i) {
        const std::uint32_t g = i >> 3 & 3, k = g == 1 ? i + 8 : g == 2 ? i - 8 : i;
        put(b, 64 + w * h + k * 4, 0x80000000u | i, 4);
    }
    return b;
}

// Un ADX mono de 32 muestras, todas 0 salvo la primera.
Bytes adx() {
    Bytes b(0x24 + 18);
    b[0] = 0x80, b[3] = 0x20, b[4] = 3, b[5] = 18, b[6] = 4, b[7] = 1;
    b[10] = 0x56, b[11] = 0x22, b[15] = 30, b[16] = 1, b[17] = 0xF4, b[18] = 3;
    b[0x24 + 1] = 99, b[0x24 + 2] = 0x70;
    return b;
}

std::vector<std::int16_t> tone(std::size_t frames) {
    std::vector<std::int16_t> s(frames);
    for (std::size_t i = 0; i < frames; ++i) s[i] = static_cast<std::int16_t>(12000 * std::sin(static_cast<double>(i) * 0.06) + 3000 * std::sin(static_cast<double>(i) * 0.9));
    return s;
}

// Suma de a palabras de lo que cubre la entrada: el driver de sonido (SSD.IRX) la rechaza si no da 0.
std::uint32_t entry_sum(const Bytes &b, std::size_t entry) {
    const auto word = [&](std::size_t at) { return static_cast<std::uint32_t>(b[at] | b[at + 1] << 8 | b[at + 2] << 16) | static_cast<std::uint32_t>(b[at + 3]) << 24; };
    std::uint32_t sum = 0;
    for (std::size_t at = 0; at < word(entry + 0x14); at += 4) sum += word(entry + at);
    return sum;
}

// Un banco de gritos de dos sonidos: el primero toca la muestra 0 y el segundo la 2; la 1 es un registro vacio.
Bytes bank() {
    Bytes seds(0x80);
    std::copy_n("seds", 4, seds.begin());
    put(seds, 0x32, 2, 2), put(seds, 0x40, 0x50, 2), put(seds, 0x42, 0x68, 2);
    for (const std::size_t at : {0x50u, 0x68u}) seds[at + 3] = 1, put(seds, at + 8, 12, 2);
    const Bytes track = {0xAA, 0, 60, 20, 0, 0x89, 5, 0, 0x90};
    std::ranges::copy(track, seds.begin() + 0x5C), std::ranges::copy(track, seds.begin() + 0x74);
    seds[0x75] = 2;
    put(seds, 0x14, 0x80, 4), put(seds, 0x10, 0u - entry_sum(seds, 0), 4);
    const Bytes a = mods::spu_encode(tone(5000)), c = mods::spu_encode(tone(700));
    Bytes swdm(0x60 + 3 * 32);
    std::copy_n("swdm", 4, swdm.begin());
    put(swdm, 0x38, 3, 4), put(swdm, 0x48, static_cast<std::uint32_t>(a.size() + c.size()), 4), put(swdm, 0x4C, static_cast<std::uint32_t>(swdm.size()), 4);
    put(swdm, 0xAA, 0xEF06, 2);  // la tercera suena a 18000 Hz, como casi todos los gritos del disco
    put(swdm, 0x64, 16, 4), put(swdm, 0xA0, static_cast<std::uint32_t>(a.size()), 4), put(swdm, 0xA4, 16, 4);
    swdm[0x70] = 'A', swdm[0xB0] = 'C';
    swdm.insert(swdm.end(), a.begin(), a.end()), swdm.insert(swdm.end(), c.begin(), c.end());
    put(swdm, 8, static_cast<std::uint32_t>(swdm.size()), 4);
    put(swdm, 0x14, 0x60 + 3 * 32, 4), put(swdm, 0x10, 0u - entry_sum(swdm, 0), 4);
    Bytes b(32);
    std::copy_n("FJF", 3, b.begin());
    put(b, 4, 2, 2), put(b, 8, 32, 4), put(b, 12, 32 + 0x80, 4), put(b, 16, static_cast<std::uint32_t>(32 + 0x80 + swdm.size()), 4);
    b.insert(b.end(), seds.begin(), seds.end()), b.insert(b.end(), swdm.begin(), swdm.end());
    return b;
}

const mods::Plan::Picture *picture(const mods::Plan &p, const std::string &key, std::size_t index) {
    const auto it = std::ranges::find_if(p.pictures, [&](const auto &x) { return x.key == key && x.index == index; });
    return it == p.pictures.end() ? nullptr : &*it;
}

}  // namespace

void characters(const fs::path &folder) {
    const auto put_text = [&](const char *name, const std::string &text) { write(folder / name, Bytes(text.begin(), text.end())); };
    CHECK(mods::read_characters(folder / "no").table.empty() && mods::read_characters(folder / "no").id == 0);
    put_text("milo.ini", "# otro Milo\nid = 10\nnormal = fuego 3 1 0 3\nmetal = 255 0 51\n");
    const mods::Characters one = mods::read_characters(folder);
    CHECK(one.table == "10,10,1.000,0.000,0.200,4.3.1.0.3,-,-,-,-" && one.id != 0);
    put_text("milo.ini", "id=10\r\nmetal=255 0 51\r\nnormal=fuego 3 1 0 3 ; igual\r\n");
    CHECK(mods::read_characters(folder).id == one.id);  // comentarios, orden y fin de linea no cuentan
    put_text("nuevo.ini", "id = 24\nnombre = Prueba\nbase = 0\nvoz = 24\nbba3 = aguja 6 8 1 14\n");
    const mods::Characters two = mods::read_characters(folder);
    CHECK(two.table == one.table + ";24,0,-1.000,-1.000,-1.000,-,-,-,-,2.6.8.1.14" && two.id != one.id);
    put_text("malo1.ini", "id = 25\n");                        // sin base
    put_text("malo2.ini", "id = 26\nbase = 1\nnormal = laser 1 1 0 0\n");
    put_text("malo3.ini", "id = 27\nbase = 1\nnormal = rayo 1 1 0\n");
    put_text("malo4.ini", "id = 5\nbase = 1\n");
    put_text("malo5.ini", "id = 60\nbase = 1\n");
    put_text("repite.ini", "id = 24\nbase = 3\n");
    const mods::Characters bad = mods::read_characters(folder);
    CHECK(bad.id == two.id && bad.table == two.table && bad.notes.size() == 9);
}

int main(int argc, char **argv) {
    const fs::path work = argc > 1 ? argv[1] : "mods_test";
    fs::remove_all(work);

    // Los nombres de la lista
    std::vector<std::string> bad;
    CHECK((mods::split_names(" DoblajeLatino ,Texturas HD,, doblajelatino", &bad) == std::vector<std::string>{"DoblajeLatino", "Texturas HD"}) && bad.empty());
    CHECK(mods::split_names("../fuera, a/b, c\\d, .., C:, .oculto", &bad).empty() && bad.size() == 6);
    CHECK(mods::split_names("").empty());
    CHECK(mods::picture_name("CHARSEL/A.TPL", 0) == "CHARSEL/A.png" && mods::picture_name("CHARSEL/A.TPL", 2) == "CHARSEL/A.2.png");
    CHECK(mods::picture_name("X/B.BIN", 0) == "X/B.BIN.0.png");

    // La cascada
    const fs::path game = work / "assets", folder = work / "mods";
    std::vector<mods::GameFile> files;
    for (const char *key : {"VOZ/UNO.ADX", "VOZ/DOS.ADX", "VOZ/TRES.ADX", "VOZ/CUATRO.ADX", "IMG/A.TPL", "IMG/B.TPL", "IMG/C.BIN", "SYSTEM.CNF"}) files.push_back({key, game / key});
    write(folder / "Alta" / "VOZ" / "uno.wav"), write(folder / "Alta" / "VOZ" / "DOS.adx"), write(folder / "Alta" / "IMG" / "a.png"), write(folder / "Alta" / "IMG" / "a.12.png");
    write(folder / "Alta" / "IMG" / "B.TPL"), write(folder / "Alta" / "LEEME.txt"), write(folder / "Alta" / "IMG" / "nada.png");
    write(folder / "Baja" / "VOZ" / "UNO.ADX"), write(folder / "Baja" / "VOZ" / "DOS.ogg"), write(folder / "Baja" / "DATA" / "AFSDATA" / "VOZ" / "TRES.ADX.ogg"), write(folder / "Baja" / "VOZ" / "TRES.wav");
    write(folder / "Baja" / "IMG" / "A.png"), write(folder / "Baja" / "IMG" / "B.png"), write(folder / "Baja" / "IMG" / "C.BIN.3.png"), write(folder / "Baja" / "IMG" / "A.TPL");
    write(folder / "Apagado" / "SYSTEM.CNF");
    const mods::Plan p = mods::plan(files, folder, {"Alta", "Baja", "NoEsta"});
    CHECK(p.files.size() == 3 && p.files.at("voz/dos.adx") == folder / "Alta" / "VOZ" / "DOS.adx" && p.files.contains("img/b.tpl") && p.files.contains("img/a.tpl"));
    CHECK(p.sounds.size() == 2);
    const auto sound = [&](const std::string &key) {
        const auto it = std::ranges::find_if(p.sounds, [&](const auto &s) { return s.key == key; });
        return it == p.sounds.end() ? std::string() : it->file.lexically_relative(folder).generic_string();
    };
    CHECK(sound("VOZ/UNO.ADX") == "Alta/VOZ/uno.wav");  // el de mas prioridad, aunque el otro traiga el archivo tal cual
    CHECK(sound("VOZ/TRES.ADX").starts_with("Baja/"));
    CHECK(p.pictures.size() == 3);
    CHECK(picture(p, "IMG/A.TPL", 0) && picture(p, "IMG/A.TPL", 0)->png == folder / "Alta" / "IMG" / "a.png" && picture(p, "IMG/A.TPL", 0)->source == folder / "Baja" / "IMG" / "A.TPL");
    CHECK(picture(p, "IMG/A.TPL", 12));
    CHECK(!picture(p, "IMG/B.TPL", 0));  // el archivo entero lo cambio un mod con mas prioridad
    CHECK(picture(p, "IMG/C.BIN", 3) && picture(p, "IMG/C.BIN", 3)->source == game / "IMG/C.BIN");
    CHECK(std::ranges::any_of(p.notes, [](const std::string &n) { return n.find("NoEsta") != std::string::npos; }));
    CHECK(std::ranges::any_of(p.notes, [](const std::string &n) { return n.find("nada.png") != std::string::npos; }));
    CHECK(std::ranges::none_of(p.notes, [](const std::string &n) { return n.find("leeme") != std::string::npos; }));
    CHECK(mods::plan(files, folder, {}).empty() && mods::plan(files, work / "nada", {"Alta"}).empty());

    // Doblaje (VOZ_LATINA): los indices de START/SEL/WIN que el mod no trae se cubren con sus otras tomas del grupo
    std::vector<mods::GameFile> voices;
    for (const char *key : {"BGM/START/21/START21_00.ADX", "BGM/START/21/START21_01.ADX", "BGM/START/21/START21_02.ADX",
                            "BGM/VOICE/WIN/WIN21_00.ADX", "BGM/VOICE/WIN/WIN21_01.ADX", "BGM/BBA/21_00.ADX", "BGM/BBA/21_01.ADX"})
        voices.push_back({key, game / key});
    write(folder / "Dub" / "VOZ_LATINA"), write(folder / "Dub" / "bgm" / "start" / "21" / "start21_00.ogg"),
        write(folder / "Dub" / "bgm" / "start" / "21" / "start21_01.ogg"), write(folder / "Dub" / "bgm" / "bba" / "21_00.ogg");
    write(folder / "Otro" / "bgm" / "voice" / "win" / "win21_00.ogg");
    const mods::Plan d = mods::plan(voices, folder, {"Dub", "Otro"});
    const auto from_dub = [&](const std::string &key) {
        const auto it = std::ranges::find_if(d.sounds, [&](const auto &s) { return s.key == key; });
        return it == d.sounds.end() ? std::string() : it->file.lexically_relative(folder).generic_string();
    };
    CHECK(from_dub("BGM/START/21/START21_02.ADX") == "Dub/bgm/start/21/start21_00.ogg");  // por turno, desde la primera
    CHECK(from_dub("BGM/BBA/21_01.ADX").empty());       // las tecnicas no son tomas intercambiables
    CHECK(from_dub("BGM/VOICE/WIN/WIN21_01.ADX").empty() && from_dub("BGM/VOICE/WIN/WIN21_00.ADX") == "Otro/bgm/voice/win/win21_00.ogg");
    CHECK(d.sounds.size() == 5);

    // Las imagenes
    Bytes two = tim(16, 16);
    two.resize(two.size() + 7);
    const Bytes second = tim(8, 4);
    two.insert(two.end(), second.begin(), second.end());
    const std::vector<mods::Image> found = mods::images(two);
    CHECK(found.size() == 2 && found[0].width == 16 && found[0].height == 16 && found[1].height == 4 && found[0].colors.size() == 256);
    if (found.size() == 2) {
        bool right = true;
        const Bytes rgba = found[0].rgba();
        for (std::size_t i = 0; i < 256; ++i) right = right && found[0].colors[i] == (0x80000000u | i) && rgba[i * 4] == i && rgba[i * 4 + 3] == 255;
        CHECK(right);
        const Bytes png = mods::png(rgba, 16, 16);
        std::uint32_t w = 0, h = 0;
        CHECK(mods::png_size(png, w, h) && w == 16 && h == 16);
        CHECK(!mods::png_size(Bytes(24), w, h));
    }
    two.resize(200);
    CHECK(mods::images(two).empty());  // cortada

    // Los sonidos
    mods::Sound s;
    CHECK(mods::adx_decode(adx(), s) && s.channels == 1 && s.rate == 22050 && !s.loop && s.samples.size() == 30 && s.samples[0] == 700);
    CHECK(mods::wav(s).size() == 44 + 60);
    CHECK(!mods::adx_decode({1, 2, 3}, s));

    // La repeticion de la musica: entra donde entraba la original, en un bloque que empieza en un sector
    mods::Sound tune;
    tune.channels = 2, tune.rate = 48000, tune.loop = true, tune.loop_start = 9632, tune.loop_end = 1072108;
    const auto points = [&](std::uint32_t frames, std::uint32_t start, std::uint32_t end) {
        const mods::LoopPoints l = mods::loop_points(tune, 1269793, frames);
        return l.start == start && l.end == end;
    };
    CHECK(points(1269793, 9632, 1072108) && points(900000, 9632, 900000) && points(2000000, 9632, 2000000) && points(50000, 0, 50000));
    Bytes plain(0x28 + 2000 * 36 + 18);
    const Bytes one = adx();
    std::copy_n(one.begin(), 18, plain.begin());
    plain[3] = 0x24, plain[7] = 2, plain[0x0D] = 0, plain[0x0E] = 64000 >> 8, plain[0x0F] = 64000 & 255;
    for (std::size_t i = 0x28; i + 18 < plain.size(); ++i) plain[i] = static_cast<std::uint8_t>(i * 7 & 0x1F);
    const Bytes tuned = mods::with_loop(plain, {9632, 63990});
    const auto be = [&](std::size_t at) { return std::size_t{tuned[at]} << 24 | std::size_t{tuned[at + 1]} << 16 | std::size_t{tuned[at + 2]} << 8 | tuned[at + 3]; };
    CHECK(!tuned.empty() && tuned.size() % 2048 == 0);
    if (!tuned.empty()) {
        const std::size_t data = (be(0) & 0xFFFF) + 4;
        CHECK(data == 1452 && be(0x2C) == 12288 && be(0x28) == 9632 && be(0x30) == 63990 && be(0x34) == data + 2000 * 36);  // los de BGM/B01.ADX
        mods::Sound a, b;
        CHECK(mods::adx_decode(plain, a) && mods::adx_decode(tuned, b) && a.samples == b.samples && !a.loop && b.loop && b.loop_start == 9632 && b.loop_end == 63990);
    }
    CHECK(mods::with_loop(plain, {9632, 64001}).empty() && mods::with_loop(plain, {5, 6000}).empty() && mods::with_loop({1, 2}, {0, 1}).empty());

    // Los gritos de combate: cambiar una muestra no toca las otras y alarga su nota
    const Bytes voice = bank();
    std::vector<mods::BankChange> none;
    CHECK(mods::bank_replace(voice, none, voice.size()) == voice);
    const auto shape = mods::bank_samples(voice);
    CHECK(shape.size() == 3 && shape[0].name == "A" && shape[0].frames >= 5000 && shape[1].frames == 0 && shape[2].name == "C");
    CHECK(shape[0].rate == 48000 && shape[2].rate == 18004);
    std::vector<mods::BankChange> change{{2, tone(18004), {}}, {1, tone(50), {}}, {9, tone(50), {}}, {0, tone(90000), {}}};
    const Bytes changed = mods::bank_replace(voice, change, voice.size() + 30000);
    const auto after = mods::bank_samples(changed);
    CHECK(change[0].why.empty() && !change[1].why.empty() && !change[2].why.empty() && !change[3].why.empty());  // la 0 no entra
    CHECK(after.size() == 3 && after[0].frames == shape[0].frames && after[1].frames == 0 && after[2].frames >= 18004 && after[2].rate == 18004 && after[2].name == "C");
    CHECK(changed.size() > 200 && changed[32 + 0x5F] == 20 && changed[32 + 0x77] + changed[32 + 0x78] * 256 == 192 + 8 - 5);
    CHECK(entry_sum(changed, 32) == 0 && entry_sum(changed, 32 + 0x80) == 0 && !std::equal(changed.begin() + 48, changed.begin() + 52, voice.begin() + 48));
    // Un segundo de 440 Hz y 15000 Hz a 48000 Hz pasa a un segundo de 440 Hz solo: lo que no cabe a 18000 Hz se corta, no se dobla
    const auto wave = [](double hz, std::uint32_t rate, std::size_t n) {
        std::vector<std::int16_t> s(n);
        for (std::size_t i = 0; i < n; ++i) s[i] = static_cast<std::int16_t>(std::lround(8000 * std::sin(2 * 3.14159265358979 * hz * static_cast<double>(i) / rate)));
        return s;
    };
    std::vector<std::int16_t> both = wave(440, 48000, 48000);
    const std::vector<std::int16_t> high = wave(15000, 48000, 48000);
    for (std::size_t i = 0; i < both.size(); ++i) both[i] = static_cast<std::int16_t>(both[i] + high[i]);
    const std::vector<std::int16_t> low = mods::resample(both, 48000, 18000), want = wave(440, 18000, 18000);
    int worst = 0;
    for (std::size_t i = 200; i + 200 < std::min(low.size(), want.size()); ++i) worst = std::max(worst, std::abs(low[i] - want[i]));
    CHECK(low.size() == 18000 && worst < 40 && mods::resample(both, 48000, 48000) == both);
    const std::vector<std::int16_t> sung = tone(5000);
    const Bytes coded = mods::spu_encode(sung);
    const std::vector<std::int16_t> heard = mods::spu_decode(coded.data(), coded.size());
    double error = 0, power = 0;
    for (std::size_t i = 0; i < sung.size() && 28 + i < heard.size(); ++i) {
        error += std::pow(static_cast<double>(heard[28 + i]) - static_cast<double>(sung[i]), 2), power += std::pow(static_cast<double>(sung[i]), 2);
    }
    CHECK(coded.size() % 16 == 0 && coded[1] == 0 && coded[17] == 4 && coded[coded.size() - 31] == 1 && coded[coded.size() - 15] == 7);
    CHECK(heard.size() >= 28 + sung.size() && error < power / 100);
    Bytes torn = voice;
    torn.resize(voice.size() / 2);
    CHECK(mods::bank_samples(torn).empty() && mods::bank_replace({1, 2}, change, 100).empty());

    const fs::path arena = work / "arena";
    const std::vector<mods::GameFile> banks = {{"SE/SE_BATTLE_05.BIN", arena / "b5"}, {"SE/SE_BATTLEVOICE_05.BIN", arena / "v5"}, {"SE/SE_BATTLE_06.BIN", arena / "b6"}, {"SE/SE_BATTLEVOICE_06.BIN", arena / "v6"}, {"SE/SE_SYSTEM.BIN", arena / "s"}};
    write(arena / "b5", Bytes(100)), write(arena / "v5", Bytes(500)), write(arena / "b6", Bytes(300)), write(arena / "v6", Bytes(400)), write(arena / "s");
    for (const char *f : {"Uno/SE/SE_BATTLEVOICE_05/12.ogg", "Uno/SE/SE_BATTLEVOICE_05/12.flac", "Uno/SE/SE_BATTLEVOICE_05/003.wav", "Uno/SE/SE_BATTLEVOICE_05/x.wav", "Uno/SE/SE_SYSTEM/1.wav",
                          "Dos/SE/SE_BATTLEVOICE_05/12.wav", "Dos/SE/SE_BATTLEVOICE_06/0.wav", "Tres/SE/SE_BATTLEVOICE_06.BIN"})
        write(work / f);
    const mods::Plan fight = mods::plan(banks, work, {"Uno", "Dos", "Tres"});
    CHECK(fight.banks.size() == 2 && fight.banks[0].samples.size() == 2 && fight.banks[0].samples.at(12).extension() == ".flac" && fight.banks[0].samples.contains(3));
    CHECK(fight.banks.size() == 2 && fight.banks[0].limit == 500 && fight.banks[1].limit == 400 && fight.banks[1].source == work / "Tres" / "SE" / "SE_BATTLEVOICE_06.BIN");
    const mods::Plan other = mods::plan(banks, work, {"Tres", "Dos"});  // el banco 06 entero de Tres va antes que la muestra de Dos
    CHECK(other.banks.size() == 1 && other.banks[0].key == "SE/SE_BATTLEVOICE_05.BIN" && fight.files.size() == 1);
    CHECK(std::ranges::count_if(fight.notes, [](const std::string &n) { return n.ends_with("no se usa"); }) == 2);

    // FLAC: un bloque constante de 192 cuadros; un byte cambiado no pasa la suma
    Bytes flac = {'f', 'L', 'a', 'C', 0x80, 0, 0, 34, 0, 192, 0, 192, 0, 0, 0, 0, 0, 0, 0x0B, 0xB8, 0x00, 0xF0, 0, 0, 0, 192};
    flac.resize(42);
    const std::size_t frame = flac.size();
    flac.insert(flac.end(), {0xFF, 0xF8, 0x10, 0x08, 0x00});
    const auto crc = [&](unsigned width, unsigned poly) {
        unsigned v = 0;
        for (std::size_t i = frame; i < flac.size(); ++i) {
            v ^= static_cast<unsigned>(flac[i]) << (width - 8);
            for (int k = 0; k < 8; ++k) v = (v >> (width - 1) & 1 ? v << 1 ^ poly : v << 1) & ((1u << width) - 1);
        }
        return v;
    };
    flac.push_back(static_cast<std::uint8_t>(crc(8, 0x07)));
    flac.insert(flac.end(), {0x00, 0x12, 0x34});
    const unsigned tail = crc(16, 0x8005);
    flac.push_back(static_cast<std::uint8_t>(tail >> 8)), flac.push_back(static_cast<std::uint8_t>(tail));
    mods::Sound plainest;
    std::string why;
    CHECK(mods::flac_decode(flac, plainest, why) && plainest.rate == 48000 && plainest.channels == 1 && plainest.samples == std::vector<std::int16_t>(192, 0x1234));
    ++flac[frame + 7];
    CHECK(!mods::flac_decode(flac, plainest, why) && !why.empty());

    // La plantilla
    for (const mods::GameFile &f : files) write(f.path);
    write(game / "VOZ/UNO.ADX", adx()), write(game / "IMG/A.TPL", tim(16, 16)), write(game / "IMG/C.BIN", two);
    const fs::path out = work / "mod_templates";
    mods::Exported e = mods::export_base(files, out, 3);
    CHECK(e.sounds == 1 && e.pictures == 1 && e.kept == 0 && e.failed == 3);
    CHECK(fs::exists(out / "VOZ/UNO.wav") && fs::exists(out / "IMG/A.png") && fs::exists(out / "LEEME.txt"));
    e = mods::export_base(files, out, 3);
    CHECK(e.sounds == 0 && e.pictures == 0 && e.kept == 2);  // no pisa lo que ya esta
    const mods::Plan again = mods::plan(files, work, {"mod_templates"});
    CHECK(again.sounds.size() == 1 && again.pictures.size() == 1 && again.files.empty());  // los nombres que escribe son los que se leen

    // La suma con la que se comparan los mods de los dos jugadores: mismo largo, cambia el principio, un tramo del medio o el final
    const auto sample = [&](std::size_t size, std::size_t from, std::size_t count) {
        Bytes b(size);
        for (std::size_t i = from; i < from + count; ++i) b[i] = 1;
        write(work / "muestra.wav", b);
        return mods::file_sum(work / "muestra.wav");
    };
    const std::uint64_t same = sample(3000003, 0, 0);
    CHECK(same == sample(3000003, 0, 0) && same != sample(3000004, 0, 0));
    for (std::size_t at : {std::size_t{0}, std::size_t{1500000}, std::size_t{1048575}, std::size_t{1048576}, std::size_t{3000002}}) CHECK(same != sample(3000003, at, 1));
    CHECK(sample(500, 0, 0) != sample(500, 250, 1) && sample(0, 0, 0) != sample(1, 0, 0));
    CHECK_THROWS("no se puede leer", mods::file_sum(work / "no_esta.wav"));
    {  // el patron de tres bits que anulaba la suma anterior: el bit 63 de una palabra, y los bits 63 y 34 de la siguiente
        Bytes b(3000003, 0);
        write(work / "muestra.wav", b);
        const std::uint64_t before = mods::file_sum(work / "muestra.wav");
        b[8 * 1000 + 7] ^= 0x80, b[8 * 1001 + 7] ^= 0x80, b[8 * 1001 + 4] ^= 0x04;
        write(work / "muestra.wav", b);
        CHECK(before != mods::file_sum(work / "muestra.wav"));
    }

    std::atomic<int> sum{0};
    mods::in_parallel(100, 4, [&](std::size_t i) { sum += static_cast<int>(i); });
    CHECK(sum == 4950);
    characters(work / "personajes");
    CHECK_THROWS("basta", mods::in_parallel(10, 3, [](std::size_t i) { if (i == 5) throw std::runtime_error("basta"); }));
    return finish();
}
