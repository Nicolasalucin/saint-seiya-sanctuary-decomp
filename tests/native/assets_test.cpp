// Prueba src/assets con un disco inventado (ningún dato del juego): lectura, rechazos, instalación, disco virtual y mods.
#include "assets/afs.hpp"
#include "assets/asset_disc.hpp"
#include "assets/install.hpp"
#include "assets/sha1.hpp"
#include "assets/sha256.hpp"
#include "check.hpp"

#include <cstring>
#include <fstream>
#include <iterator>

namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;
using assets::kSector;

static std::string hash(const Bytes &b) {
    assets::Sha256 s;
    s.add(b.data(), b.size());
    return s.hex();
}
static void pad(Bytes &b) { b.resize((b.size() + kSector - 1) / kSector * kSector); }
static void write(const fs::path &p, const Bytes &b) {
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary).write(reinterpret_cast<const char *>(b.data()), static_cast<std::streamsize>(b.size()));
}
static Bytes slurp(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return Bytes(std::istreambuf_iterator<char>(in), {});
}
static Bytes fill(std::size_t n, int seed) {
    Bytes b(n);
    for (std::size_t i = 0; i < n; ++i) b[i] = static_cast<std::uint8_t>(i * 7 + static_cast<std::size_t>(seed) * 31 + 1);
    return b;
}

static Bytes make_afs(const std::vector<std::pair<std::string, Bytes>> &files) {
    Bytes out(16 + files.size() * 8), names;
    std::memcpy(out.data(), "AFS\0", 4);
    assets::put_le32(&out[4], static_cast<std::uint32_t>(files.size()));
    pad(out);
    for (std::size_t i = 0; i < files.size(); ++i) {
        assets::put_le32(&out[8 + i * 8], static_cast<std::uint32_t>(out.size()));
        assets::put_le32(&out[12 + i * 8], static_cast<std::uint32_t>(files[i].second.size()));
        out.insert(out.end(), files[i].second.begin(), files[i].second.end());
        pad(out);
        Bytes row(48);
        std::memcpy(row.data(), files[i].first.data(), files[i].first.size());
        names.insert(names.end(), row.begin(), row.end());
    }
    assets::put_le32(&out[8 + files.size() * 8], static_cast<std::uint32_t>(out.size()));
    assets::put_le32(&out[12 + files.size() * 8], static_cast<std::uint32_t>(names.size()));
    out.insert(out.end(), names.begin(), names.end());
    return out;
}

static Bytes record(const std::string &name, std::uint32_t sector, std::uint32_t size, bool dir) {
    Bytes r((33 + name.size() + 1) / 2 * 2);
    r[0] = static_cast<std::uint8_t>(r.size());
    const auto both = [&](std::size_t at, std::uint32_t v) {
        assets::put_le32(&r[at], v);
        for (std::size_t i = 0; i < 4; ++i) r[at + 4 + i] = static_cast<std::uint8_t>(v >> (24 - 8 * i));
    };
    both(2, sector);
    both(10, size);
    r[25] = dir ? 2 : 0;
    r[32] = static_cast<std::uint8_t>(name.size());
    std::memcpy(&r[33], name.data(), name.size());
    return r;
}

// Raíz en el sector 18, DATA en el 19; los archivos detrás.
struct Disc {
    Bytes image;
    assets::KnownDisc known{"PRUEBA", "PROG.01", "DATA/ALL.AFS", {}};
    std::vector<std::pair<std::string, Bytes>> inner{{"A.BIN", fill(3000, 1)}, {"a.bin", fill(10, 2)}, {"C.ADX", fill(2048, 3)}};
    Bytes program, afs;

    Disc() {
        const std::string text = std::string("\x7F" "ELF\0codigo\0DATA\\SUELTO.SFD\0UNO\\A.BIN\0DOS\\SUB\\a.bin\0sobra\\x.bin\0UNO\\C.ADX\0", 79);
        program.assign(text.begin(), text.end());
        afs = make_afs(inner);
        image.assign(24 * kSector, 0);
        image[16 * kSector] = 1;
        std::memcpy(&image[16 * kSector + 1], "CD001", 5);
        std::memcpy(&image[16 * kSector + 40], "PRUEBA                          ", 32);
        const Bytes root = record(std::string(1, '\0'), 18, kSector, true);
        std::copy(root.begin(), root.end(), &image[16 * kSector + 156]);
        std::size_t at_root = 18 * kSector, at_data = 19 * kSector;
        const auto add = [&](std::size_t &at, const Bytes &r) {
            std::copy(r.begin(), r.end(), &image[at]);
            at += r.size();
        };
        add(at_root, root);
        add(at_root, record(std::string(1, '\1'), 18, kSector, true));
        add(at_root, record("DATA", 19, kSector, true));
        const auto put = [&](std::size_t &dir, const std::string &path, const std::string &name, const Bytes &bytes) {
            const auto sector = static_cast<std::uint32_t>(image.size() / kSector);
            const Bytes r = record(name + ";1", sector, static_cast<std::uint32_t>(bytes.size()), false);
            std::copy(r.begin(), r.end(), &image[dir]);
            dir += r.size();
            image.insert(image.end(), bytes.begin(), bytes.end());
            pad(image);
            known.files[path] = hash(bytes);
        };
        put(at_root, "PROG.01", "PROG.01", program);
        put(at_data, "DATA/ALL.AFS", "ALL.AFS", afs);
        put(at_data, "DATA/SUELTO.SFD", "SUELTO.SFD", fill(5000, 4));
        image.resize(image.size() + 3 * kSector);
        image.back() = 0x5A;  // un dato que no es de ningún archivo, como el último sector del disco real
    }
    assets::IsoImage iso() const {
        return {[this](std::uint64_t at, void *out, std::size_t n) { return std::memcpy(out, &image[at], n), n; }, image.size()};
    }
};

static Bytes all(const assets::AssetDisc &d) {
    Bytes out(d.bytes());
    d.read(0, out.data(), out.size());
    return out;
}
// El disco virtual visto como lo ve el juego: sistema de archivos y, dentro, el AFS.
static Bytes inner_file(const assets::AssetDisc &d, std::size_t id, std::string *name = nullptr) {
    const assets::IsoImage iso([&](std::uint64_t at, void *out, std::size_t n) { return d.read(at, out, n); }, d.bytes());
    const assets::IsoEntry *e = iso.find("DATA/ALL.AFS");
    const std::uint64_t base = std::uint64_t{e->sector} * kSector;
    const assets::Afs afs = assets::read_afs([&](std::uint64_t at, void *out, std::size_t n) { return d.read(base + at, out, n); }, e->size);
    Bytes out(afs.entries[id].size);
    d.read(base + afs.entries[id].offset, out.data(), out.size());
    if (name) *name = afs.entries[id].name;
    return out;
}

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    const fs::path work = argv[1];
    fs::remove_all(work);
    fs::create_directories(work);

    // SHA-256: vectores del estándar, y en trozos.
    CHECK(hash({}) == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    CHECK(hash({'a', 'b', 'c'}) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    {  // SHA-1 y MD5: vectores de FIPS 180 y RFC 1321, más uno de varios bloques partido en pedazos
        const auto digest = [](auto d, const std::string &text, std::size_t step) {
            for (std::size_t i = 0; i < text.size(); i += step) d.add(text.data() + i, std::min(step, text.size() - i));
            return d.hex();
        };
        const std::string million(1000000, 'a');
        CHECK(digest(assets::Sha1{}, "", 1) == "da39a3ee5e6b4b0d3255bfef95601890afd80709");
        CHECK(digest(assets::Sha1{}, "abc", 1) == "a9993e364706816aba3e25717850c26c9cd0d89d");
        CHECK(digest(assets::Sha1{}, million, 777) == "34aa973cd4c4daa4f61eeb2bdbad27316534016f");
        CHECK(digest(assets::Md5{}, "", 1) == "d41d8cd98f00b204e9800998ecf8427e");
        CHECK(digest(assets::Md5{}, "abc", 1) == "900150983cd24fb0d6963f7d28e17f72");
        CHECK(digest(assets::Md5{}, "12345678901234567890123456789012345678901234567890123456789012345678901234567890", 7) == "57edf4a22be3c955ac49da2e2107b67a");
        CHECK(assets::saint_seiya().program_sha1 == "af4b63489436ef6c84b0c5610a6c5081a34d9552" && assets::saint_seiya().program_md5 == "1c438b041720a1264a8c741e83224ffc");
    }
    {
        const Bytes b = fill(200, 9);
        for (std::size_t cut = 0; cut <= b.size(); cut += 13) {
            assets::Sha256 s;
            s.add(b.data(), cut);
            s.add(b.data() + cut, b.size() - cut);
            CHECK(s.hex() == hash(b));
        }
    }

    CHECK(assets::saint_seiya().files.size() == 17);
    CHECK(assets::saint_seiya().files.at("SLES_532.01") == "e5f23e88561f7f5175589eae873366f1f8eee74a4c2da19e57e44a0a6840eb53");

    for (const char *good : {"A.BIN", "UNO/A.BIN", "comic/main/01_sp.bin"}) CHECK(assets::safe_relative(good));
    for (const char *bad : {"", "/A", "../A", "A/../B", "A//B", "C:/A", "A\\B", "A/", "A B", "nul", "X/COM1.BIN", "A.", ".git", "\xC3\xB1"}) CHECK(!assets::safe_relative(bad));

    const Disc disc;
    {
        const assets::IsoImage iso = disc.iso();
        CHECK(iso.volume_id() == "PRUEBA");
        CHECK(iso.files().size() == 3);
        CHECK(iso.find("data/suelto.sfd") && iso.find("data/suelto.sfd")->size == 5000);
        CHECK(!iso.find("DATA"));
    }
    // Imágenes dañadas: error con motivo, nunca una lectura fuera de lugar.
    const auto broken = [&](const std::string &why, auto change) {
        Disc d;
        change(d.image);
        CHECK_THROWS(why, d.iso());
    };
    broken("múltiplo", [](Bytes &b) { b.pop_back(); });
    broken("ISO 9660", [](Bytes &b) { b[16 * kSector + 1] = 'X'; });
    broken("fuera de la imagen", [](Bytes &b) { b.resize(26 * kSector); });
    broken("chico", [](Bytes &b) { b.resize(kSector); });
    broken("dañado", [](Bytes &b) { b[18 * kSector] = 20; });
    broken("dañado", [](Bytes &b) { b[18 * kSector + 32] = 200; });
    broken("repetido", [](Bytes &b) { assets::put_le32(&b[18 * kSector + 34 * 2 + 2], 18); });  // DATA apunta a la raíz
    broken("imposible", [](Bytes &b) { assets::put_le32(&b[16 * kSector + 156 + 10], 0x7FFFFFFF); });

    // Instalación y disco virtual idéntico.
    const fs::path iso_file = work / "juego.iso", home = work / "assets";
    write(iso_file, disc.image);
    write(work / "a_otro.iso", fill(40 * kSector, 5));
    CHECK(assets::find_iso({work / "no_existe", work}, disc.known) == iso_file);
    CHECK(!assets::find_iso({work}, assets::saint_seiya()));
    CHECK(!assets::installed(home));
    double last = -1;
    bool forward = true;
    assets::install(iso_file, home, disc.known, [&](double d, const std::string &) { return forward = forward && d >= last, last = d, true; });
    CHECK(forward && last == 1.0);
    CHECK(assets::installed(home) && !fs::exists(work / "assets.parcial") && fs::is_directory(home / "mods"));
    CHECK(slurp(home / "DATA/ALL/UNO/A.BIN") == disc.inner[0].second);
    CHECK(slurp(home / "DATA/ALL/DOS/SUB/a.bin") == disc.inner[1].second);
    CHECK(slurp(home / "DATA/SUELTO.SFD") == fill(5000, 4));
    {
        const assets::AssetDisc d(home);
        CHECK(all(d) == disc.image);
        CHECK(d.files() == 5 && d.replaced() == 0 && d.notes().empty());
        Bytes odd(3001);  // una lectura cualquiera, a caballo de varios tramos
        CHECK(d.read(disc.image.size() - 3000, odd.data(), odd.size()) == 3000);
        CHECK(std::equal(odd.begin(), odd.begin() + 3000, disc.image.end() - 3000));
        CHECK(d.read(disc.image.size(), odd.data(), 1) == 0);
    }
    CHECK_THROWS("ya hay una instalación", assets::install(iso_file, home, disc.known));

    // Lo que se rechaza no deja nada a medias.
    const auto refused = [&](const std::string &why, auto change) {
        Disc d;
        const assets::KnownDisc original = d.known;
        change(d);
        write(work / "mala.iso", d.image);
        CHECK_THROWS(why, assets::install(work / "mala.iso", work / "mala", original));
        CHECK(!fs::exists(work / "mala/disc_manifest.tsv") && !fs::exists(work / "mala.parcial"));
    };
    refused("otro disco", [](Disc &d) { d.image[16 * kSector + 40] = 'X'; });
    refused("PROG.01 no coincide", [](Disc &d) { d.image[24 * kSector + 5] ^= 1; });
    refused("DATA/ALL.AFS no coincide", [](Disc &d) { d.image[26 * kSector + 9] ^= 1; });
    refused("DATA/SUELTO.SFD no coincide", [](Disc &d) { d.image[d.image.size() - 5 * kSector] ^= 1; });
    CHECK_THROWS("cancelada", assets::install(iso_file, work / "mala", disc.known, [](double d, const std::string &) { return d < 0.5; }));
    CHECK(!fs::exists(work / "mala.parcial"));
    write(work / "ocupada/algo.txt", fill(3, 1));
    CHECK_THROWS("tiene otros archivos", assets::install(iso_file, work / "ocupada", disc.known));
    CHECK(fs::exists(work / "ocupada/algo.txt"));

    // Los mods del usuario sobreviven a una reinstalación, a una que falla y a una cortada justo al final.
    write(work / "con_mods/mods/UNO/A.BIN", fill(5, 7));
    CHECK_THROWS("cancelada", assets::install(iso_file, work / "con_mods", disc.known, [](double, const std::string &) { return false; }));
    CHECK(slurp(work / "con_mods/mods/UNO/A.BIN") == fill(5, 7));
    fs::rename(work / "con_mods", work / "con_mods.parcial");
    assets::install(iso_file, work / "con_mods", disc.known);
    CHECK(slurp(work / "con_mods/mods/UNO/A.BIN") == fill(5, 7));

    // Y a un fallo después de mover mods/, al poner la carpeta en su lugar (algo la ocupa): lo copiado se conserva y la próxima vez alcanza
    // con terminar, sin la ISO de nuevo.
    write(work / "trabada/mods/UNO/A.BIN", fill(5, 7));
    CHECK_THROWS("no se pudo renombrar", assets::install(iso_file, work / "trabada", disc.known, [&](double, const std::string &) {
                     write(work / "trabada/ajeno.txt", fill(3, 1));
                     return true;
                 }));
    CHECK(slurp(work / "trabada/mods/UNO/A.BIN") == fill(5, 7) && slurp(work / "trabada/ajeno.txt") == fill(3, 1));
    CHECK(!assets::installed(work / "trabada") && assets::installed(work / "trabada.parcial"));
    fs::remove(work / "trabada/ajeno.txt");
    bool copied = false;
    assets::install(iso_file, work / "trabada", disc.known, [&](double d, const std::string &) { return copied = copied || d < 1, true; });
    CHECK(!copied && !fs::exists(work / "trabada.parcial") && slurp(work / "trabada/mods/UNO/A.BIN") == fill(5, 7));
    fs::remove_all(work / "trabada/mods");
    CHECK(all(assets::AssetDisc(work / "trabada")) == disc.image);

    // Manifiestos dañados: siempre Error con motivo.
    const auto damaged = [&](const std::string &why, const std::string &from, const std::string &to) {
        const Bytes good = slurp(home / "disc_manifest.tsv");
        std::string text(good.begin(), good.end());
        CHECK(text.find(from) != std::string::npos);
        text.replace(text.find(from), from.size(), to);
        write(work / "danado/disc_manifest.tsv", Bytes(text.begin(), text.end()));
        fs::copy(home / "DATA", work / "danado/DATA", fs::copy_options::recursive | fs::copy_options::skip_existing);
        for (const char *f : {"PROG.01", "disc_meta.bin"}) fs::copy_file(home / f, work / "danado" / f, fs::copy_options::skip_existing);
        write(work / "danado/mods/UNO/A.BIN", fill(9000, 2));  // obliga a rearmar el AFS
        CHECK_THROWS(why, assets::AssetDisc{work / "danado"});
    };
    damaged("dañado", "TOTAL_SECTORS\t", "TOTAL_SECTORS\tx");
    damaged("dañado", "TOTAL_SECTORS\t", "TOTAL_SECTORS\t1\t");
    damaged("todas las entradas", "ALL.AFS\t3", "ALL.AFS\t4");
    damaged("volvé a instalar", "AFS\tDATA/ALL.AFS", "AFS\tDATA/OTRO.AFS");
    damaged("tablas del AFS", "ALL.AFS\t3", "ALL.AFS\t2");

    // Mods: del mismo tamaño quedan en su lugar; de otro tamaño, el AFS se rearma y el directorio apunta al nuevo.
    write(home / "mods/uno/c.adx", fill(2048, 8));
    {
        const assets::AssetDisc d(home);
        CHECK(d.bytes() == disc.image.size() && d.replaced() == 1 && d.notes().size() == 1);
        CHECK(inner_file(d, 2) == fill(2048, 8) && inner_file(d, 0) == disc.inner[0].second);
    }
    write(home / "mods/DOS/SUB/A.BIN", fill(9000, 6));
    {
        // Los de la carpeta mods/ de afuera mandan sobre los de la instalación.
        write(work / "afuera.bin", fill(3000, 9));
        const std::vector<assets::GameFile> files = assets::game_files(home);
        std::string key;
        for (const assets::GameFile &f : files)
            if (assets::lower(f.path.filename().string()) == "a.bin") key = assets::lower(f.key);
        CHECK(!key.empty());
        const assets::AssetDisc d(home, {{key, work / "afuera.bin"}});
        CHECK(inner_file(d, 1) == fill(3000, 9) && inner_file(d, 2) == fill(2048, 8) && d.replaced() == 2);
    }
    write(home / "mods/no/existe.bin", fill(4, 1));
    write(home / "mods/audio/12.wav", fill(4, 1));
    write(home / "mods/PROG.01", fill(4, 1));
    write(home / "DATA/SUELTO.SFD", fill(7000, 5));  // pisar un archivo directamente también vale
    {
        const assets::AssetDisc d(home);
        std::string name;
        CHECK(inner_file(d, 0) == disc.inner[0].second);
        CHECK(inner_file(d, 1, &name) == fill(9000, 6) && name == "a.bin");
        CHECK(inner_file(d, 2) == fill(2048, 8));
        CHECK(d.replaced() == 3);
        const assets::IsoImage iso([&](std::uint64_t at, void *out, std::size_t n) { return d.read(at, out, n); }, d.bytes());
        CHECK(iso.read_file(*iso.find("DATA/SUELTO.SFD"), 1 << 20) == fill(7000, 5));
        CHECK(iso.read_file(*iso.find("PROG.01"), 1 << 20) == disc.program);
        std::string notes;
        for (const std::string &n : d.notes()) notes += n + "\n";
        CHECK(notes.find("ejecutable no se puede") != std::string::npos);
        CHECK(notes.find("mods/no/existe.bin") != std::string::npos && notes.find("12.wav") == std::string::npos);
    }
    fs::remove_all(home / "mods");
    write(home / "DATA/SUELTO.SFD", fill(5000, 4));
    CHECK(all(assets::AssetDisc(home)) == disc.image);  // sin los mods, otra vez el original
    {
        // Con keep() los bytes son los mismos, y la segunda vuelta sale de la memoria
        assets::AssetDisc d(home);
        d.keep(1);
        CHECK(all(d) == disc.image);
        CHECK(d.use().held > 0 && d.use().held <= (1u << 20));
        fs::rename(home / "DATA/SUELTO.SFD", home / "DATA/OTRO.SFD");
        CHECK(all(d) == disc.image);
        fs::rename(home / "DATA/OTRO.SFD", home / "DATA/SUELTO.SFD");
        d.expect(3);  // ninguno de ese luchador: no hace nada
    }
    CHECK(assets::fighter_of("SAINT/MODEL/05S.GMI") == 5 && assets::fighter_of("c:\\x\\se\\fr\\se_battlevoice_17.bin") == 17 && assets::fighter_of("SE/SE_BATTLE_03.BIN") == 3);
    CHECK(assets::fighter_of("SAINT/COMBO/DUMMY.CMB") == -1 && assets::fighter_of("LANDS/05.BIN") == -1 && assets::fighter_of("SAINT/MODEL/123.GMI") == -1);
    CHECK(assets::fighter_of("SCENE/11/ATTACK.BIN") == 11 && assets::fighter_of("SCENE/60X/ATTACK.BIN") == -1);
    fs::remove(home / "DATA/ALL/UNO/A.BIN");
    CHECK_THROWS("falta", assets::AssetDisc{home});
    CHECK_THROWS("no hay una instalación", assets::AssetDisc{work / "nada"});

    return finish();
}
