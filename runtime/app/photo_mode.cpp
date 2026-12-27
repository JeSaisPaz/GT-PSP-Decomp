#include "app/photo_mode.hpp"

#include "hle/font/font.hpp"
#include "hle/hle.hpp"
#include "mod/api/race_physics.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <string_view>
#include <utility>

namespace gt::app {
namespace {
namespace fs = std::filesystem;
namespace race = gt::mod::race;

constexpr float kTurn = 0.017453292f;  // degrees to radians
constexpr float kPanelX = 8, kPanelY = 10, kPanelW = 176, kTitle = 20, kTabH = 15, kRowH = 15;
constexpr float kBarX = 84, kBarW = 44;
constexpr float kFarthest = 500;  // metres from where the camera began
constexpr float kPaces[] = {0.5f, 1, 2, 3.5f, 6, 10, 18, 30, 60};  // metres a second

struct Words {
    const char *title, *hint_key, *hint_pad, *tabs[5], *rows[19];
    const char *smooth, *steps, *off, *on, *middle, *thirds, *cross, *enhanced, *original;
    const char *help_key, *help_pad, *saving, *saved, *failed, *none, *faults[4];  // faults: PhotoFault from NoPicture on
};
const Words &words(std::uint32_t language) {
    static constexpr Words kEnglish{
        "Photo Mode", "Photo Mode: F8", "Photo Mode: press the right stick", {"Camera", "Lens", "Light", "Picture", "Photos"},
        {"Movement", "Speed", "Field of view", "Tilt", "Blur", "Sharp at", "Exposure", "Colour", "Warmth", "Dark corners", "Film grain",
         "Grid lines", "Race display", "Look", "Size", "Take photo", "Photo", "Open the folder", "Reset"},
        "Smooth", "Step by step", "Off", "On", "Middle", "Thirds", "Cross", "Enhanced", "Original",
        "WASD, Q, E: move   Mouse or IJKL: look   Tab, arrows: set   H: hide   Enter: photo   Esc: close",
        "Left stick, triggers: move   Right stick: look   LB, RB, D-pad: set   X: hide   A: photo   B: close",
        "Saving the photo...", "Saved in", "The photo could not be taken:", "None yet",
        {"There is no picture to take.", "This size is too much for the graphics card. Choose a smaller one.", "The computer has too little free memory. Choose a smaller size.",
         "The folder cannot be written to, or the disk is full."}};
    static constexpr Words kFrench{
        "Mode Photo", "Mode Photo : F8", "Mode Photo : enfoncez le stick droit", {"Caméra", "Objectif", "Lumière", "Image", "Photos"},
        {"Mouvement", "Vitesse", "Champ de vision", "Inclinaison", "Flou", "Net à", "Exposition", "Couleur", "Chaleur", "Coins sombres", "Grain",
         "Grille", "Affichage course", "Rendu", "Taille", "Prendre la photo", "Photo", "Ouvrir le dossier", "Réinitialiser"},
        "Fluide", "Pas à pas", "Non", "Oui", "Centre", "Tiers", "Croix", "Amélioré", "Original",
        "WASD, Q, E : bouger   Souris ou IJKL : regarder   Tab, flèches : régler   H : masquer   Entrée : photo   Échap : fermer",
        "Stick gauche, gâchettes : bouger   Stick droit : regarder   LB, RB, croix : régler   X : masquer   A : photo   B : fermer",
        "Enregistrement de la photo...", "Enregistrée dans", "La photo n'a pas pu être prise :", "Aucune",
        {"Il n'y a pas d'image à prendre.", "Cette taille est trop grande pour la carte graphique. Choisissez-en une plus petite.",
         "L'ordinateur n'a pas assez de mémoire libre. Choisissez une taille plus petite.", "Impossible d'écrire dans le dossier, ou le disque est plein."}};
    static constexpr Words kSpanish{
        "Modo Foto", "Modo Foto: F8", "Modo Foto: pulsa el stick derecho", {"Cámara", "Lente", "Luz", "Imagen", "Fotos"},
        {"Movimiento", "Velocidad", "Campo de visión", "Inclinación", "Desenfoque", "Nítido a", "Exposición", "Color", "Calidez", "Esquinas oscuras", "Grano",
         "Cuadrícula", "Datos de carrera", "Aspecto", "Tamaño", "Hacer la foto", "Foto", "Abrir la carpeta", "Restablecer"},
        "Suave", "Paso a paso", "No", "Sí", "Centro", "Tercios", "Cruz", "Mejorado", "Original",
        "WASD, Q, E: mover   Ratón o IJKL: mirar   Tab, flechas: ajustar   H: ocultar   Intro: foto   Esc: cerrar",
        "Stick izquierdo, gatillos: mover   Stick derecho: mirar   LB, RB, cruceta: ajustar   X: ocultar   A: foto   B: cerrar",
        "Guardando la foto...", "Guardada en", "No se pudo hacer la foto:", "Ninguna",
        {"No hay ninguna imagen.", "Este tamaño es demasiado grande para la tarjeta gráfica. Elige uno menor.", "El ordenador tiene poca memoria libre. Elige un tamaño menor.",
         "No se puede escribir en la carpeta o el disco está lleno."}};
    static constexpr Words kGerman{
        "Foto-Modus", "Foto-Modus: F8", "Foto-Modus: rechten Stick drücken", {"Kamera", "Objektiv", "Licht", "Bild", "Fotos"},
        {"Bewegung", "Geschwindigkeit", "Blickfeld", "Neigung", "Unschärfe", "Scharf bei", "Belichtung", "Farbe", "Wärme", "Dunkle Ecken", "Filmkorn",
         "Rasterlinien", "Rennen-Anzeige", "Aussehen", "Größe", "Foto aufnehmen", "Foto", "Ordner öffnen", "Zurücksetzen"},
        "Flüssig", "Schrittweise", "Aus", "An", "Mitte", "Drittel", "Kreuz", "Verbessert", "Original",
        "WASD, Q, E: bewegen   Maus oder IJKL: blicken   Tab, Pfeile: einstellen   H: ausblenden   Enter: Foto   Esc: schließen",
        "Linker Stick, Schultertasten: bewegen   Rechter Stick: blicken   LB, RB, Steuerkreuz: einstellen   X: ausblenden   A: Foto   B: schließen",
        "Foto wird gespeichert...", "Gespeichert in", "Das Foto konnte nicht aufgenommen werden:", "Noch keins",
        {"Es gibt kein Bild aufzunehmen.", "Diese Größe ist zu viel für die Grafikkarte. Wählen Sie eine kleinere.",
         "Dem Computer fehlt freier Speicher. Wählen Sie eine kleinere Größe.", "In den Ordner kann nicht geschrieben werden, oder die Festplatte ist voll."}};
    static constexpr Words kItalian{
        "Modalità Foto", "Modalità Foto: F8", "Modalità Foto: premi lo stick destro", {"Fotocamera", "Obiettivo", "Luce", "Immagine", "Foto"},
        {"Movimento", "Velocità", "Campo visivo", "Inclinazione", "Sfocatura", "Nitido a", "Esposizione", "Colore", "Calore", "Angoli scuri", "Grana pellicola",
         "Linee griglia", "Dati gara", "Aspetto", "Dimensione", "Scatta foto", "Foto", "Apri la cartella", "Reimposta"},
        "Fluido", "Passo a passo", "No", "Sì", "Centro", "Terzi", "Croce", "Migliorato", "Originale",
        "WASD, Q, E: muovi   Mouse o IJKL: guarda   Tab, frecce: regola   H: nascondi   Invio: foto   Esc: chiudi",
        "Stick sinistro, grilletti: muovi   Stick destro: guarda   LB, RB, croce: regola   X: nascondi   A: foto   B: chiudi",
        "Salvataggio della foto...", "Salvata in", "Non è stato possibile scattare la foto:", "Ancora nessuna",
        {"Non c'è un'immagine da scattare.", "Questa dimensione è troppo grande per la scheda grafica. Scegline una più piccola.",
         "Il computer ha troppo poca memoria libera. Scegli una dimensione più piccola.", "Non è possibile scrivere nella cartella, o il disco è pieno."}};
    static constexpr Words kDutch{
        "Fotomodus", "Fotomodus: F8", "Fotomodus: druk op de rechterstick", {"Camera", "Lens", "Licht", "Beeld", "Foto's"},
        {"Beweging", "Snelheid", "Gezichtsveld", "Kanteling", "Onscherpte", "Scherp op", "Belichting", "Kleur", "Warmte", "Donkere hoeken", "Filmkorrel",
         "Rasterlijnen", "Raceweergave", "Uiterlijk", "Grootte", "Foto maken", "Foto", "Map openen", "Herstellen"},
        "Vloeiend", "Stap voor stap", "Uit", "Aan", "Midden", "Derden", "Kruis", "Verbeterd", "Origineel",
        "WASD, Q, E: bewegen   Muis of IJKL: kijken   Tab, pijlen: instellen   H: verbergen   Enter: foto   Esc: sluiten",
        "Linkerstick, triggers: bewegen   Rechterstick: kijken   LB, RB, D-pad: instellen   X: verbergen   A: foto   B: sluiten",
        "Foto wordt opgeslagen...", "Opgeslagen in", "De foto kon niet worden gemaakt:", "Nog geen",
        {"Er is geen beeld om te fotograferen.", "Deze grootte is te veel voor de grafische kaart. Kies een kleinere.",
         "De computer heeft te weinig vrij geheugen. Kies een kleinere grootte.", "De map kan niet worden beschreven, of de schijf is vol."}};
    static constexpr Words kPortuguese{
        "Modo Foto", "Modo Foto: F8", "Modo Foto: prima a alavanca direita", {"Câmara", "Lente", "Luz", "Imagem", "Fotos"},
        {"Movimento", "Velocidade", "Campo de visão", "Inclinação", "Desfoque", "Nítido a", "Exposição", "Cor", "Quente", "Cantos escuros", "Grão do filme",
         "Linhas da grelha", "Exibição da corrida", "Aparência", "Tamanho", "Tirar foto", "Foto", "Abrir a pasta", "Repor"},
        "Suave", "Passo a passo", "Não", "Sim", "Centro", "Terços", "Cruz", "Melhorado", "Original",
        "WASD, Q, E: mover   Rato ou IJKL: olhar   Tab, setas: ajustar   H: esconder   Enter: foto   Esc: fechar",
        "Alavanca esquerda, gatilhos: mover   Alavanca direita: olhar   LB, RB, direcional: ajustar   X: esconder   A: foto   B: fechar",
        "A guardar a foto...", "Guardada em", "Não foi possível tirar a foto:", "Ainda nenhuma",
        {"Não há imagem para tirar.", "Este tamanho é demasiado grande para a placa gráfica. Escolha um menor.",
         "O computador tem pouca memória livre. Escolha um tamanho menor.", "Não é possível escrever na pasta, ou o disco está cheio."}};
    static constexpr Words kRussian{
        "Фоторежим", "Фоторежим: F8", "Фоторежим: нажмите правый стик", {"Камера", "Объектив", "Свет", "Изображение", "Фото"},
        {"Движение", "Скорость", "Поле зрения", "Наклон", "Размытие", "Резко на", "Экспозиция", "Цвет", "Тепло", "Тёмные углы", "Зерно плёнки",
         "Линии сетки", "Показ гонки", "Вид", "Размер", "Сделать фото", "Фото", "Открыть папку", "Сброс"},
        "Плавно", "Шаг за шагом", "Выкл", "Вкл", "Центр", "Трети", "Крест", "Улучшенный", "Оригинал",
        "WASD, Q, E: движение   Мышь или IJKL: обзор   Tab, стрелки: настройка   H: скрыть   Enter: фото   Esc: закрыть",
        "Левый стик, триггеры: движение   Правый стик: обзор   LB, RB, крест: настройка   X: скрыть   A: фото   B: закрыть",
        "Сохранение фото...", "Сохранено в", "Не удалось сделать фото:", "Пока нет",
        {"Нет изображения, которое можно снять.", "Этот размер слишком велик для видеокарты. Выберите меньший.",
         "На компьютере слишком мало свободной памяти. Выберите меньший размер.", "Не удалось записать в папку, или диск заполнен."}};
    switch (language) {
        case 2u: return kFrench;
        case 3u: return kSpanish;
        case 4u: return kGerman;
        case 5u: return kItalian;
        case 6u: return kDutch;
        case 7u: return kPortuguese;
        case 8u: return kRussian;
        default: return kEnglish;
    }
}

std::string number(const char *format, double value, std::uint32_t language) {
    char text[32];
    std::snprintf(text, sizeof text, format, value);
    std::string s = text;
    if (language >= 2u && language <= 8u) std::replace(s.begin(), s.end(), '.', ',');
    return s;
}

std::uint16_t next_code(std::string_view s, std::size_t &at) {
    const auto lead = static_cast<unsigned char>(s[at++]);
    if (lead < 0x80u) return lead;
    const int more = lead >= 0xF0u ? 3 : lead >= 0xE0u ? 2 : lead >= 0xC0u ? 1 : 0;
    std::uint32_t code = lead & (0x3Fu >> more);
    for (int i = 0; i < more && at < s.size() && (static_cast<unsigned char>(s[at]) & 0xC0u) == 0x80u; ++i)
        code = code << 6 | (static_cast<unsigned char>(s[at++]) & 0x3Fu);
    return more == 0 || code > 0xFFFFu ? '?' : static_cast<std::uint16_t>(code);
}

const gt::hle::font::PgfFont *text_font() {
    const auto *fonts = gt::hle::host_fonts();
    if (fonts == nullptr || fonts->count() == 0) return nullptr;
    for (int i = 0; i < fonts->count(); ++i)
        if (fonts->entry(i).file_name == "ltn0.pgf") return &fonts->font(i);
    return &fonts->font(0);
}

std::string utf8(const fs::path &path) {
    const std::u8string s = path.u8string();
    return {s.begin(), s.end()};
}

} // namespace

// What is drawn, as an SVG in pixels of the 480x272 screen.
struct PhotoMode::Sheet {
    const gt::ge::Drawings &letters;
    const gt::hle::font::PgfFont *font = text_font();
    std::string svg;

    void box(float x, float y, float w, float h, const char *colour, float opacity = 1, float radius = 0) {
        char s[200];
        std::snprintf(s, sizeof s, "<rect x=\"%.2f\" y=\"%.2f\" width=\"%.2f\" height=\"%.2f\" rx=\"%.2f\" fill=\"%s\" fill-opacity=\"%.2f\"/>", x, y, w, h, radius, colour, opacity);
        svg += s;
    }
    void path(const char *colour, const std::string &d) { svg += std::string("<path fill=\"") + colour + "\" d=\"" + d + "\"/>"; }
    float advance(std::uint16_t code) const {
        gt::hle::font::CharInfo info{};
        return font != nullptr && font->get_char_info(code, '?', info) ? static_cast<float>(info.data.h_shift) / 64 : 0;
    }
    float width(std::string_view s, float size) const {
        float w = 0;
        for (std::size_t at = 0; at < s.size();) w += advance(next_code(s, at));
        return w * size;
    }
    // On the baseline y, `size` times the font's own; narrower when it would be wider than `most`.
    void text(float x, float y, std::string_view s, float size, const char *colour, float most = 1000) {
        const float wide = width(s, size), narrow = wide > most ? most / wide : 1;
        char head[160];
        for (std::size_t at = 0; at < s.size();) {
            const std::uint16_t code = next_code(s, at);
            std::snprintf(head, sizeof head, "letters/ltn0/U+%04X.svg", code);
            const std::string outline = letters.read(head);
            const std::size_t open = outline.find('>'), close = outline.rfind("</svg>");
            if (open != outline.npos && close != outline.npos && close > open) {
                std::string inner = outline.substr(open + 1, close - open - 1);
                for (std::size_t f; (f = inner.find(" fill=\"#000\"")) != inner.npos;) inner.erase(f, 12);
                std::snprintf(head, sizeof head, "<g transform=\"translate(%.3f %.3f) scale(%.6f %.6f)\" fill=\"%s\">", x, y, size * narrow / 64, size / 64, colour);
                svg += head + inner + "</g>";
            } else {
                bitmap(x, y, code, size, narrow, colour);
            }
            x += advance(code) * size * narrow;
        }
    }
    // Without the outlines: the font's own pixels.
    void bitmap(float x, float y, std::uint16_t code, float size, float narrow, const char *colour) {
        gt::hle::font::CharInfo info{};
        if (font == nullptr || !font->get_char_info(code, '?', info) || info.width == 0 || info.height == 0) return;
        std::vector<std::uint8_t> glyph(std::size_t{info.width} * info.height);
        const gt::hle::font::GlyphImage image{gt::hle::font::kPixel8, 0, 0, static_cast<std::uint16_t>(info.width), static_cast<std::uint16_t>(info.height),
                                              static_cast<std::uint16_t>(info.width), 0};
        font->draw_glyph(code, '?', image, glyph.data(), glyph.size());
        for (std::uint32_t j = 0; j < info.height; ++j)
            for (std::uint32_t i = 0; i < info.width; ++i)
                if (const int a = glyph[j * info.width + i]; a > 16)
                    box(x + (static_cast<float>(info.x) + static_cast<float>(i)) * size * narrow, y + (static_cast<float>(j) - static_cast<float>(info.y)) * size, size * narrow, size, colour,
                        static_cast<float>(a) / 255);
    }
};

int PhotoMode::row() const {
    static constexpr int kLines[kTabs][6] = {{Movement, Speed, Fov, Roll, Reset, kRows}, {Blur, Focus, Grid, Reset, kRows}, {Exposure, Colour, Warmth, Vignette, Grain, Reset},
                                             {Display, Kind, Size, Take, kRows}, {Album, Folder, kRows}};
    return kLines[tab_][place_[tab_]];
}
int PhotoMode::rows() const {
    static constexpr int kCount[kTabs] = {5, 4, 6, 4, 2};
    return kCount[tab_];
}
float PhotoMode::panel_height() const { return kTitle + kTabH + kRowH * static_cast<float>(rows()) + 5; }

void PhotoMode::change_tab(int by) {
    tab_ = (tab_ + by + kTabs) % kTabs;
    if (tab_ == kTabs - 1) look_for_photos();
}

void PhotoMode::look_for_photos() {
    std::vector<std::pair<fs::file_time_type, fs::path>> found;
    std::error_code error;
    for (fs::directory_iterator at(host_.folder, error), end; !error && at != end; at.increment(error))
        if (at->path().extension() == ".png" && (!writing_.valid() || at->path() != written_)) {
            std::error_code none;
            found.emplace_back(at->last_write_time(none), at->path());
        }
    std::sort(found.begin(), found.end(), [](const auto &a, const auto &b) { return a > b; });
    photos_.clear();
    for (auto &f : found) photos_.push_back(std::move(f.second));
    album_ = 0;
}

PhotoMode::PhotoMode(Host host) : host_(std::move(host)), letters_(host_.drawings) {}
PhotoMode::~PhotoMode() = default;

bool PhotoMode::start() {
    if (open_ || !race::started() || race::online() || (!race::stands_still() && !race::replaying() && !race::photo_asked())) return false;
    race::ask_photo(false);
    const auto from = race::photo_start();
    if (!from) return false;
    stopped_ = !race::stands_still();
    if (stopped_ && !race::stand_still(true)) return false;
    start_ = *from;
    look_ = {};
    with_display_ = original_ = hidden_ = false;
    grid_ = 0;
    tab_ = 0;
    for (int &place : place_) place = 0;
    asked_ = 0;
    said_.clear();
    held_ = ~0u;
    open_ = true;
    reset();
    return true;
}

void PhotoMode::leave() {
    if (!open_) return;
    open_ = false;
    race::end_photo();
    if (stopped_) race::stand_still(false);
    stopped_ = false;
    gt::input_mute();  // the button that closed it is not for the game
}

void PhotoMode::reset() {
    const float back[3] = {start_.look_x - start_.x, start_.look_y - start_.y, start_.look_z - start_.z};
    eye_[0] = start_.x, eye_[1] = start_.y, eye_[2] = start_.z;
    yaw_ = std::atan2(back[0], back[2]) / kTurn;
    pitch_ = std::atan2(back[1], std::hypot(back[0], back[2])) / kTurn;
    roll_ = 0;
    fov_ = std::round(start_.fov.value_or(45));
    look_ = {};
    for (float &v : speed_) v = 0;
    for (float &v : turn_) v = 0;
}

bool PhotoMode::available(int row) const {
    if (row == Album) return !photos_.empty();
    if (row >= Blur && row <= Grain) return host_.effects && !original_ && (row != Focus || look_.blur > 0);
    return row != Kind || host_.effects;
}

float PhotoMode::share(int row) const {
    const platform::GpuGe::Look &l = look_;
    switch (row) {
    case Speed: return static_cast<float>(pace_) / static_cast<float>(std::size(kPaces) - 1);
    case Fov: return (fov_ - 5) / 115;
    case Roll: return (roll_ + 90) / 180;
    case Blur: return l.blur;
    case Focus: return l.focus <= 0 ? 0 : 0.05f + 0.95f * std::log(l.focus / 0.5f) / std::log(400.0f);
    case Exposure: return (l.exposure + 3) / 6;
    case Colour: return (l.colour + 1) / 2;
    case Warmth: return (l.warmth + 1) / 2;
    case Vignette: return l.vignette;
    case Grain: return l.grain;
    default: return -1;
    }
}

void PhotoMode::set_share(int row, float to) {
    platform::GpuGe::Look &l = look_;
    to = std::clamp(to, 0.0f, 1.0f);
    const auto round_to = [](float v, float step) { return std::round(v / step) * step; };
    switch (row) {
    case Speed: pace_ = static_cast<int>(std::lround(to * static_cast<float>(std::size(kPaces) - 1))); break;
    case Fov: fov_ = std::round(5 + 115 * to); break;
    case Roll: roll_ = std::round(180 * to - 90); break;
    case Blur: l.blur = round_to(to, 0.05f); break;
    case Focus: l.focus = to < 0.05f ? 0 : 0.5f * std::pow(400.0f, (to - 0.05f) / 0.95f); break;
    case Exposure: l.exposure = round_to(6 * to - 3, 0.1f); break;
    case Colour: l.colour = round_to(2 * to - 1, 0.05f); break;
    case Warmth: l.warmth = round_to(2 * to - 1, 0.05f); break;
    case Vignette: l.vignette = round_to(to, 0.05f); break;
    case Grain: l.grain = round_to(to, 0.05f); break;
    default: break;
    }
}

void PhotoMode::step(int row, int by) {
    if (!available(row)) return;
    const auto turn = [by](int &v, int n) { v = (v + by + n) % n; };
    switch (row) {
    case Movement: steps_ = !steps_; break;
    case Grid: turn(grid_, 3); break;
    case Display: with_display_ = !with_display_; break;
    case Kind: original_ = !original_; break;
    case Size: turn(size_, 3); break;
    case Album: turn(album_, static_cast<int>(photos_.size())); break;
    case Speed: pace_ = std::clamp(pace_ + by, 0, static_cast<int>(std::size(kPaces)) - 1); break;
    case Fov: fov_ = std::clamp(fov_ + static_cast<float>(by), 5.0f, 120.0f); break;
    case Roll: roll_ = std::clamp(roll_ + static_cast<float>(by), -90.0f, 90.0f); break;
    case Exposure: set_share(row, share(row) + static_cast<float>(by) / 60); break;
    case Colour: case Warmth: set_share(row, share(row) + static_cast<float>(by) / 40); break;
    case Blur: case Vignette: case Grain: set_share(row, share(row) + static_cast<float>(by) / 20); break;
    case Focus:
        look_.focus = look_.focus <= 0 ? (by > 0 ? 0.5f : 0) : by < 0 && look_.focus < 0.51f ? 0 : std::clamp(look_.focus * (by > 0 ? 1.05f : 1 / 1.05f), 0.5f, 200.0f);
        break;
    default: break;
    }
}

void PhotoMode::press(int row) {
    switch (row) {
    case Movement: case Grid: case Display: case Kind: case Size: step(row, 1); break;
    case Album: step(row, 1); break;
    case Folder:
        if (host_.show_folder) host_.show_folder(host_.folder);
        break;
    case Reset: {  // what this tab sets
        const platform::GpuGe::Look was = look_;
        const float eye[3] = {eye_[0], eye_[1], eye_[2]}, view[4] = {yaw_, pitch_, roll_, fov_};
        reset();
        if (tab_ != 0) {
            std::copy_n(eye, 3, eye_);
            yaw_ = view[0], pitch_ = view[1], roll_ = view[2], fov_ = view[3];
            platform::GpuGe::Look &l = look_;
            if (tab_ == 1) l = was, l.blur = l.focus = 0, grid_ = 0;
            if (tab_ == 2) l.blur = was.blur, l.focus = was.focus;
        } else {
            look_ = was;
        }
        break;
    }
    default:
        if (asked_ != 0 || writing_.valid()) break;
        asked_ = 3;
        say(words(host_.language).saving, 60);
        break;
    }
}

void PhotoMode::move(const HostInput &input, const platform::Window::Mouse &mouse) {
    const float yaw = yaw_ * kTurn, pitch = pitch_ * kTurn;
    const float ahead[3] = {std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch)};
    const float right[3] = {-std::cos(yaw), 0, std::sin(yaw)};
    const float rate = input.fast ? 4.0f : input.slow ? 0.25f : 1.0f, narrow = fov_ / 45;  // a long lens turns slowly
    float go[3], turn[2];
    if (steps_) {
        for (int i = 0; i < 5; ++i) {
            const float v = i < 3 ? input.move[i] : input.look[i - 3];
            const bool down = std::fabs(v) > 0.5f, now = down && !stepped_[i];
            stepped_[i] = down;
            const float one = now ? std::copysign(1.0f, v) * rate : 0;
            if (i < 3) go[i] = one * kPaces[pace_] * 0.1f;
            else turn[i - 3] = one * 5 * std::min(narrow, 1.0f);
        }
    } else {
        constexpr float kFrame = 1.0f / 60, kFollow = 0.16f;
        for (int i = 0; i < 3; ++i) go[i] = (speed_[i] += (std::clamp(input.move[i], -1.0f, 1.0f) * kPaces[pace_] * rate - speed_[i]) * kFollow) * kFrame;
        for (int i = 0; i < 2; ++i) turn[i] = (turn_[i] += (std::clamp(input.look[i], -1.0f, 1.0f) * 75 * narrow * (input.slow ? 0.25f : 1.0f) - turn_[i]) * kFollow) * kFrame;
    }
    if (mouse.right || (mouse.left && drags_)) {
        turn[0] += mouse.dx * 0.25f * narrow;
        turn[1] -= mouse.dy * 0.25f * narrow;
    }
    yaw_ = std::remainder(yaw_ - turn[0], 360.0f);
    pitch_ = std::clamp(pitch_ + turn[1], -89.0f, 89.0f);
    const float from[3] = {start_.x, start_.y, start_.z};
    float away = 0;
    for (int i = 0; i < 3; ++i) {
        eye_[i] += right[i] * go[0] + (i == 1 ? go[1] : 0) + ahead[i] * go[2];
        away += (eye_[i] - from[i]) * (eye_[i] - from[i]);
    }
    if (away = std::sqrt(away); away > kFarthest)
        for (int i = 0; i < 3; ++i) eye_[i] = from[i] + (eye_[i] - from[i]) * kFarthest / away;
}

bool PhotoMode::frame(const HostInput &input, const platform::Window::Mouse &mouse) {
    const std::uint32_t pressed = input.held & ~held_;
    held_ = input.held;
    pad_ = input.pad;
    if (said_for_ > 0 && (said_for_ -= 1.0f / 60) <= 0) said_.clear();
    if (writing_.valid() && writing_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
        const Words &t = words(host_.language);
        const platform::PhotoFault fault = writing_.get();
        look_for_photos();
        if (fault != platform::PhotoFault::None) say_failed(fault);
        else say(std::string(t.saved) + " " + utf8(written_.parent_path()) + "\n" + utf8(written_.filename()), 8);
    }
    if (!open_) {
        const bool on_hint = !hint_.key.empty() && mouse.inside && mouse.x >= hint_.layer.x && mouse.y >= hint_.layer.y &&
                             mouse.x < hint_.layer.x + hint_.layer.width && mouse.y < hint_.layer.y + hint_.layer.height;
        if ((pressed & HostInput::Open) != 0 || (race::photo_asked() && race::started()) || (on_hint && mouse.left_pressed != 0)) (void)start();
        return open_;
    }
    if (!race::started()) {
        leave();
        return true;
    }
    if (asked_ != 0) {  // the picture is as it was when the button went down
        if (--asked_ == 0) take();
        return true;
    }
    if ((pressed & (HostInput::Leave | HostInput::Open)) != 0) {
        leave();
        return true;
    }
    if ((pressed & HostInput::Hide) != 0) hidden_ = !hidden_;
    if ((pressed & HostInput::Reset) != 0) reset();

    if ((pressed & HostInput::NextTab) != 0) hidden_ = false, change_tab(1);
    if ((pressed & HostInput::LastTab) != 0) hidden_ = false, change_tab(-1);

    const bool over_panel = !hidden_ && mouse.inside && mouse.x >= kPanelX && mouse.x < kPanelX + kPanelW && mouse.y >= kPanelY && mouse.y < kPanelY + panel_height();
    const float x = mouse.x - kPanelX, y = mouse.y - kPanelY;
    const int under = over_panel ? static_cast<int>(std::floor((y - kTitle - kTabH) / kRowH)) : -1;
    const bool on_row = under >= 0 && under < rows();
    if (!mouse.left) drags_ = slides_ = false;
    if (on_row && !drags_ && (mouse.dx != 0 || mouse.dy != 0)) place_[tab_] = under;
    if (mouse.left_pressed != 0) {
        drags_ = !over_panel;
        if (over_panel && y < kTitle && x > kPanelW - 20) {
            leave();
            return true;
        }
        if (over_panel && y >= kTitle && y < kTitle + kTabH) change_tab(std::clamp(static_cast<int>(x * kTabs / kPanelW), 0, kTabs - 1) - tab_);
        if (on_row) {
            place_[tab_] = under;
            slides_ = share(row()) >= 0;
            if (!slides_) row() == Album && x < kPanelW - 60 ? step(Album, -1) : press(row());
        }
    }
    if (slides_ && available(row())) set_share(row(), (x - kBarX) / kBarW);
    if (mouse.wheel != 0) step(on_row ? row() : Fov, on_row ? mouse.wheel : -2 * mouse.wheel);

    if (!hidden_) {
        const std::uint32_t arrows = HostInput::Up | HostInput::Down | HostInput::Left | HostInput::Right;
        repeat_held_ = (input.held & arrows) != 0 && (pressed & arrows) == 0 ? repeat_held_ + 1 : 0;
        const std::uint32_t now = pressed | (repeat_held_ > 24 && repeat_held_ % 4 == 0 ? input.held & arrows : 0);
        int &place = place_[tab_];
        if ((now & HostInput::Up) != 0) place = (place + rows() - 1) % rows();
        if ((now & HostInput::Down) != 0) place = (place + 1) % rows();
        if ((now & (HostInput::Left | HostInput::Right)) != 0) step(row(), (now & HostInput::Right) != 0 ? 1 : -1);
    }
    if ((pressed & HostInput::Accept) != 0) press(hidden_ || share(row()) >= 0 ? static_cast<int>(Take) : row());
    move(input, mouse);
    const float yaw = yaw_ * kTurn, pitch = pitch_ * kTurn;
    race::set_photo({eye_[0], eye_[1], eye_[2], eye_[0] + std::sin(yaw) * std::cos(pitch), eye_[1] + std::sin(pitch), eye_[2] + std::cos(yaw) * std::cos(pitch), fov_, roll_});
    return true;
}

void PhotoMode::say(std::string text, float seconds) {
    said_ = std::move(text);
    said_for_ = seconds;
}

void PhotoMode::say_failed(platform::PhotoFault fault) {
    const Words &t = words(host_.language);
    say(std::string(t.failed) + "\n" + t.faults[static_cast<int>(fault) - 1], 8);
}

void PhotoMode::take() {
    std::uint32_t width = 0, height = 0;
    auto fault = platform::PhotoFault::NoPicture;
    std::vector<std::uint32_t> rgba;
    try {
        rgba = host_.take({std::min(host_.scale << size_, 32u), with_display_, original_}, width, height, fault);
    } catch (const std::bad_alloc &) {
        fault = platform::PhotoFault::Memory;
    }
    if (rgba.empty()) return say_failed(fault);
    const std::time_t now = std::time(nullptr);
    char when[32];
    std::strftime(when, sizeof when, "%Y-%m-%d %H.%M.%S", std::localtime(&now));
    written_ = photo_path(host_.folder, race::photo_names().car, host_.course(race::photo_names().course), when);
    writing_ = std::async(std::launch::async, [path = written_, rgba = std::move(rgba), width, height] {
        try {
            return write_photo(path, rgba, width, height);
        } catch (const std::bad_alloc &) {  // get() would throw it in the middle of the game's frame
            return platform::PhotoFault::Memory;
        }
    });
}

std::string PhotoMode::value(int row) const {
    const Words &t = words(host_.language);
    const auto percent = [&](float v, bool sign) { return v == 0 ? std::string(t.off) : number(sign ? "%+.0f %%" : "%.0f %%", static_cast<double>(v * 100), host_.language); };
    if (row == Album && photos_.empty()) return t.none;
    if (!available(row)) return "-";
    switch (row) {
    case Movement: return steps_ ? t.steps : t.smooth;
    case Speed: return number("%g m/s", static_cast<double>(kPaces[pace_]), host_.language);
    case Fov: return number("%.0f°", static_cast<double>(fov_), host_.language);
    case Roll: return number("%.0f°", static_cast<double>(roll_ + 0.0f), host_.language);
    case Blur: return percent(look_.blur, false);
    case Focus: return look_.focus <= 0 ? t.middle : number(look_.focus < 10 ? "%.1f m" : "%.0f m", static_cast<double>(look_.focus), host_.language);
    case Exposure: return std::fabs(look_.exposure) < 0.05f ? t.off : number("%+.1f", static_cast<double>(look_.exposure), host_.language);
    case Colour: return percent(look_.colour, true);
    case Warmth: return percent(look_.warmth, true);
    case Vignette: return percent(look_.vignette, false);
    case Grain: return percent(look_.grain, false);
    case Grid: return grid_ == 0 ? t.off : grid_ == 1 ? t.thirds : t.cross;
    case Display: return with_display_ ? t.on : t.off;
    case Album: return std::to_string(album_ + 1) + " / " + std::to_string(photos_.size());
    case Kind: return original_ || !host_.effects ? t.original : t.enhanced;
    case Size: {
        const std::uint32_t k = std::min(host_.scale << size_, 32u);
        return std::to_string(480 * k) + " x " + std::to_string(272 * k);
    }
    default: return {};
    }
}

bool PhotoMode::draw(Picture &to, const std::string &key, float x, float y, float width, float height, const std::function<void(Sheet &)> &what) {
    to.layer.x = x, to.layer.y = y, to.layer.width = width, to.layer.height = height;
    if (to.key == key) return true;
    Sheet s{letters_};
    char head[160];
    std::snprintf(head, sizeof head, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%g\" height=\"%g\">", static_cast<double>(width), static_cast<double>(height));
    s.svg = head;
    what(s);
    s.svg += "</svg>";
    const auto across = static_cast<std::uint32_t>(std::lround(width)) * host_.scale, down = static_cast<std::uint32_t>(std::lround(height)) * host_.scale;
    std::size_t bytes = 0;  // the picture and, after it, each half of the one before
    for (std::uint32_t w = across, h = down;; w = std::max(w / 2, 1u), h = std::max(h / 2, 1u)) {
        bytes += std::size_t{w} * h * 4;
        if (w == 1 && h == 1) break;
    }
    to.rgba.assign(bytes / 4, 0);
    if (host_.draw == nullptr || !host_.draw(reinterpret_cast<const std::uint8_t *>(s.svg.data()), s.svg.size(), across, down, reinterpret_cast<std::uint8_t *>(to.rgba.data()), bytes)) return false;
    to.rgba.resize(std::size_t{across} * down);
    for (std::uint32_t &p : to.rgba) {
        const std::uint32_t a = p >> 24;
        if (a == 0 || a == 255) continue;
        std::uint32_t v = a << 24;
        for (int c = 0; c < 24; c += 8) v |= std::min((p >> c & 255u) * 255u / a, 255u) << c;
        p = v;
    }
    to.layer.across = across;
    to.layer.down = down;
    to.layer.rgba = to.rgba.data();
    to.layer.version = ++version_;
    to.key = key;
    return true;
}

const std::vector<platform::GpuGe::Layer> &PhotoMode::layers() {
    const Words &t = words(host_.language);
    layers_.clear();
    const auto line = [&](float x, float y, float w, float h) {
        if (line_.rgba.empty()) {
            line_.rgba = {0x99FFFFFFu};
            line_.layer.across = line_.layer.down = 1;
            line_.layer.version = ++version_;
            line_.layer.rgba = line_.rgba.data();
        }
        platform::GpuGe::Layer l = line_.layer;
        l.x = x, l.y = y, l.width = w, l.height = h;
        layers_.push_back(l);
    };
    if (!open_) {
        offered_ = race::replaying() && race::started() && !race::stands_still() ? offered_ + 1 : 0;
        const bool offers = race::started() && !race::online() && (race::stands_still() || (offered_ > 0 && offered_ < 300));
        if (!offers) {
            hint_.key.clear();
            return layers_;
        }
        const std::string text = pad_ ? t.hint_pad : t.hint_key;
        const float wide = std::ceil(Sheet{letters_}.width(text, 0.6f)) + 16;
        if (draw(hint_, text, 472 - wide, 252, wide, 14, [&](Sheet &s) {
                s.box(0, 0, wide, 14, "#101010", 0.72f, 3);
                s.text(8, 10.2f, text, 0.6f, "#f0f0f0");
            }))
            layers_.push_back(hint_.layer);
        return layers_;
    }
    hint_.key.clear();
    if (grid_ == 1)
        for (const float k : {1.0f, 2.0f}) line(480 * k / 3, 0, 0.5f, 272), line(0, 272 * k / 3, 480, 0.5f);
    if (grid_ == 2) line(240, 0, 0.5f, 272), line(0, 136, 480, 0.5f);
    if (!hidden_ && tab_ == kTabs - 1 && !photos_.empty()) {
        const fs::path &wanted = photos_[static_cast<std::size_t>(album_)];
        if (reading_.valid() && reading_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            shown_ = reading_.get();
            shown_layer_ = {0, 0, 480, 272, shown_.width, shown_.height, shown_.rgba.data(), ++version_};
        }
        if (!reading_.valid() && shown_path_ != wanted) {
            shown_path_ = wanted;
            reading_ = std::async(std::launch::async, [wanted, most = 480 * std::min(host_.scale, 4u)] { return read_photo(wanted, most); });
        }
        if (!shown_.rgba.empty()) layers_.push_back(shown_layer_);
    }
    if (!hidden_) {
        std::string key = std::to_string(tab_) + "," + std::to_string(place_[tab_]);
        const int chosen = place_[tab_], count = rows();
        std::array<int, 6> lines{};
        for (int i = 0; i < count; ++i) {
            place_[tab_] = i;
            lines[static_cast<std::size_t>(i)] = row();
            key += "|" + value(row());
        }
        place_[tab_] = chosen;
        const float height = panel_height();
        if (draw(panel_, key, kPanelX, kPanelY, kPanelW, height, [&](Sheet &s) {
                s.box(0, 0, kPanelW, height, "#101010", 0.78f, 4);
                s.text(8, 14, t.title, 0.78f, "#ffffff");
                s.path("#f0f0f0", "M164 6l1.2-1.2 3.3 3.3 3.3-3.3L173 6l-3.3 3.3 3.3 3.3-1.2 1.2-3.3-3.3-3.3 3.3L164 12.6l3.3-3.3z");
                constexpr float kTab = (kPanelW - 6) / kTabs;
                for (int i = 0; i < kTabs; ++i) {
                    const float x = 3 + kTab * static_cast<float>(i), wide = std::min(s.width(t.tabs[i], 0.5f), kTab - 5);
                    s.box(x + 0.5f, kTitle, kTab - 1, kTabH - 3, i == tab_ ? "#707070" : "#303030", 0.9f, 2);
                    if (i == tab_) s.box(x + 0.5f, kTitle + kTabH - 4.5f, kTab - 1, 1.5f, "#4ca044");
                    s.text(x + (kTab - wide) / 2, kTitle + 8.8f, t.tabs[i], 0.5f, i == tab_ ? "#ffffff" : "#b0b0b0", kTab - 5);
                }
                for (int i = 0; i < count; ++i) {
                    const int line = lines[static_cast<std::size_t>(i)];
                    const float y = kTitle + kTabH + kRowH * static_cast<float>(i), base = y + 10.8f;
                    const bool on = available(line);
                    if (i == chosen) {
                        s.box(3, y + 0.5f, kPanelW - 6, kRowH - 1, "#606060", 0.9f, 2);
                        s.box(3, y + 0.5f, 2, kRowH - 1, "#4ca044");
                    }
                    const char *colour = !on ? "#707070" : "#f0f0f0";
                    const float at = share(line);
                    s.text(9, base, t.rows[line], 0.6f, colour, at >= 0 ? kBarX - 14 : 86);
                    if (at >= 0) {
                        s.box(kBarX, y + 6.9f, kBarW, 1.2f, "#a0a0a0", on ? 0.9f : 0.3f, 0.6f);
                        if (on) s.box(kBarX + at * kBarW - 1.6f, y + 3.7f, 3.2f, 7.6f, i == chosen ? "#ffffff" : "#d0d0d0", 1, 1);
                    }
                    const std::string v = value(line);
                    const float most = at >= 0 ? kPanelW - kBarX - kBarW - 13 : 76, wide = std::min(s.width(v, 0.6f), most);
                    const bool turns = at < 0 && i == chosen && on && !v.empty();
                    const float end = kPanelW - (turns ? 14 : 8);
                    s.text(end - wide, base, v, 0.6f, colour, most);
                    if (turns) {
                        char d[160];
                        std::snprintf(d, sizeof d, "M%.1f %.1fl-3.5 2.5l3.5 2.5zM%.1f %.1fl3.5 2.5l-3.5 2.5z", end - wide - 3, y + 5.0f, end + 3, y + 5.0f);
                        s.path("#ffffff", d);
                    }
                }
            }))
            layers_.push_back(panel_.layer);
    }
    if (const std::string text = !said_.empty() ? said_ : hidden_ ? "" : pad_ ? t.help_pad : t.help_key; !text.empty()) {
        const bool two = text.find('\n') != text.npos;
        const float height = two ? 24 : 14, wide = 464;
        if (draw(help_, text, 8, 266 - height, wide, height, [&](Sheet &s) {
                s.box(0, 0, wide, height, "#101010", 0.78f, 3);
                float y = 9.8f;
                for (std::size_t from = 0; from <= text.size(); y += 10) {
                    const std::size_t to = std::min(text.find('\n', from), text.size());
                    s.text(8, y, std::string_view(text).substr(from, to - from), 0.5f, "#f0f0f0", wide - 16);
                    from = to + 1;
                }
            }))
            layers_.push_back(help_.layer);
    }
    return layers_;
}

} // namespace gt::app
