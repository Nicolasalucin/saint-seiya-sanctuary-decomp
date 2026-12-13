// La cascada mods/ -> assets/, los nombres, las imagenes y los sonidos. Todo con archivos inventados aca.
#include "check.hpp"
#include "mods/adx.hpp"
#include "mods/cascade.hpp"
#include "mods/image.hpp"

#include <algorithm>
#include <atomic>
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

const mods::Plan::Picture *picture(const mods::Plan &p, const std::string &key, std::size_t index) {
    const auto it = std::ranges::find_if(p.pictures, [&](const auto &x) { return x.key == key && x.index == index; });
    return it == p.pictures.end() ? nullptr : &*it;
}

}  // namespace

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
    CHECK_THROWS("basta", mods::in_parallel(10, 3, [](std::size_t i) { if (i == 5) throw std::runtime_error("basta"); }));
    return finish();
}
