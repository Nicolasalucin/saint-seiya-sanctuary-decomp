// El microscopio de la memoria (runtime/src/mem_watch.hpp) con memoria inventada: qué entra, qué no, el tope del archivo y sus bytes. Sin nada del juego.
#include "check.hpp"

#include "mem_watch.hpp"

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace mw = ps2::mem_watch;
namespace fs = std::filesystem;

namespace {

constexpr std::uint32_t kRam = 1u << 20, kScratch = 1u << 14;
std::vector<std::uint8_t> g_ram(kRam), g_spr(kScratch);
fs::path g_folder;

struct Record {
    std::uint32_t frame, seq, caller;
    std::uint64_t vu1;
    std::uint32_t address;
    std::uint8_t width, flags;
    std::uint32_t code;
    std::uint64_t cycle;
    std::vector<std::uint8_t> was, now;
};

struct File {
    std::uint32_t end = 0;
    std::uint64_t bytes = 0, count = 0, names = 0;
    std::vector<Record> records;
    std::string name_bytes;
    std::vector<std::uint8_t> all;
};

template <typename T>
T get(const std::vector<std::uint8_t> &v, std::size_t &at) {
    T x{};
    if (at + sizeof x <= v.size()) std::memcpy(&x, &v[at], sizeof x);
    at += sizeof x;
    return x;
}

File read(const fs::path &path) {
    std::ifstream f(path, std::ios::binary);
    File o;
    o.all.assign(std::istreambuf_iterator<char>(f), {});
    std::size_t at = 0;
    CHECK(get<std::uint32_t>(o.all, at) == mw::kMagic);
    CHECK(get<std::uint16_t>(o.all, at) == mw::kVersion);
    const auto ranges = get<std::uint16_t>(o.all, at);
    CHECK(get<std::uint32_t>(o.all, at) == 38);
    o.end = get<std::uint32_t>(o.all, at), o.bytes = get<std::uint64_t>(o.all, at), o.count = get<std::uint64_t>(o.all, at), o.names = get<std::uint64_t>(o.all, at);
    at = mw::kHeader;
    std::size_t images = 0;
    for (int i = 0; i < ranges; ++i) at += 4, images += get<std::uint32_t>(o.all, at), at += 8;
    at += images;
    const std::size_t stop = at + o.bytes;
    CHECK(stop + o.names == o.all.size());
    while (at < stop && at < o.all.size()) {
        Record r{};
        r.frame = get<std::uint32_t>(o.all, at), r.seq = get<std::uint32_t>(o.all, at), r.caller = get<std::uint32_t>(o.all, at), r.vu1 = get<std::uint64_t>(o.all, at);
        r.address = get<std::uint32_t>(o.all, at), r.width = get<std::uint8_t>(o.all, at), r.flags = get<std::uint8_t>(o.all, at);
        r.code = get<std::uint32_t>(o.all, at), r.cycle = get<std::uint64_t>(o.all, at);
        for (auto *side : {&r.was, &r.now})
            for (int i = 0; i < r.width; ++i) side->push_back(get<std::uint8_t>(o.all, at));
        o.records.push_back(std::move(r));
    }
    CHECK(at == stop && o.records.size() == o.count);
    if (stop <= o.all.size()) o.name_bytes.assign(o.all.begin() + static_cast<std::ptrdiff_t>(stop), o.all.end());
    return o;
}

// Lo que hace el juego: avisar y escribir.
[[gnu::noinline]] void guest_store(std::uint32_t a, const void *v, std::uint32_t n) {
    if (mw::g_on) mw::store(a, v, n, __builtin_return_address(0), 0x00123458u, 1000);
    const std::uint32_t p = a & 0x0FFFFFFFu;
    std::memcpy((a >> 28) == 7 ? &g_spr[a & (kScratch - 1)] : &g_ram[p], v, n);
}
template <typename T>
void put(std::uint32_t a, T v) { guest_store(a, &v, sizeof v); }

fs::path start(const char *name, const std::string &spec, std::uint64_t limit = 1u << 20) {
    std::string why;
    const fs::path path = g_folder / name;
    CHECK(mw::open(spec, path.string(), limit, why));
    CHECK(why.empty());
    return path;
}

[[gnu::noinline]] void writer_00123450() {
    put(0x1000, 1.5f);
    put(0x1004, std::uint8_t{7});
    asm volatile("");  // que no termine en un salto: el que escribe tiene que seguir siendo esta función
}

void in_and_out() {
    std::fill(g_ram.begin(), g_ram.end(), std::uint8_t{0});
    const fs::path path = start("dentro.memwatch", "0x1000:0x20:5:6");
    mw::frame(4, 10);
    CHECK(!mw::g_on);  // antes de sus cuadros no hay nada que mirar
    put(0x1000, 99u);
    mw::frame(5, 20);
    CHECK(mw::g_on);
    writer_00123450();
    put(0x0FFC, 1u), put(0x1020, 1u), put(0x5000, 1u);           // justo antes, justo después y lejos
    put(0x20001008, std::uint16_t{0xBEEF});                      // el mismo lugar por el espejo sin caché
    put(0x0FFC, std::uint64_t{0x1122334455667788ull});           // una mitad adentro: entra entera
    mw::frame(6, 30);
    put(0x1010, std::uint64_t{5});
    mw::frame(7, 40);
    CHECK(!mw::g_on);
    put(0x1010, 6u);
    const File f = read(path);
    CHECK(f.end == mw::kFrames);
    CHECK(f.records.size() == 5);
    if (f.records.size() != 5) return;
    const Record &a = f.records[0];
    CHECK(a.frame == 5 && a.seq == 0 && a.caller == 0x00123458u && a.vu1 == 0 && a.address == 0x1000 && a.width == 4 && a.flags == mw::kCpu && a.cycle == 1000 && a.code);
    CHECK(a.was == (std::vector<std::uint8_t>{99, 0, 0, 0}) && a.now == (std::vector<std::uint8_t>{0, 0, 0xC0, 0x3F}));
    CHECK(f.records[1].width == 1 && f.records[1].address == 0x1004 && f.records[1].seq == 1);
    CHECK(f.records[2].address == 0x1008 && f.records[2].width == 2);
    CHECK(f.records[3].address == 0x0FFC && f.records[3].width == 8 && f.records[3].was[4] == 0 && f.records[3].was[6] == 0xC0);
    CHECK(f.records[4].frame == 6 && f.records[4].seq == 0);
    CHECK(f.name_bytes.find("writer_00123450") != std::string::npos);
}

void kinds() {
    std::fill(g_ram.begin(), g_ram.end(), std::uint8_t{0});
    const fs::path path = start("clases.memwatch", "0x2000:0x40:1:2;0x70000010:0x10:1:1");
    mw::frame(1, 0);
    std::memset(&g_ram[0x1FF8], 0xAB, 0x20);
    mw::written(0x1FF8, 0x20, mw::kDma, 0x00324768, 50);  // una copia por DMA que entra a medias
    put(0x70000018, 3u);
    g_ram[0x2031] = 9;                                    // alguien escribe sin avisar
    put(0x2030, 0x01020304u);                             // y el siguiente lo encuentra
    g_ram[0x203C] = 1;                                    // esto se ve al terminar el cuadro
    mw::frame(2, 60);
    mw::written(0x9000, 0x100, mw::kIop, 0, 70);
    mw::finish(mw::kProgram);
    const File f = read(path);
    CHECK(f.end == mw::kProgram);
    CHECK(f.records.size() == 6);
    if (f.records.size() != 6) return;
    CHECK(f.records[0].flags == mw::kDma && f.records[0].address == 0x2000 && f.records[0].width == 16 && f.records[0].was[0] == 0 && f.records[0].now[0] == 0xAB && f.records[0].caller == 0x00324768);
    CHECK(f.records[1].flags == mw::kDma && f.records[1].address == 0x2010 && f.records[1].width == 8);
    CHECK(f.records[2].flags == mw::kCpu && f.records[2].address == 0x70000018u);
    CHECK(f.records[3].flags == mw::kUnseen && f.records[3].address == 0x2030 && f.records[3].now[1] == 9 && f.records[3].caller == 0);
    CHECK(f.records[4].flags == mw::kCpu && f.records[4].was[1] == 9);
    CHECK(f.records[5].flags == mw::kUnseen && f.records[5].address == 0x203C && f.records[5].frame == 1);
}

void limit() {
    const std::uint64_t top = mw::kHeader + 16 + 0x10 + 3 * 46 + 10;  // lugar para tres escrituras de 4 bytes
    const fs::path path = start("lleno.memwatch", "0x3000:0x10:0:9", top);
    mw::frame(0, 0);
    for (std::uint32_t i = 0; i < 10; ++i) put(0x3000, i + 1);
    CHECK(!mw::g_on);
    CHECK(g_ram[0x3000] == 10);  // llenarse no toca al juego
    const File f = read(path);
    CHECK(f.end == mw::kFull && f.records.size() == 3);
    CHECK(f.all.size() - f.names <= top);
}

void refused() {
    std::string why;
    const std::string out = (g_folder / "no.memwatch").string();
    for (const char *bad : {"", "0x1000", "0x1000:0x10:5", "0x1000:0x0:1:2", "0x1000:0x10:5:4", "0xFFFF0:0x20:1:2", "0x80000000000:0x10:1:2", "zz:1:1:1", "0x1000:0x10:1:2x",
                            "0:4:0:1;8:4:0:1;10:4:0:1;18:4:0:1;20:4:0:1;28:4:0:1;30:4:0:1;38:4:0:1;40:4:0:1"}) {
        why.clear();
        CHECK(!mw::open(bad, out, 1u << 20, why));
        CHECK(!why.empty());
    }
    CHECK(!mw::open("0x1000:0x10:1:2", "", 1u << 20, why));
    CHECK(!mw::open("0x1000:0x1000:1:2", out, 1024, why));
    CHECK(!fs::exists(out));
}

}  // namespace

int main(int argc, char **argv) {
    g_folder = argc > 1 ? argv[1] : "mem_watch_test";
    fs::remove_all(g_folder);
    fs::create_directories(g_folder);
    mw::memory(g_ram.data(), kRam, g_spr.data(), kScratch);
    in_and_out(), kinds(), limit(), refused();
    return finish();
}
