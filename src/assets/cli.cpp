// ss_assets_cli: instalar y comprobar assets/ sin el juego.
//   ss_assets_cli install <iso> <carpeta>
//   ss_assets_cli compare <iso> <carpeta>   compara byte a byte la imagen con el disco armado desde la carpeta
#include "asset_disc.hpp"
#include "install.hpp"

#include <cstdio>
#include <cstring>
#include <string>

int main(int argc, char **argv) {
    const std::string what = argc == 4 ? argv[1] : "";
    try {
        if (what == "install") {
            int shown = -1;
            assets::install(argv[2], argv[3], assets::saint_seiya(), [&](double done, const std::string &name) {
                if (const int now = static_cast<int>(done * 20); now != shown) std::printf("%3d %%  %s\n", (shown = now) * 5, name.c_str()), std::fflush(stdout);
                return true;
            });
            return 0;
        }
        if (what == "compare") {
            const assets::IsoImage iso{std::filesystem::path(argv[2])};
            const assets::AssetDisc disc{std::filesystem::path(argv[3])};
            for (const std::string &note : disc.notes()) std::printf("%s\n", note.c_str());
            std::vector<std::uint8_t> a(4u << 20), b(4u << 20);
            const std::uint64_t total = iso.sectors() * assets::kSector;
            std::uint64_t different = disc.bytes() == total ? 0 : 1;
            for (std::uint64_t at = 0; at < total; at += a.size()) {
                const std::size_t n = static_cast<std::size_t>(std::min<std::uint64_t>(a.size(), total - at));
                iso.read(at, a.data(), n);
                disc.read(at, b.data(), n);
                for (std::size_t s = 0; s < n; s += assets::kSector)
                    if (std::memcmp(&a[s], &b[s], assets::kSector) != 0 && different++ < 10)
                        std::printf("sector %llu distinto\n", static_cast<unsigned long long>((at + s) / assets::kSector));
            }
            std::printf("%zu archivos, %zu reemplazados; %llu sectores, %llu distintos\n", disc.files(), disc.replaced(), static_cast<unsigned long long>(iso.sectors()),
                        static_cast<unsigned long long>(different));
            return different ? 1 : 0;
        }
    } catch (const std::exception &e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
    std::fprintf(stderr, "uso: ss_assets_cli install|compare <iso> <carpeta>\n");
    return 2;
}
