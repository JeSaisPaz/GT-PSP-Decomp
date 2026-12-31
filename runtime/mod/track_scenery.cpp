#include "mod/track_scenery.hpp"

#include "native/race_hooks.h"

#include "ge/hdtex.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <future>
#include <iterator>
#include <map>
#include <string_view>
#include <vector>

namespace gt::mod {

namespace {

using platform::TrackModel;
using platform::TrackRefusal;
using platform::TrackState;

struct Opened {
  std::shared_ptr<const TrackModel> model;
  std::string why;
};
TrackRenderer g_renderer;
std::map<std::string, TrackScenery> g_scenery;
std::string g_course;           // whose scenery is being read or there
std::uint32_t g_holder = 0;     // the game's object of that course
std::future<Opened> g_opening;  // the file's head and the lamps' places, off the game's thread
std::shared_ptr<const TrackModel> g_model;
gt::ge::HdTextures* g_textures = nullptr;  // the HD tracks store, if there is one
std::string g_hd_course;                   // whose textures were last asked for
std::chrono::steady_clock::time_point g_hd_deadline;

Opened open(const TrackScenery& scenery) {
  Opened out;
  std::ifstream in(scenery.light, std::ios::binary);
  const std::vector<std::uint8_t> bytes{std::istreambuf_iterator<char>(in), {}};
  const auto light = platform::read_track_light(bytes);
  if (!light) {
    out.why = "the light of its time of day cannot be read";
    return out;
  }
  out.model = TrackModel::open(scenery.file, scenery.time, *light, out.why);
  return out;
}

void leave() {
  if (g_course.empty()) return;
  g_course.clear();
  g_holder = 0;
  g_opening = {};
  g_model.reset();
  g_renderer.set(nullptr);
}

}  // namespace

void set_track_scenery(const std::string& course, TrackScenery scenery) { g_scenery[course] = std::move(scenery); }
void set_track_renderer(TrackRenderer renderer) { g_renderer = std::move(renderer); }
void set_track_textures(gt::ge::HdTextures* textures) { g_textures = textures; }

void prepare_track(const std::string& course) {
  const auto found = g_scenery.find(course);
  if (found == g_scenery.end() || !g_renderer.set) return;
  if (course == g_course && (g_model != nullptr || g_opening.valid())) return;
  leave();
  Opened opened = open(found->second);
  if (opened.model == nullptr) {
    std::fprintf(stderr, "[tracks] %s cannot be read before the race: %s\n", course.c_str(), opened.why.c_str());
    return;
  }
  g_course = course;
  g_model = std::move(opened.model);
  g_renderer.set(g_model);
}

TrackRefusal track_refusal(const std::string& course) {
  const auto found = g_scenery.find(course);
  if (found == g_scenery.end()) return TrackRefusal::None;
  if (!g_renderer.refusal) return TrackRefusal::NeedsEnhanced;
  const Opened opened = open(found->second);
  if (opened.model != nullptr) return g_renderer.refusal(opened.model->file->table());
  std::fprintf(stderr, "[tracks] %s cannot be read: %s\n", course.c_str(), opened.why.c_str());
  return TrackRefusal::Unreadable;
}

std::string_view track_refusal_text(TrackRefusal why, std::string_view language) {
  static constexpr std::string_view kLanguages[] = {"GB", "FR", "ES", "DE", "IT", "NL", "PT", "RU"};
  static constexpr std::string_view kTexts[][std::size(kLanguages)] = {
      {},
      {"This track needs Enhanced graphics (Options, Graphics).",
       "Ce circuit nécessite les graphismes Amélioré (Options, Graphismes).",
       "Este circuito necesita los gráficos Mejorado (Opciones, Gráficos).",
       "Diese Strecke braucht die Grafik „Verbessert“ (Optionen, Grafik).",
       "Questo tracciato richiede la grafica Migliorato (Opzioni, Grafica).",
       "Dit circuit heeft de graphics Verbeterd nodig (Opties, Graphics).",
       "Esta pista precisa dos gráficos Melhorado (Opções, Gráficos).",
       "Для этой трассы нужна графика «Улучшенный» (Настройки, Графика)."},
      {"Your graphics card cannot show this track: it cannot read its textures.",
       "Votre carte graphique ne peut pas afficher ce circuit : elle ne sait pas lire ses textures.",
       "Tu tarjeta gráfica no puede mostrar este circuito: no puede leer sus texturas.",
       "Deine Grafikkarte kann diese Strecke nicht zeigen: Sie kann ihre Texturen nicht lesen.",
       "La tua scheda grafica non può mostrare questo tracciato: non può leggerne le texture.",
       "Je grafische kaart kan dit circuit niet tonen: ze kan de texturen niet lezen.",
       "A sua placa gráfica não consegue mostrar esta pista: não consegue ler as texturas.",
       "Видеокарта не может показать эту трассу: она не читает её текстуры."},
      {"Your graphics card has too little memory for this track.",
       "Votre carte graphique n'a pas assez de mémoire pour ce circuit.",
       "Tu tarjeta gráfica no tiene memoria suficiente para este circuito.",
       "Deine Grafikkarte hat zu wenig Speicher für diese Strecke.",
       "La tua scheda grafica ha troppo poca memoria per questo tracciato.",
       "Je grafische kaart heeft te weinig geheugen voor dit circuit.",
       "A sua placa gráfica tem pouca memória para esta pista.",
       "У видеокарты слишком мало памяти для этой трассы."},
      {"The file of this track is damaged. Install its mod again.",
       "Le fichier de ce circuit est endommagé. Réinstallez son mod.",
       "El archivo de este circuito está dañado. Vuelve a instalar su mod.",
       "Die Datei dieser Strecke ist beschädigt. Installiere ihren Mod neu.",
       "Il file di questo tracciato è danneggiato. Reinstalla la sua mod.",
       "Het bestand van dit circuit is beschadigd. Installeer de mod opnieuw.",
       "O ficheiro desta pista está danificado. Instale o mod novamente.",
       "Файл этой трассы повреждён. Установите её мод заново."},
      {"This track is not installed. Install its mod or switch it on.",
       "Ce circuit n'est pas installé. Installez son mod ou activez-le.",
       "Este circuito no está instalado. Instala su mod o actívalo.",
       "Diese Strecke ist nicht installiert. Installiere ihren Mod oder schalte ihn ein.",
       "Questo tracciato non è installato. Installa la sua mod o attivala.",
       "Dit circuit is niet geïnstalleerd. Installeer de mod of zet hem aan.",
       "Esta pista não está instalada. Instale o mod ou ative-o.",
       "Эта трасса не установлена. Установите её мод или включите его."}};
  const auto known = std::ranges::find(kLanguages, language);
  return kTexts[static_cast<std::size_t>(why)][known == std::end(kLanguages) ? 0 : known - std::begin(kLanguages)];
}

// Whether the thread that reads the course's files must wait.
bool track_files(std::string_view files, std::uint32_t holder) {
  const std::string course(files.substr(0, 4));  // as the game takes it: "m001x" is the pack, "m001.cam" the cameras
  // The HD tracks store's textures are read before the game reads the course's; at most 15 s, then the race starts.
  if (g_textures != nullptr && course != g_hd_course) {
    g_hd_course = course;
    g_hd_deadline = std::chrono::steady_clock::now() + std::chrono::seconds(15);
    g_textures->expect(course);
  }
  const bool hd_pending =
      g_textures != nullptr && g_textures->expecting() && std::chrono::steady_clock::now() < g_hd_deadline;
  if (course != g_course) {
    const auto found = g_scenery.find(course);
    leave();
    if (found == g_scenery.end() || !g_renderer.set) return hd_pending;
    g_course = course;
    g_holder = holder;
    g_opening = std::async(std::launch::async, open, found->second);
  } else if (holder != g_holder) {
    // The race page prepared the model: its race only takes the game's object for it.
    g_holder = holder;
  }
  const auto failed = [&](const std::string& why) {
    std::fprintf(stderr, "[tracks] %s cannot be shown: %s\n", g_course.c_str(), why.c_str());
    return false;
  };
  if (g_opening.valid()) {
    if (g_opening.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return true;
    Opened opened = g_opening.get();
    if (opened.model == nullptr) return failed(opened.why);
    g_model = std::move(opened.model);
    g_renderer.set(g_model);
  }
  if (g_model == nullptr) return hd_pending;
  std::string why;
  const TrackState state = g_renderer.state(&why);
  if (state == TrackState::Ready) std::fprintf(stderr, "[tracks] %s: there\n", g_course.c_str());
  return state == TrackState::Failed ? failed(why) : state == TrackState::Loading || hd_pending;
}

bool track_shown() { return g_model != nullptr; }
float track_night() { return g_model != nullptr && g_model->lamps_on ? 1.0f : 0.0f; }

std::uint32_t track_hook(std::uint32_t point, std::uint32_t a, std::uint32_t b) {
  if (g_scenery.empty() && g_textures == nullptr) return 0;
  if (point == GT_TRACK_FILES) return track_files(reinterpret_cast<const char*>(static_cast<std::uintptr_t>(a)), b);
  // The next race's thread may have begun before this one ends.
  if (point == GT_TRACK_GONE) {
    if (g_course.empty() || a == 0 || a == g_holder) g_hd_course.clear();
    if (!g_scenery.empty() && (a == 0 || a == g_holder)) leave();
  }
  return 0;
}

}  // namespace gt::mod
