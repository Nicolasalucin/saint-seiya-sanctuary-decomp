#include "app/mods_host.hpp"

#include "assets/cmps.hpp"
#include "mods/adx.hpp"
#include "mods/flac.hpp"
#include "mods/image.hpp"
#include "mods/manifest.hpp"
#include "mods/swdm.hpp"

#include "ps2/custom_audio.hpp"
#include "ps2/texture_mods.hpp"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <random>
#include <set>
#include <stdexcept>
#include <thread>

namespace app {
namespace {

namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;

constexpr std::uint64_t kFnvPrime = 0x100000001B3ull;  // FNV-1a de 64 bits
constexpr int kAdxHeadBytes = 64;                      // lo que se lee del original para saber su forma
constexpr int kPngHeadBytes = 24;                      // firma e IHDR hasta el ancho y el alto
constexpr int kDefaultShoutRate = 48000;               // Hz, si el banco no tiene registro para esa muestra
constexpr int kQuietJobs = 20;                         // con menos sonidos por convertir no se muestra la ventana de avance
constexpr int kMostRejectLines = 20;                   // imagenes rechazadas que se anotan en el registro
constexpr int kLatinoLabelLines = 67;                  // lineas minimas para que exista la 66 («Latino»)

std::uint64_t mix(std::uint64_t h, const void *data, std::size_t size) {
    const auto *p = static_cast<const std::uint8_t *>(data);
    for (std::size_t i = 0; i < size; ++i) h = (h ^ p[i]) * kFnvPrime;
    return h;
}
std::uint64_t mix(std::uint64_t h, const std::string &text) { return mix(h, text.c_str(), text.size() + 1); }
constexpr std::uint64_t kSeed = 0xCBF29CE484222325ull;  // base de FNV-1a

// La suma del archivo del autor de un sonido, guardada junto al convertido (su nombre ya cambia si el archivo cambia de ruta, largo o fecha):
// un pack de doblaje se lee entero una sola vez.
std::uint64_t source_sum(const fs::path &source, const fs::path &made) {
    const fs::path note = fs::path(made).replace_extension(".sum");
    std::string text;
    if (std::ifstream in(note); in >> text && text.size() == 16 && text.find_first_not_of("0123456789abcdef") == std::string::npos)
        return std::stoull(text, nullptr, 16);  // si quedo a medias (un corte de luz), no tiene 16 cifras y se vuelve a sumar
    const std::uint64_t sum = mods::file_sum(source);
    char line[24];
    std::snprintf(line, sizeof line, "%016llx\n", static_cast<unsigned long long>(sum));
    std::ofstream(note, std::ios::binary) << line;  // si no se puede escribir, se vuelve a sumar la proxima vez
    return sum;
}

// La mitad de los núcleos: preparar los mods no tiene que frenar la PC.
unsigned workers() { return std::clamp(std::thread::hardware_concurrency() / 2, 1u, 8u); }

// FLAC, por el gancho de formatos del runtime: vale para los sonidos de los mods y para --custom-audio.
void add_flac() {
    namespace ca = ps2::custom_audio;
    ca::add_decoder({".flac", "fLaC", [](const Bytes &file, ca::Pcm &out, std::string &why) {
                         mods::Sound s;
                         if (!mods::flac_decode(file, s, why, ca::kMostSeconds)) return false;
                         out.channels = static_cast<int>(s.channels), out.rate = static_cast<int>(s.rate), out.samples = std::move(s.samples);
                         return true;
                     }});
}

// El sonido de un mod, en la forma pedida: WAV, OGG Vorbis o FLAC. Lanza con el motivo si no se puede.
// Con `rate` 0 queda a la frecuencia del archivo.
// MOD-HOOK: los formatos de sonido son los decodificadores registrados en custom_audio; add_flac muestra como sumar otro.
ps2::custom_audio::Pcm decode(const fs::path &from, std::uint32_t channels, std::uint32_t rate) {
    namespace ca = ps2::custom_audio;
    const Bytes file = mods::read_file(from);
    const ca::Decoder *const decoder = ca::decoder_for(file);
    if (!decoder) throw std::runtime_error("no es un WAV, un OGG Vorbis ni un FLAC");
    ca::Pcm pcm;
    std::string why;
    if (!decoder->decode(file, pcm, why)) throw std::runtime_error(why);
    return ca::convert(pcm, static_cast<int>(channels), rate ? static_cast<int>(rate) : pcm.rate);
}

// El sonido del mod, con la forma del original. Lanza con el motivo si no se puede.
Bytes convert(const fs::path &file, const mods::Sound &original, std::uint32_t count) {
    const ps2::custom_audio::Pcm pcm = decode(file, original.channels, original.rate);
    const auto frames = static_cast<std::uint32_t>(pcm.samples.size() / original.channels);
    if (!frames) throw std::runtime_error("no tiene sonido");
    if (original.loop) {
        const mods::LoopPoints points = mods::loop_points(original, count, frames);
        if (points.start) {
            Bytes looped = mods::with_loop(ps2::custom_audio::encode_adx(pcm, false), points);
            if (!looped.empty()) return looped;
        }
    }
    return ps2::custom_audio::encode_adx(pcm, original.loop);
}

// El banco de gritos con las muestras del mod. Las que no se pueden usar se avisan y quedan como estaban; vacio si no entro ninguna.
Bytes convert(const mods::Plan::Bank &bank) {
    const auto reject = [](const fs::path &file, const std::string &why) { std::fprintf(stderr, "[mods] %s no se usa: %s\n", assets::utf8(file).c_str(), why.c_str()); };
    const Bytes original = mods::read_file(bank.source);
    const std::vector<mods::BankSample> shape = mods::bank_samples(original);
    std::vector<mods::BankChange> changes;
    std::map<std::size_t, fs::path> used;
    for (const auto &[index, first] : bank.samples) {
        std::vector<fs::path> files = {first};
        if (const auto more = bank.next.find(index); more != bank.next.end()) files.insert(files.end(), more->second.begin(), more->second.end());
        for (const fs::path &file : files) try {
            // Cada muestra suena a la frecuencia de su registro: un reemplazo a otra cambiaria de velocidad y de tono.
            const ps2::custom_audio::Pcm pcm = decode(file, 1, 0);
            const std::uint32_t rate = index < shape.size() ? shape[index].rate : kDefaultShoutRate;
            changes.push_back({index, mods::resample(pcm.samples, static_cast<std::uint32_t>(pcm.rate), rate), {}});
            used[index] = file;
            break;
        } catch (const std::exception &e) {
            reject(file, e.what());
        }
    }
    if (changes.empty()) return {};
    Bytes made = mods::bank_replace(original, changes, bank.limit);
    for (const mods::BankChange &c : changes)
        if (!c.why.empty() || made.empty()) reject(used.at(c.index), c.why.empty() ? "el archivo no es un banco de gritos" : c.why);
    return made;
}

// Un PNG que llega hasta su final, sin abrirlo entero: de tramo en tramo. Uno cortado deja lugar al del mod siguiente.
bool whole_png(const fs::path &file) {
    std::ifstream in(file, std::ios::binary);
    std::error_code error;
    const std::uint64_t size = fs::file_size(file, error);
    for (std::uint64_t at = 8; !error && at + 12 <= size;) {
        std::uint8_t h[8];
        if (!in.seekg(static_cast<std::streamoff>(at)) || !in.read(reinterpret_cast<char *>(h), 8)) return false;
        at += 12 + (std::uint64_t{h[0]} << 24 | std::uint64_t{h[1]} << 16 | std::uint64_t{h[2]} << 8 | h[3]);
        if (std::equal(h + 4, h + 8, "IEND")) return at <= size;
    }
    return false;
}

void write(const fs::path &file, const Bytes &bytes) {
    const fs::path part = fs::path(file).replace_extension(".part");
    {
        std::ofstream out(part, std::ios::binary);
        if (!out.write(reinterpret_cast<const char *>(bytes.data()), static_cast<std::streamsize>(bytes.size())).flush()) throw std::runtime_error("no se puede escribir " + assets::utf8(part));
    }
    fs::rename(part, file);
}

}

bool prepare_mods(const SetupOptions &options, const fs::path &folder, const std::vector<std::string> &names, const fs::path &cache, bool purge, ActiveMods &out) {
    add_flac();
    out = {};
    std::error_code error;
    if (!names.empty()) {
        out.plan = mods::plan(assets::game_files(options.assets), folder, names);
        for (const std::string &note : out.plan.notes) std::fprintf(stderr, "[mods] %s\n", note.c_str());
    }
    out.files = out.plan.files;

    struct Job {
        const mods::Plan::Sound *sound;
        mods::Sound original;
        std::uint32_t count = 0;
        // De donde puede salir y donde queda convertido, en orden: el del mod que manda y, por si esta dañado, los de los siguientes. Un .ADX entero va tal cual.
        std::vector<std::pair<fs::path, fs::path>> options;
        fs::path from, made;
        bool ready = false;
    };
    std::vector<Job> jobs;
    std::set<fs::path> used;
    for (const mods::Plan::Sound &sound : out.plan.sounds) {
        Job job{.sound = &sound, .original = {}, .count = 0, .options = {}, .from = {}, .made = {}, .ready = false};
        Bytes head(kAdxHeadBytes);
        std::ifstream(sound.original, std::ios::binary).read(reinterpret_cast<char *>(head.data()), kAdxHeadBytes);
        if (!mods::adx_head(head, job.original, job.count)) {
            std::fprintf(stderr, "[mods] %s: el original no es un sonido conocido\n", sound.key.c_str());
            continue;
        }
        std::vector<fs::path> sources = {sound.file};
        sources.insert(sources.end(), sound.next.begin(), sound.next.end());
        for (const fs::path &file : sources) {
            if (assets::lower(assets::utf8(file.extension())) == ".adx") {
                job.options.emplace_back(file, file);
                continue;
            }
            const std::uint64_t size = fs::file_size(file, error);
            const auto when = fs::last_write_time(file, error).time_since_epoch().count();
            // El nombre en cache sale de ruta, largo, fecha y forma del original. El 1 es la version de la conversion: cambiarlo rehace todo.
            const std::uint32_t shape[] = {1, job.original.channels, job.original.rate, job.original.loop, job.original.loop_start, job.original.loop_end, job.count};
            std::uint64_t h = mix(kSeed, assets::utf8(fs::absolute(file, error)));
            h = mix(mix(mix(h, &size, sizeof size), &when, sizeof when), shape, sizeof shape);
            char name[24];
            std::snprintf(name, sizeof name, "%016llx.adx", static_cast<unsigned long long>(h));
            job.options.emplace_back(file, cache / name);
            used.insert(cache / name), used.insert((cache / name).replace_extension(".sum"));
        }
        job.from = job.options.front().first, job.made = job.options.front().second;
        job.ready = fs::is_regular_file(job.made, error);
        jobs.push_back(std::move(job));
    }
    struct Made {
        const mods::Plan::Bank *bank;
        fs::path file;
    };
    std::vector<Made> banks;
    for (const mods::Plan::Bank &bank : out.plan.banks) {
        const std::uint64_t shape[] = {2, bank.limit};  // 2: a la frecuencia de cada muestra; lo guardado antes sonaba lento
        std::uint64_t h = mix(kSeed, shape, sizeof shape);
        const auto add = [&](std::uint64_t index, const fs::path &file) {
            const std::uint64_t size = fs::file_size(file, error);
            const auto when = fs::last_write_time(file, error).time_since_epoch().count();
            h = mix(mix(h, &index, sizeof index), assets::utf8(fs::absolute(file, error)));
            h = mix(mix(h, &size, sizeof size), &when, sizeof when);
        };
        add(~0ull, bank.source);
        for (const auto &[index, file] : bank.samples) add(index, file);
        for (const auto &[index, files] : bank.next)
            for (const fs::path &file : files) add(index, file);
        char name[24];
        std::snprintf(name, sizeof name, "%016llx.bin", static_cast<unsigned long long>(h));
        banks.push_back({&bank, cache / name});
        used.insert(banks.back().file);
    }
    if (purge)
        for (const fs::directory_entry &e : fs::directory_iterator(cache, error))
            if (!used.contains(e.path())) fs::remove(e.path(), error);

    std::vector<Job *> todo;
    for (Job &job : jobs)
        if (!job.ready) todo.push_back(&job);
    if (!todo.empty()) {
        fs::create_directories(cache);
        std::fprintf(stderr, "[mods] %zu sonidos por convertir\n", todo.size());
        std::mutex lock;
        const auto work = [&](const Progress &progress) {
            std::atomic<std::size_t> done{0};
            mods::in_parallel(todo.size(), workers(), [&](std::size_t i) {
                Job &job = *todo[i];
                for (const auto &[from, to] : job.options) {
                    std::error_code missing;
                    Bytes made;
                    if (!(job.ready = fs::is_regular_file(to, missing))) {
                        try {
                            made = convert(from, job.original, job.count);
                        } catch (const std::exception &e) {
                            const std::lock_guard hold(lock);
                            std::fprintf(stderr, "[mods] %s no se usa: %s\n", assets::utf8(from).c_str(), e.what());
                        }
                        if (!made.empty()) write(to, made), job.ready = true;  // sin lugar en el disco: se corta todo
                    }
                    if (!job.ready) continue;
                    job.from = from, job.made = to;
                    break;
                }
                if (!progress(static_cast<double>(++done) / static_cast<double>(todo.size()))) throw std::runtime_error("cancelado");
            });
        };
        SetupOptions quiet = options;
        quiet.headless = options.headless || todo.size() < kQuietJobs;  // unos pocos no llegan a un segundo
        if (!with_progress(quiet, "preparando los mods", work)) return false;
    }

    std::size_t sounds = 0, shouts = 0, loaded = 0;
    for (const Made &m : banks) {
        try {
            if (!fs::is_regular_file(m.file, error)) {
                const Bytes made = convert(*m.bank);
                if (made.empty()) continue;
                fs::create_directories(cache);
                write(m.file, made);
            }
        } catch (const std::exception &e) {
            std::fprintf(stderr, "[mods] %s: %s\n", m.bank->key.c_str(), e.what());
            continue;
        }
        out.files[assets::lower(m.bank->key)] = m.file, shouts += m.bank->samples.size(), ++loaded;
    }
    std::map<std::string, fs::path> source;  // el archivo del autor del mod: el convertido podría variar de una PC a otra en el último bit
    for (const Job &job : jobs)
        if (const std::string key = assets::lower(job.sound->key); job.ready) {
            out.files[key] = job.made, ++sounds;
            if (job.from != job.made) source[key] = job.from;
        }
    if (!out.files.empty()) {
        out.id = kSeed;
        for (const auto &[key, file] : out.files) {  // en orden alfabético: igual en las dos PC
            const auto made_from = source.find(key);
            std::uint64_t size = 0, sum = 0;
            try {
                size = fs::file_size(file);  // sin leerlo no se puede comparar: va por el mismo aviso
                sum = made_from != source.end() ? source_sum(made_from->second, file) : mods::file_sum(file);
            } catch (const std::exception &e) {
                // Se juega igual, pero sin saber que tiene no se puede comparar con nadie: un valor al azar hace que ONLINE no empareje.
                std::fprintf(stderr, "[mods] %s; ONLINE no va a poder comparar los mods\n", e.what());
                sum = (static_cast<std::uint64_t>(std::random_device{}()) << 32) ^ std::random_device{}();
            }
            out.id = mix(mix(out.id, key), &size, sizeof size);
            out.id = mix(out.id, &sum, sizeof sum);
        }
    }
    if (shouts) std::fprintf(stderr, "[mods] %zu gritos de combate en %zu bancos\n", shouts, loaded);
    if (!names.empty())
        std::fprintf(stderr, "[mods] en uso: %zu archivos, %zu sonidos, %zu imágenes\n", out.plan.files.size(), sounds, out.plan.pictures.size());
    return true;
}

void use_pictures(const mods::Plan &plan) {
    namespace tm = ps2::texture_mods;
    std::map<fs::path, std::vector<const mods::Plan::Picture *>> files;
    for (const mods::Plan::Picture &p : plan.pictures) files[p.source].push_back(&p);
    const std::vector<std::pair<fs::path, std::vector<const mods::Plan::Picture *>>> jobs(files.begin(), files.end());
    std::vector<std::vector<tm::Picture>> found(jobs.size());
    std::atomic<std::size_t> rejected{0}, maps{0};
    std::mutex lock;
    const auto reject = [&](const mods::Plan::Picture &p, const char *why) {
        if (rejected++ >= kMostRejectLines) return;
        const std::lock_guard hold(lock);
        std::fprintf(stderr, "[mods] %s no se usa: %s\n", assets::utf8(p.png).c_str(), why);
    };
    mods::in_parallel(jobs.size(), workers(), [&](std::size_t i) {
        std::vector<mods::Image> images;
        try {
            images = mods::images(assets::unpack(mods::read_file(jobs[i].first)));
        } catch (const std::exception &) {
        }
        for (const mods::Plan::Picture *p : jobs[i].second) {
            if (p->index >= images.size()) {
                reject(*p, "el original no tiene esa imagen");
                continue;
            }
            const mods::Image &image = images[p->index];
            // MOD-HOOK: solo se reemplazan imagenes RGBA8888 o indexadas con paleta RGBA8888.
            if (image.indexed() ? image.colors.empty() || image.color_format != mods::Image::rgba8888 : image.format != mods::Image::rgba8888) {
                reject(*p, "el original no trae sus colores y el juego se los pone después");
                continue;
            }
            tm::Picture out;
            std::vector<fs::path> files;
            if (!p->png.empty()) files.push_back(p->png);
            files.insert(files.end(), p->next.begin(), p->next.end());
            const auto sized = [&](const fs::path &file, std::uint32_t &w, std::uint32_t &h, bool whole) {
                Bytes head(kPngHeadBytes);
                std::ifstream(file, std::ios::binary).read(reinterpret_cast<char *>(head.data()), kPngHeadBytes);
                if (mods::png_size(head, w, h) && (!whole || whole_png(file))) return true;
                mods::Plan::Picture bad = *p;
                bad.png = file;
                return reject(bad, "no es un PNG o esta cortado"), false;
            };
            for (const fs::path &file : files)
                if (sized(file, out.png_w, out.png_h, files.size() > 1)) {
                    out.file = assets::utf8(file);
                    break;
                }
            for (std::size_t k = 0; k < out.maps.size(); ++k)
                if (tm::Map &map = out.maps[k]; !p->maps[k].empty() && sized(p->maps[k], map.w, map.h, false)) map.file = assets::utf8(p->maps[k]), ++maps;
            if (out.file.empty() && !out.mapped()) continue;
            out.kind = image.format;
            out.w = image.width, out.h = image.height;
            out.pixels = tm::bytes(image.pixels.data(), image.pixels.size());
            out.palette = image.indexed() ? tm::bytes(image.colors.data(), image.colors.size() * 4) : 0;
            found[i].push_back(std::move(out));
        }
    });
    std::vector<tm::Picture> all;
    for (auto &f : found) std::move(f.begin(), f.end(), std::back_inserter(all));
    if (!plan.pictures.empty()) std::fprintf(stderr, "[mods] %zu imágenes listas, %zu que no se pueden usar\n", all.size(), rejected.load());
    if (maps) std::fprintf(stderr, "[mods] %zu mapas de material (_m, _r, _e): se ven con --renderer=native, Vulkan o Direct3D 12 y los gráficos mejorados\n", maps.load());
    tm::set(std::move(all));
}

bool export_mods(const SetupOptions &options, const fs::path &folder) {
    std::fprintf(stderr, "[mods] plantilla en %s\n", assets::utf8(folder).c_str());
    mods::Exported e;
    const bool whole = with_progress(options, "exportando la plantilla para mods", [&](const Progress &progress) {
        e = mods::export_base(assets::game_files(options.assets), folder, workers(), [&](std::size_t done, std::size_t total) {
            if (!progress(static_cast<double>(done) / static_cast<double>(total))) throw std::runtime_error("cancelado");
        });
    });
    if (!whole) return false;
    std::fprintf(stderr, "[mods] %zu sonidos y %zu imágenes nuevos, %zu que ya estaban, %zu sin convertir\n", e.sounds, e.pictures, e.kept, e.failed);
    if (!options.headless)
        platform::message(nullptr, false, "Plantilla para mods", "Quedó en " + assets::utf8(folder) + "\n\n" + std::to_string(e.sounds + e.kept + e.pictures) + " archivos. LEEME.txt explica cómo armar un mod.");
    return true;
}

// MOD-HOOK: un mod se reconoce como doblaje latino por tener un archivo VOZ_LATINA en su raiz.
void latino_voice(const fs::path &card, const fs::path &folder, std::vector<std::string> &names, const std::vector<std::string> &off) {
    std::ifstream in(fs::path(card).concat(".voz"));
    std::string word;
    if (!(in >> word) || word != "latino") return;
    std::error_code error;
    std::vector<std::string> dubs;
    for (fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
        if (std::error_code bad; it->is_directory(bad) && fs::is_regular_file(it->path() / "VOZ_LATINA", bad))
            if (const std::string name = assets::utf8(it->path().filename()); std::find(off.begin(), off.end(), name) == off.end()) dubs.push_back(name);
    std::sort(dubs.begin(), dubs.end());
    if (dubs.empty()) return;
    std::vector<std::string> order = dubs;
    for (const std::string &name : names)
        if (std::find(dubs.begin(), dubs.end(), name) == dubs.end()) order.push_back(name);
    if (order != names) std::fprintf(stderr, "[mods] voz latina: los mods de doblaje van primero\n");
    names = std::move(order);
}

bool latino_voice_label(const ActiveMods &mods) {
    for (const auto &[key, path] : mods.files) {
        if (!key.ends_with("title/msg_option.bin")) continue;
        std::ifstream in(path, std::ios::binary);
        const Bytes d{std::istreambuf_iterator<char>(in), {}};
        const auto u16 = [&](std::size_t at) -> std::size_t { return at + 2 <= d.size() ? static_cast<std::size_t>(d[at] | d[at + 1] << 8) : 0u; };
        const auto u32 = [&](std::size_t at) -> std::size_t { return u16(at) | u16(at + 2) << 16; };
        // Formato FJF: cantidad de idiomas (u16) en el byte 4, desde el 8 un desplazamiento u32 por idioma, y alli su cantidad de lineas.
        const std::size_t languages = u16(4);
        if (d.size() < 8 || d[0] != 'F' || d[1] != 'J' || d[2] != 'F' || languages == 0) return false;
        for (std::size_t i = 0; i < languages; ++i)
            if (u16(u32(8 + 4 * i)) < kLatinoLabelLines) return false;
        return true;
    }
    return false;
}

std::unique_ptr<music::Jukebox> make_jukebox(const fs::path &assets, const fs::path &folder, const std::vector<std::string> &names, const ActiveMods &mods, const std::string &chosen,
                                             bool everything, std::uint32_t longest) {
    std::vector<music::Track> tracks = music::disc_tracks(assets / "DATA" / "AFSDATA" / "BGM", mods.files);
    const std::size_t of_disc = tracks.size();
    std::vector<std::string> notes;
    const mods::Catalog catalog = names.empty() ? mods::Catalog{} : mods::scan(folder, std::nullopt, {});
    for (const std::string &name : names) {
        const mods::Mod *const m = catalog.find(name);
        for (music::Track &t : music::mod_tracks(folder / assets::path_of(name), m && !m->info.id.empty() ? m->info.id : name, notes)) tracks.push_back(std::move(t));
    }
    music::rename_tracks(tracks, folder / "bgm_titulos.json", notes);
    if (everything)
        for (music::Track &t : tracks) t.listed = true;
    for (const std::string &note : notes) std::fprintf(stderr, "[musica] %s\n", note.c_str());
    const auto shown = static_cast<std::size_t>(std::count_if(tracks.begin(), tracks.end(), [](const music::Track &t) { return t.listed; }));
    std::fprintf(stderr, "[musica] en la lista, %zu pistas (%zu de los mods); escenas, fanfarrias y cortes del disco que no estan: %zu; elegida: %s\n", shown, tracks.size() - of_disc, tracks.size() - shown, chosen.c_str());
    add_flac();
    const auto read = [longest](const music::Track &track, std::string &why) -> std::shared_ptr<const music::Sound> {
        namespace ca = ps2::custom_audio;
        try {
            const Bytes file = mods::read_file(track.file);
            ca::Pcm pcm;
            std::uint32_t start = 0, end = 0;
            if (mods::Sound s; mods::adx_decode(file, s)) {
                if (s.loop) start = s.loop_start, end = s.loop_end;
                pcm.channels = static_cast<int>(s.channels), pcm.rate = static_cast<int>(s.rate), pcm.samples = std::move(s.samples);
            } else {
                const ca::Decoder *const decoder = ca::decoder_for(file);
                if (!decoder) return why = "no es un ADX del juego, un WAV, un OGG Vorbis ni un FLAC", nullptr;
                if (!decoder->decode(file, pcm, why)) return nullptr;
            }
            if (pcm.channels < 1 || pcm.rate < 1) return why = "no tiene sonido", nullptr;
            if (const std::size_t most = std::size_t{longest} * static_cast<std::size_t>(pcm.rate) * static_cast<std::size_t>(pcm.channels); longest && pcm.samples.size() > most) {
                std::fprintf(stderr, "[musica] %s: se usan los primeros %u segundos\n", track.id.c_str(), longest);
                pcm.samples.resize(most);
            }
            const double ratio = static_cast<double>(music::kRate) / pcm.rate;
            auto out = std::make_shared<music::Sound>();
            out->samples = ca::convert(pcm, 2, music::kRate).samples;
            music::settle(*out, track, static_cast<std::uint32_t>(start * ratio), static_cast<std::uint32_t>(end * ratio));
            std::fprintf(stderr, "[musica] %s: %.1f s, vuelve de %.2f a %.2f, nivel %.2f\n", track.id.c_str(), out->frames() / static_cast<double>(music::kRate), out->loop_end / static_cast<double>(music::kRate),
                         out->loop_start / static_cast<double>(music::kRate), static_cast<double>(out->level));
            return out;
        } catch (const std::exception &e) {
            return why = e.what(), nullptr;
        }
    };
    return std::make_unique<music::Jukebox>(std::move(tracks), read, chosen, std::random_device{}());
}

}
