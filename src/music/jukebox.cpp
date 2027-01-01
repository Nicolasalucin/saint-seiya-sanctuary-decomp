#include "music/jukebox.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <utility>

namespace music {
namespace {

// MOD-HOOK, en segundos: lo que tarda en irse una pista y entrar la otra; lo que se espera la pelea con la pista sonando (un teléfono viejo tarda en cargarla); lo que puede tardar
// en subir la música de la pelea, y cuánto sin subir quiere decir que ya llegó; cuándo se da por hecho que se volvió atrás; cuánto dura un aviso.
constexpr float kFade = 0.25f, kHold = 120.0f, kRise = 5.0f, kStill = 0.5f, kBack = 1.5f, kNote = 5.0f;
constexpr std::uint32_t kQuiet = 12;  // tramos sin que el juego mezcle nada: no hay música
constexpr float kPieceSeconds = static_cast<float>(kPiece) / static_cast<float>(kRate);
// Cuánto suena la música del disco: la media de su valor eficaz, sobre 32768. A eso se lleva una pista de un mod que no dice su volumen.
constexpr float kDiscLevel = 0.26f;

std::vector<Track> listed_first(std::vector<Track> tracks) {
    std::stable_partition(tracks.begin(), tracks.end(), [](const Track &t) { return t.listed; });
    return tracks;
}
float toward(float from, float to, float step) { return from < to ? std::min(to, from + step) : std::max(to, from - step); }

}  // namespace

void settle(Sound &sound, const Track &track, std::uint32_t start, std::uint32_t end) {
    const std::uint32_t frames = sound.frames();
    const auto of = [&](double seconds) { return static_cast<std::uint32_t>(std::min(seconds * kRate, static_cast<double>(frames))); };
    sound.loop_start = start, sound.loop_end = end ? end : frames;
    if (track.loop_start > 0 || track.loop_end > 0) sound.loop_start = of(track.loop_start), sound.loop_end = track.loop_end > 0 ? of(track.loop_end) : frames;
    sound.loop_end = std::min(sound.loop_end, frames);
    if (sound.loop_start + kRate / 10 > sound.loop_end) sound.loop_start = 0, sound.loop_end = frames;  // un tramo de menos de una décima no es música: entera
    if (track.volume > 0) return void(sound.level = static_cast<float>(track.volume));
    double sum = 0;
    std::size_t count = 0;
    for (std::size_t i = 0; i < sound.samples.size(); i += 7) {  // con una de cada siete alcanza; los silencios no cuentan
        const double v = sound.samples[i] / 32768.0;
        if (std::abs(v) > 0.002) sum += v * v, ++count;
    }
    const double level = count ? std::sqrt(sum / static_cast<double>(count)) : 0;
    sound.level = level > 0 ? static_cast<float>(std::clamp(kDiscLevel / level, 0.1, 2.0)) : 1.0f;
}

Scene::Where Scene::step(bool screen, std::uint32_t file, int loud) {
    const float now = static_cast<float>(std::clamp(loud, 0, 255)) / 255.0f;
    constexpr auto pieces = [](float seconds) { return static_cast<std::uint32_t>(seconds / kPieceSeconds); };
    if (screen) {
        if (where_ != Where::choosing) where_ = Where::choosing, loud_ = 0;
        loud_ = std::max(loud_, now), held_ = 0;  // al elegir, el juego baja su música: la pista sigue con el volumen que tenía
        return where_;
    }
    const Where was = where_;
    if (was == Where::elsewhere) return where_;
    if (of_a_fight(file)) {
        if (was != Where::fight) where_ = Where::fight, held_ = still_ = 0, top_ = 0, caught_ = was == Where::silent;
        // La de la pelea entra subiendo; la pista ya venía sonando y no baja a esperarla.
        if (now > top_) top_ = now, still_ = 0;
        else ++still_;
        if (!caught_) caught_ = now >= loud_ || (top_ > 0 && still_ > pieces(kStill)) || ++held_ > pieces(kRise);
        if (caught_) loud_ = now;
        return where_;
    }
    if (was == Where::choosing) where_ = Where::leaving, held_ = 0, sure_ = false;
    if (was == Where::fight || was == Where::silent) return where_ = of_a_menu(file) ? Where::elsewhere : Where::silent;
    // La pantalla se cerró: al elegir, su música se va apagando enseguida; si al rato sigue igual, el jugador volvió atrás. Ya elegido, otra música de menú es que no hay pelea.
    if (file == kSelection && !sure_) {
        sure_ = now < loud_ * 0.9f;
        if (++held_ > pieces(kBack)) where_ = Where::elsewhere;
    } else if ((of_a_menu(file) && file != kSelection) || ++held_ > pieces(kHold)) where_ = Where::elsewhere;
    return where_;
}

Jukebox::Jukebox(std::vector<Track> tracks, Decode decode, const std::string &chosen, std::uint32_t seed)
    : tracks_(listed_first(std::move(tracks))), shown_(static_cast<std::size_t>(std::count_if(tracks_.begin(), tracks_.end(), [](const Track &t) { return t.listed; }))), decode_(std::move(decode)),
      random_(seed) {
    choice_ = chosen == "azar" ? kDraw : chosen.empty() || chosen == "escenario" ? kStage : find(chosen);
    if (choice_ == kDraw) draw();
}
Jukebox::~Jukebox() {
    {
        const std::lock_guard hold(lock_);
        stop_ = true;
    }
    wake_.notify_all();
    if (thread_.joinable()) thread_.join();
}

int Jukebox::find(const std::string &id) const {
    for (std::size_t i = 0; i < tracks_.size(); ++i)
        if (tracks_[i].id == id) return static_cast<int>(i);
    return kStage;
}
int Jukebox::now() const {
    const int n = role_ == Role::guest ? told_place_ : choice_ == kDraw ? drawn_ : choice_;
    return n == broken_ ? kStage : n;
}
void Jukebox::draw() {
    std::vector<int> pool;
    for (std::size_t i = 0; i < tracks_.size(); ++i)
        if (tracks_[i].draws && static_cast<int>(i) != drawn_) pool.push_back(static_cast<int>(i));
    if (!pool.empty()) drawn_ = pool[random_() % pool.size()];
}
void Jukebox::want() {
    const int n = now();
    if (n == wanted_) return;
    wanted_ = n;
    if (n < 0 || n == ready_) return;
    if (!thread_.joinable()) thread_ = std::thread(&Jukebox::work, this);
    wake_.notify_all();
}
void Jukebox::work() {
    std::unique_lock hold(lock_);
    for (;;) {
        wake_.wait(hold, [&] { return stop_ || (wanted_ >= 0 && wanted_ != ready_ && wanted_ != broken_); });
        if (stop_) return;
        // Al pasar rápido por la lista solo se lee la pista en la que uno se queda.
        const int n = wanted_;
        if (wake_.wait_for(hold, std::chrono::milliseconds(60), [&] { return stop_ || wanted_ != n; })) continue;
        hold.unlock();
        std::string why;
        std::shared_ptr<const Sound> made = decode_(tracks_[static_cast<std::size_t>(n)], why);
        if (made && !made->frames()) made.reset(), why = "no tiene sonido";
        hold.lock();
        if (!made) {
            broken_ = n, note_ = tracks_[static_cast<std::size_t>(n)].title + ": " + why, note_until_ = pieces_ + static_cast<std::uint64_t>(kNote / kPieceSeconds);
            want();
        } else ready_ = n, sound_ = std::move(made);
    }
}

void Jukebox::add(Voice &v, float (&mix)[kPiece][2]) {
    if (!v.sound || (v.gain == 0 && v.target == 0)) return;
    const Sound &s = *v.sound;
    constexpr float kStep = 1.0f / (kFade * static_cast<float>(kRate));
    const float level = s.level / 32768.0f;
    for (unsigned i = 0; i < kPiece; ++i) {
        v.gain = toward(v.gain, v.target, kStep);
        const std::size_t at = std::size_t{v.at} * 2;
        mix[i][0] += static_cast<float>(s.samples[at]) * v.gain * level, mix[i][1] += static_cast<float>(s.samples[at + 1]) * v.gain * level;
        if (++v.at >= s.loop_end) v.at = s.loop_start;
    }
}

void Jukebox::mixed(std::uint32_t file, int loud, float (&keep)[2]) {
    const std::lock_guard hold(lock_);
    file_ = file, file_loud_ = loud, quiet_ = 0;
    keep[0] = keep_, keep_ = toward(keep_, keep_target_, kPieceSeconds / kFade), keep[1] = keep_;
}

bool Jukebox::play(std::int16_t (&out)[kPiece][2]) {
    const std::lock_guard hold(lock_);
    ++pieces_;
    if (quiet_ < kQuiet && ++quiet_ == kQuiet) file_ = 0, file_loud_ = 0;
    using Where = Scene::Where;
    const Where was = std::exchange(before_, scene_.step(screen_.load(std::memory_order_relaxed), file_, file_loud_)), is = before_;
    if (is == Where::choosing && was != Where::choosing && role_ != Role::guest && choice_ == kDraw) draw();  // cada vez que se entra, otra
    const bool on = is == Where::choosing || is == Where::leaving || is == Where::fight;
    if (on) want();
    const int n = is == Where::elsewhere ? kStage : now();
    // La que sonaba se va si ya no es la suya; la nueva entra apenas está leída.
    if (playing_ != n) {
        if (front_.sound) back_ = std::move(front_), back_.target = 0;
        front_ = {}, playing_ = kStage;
        if (n >= 0 && n == ready_) front_ = {sound_, 0, 0, 1}, playing_ = n;
    }
    front_.target = on ? 1.0f : 0.0f;
    keep_target_ = on && n >= 0 ? 0.0f : 1.0f;
    if (!front_.gain && !front_.target && !back_.sound) return false;
    const float loud_from = loud_;
    if (on) loud_ = toward(loud_, scene_.loud(), kPieceSeconds / kFade);
    if (!front_.sound && !back_.sound) return false;
    float mix[kPiece][2] = {};
    add(back_, mix), add(front_, mix);
    if (back_.sound && !back_.gain) back_ = {};
    for (unsigned i = 0; i < kPiece; ++i) {
        const float v = (loud_from + (loud_ - loud_from) * static_cast<float>(i) / static_cast<float>(kPiece)) * 32767.0f;
        for (int s = 0; s < 2; ++s) out[i][s] = static_cast<std::int16_t>(std::lround(std::clamp(mix[i][s] * v, -32767.0f, 32767.0f)));
    }
    return true;
}

void Jukebox::move(int steps) {
    const std::lock_guard hold(lock_);
    if (role_ == Role::guest || before_ != Scene::Where::choosing) return;
    const int all = static_cast<int>(shown_) + 2;
    if (choice_ >= static_cast<int>(shown_)) choice_ = steps > 0 ? static_cast<int>(shown_) - 1 : kStage;  // una de las que no están en la lista: se vuelve por donde se iba
    choice_ = (((choice_ + 2 + steps) % all) + all) % all - 2;
    broken_ = kStage, note_.clear();
    if (choice_ == kDraw) draw();
    want();
}
std::string Jukebox::chosen() const {
    const std::lock_guard hold(lock_);
    return choice_ == kStage ? "escenario" : choice_ == kDraw ? "azar" : tracks_[static_cast<std::size_t>(choice_)].id;
}
void Jukebox::role(Role role) {
    const std::lock_guard hold(lock_);
    if (role == role_) return;
    role_ = role, told_.clear(), told_place_ = kStage, note_.clear();
}
std::string Jukebox::sent() const {
    const std::lock_guard hold(lock_);
    const int n = role_ == Role::guest ? kStage : now();
    return n >= 0 ? tracks_[static_cast<std::size_t>(n)].id : std::string();
}
void Jukebox::heard(const std::string &id) {
    const std::lock_guard hold(lock_);
    if (role_ != Role::guest || id == told_) return;
    told_ = id, told_place_ = id.empty() ? kStage : find(id), broken_ = kStage, note_.clear();
    if (!id.empty() && told_place_ == kStage) {
        const std::size_t colon = id.find(':');
        note_ = "No tenés \"" + (colon == std::string::npos ? id : id.substr(colon + 1)) + "\": suena la del escenario", note_until_ = pieces_ + static_cast<std::uint64_t>(kNote / kPieceSeconds);
    }
}
Bar Jukebox::bar() const {
    const std::lock_guard hold(lock_);
    Bar b;
    const bool choosing = before_ == Scene::Where::choosing, noted = !note_.empty() && pieces_ < note_until_ && before_ != Scene::Where::elsewhere;
    if (!choosing && !noted) return b;
    b.shown = true, b.fixed = role_ == Role::guest || !choosing;
    const int n = role_ == Role::guest ? told_place_ : choice_;
    const auto title = [&](int place) { return place < 0 ? std::string("Por defecto (escenario)") : tracks_[static_cast<std::size_t>(place)].title; };
    b.title = n == kDraw ? "Aleatorio: " + title(drawn_) : title(n);
    if (role_ == Role::guest) b.title += " — elige el anfitrión";
    else if (n < static_cast<int>(shown_)) b.place = std::to_string(n + 3) + "/" + std::to_string(shown_ + 2);
    if (noted || (choosing && !note_.empty())) b.note = note_;
    return b;
}

}  // namespace music
