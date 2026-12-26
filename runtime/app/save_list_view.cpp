#include "app/save_list_view.hpp"

#include "ge/hdtex.hpp"  // decode_png
#include "hle/font/font.hpp"
#include "hle/hle.hpp"

#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>
#include <vector>

namespace gt::app {
namespace {
using gt::hle::savedata::SaveList;
using gt::hle::savedata::SaveSlot;

constexpr int kW = 480, kH = 272;
constexpr std::uint32_t rgb(int r, int g, int b) {
    return static_cast<std::uint32_t>(r | g << 8 | b << 16);
}
constexpr std::uint32_t kWhite = rgb(240, 240, 240), kGrey = rgb(160, 160, 160), kDark = rgb(30, 30, 30),
                        kGreen = rgb(52, 128, 46), kRed = rgb(150, 34, 34), kOrange = rgb(196, 118, 20);

struct Words {
    const char *load, *save, *new_data, *no_data, *overwrite, *yes, *no, *ok, *back, *close;
};
const Words &words(std::uint32_t language) {
    static constexpr Words kEnglish{"Load Replay", "Save Replay", "New data", "There is no data.",
                                    "Do you want to overwrite this data?", "Yes", "No", "OK", "Back", "Close"};
    static constexpr Words kFrench{"Charger une rediffusion", "Sauvegarder la rediffusion", "Nouvelles données",
                                   "Il n'y a aucune donnée.", "Voulez-vous écraser ces données ?", "Oui", "Non",
                                   "OK", "Retour", "Fermer"};
    static constexpr Words kSpanish{"Cargar repetición", "Guardar repetición", "Datos nuevos", "No hay datos.",
                                    "¿Quieres sobrescribir estos datos?", "Sí", "No", "Aceptar", "Volver", "Cerrar"};
    return language == 2u ? kFrench : language == 3u ? kSpanish : kEnglish;
}

// The next code point of UTF-8 text; '?' for anything a 16-bit font cannot have.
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
    if (fonts == nullptr) return nullptr;
    for (int i = 0; i < fonts->count(); ++i)
        if (fonts->entry(i).file_name == "ltn0.pgf") return &fonts->font(i);
    return &fonts->font(0);
}

// A 480x272 layer with premultiplied alpha, starting as the dimming of the game's dialogs.
struct Layer {
    std::vector<std::uint32_t> px = std::vector<std::uint32_t>(kW * kH, 228u << 24);
    const gt::hle::font::PgfFont *font = text_font();

    void blend(int x, int y, std::uint32_t colour, std::uint32_t alpha) {
        if (x < 0 || y < 0 || x >= kW || y >= kH || alpha == 0u) return;
        std::uint32_t &d = px[static_cast<std::size_t>(y * kW + x)];
        std::uint32_t out = 0;
        for (int shift = 0; shift < 32; shift += 8) {
            const std::uint32_t s = shift == 24 ? 255u : colour >> shift & 255u;
            out |= (s * alpha + (d >> shift & 255u) * (255u - alpha) + 127u) / 255u << shift;
        }
        d = out;
    }
    // A rectangle with corners of the given radius.
    void box(int x, int y, int w, int h, std::uint32_t colour, std::uint32_t alpha = 255u, int radius = 0) {
        for (int j = 0; j < h; ++j)
            for (int i = 0; i < w; ++i) {
                const int dx = std::max({radius - i, i - (w - 1 - radius), 0});
                const int dy = std::max({radius - j, j - (h - 1 - radius), 0});
                if (dx * dx + dy * dy <= radius * radius) blend(x + i, y + j, colour, alpha);
            }
    }
    // A triangle pointing down (step 1) or up (step -1), its base at y.
    void arrow(int cx, int y, int half, int step, std::uint32_t colour) {
        for (int j = 0; j <= half; ++j) box(cx - (half - j), y + j * step, 2 * (half - j) + 1, 1, colour);
    }

    int advance(std::uint16_t code) const {
        gt::hle::font::CharInfo info{};
        return font->get_char_info(code, '?', info) ? (info.data.h_shift + 32) >> 6 : 0;
    }
    int width(std::string_view s) const {
        int w = 0;
        for (std::size_t at = 0; font != nullptr && at < s.size();) w += advance(next_code(s, at));
        return w;
    }
    // Text from x on the baseline y, cut off before `limit`.
    void text(int x, int y, std::string_view s, std::uint32_t colour = kWhite, int limit = kW) {
        std::vector<std::uint8_t> glyph;
        for (std::size_t at = 0; font != nullptr && at < s.size();) {
            const std::uint16_t code = next_code(s, at);
            gt::hle::font::CharInfo info{};
            if (!font->get_char_info(code, '?', info)) continue;
            if (x + advance(code) > limit) break;
            const int w = static_cast<int>(info.width), h = static_cast<int>(info.height);
            if (w > 0 && h > 0) {
                glyph.assign(static_cast<std::size_t>(w * h), 0u);
                const gt::hle::font::GlyphImage image{gt::hle::font::kPixel8, 0, 0, static_cast<std::uint16_t>(w),
                                                      static_cast<std::uint16_t>(h), static_cast<std::uint16_t>(w), 0};
                font->draw_glyph(code, '?', image, glyph.data(), glyph.size());
                for (int j = 0; j < h; ++j)
                    for (int i = 0; i < w; ++i)
                        blend(x + info.x + i, y - info.y + j, colour, glyph[static_cast<std::size_t>(j * w + i)]);
            }
            x += advance(code);
        }
    }
    void centred(int cx, int y, std::string_view s, std::uint32_t colour = kWhite) {
        text(cx - width(s) / 2, y, s, colour);
    }

    // The slot's picture, scaled down by averaging.
    void picture(int x, int y, int w, int h, const std::vector<std::uint8_t> &png) {
        gt::ge::Picture p;
        std::string error;
        if (png.empty() || !gt::ge::decode_png(png, p, &error, false) || p.width == 0 || p.height == 0) {
            box(x, y, w, h, rgb(50, 50, 50));
            return;
        }
        const int pw = static_cast<int>(p.width), ph = static_cast<int>(p.height);
        for (int j = 0; j < h; ++j)
            for (int i = 0; i < w; ++i) {
                const int x0 = i * pw / w, x1 = std::max((i + 1) * pw / w, x0 + 1);
                const int y0 = j * ph / h, y1 = std::max((j + 1) * ph / h, y0 + 1);
                std::uint32_t sum[3]{};
                for (int v = y0; v < y1; ++v)
                    for (int u = x0; u < x1; ++u) {
                        const std::uint32_t c = p.rgba[static_cast<std::size_t>(v * pw + u)];
                        sum[0] += c & 255u, sum[1] += c >> 8 & 255u, sum[2] += c >> 16 & 255u;
                    }
                const auto n = static_cast<std::uint32_t>((x1 - x0) * (y1 - y0));
                blend(x + i, y + j, rgb(static_cast<int>(sum[0] / n), static_cast<int>(sum[1] / n), static_cast<int>(sum[2] / n)), 255u);
            }
    }

    // The game's dialog buttons: a tick to agree, a bar to refuse or close.
    void button(int x, int y, int w, int h, std::uint32_t colour, bool tick) {
        box(x, y, w, h, colour, 255u, 3);
        box(x + 1, y + 1, w - 2, h / 2 - 1, rgb(255, 255, 255), 28u, 2);
        const int cx = x + w / 2, cy = y + h / 2;
        if (!tick) {
            box(cx - 6, cy - 1, 13, 3, kWhite);
            return;
        }
        for (int i = 0; i < 4; ++i) box(cx - 6 + i, cy - 1 + i, 2, 3, kWhite);
        for (int i = 0; i < 8; ++i) box(cx - 2 + i, cy + 2 - i, 2, 3, kWhite);
    }
    void balloon(int cx, int tip, std::string_view label) {
        const int w = std::max(width(label) + 20, 40), h = 22, y = tip - 6 - h;
        box(cx - w / 2, y, w, h, rgb(232, 232, 232), 255u, 4);
        arrow(cx, y + h, 6, 1, rgb(232, 232, 232));
        centred(cx, y + 16, label, kDark);
    }
};

// The lines of a save's detail text; the game pads its labels with spaces, which are cut to one.
std::vector<std::string> lines_of(std::string_view s) {
    std::vector<std::string> lines(1);
    for (const char c : s) {
        if (c == '\n') lines.emplace_back();
        else if (c != ' ' || (!lines.back().empty() && lines.back().back() != ' ')) lines.back() += c;
    }
    return lines;
}

// A detail line without its label ("Car Type: ...").
std::string_view value_of(std::string_view line) {
    if (const std::size_t colon = line.find(": "); colon != line.npos) line.remove_prefix(colon + 2u);
    return line;
}

// One entry: picture, then the car (the value on the second line of the detail) over the date.
void row(Layer &ui, int x, int y, int w, const SaveSlot &slot, const Words &t, bool focused) {
    ui.box(x, y, w, 40, focused ? rgb(92, 92, 92) : rgb(44, 44, 44), 255u, 3);
    if (focused) ui.box(x, y, 4, 40, kGreen);
    ui.picture(x + 6, y + 2, 64, 36, slot.icon);
    const int left = x + 76, right = x + w - 6;
    const auto lines = lines_of(slot.detail);
    // A detail without a second line: the title says what it is.
    const std::string_view car = lines.size() > 1u ? value_of(lines[1]) : std::string_view(slot.title);
    ui.text(left, y + 17, slot.used ? car : std::string_view(t.new_data), kWhite, right);
    ui.text(left, y + 34, slot.date, focused ? kWhite : kGrey, right);
}

void draw(Layer &ui, const SaveList &list) {
    const Words &t = words(list.language);
    ui.text(16, 20, list.saving ? t.save : t.load);
    ui.box(12, 26, kW - 24, 1, kGrey, 140u);

    if (list.page == SaveList::Page::NoData) {
        ui.centred(kW / 2, 124, t.no_data);
        ui.button(kW / 2 - 29, 196, 58, 30, kOrange, false);
        ui.balloon(kW / 2, 194, t.close);
        return;
    }
    if (list.page == SaveList::Page::Overwrite) {
        row(ui, 20, 56, kW - 40, list.slots[list.cursor], t, false);
        ui.centred(kW / 2, 132, t.overwrite);
        const int yes = kW / 2 - 36, no = kW / 2 + 36;
        ui.button(yes - 29, 196, 58, 30, kGreen, true);
        ui.button(no - 29, 196, 58, 30, kRed, false);
        ui.balloon(list.yes ? yes : no, 194, list.yes ? t.yes : t.no);
        return;
    }

    // Four rows, the focused entry's other texts under them, the buttons at the bottom.
    constexpr std::size_t kRows = 4;
    const std::size_t first = list.cursor < kRows ? 0 : list.cursor - (kRows - 1);
    for (std::size_t i = first; i < list.slots.size() && i < first + kRows; ++i)
        row(ui, 12, 30 + static_cast<int>(i - first) * 42, kW - 24, list.slots[i], t, i == list.cursor);
    if (first > 0) ui.arrow(kW - 20, 22, 5, -1, kWhite);
    if (first + kRows < list.slots.size()) ui.arrow(kW - 20, 197, 5, 1, kWhite);

    const SaveSlot &focused = list.slots[list.cursor];
    const auto lines = lines_of(focused.detail);
    ui.text(20, 213, value_of(lines[0]), kGrey, kW - 16);
    ui.text(20, 229, focused.title, kGrey, kW - 16);
    if (lines.size() > 2u) ui.text(20, 245, lines[2], kGrey, kW - 16);

    // The same two buttons as in the game's dialogs, small, with what they do.
    int bx = kW - 16 - ui.width(t.back) - 36;
    ui.button(bx, 250, 30, 18, kRed, false);
    ui.text(bx + 36, 264, t.back);
    bx -= ui.width(t.ok) + 36 + 24;
    ui.button(bx, 250, 30, 18, kGreen, true);
    ui.text(bx + 36, 264, t.ok);
}

}  // namespace

namespace {
// The layer over the frame, smoothly when the frame is larger.
void lay_over(const Layer &ui, std::uint32_t *rgba, std::uint32_t width, std::uint32_t height) {
    const std::uint32_t step_x = (kW << 16) / width, step_y = (kH << 16) / height;
    for (std::uint32_t y = 0; y < height; ++y) {
        const std::int32_t sy = std::clamp(static_cast<std::int32_t>(y * step_y + step_y / 2) - 0x8000, 0, (kH - 1) << 16);
        const int y0 = sy >> 16, y1 = std::min(y0 + 1, kH - 1);
        const std::uint32_t fy = sy >> 8 & 255;
        for (std::uint32_t x = 0; x < width; ++x) {
            const std::int32_t sx = std::clamp(static_cast<std::int32_t>(x * step_x + step_x / 2) - 0x8000, 0, (kW - 1) << 16);
            const int x0 = sx >> 16, x1 = std::min(x0 + 1, kW - 1);
            const std::uint32_t fx = sx >> 8 & 255;
            const std::uint32_t c[4] = {ui.px[static_cast<std::size_t>(y0 * kW + x0)], ui.px[static_cast<std::size_t>(y0 * kW + x1)],
                                        ui.px[static_cast<std::size_t>(y1 * kW + x0)], ui.px[static_cast<std::size_t>(y1 * kW + x1)]};
            const auto sample = [&](int shift) {
                const std::uint32_t top = (c[0] >> shift & 255u) * (256u - fx) + (c[1] >> shift & 255u) * fx;
                const std::uint32_t bottom = (c[2] >> shift & 255u) * (256u - fx) + (c[3] >> shift & 255u) * fx;
                return (top * (256u - fy) + bottom * fy) >> 16;
            };
            std::uint32_t &d = rgba[static_cast<std::size_t>(y) * width + x];
            const std::uint32_t keep = 255u - sample(24);
            std::uint32_t out = 255u << 24;
            for (int shift = 0; shift < 24; shift += 8)
                out |= std::min(sample(shift) + ((d >> shift & 255u) * keep + 127u) / 255u, 255u) << shift;
            d = out;
        }
    }
}
}  // namespace

void draw_save_list(const SaveList &list, std::uint32_t *rgba, std::uint32_t width, std::uint32_t height) {
    Layer ui;
    draw(ui, list);
    lay_over(ui, rgba, width, height);
}

void draw_original_notice(std::uint32_t language, std::uint32_t *rgba, std::uint32_t width, std::uint32_t height) {
    const char *first = language == 2u   ? "Aucun pilote graphique adapté n'a été trouvé."
                        : language == 3u ? "No se ha encontrado un controlador gráfico adecuado."
                                         : "No suitable graphics driver was found.";
    const char *second = language == 2u   ? "Ce PC affiche l'image d'origine."
                         : language == 3u ? "Este PC muestra la imagen original."
                                          : "This PC draws the original picture.";
    Layer ui;
    std::fill(ui.px.begin(), ui.px.end(), 0u);  // no dimming: the game goes on around the notice
    ui.box(8, 222, kW - 16, 44, kDark, 232u, 4);
    ui.centred(kW / 2, 240, first);
    ui.centred(kW / 2, 258, second);
    lay_over(ui, rgba, width, height);
}

}  // namespace gt::app
