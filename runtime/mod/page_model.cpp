#include "mod/page_model.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <numbers>
#include <utility>

namespace gt::mod {
namespace {

using Limits = PageLimits;
using Error = std::optional<PageError>;

constexpr float kLineHeight = 18, kLabelSpace = 4;     // of a long text
constexpr float kRow = 24, kGap = 2, kCell = 40;       // a line; one of several columns has its text above
constexpr float kTableHead = 20, kTableRow = 22;
constexpr float kCard = 88, kCardHeight = 68;          // a car
constexpr float kColumnGap = 8;
constexpr float kSeekTimes = 52, kIconGap = 8;           // the times beside a seek bar; between icons
constexpr int kSegments = 40;                            // the places of a seek bar the mouse can press
constexpr int kStride = 4096, kTextLine = 4095, kHeadLine = 4094;  // the lines of an item: its rows or cars, its text, a table's head
constexpr int kSheetLine = 4093, kCoverLines = 2048;  // of a map: its drawing, and from there on that of each place

constexpr const char* kBox[] = {"x", "y", "width", "height"};  // of the page's car

PageError invalid(std::string message) { return {"invalid_page", std::move(message)}; }

// A cell of a table that stands on the right.
bool is_number(const std::string& s) {
  bool digit = false;
  for (char c : s) {
    if (c >= '0' && c <= '9') digit = true;
    else if (std::string_view(" +-.,:'%/").find(c) == std::string_view::npos) return false;
  }
  return digit;
}

// Letters, not bytes, of UTF-8.
int letters(std::string_view s) {
  return static_cast<int>(std::count_if(s.begin(), s.end(), [](char c) { return (c & 0xc0) != 0x80; }));
}

// How wide the game writes a letter of its menus' font, in tenths of a dot of its screen: 0x20 to 0x7e, 0xa0 to 0xff.
constexpr std::uint8_t kLatin[] = {
    49, 38, 51, 86, 98, 117, 107, 36, 51, 51, 62, 83, 39, 59, 39, 61, 101, 101, 101, 101, 101, 101, 101, 101, 101,
    101, 43, 43, 78, 88, 78, 99, 111, 104, 99, 106, 106, 94, 93, 107, 107, 42, 94, 97, 92, 121, 106, 109, 101, 108,
    102, 99, 98, 107, 103, 126, 102, 101, 95, 52, 55, 52, 68, 66, 44, 86, 90, 87, 90, 88, 60, 89, 89, 41, 49, 82,
    41, 121, 88, 89, 90, 90, 67, 82, 65, 89, 84, 110, 83, 82, 78, 44, 37, 44, 68,
};
constexpr std::uint8_t kLatin1[] = {
    49, 38, 87, 101, 75, 98, 49, 81, 66, 108, 51, 82, 73, 84, 108, 66, 51, 84, 60, 60, 66, 88, 80, 53, 66, 60, 51,
    82, 111, 111, 111, 99, 104, 104, 104, 104, 104, 104, 121, 106, 94, 94, 94, 94, 43, 43, 43, 43, 106, 106, 109,
    109, 109, 109, 109, 84, 109, 107, 107, 107, 107, 101, 99, 89, 86, 86, 86, 86, 86, 86, 121, 87, 88, 88, 88, 88,
    41, 41, 41, 41, 89, 88, 89, 89, 89, 89, 89, 85, 89, 89, 89, 89, 89, 82, 90, 82,
};

float width_of(std::string_view s) {
  int tenths = 0;
  for (std::size_t i = 0; i < s.size(); ++i) {
    const auto c = static_cast<unsigned char>(s[i]);
    if (c >= 0x20 && c < 0x7f) tenths += kLatin[c - 0x20];
    else if ((c == 0xc2 || c == 0xc3) && i + 1 < s.size()) tenths += kLatin1[std::clamp((c & 3) * 64 + (static_cast<unsigned char>(s[i + 1]) & 0x3f) - 0xa0, 0, 0x5f)];
    else if ((c & 0xc0) == 0xc0) tenths += 98;
  }
  return static_cast<float>(tenths) / 10;
}

// Where the text of a button ends and its value may begin. Both are narrowed alike when they do not fit.
float split(const std::string& text, const std::string& value, float left, float width) {
  if (value.empty()) return width - 8;
  const float room = width - left - 20, first = width_of(text) + 4, second = width_of(value) + 4;
  return left + (first + second <= room ? room - second : room * first / (first + second));
}

// "#rrggbb" or "#rrggbbaa" as [r, g, b, a].
std::optional<Value> colour(const Value& from) {
  const std::string* s = from.text();
  if (s == nullptr || (s->size() != 7 && s->size() != 9) || (*s)[0] != '#') return std::nullopt;
  Value::List out;
  for (std::size_t i = 1; i < s->size(); i += 2) {
    int part = 0;
    for (std::size_t k = i; k < i + 2; ++k) {
      const char c = (*s)[k];
      const int digit = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
      if (digit < 0) return std::nullopt;
      part = part * 16 + digit;
    }
    out.emplace_back(part);
  }
  if (out.size() == 3) out.emplace_back(255);
  return out;
}

// Reads the fields of one object. The first that is wrong is `error`; one that is left out stays as it was.
struct Fields {
  const Value& from;
  std::string where;  // "page", "item \"speed\""
  Error error{};

  void wrong(const char* name, const std::string& what) {
    if (!error) error = invalid(where + ": " + name + " " + what);
  }
  const Value* get(const char* name) const {
    const Value& v = from[name];
    return v.nil() ? nullptr : &v;
  }
  void text(const char* name, std::string& out, std::size_t most = Limits::kText) {
    if (const Value* v = get(name)) check_text(name, *v, out, most);
  }
  bool check_text(const char* name, const Value& v, std::string& out, std::size_t most = Limits::kText) {
    const std::string* s = v.text();
    if (s == nullptr) return wrong(name, "must be a text"), false;
    if (s->size() > most) return wrong(name, "is longer than " + std::to_string(most)), false;
    if (s->find('\0') != std::string::npos) return wrong(name, "holds a zero byte"), false;
    out = *s;
    return true;
  }
  void flag(const char* name, bool& out) {
    if (const Value* v = get(name)) v->boolean() != nullptr ? void(out = *v->boolean()) : wrong(name, "must be true or false");
  }
  void integer(const char* name, int& out, int least, int most) {
    const Value* v = get(name);
    if (v == nullptr) return;
    if (v->integer() == nullptr || *v->integer() < least || *v->integer() > most)
      return wrong(name, "must be an int from " + std::to_string(least) + " to " + std::to_string(most));
    out = *v->integer();
  }
  void number(const char* name, float& out) {
    const Value* v = get(name);
    if (v == nullptr) return;
    const std::optional<float> n = v->number();
    if (!n || std::fabs(*n) > 1e9f) return wrong(name, "must be a number");
    out = *n;
  }
  void texts(const char* name, std::vector<std::string>& out, std::size_t least, std::size_t most) {
    if (const Value* v = get(name)) check_texts(name, *v, out, least, most);
  }
  void check_texts(const char* name, const Value& v, std::vector<std::string>& out, std::size_t least, std::size_t most) {
    const Value::List* list = v.list();
    if (list == nullptr || list->size() < least || list->size() > most)
      return wrong(name, "must be a list of " + std::to_string(least) + " to " + std::to_string(most) + " texts");
    std::vector<std::string> read(list->size());
    for (std::size_t i = 0; i < list->size(); ++i)
      if (!check_text(name, (*list)[i], read[i])) return;
    out = std::move(read);
  }
};

}  // namespace

// The lines of a long text. A word that is wider than a line stands alone; the game's letters are narrowed for it.
std::vector<std::string> wrapped(const std::string& text, float width) {
  const float space = width_of(" ");
  std::vector<std::string> out(1);
  float used = 0;
  std::string word;
  for (char c : text + "\n") {
    if (c != ' ' && c != '\n') {
      word += c;
      continue;
    }
    if (!word.empty()) {
      const float w = width_of(word);
      if (!out.back().empty() && used + space + w > width) out.emplace_back(), used = 0;
      if (!out.back().empty()) out.back() += ' ', used += space;
      out.back() += std::exchange(word, "");
      used += w;
    }
    if (c == '\n') out.emplace_back(), used = 0;
  }
  out.pop_back();
  return out;
}

Value texts(const std::vector<std::string>& all) { return Value::List(all.begin(), all.end()); }

int PageModel::steps(const Item& item) { return static_cast<int>(std::lround((item.max - item.min) / item.step)); }

Error PageModel::read_item(const Value& from, Item& item, int mod, bool change) {
  static constexpr std::pair<const char*, Kind> kKinds[] = {
      {"button", Kind::Button}, {"toggle", Kind::Toggle},   {"choice", Kind::Choice},     {"slider", Kind::Slider}, {"input", Kind::Input},
      {"label", Kind::Label},   {"heading", Kind::Heading}, {"gap", Kind::Gap},           {"picture", Kind::Picture},
      {"progress", Kind::Progress}, {"table", Kind::Table}, {"cars", Kind::Cars},         {"canvas", Kind::Canvas},
      {"seek", Kind::Seek},     {"icons", Kind::Icons},   {"map", Kind::Map},         {"cards", Kind::Cards}};
  Fields f{from, "item \"" + item.id + "\""};
  if (const Value* kind = f.get("kind")) {
    const auto known = std::find_if(std::begin(kKinds), std::end(kKinds), [&](const auto& k) { return kind->text() != nullptr && *kind->text() == k.first; });
    if (known == std::end(kKinds)) f.wrong("kind", "is none of the kinds of items");
    else if (change && known->second != item.kind) f.wrong("kind", "cannot change");
    else item.kind = known->second;
  } else if (!change) {
    f.wrong("kind", "is missing");
  }
  f.text("text", item.text, item.kind == Kind::Label ? Limits::kLabel : Limits::kText);
  f.text("help", item.help);
  f.flag("disabled", item.disabled);
  f.flag("hidden", item.hidden);
  const auto needs = [&](const char* name) {
    if (!change && f.get(name) == nullptr) f.wrong(name, "is missing");
  };
  const auto handler = [&](const char* name, bool needed) {
    const Value* v = f.get(name);
    if (v == nullptr ? needed && !change : v->object() == nullptr) f.wrong(name, "must be a function");
    if (v != nullptr) item.pressable = true;
  };
  const auto picture = [&](const Value* v) {
    if (v == nullptr) return;
    if (v->text() == nullptr) f.wrong("picture", "must be a text");
    else if (!picture_(mod, *v->text()) && !f.error) f.error = PageError{"unknown_picture", f.where + ": the mod has no picture " + *v->text()};
  };
  const auto shapes = [&](Fields& from, std::size_t most, Value::List& out) {
    const Value* draw = from.get("draw");
    if (draw == nullptr) return;
    const Value::List* list = draw->list();
    if (list == nullptr || list->size() > most) return from.wrong("draw", "must be a list of at most " + std::to_string(most) + " shapes");
    Value::List read;
    for (std::size_t i = 0; i < list->size() && !from.error; ++i) {
      Fields s{(*list)[i], from.where + ", shape " + std::to_string(i + 1)};
      std::string shape, words, align = "left";
      float x = 0, y = 0, w = 0, h = 0, opacity = 1;
      int size = 16;
      s.text("shape", shape);
      for (const char* name : {"x", "y"})
        if (s.get(name) == nullptr) s.wrong(name, "is missing");
      s.number("x", x);
      s.number("y", y);
      s.number("width", w);
      s.number("height", h);
      std::optional<Value> ink = Value(Value::List{180, 210, 225, 255});
      if (const Value* c = s.get("colour")) ink = colour(*c);
      if (!ink) s.wrong("colour", "must be \"#rrggbb\" or \"#rrggbbaa\"");
      if (shape == "text") {
        if (s.get("text") == nullptr) s.wrong("text", "is missing");
        s.text("text", words);
        s.integer("size", size, 6, 64);
        s.text("align", align);
        if (s.get("width") != nullptr && !(w > 0 && w <= 480)) s.wrong("width", "must be from 1 to 480");
        if (align != "left" && align != "centre" && align != "right") s.wrong("align", "must be left, centre or right");
      } else if (shape == "rect" || shape == "picture") {
        if (!(w > 0 && h > 0 && w <= 480 && h <= 480)) s.wrong("width", "and height must be from 1 to 480");
        s.number("opacity", opacity);
        if (!(opacity >= 0 && opacity <= 1)) s.wrong("opacity", "must be from 0 to 1");
        if (shape == "picture") {
          s.text("picture", words);
          if (!s.error) picture(s.get("picture") != nullptr ? s.get("picture") : &*ink);
        }
      } else {
        s.wrong("shape", "must be text, rect or picture");
      }
      if (s.error && !from.error) from.error = s.error;
      if (from.error || !ink) break;
      const float wide = shape == "text" ? width_of(words) * static_cast<float>(size) / 16 : 0;
      const float narrow = w > 0 && wide > w ? w / wide : 1;
      read.push_back(Value::Map{{"shape", shape}, {"x", x}, {"y", y}, {"w", w}, {"h", h}, {"text", words}, {"size", size / 16.0f}, {"narrow", narrow},
                                     {"align", align == "left" ? 3 : align == "centre" ? 4 : 5}, {"colour", std::move(*ink)}, {"opacity", opacity}});
    }
    if (!from.error) out = std::move(read);
  };
  switch (item.kind) {
    case Kind::Button:
      f.text("value", item.value);
      picture(f.get("picture"));
      f.text("picture", item.picture);
      handler("onPress", true);
      break;
    case Kind::Toggle:
      needs("on");
      f.flag("on", item.on);
      handler("onChange", true);
      break;
    case Kind::Choice:
      needs("options");
      needs("index");
      f.texts("options", item.options, 1, Limits::kOptions);
      f.integer("index", item.index, 0, static_cast<int>(std::max<std::size_t>(item.options.size(), 1)) - 1);
      if (!f.error && item.index >= static_cast<int>(item.options.size())) f.wrong("index", "is past the options");
      handler("onChange", true);
      break;
    case Kind::Slider: {
      for (const char* name : {"min", "max", "step", "value"}) needs(name);
      f.number("min", item.min);
      f.number("max", item.max);
      f.number("step", item.step);
      f.number("value", item.number);
      f.text("unit", item.unit, 16);
      if (!f.error && !(item.min < item.max)) f.wrong("max", "must be above min");
      if (!f.error && !(item.step > 0 && item.step <= item.max - item.min && (item.max - item.min) / item.step <= Limits::kSteps))
        f.wrong("step", "must cut the way from min to max into 1 to " + std::to_string(Limits::kSteps) + " parts");
      if (!f.error && !(item.number >= item.min && item.number <= item.max)) f.wrong("value", "must be from min to max");
      if (!f.error) item.index = std::min(static_cast<int>(std::lround((item.number - item.min) / item.step)), steps(item));
      handler("onChange", true);
      break;
    }
    case Kind::Input:
      needs("value");
      f.integer("maxLength", item.max_length, 1, Limits::kInput);
      f.text("value", item.value);
      if (!f.error && letters(item.value) > item.max_length) f.wrong("value", "is longer than maxLength");
      handler("onChange", true);
      break;
    case Kind::Label:
    case Kind::Heading:
    case Kind::Gap: break;
    case Kind::Picture:
      needs("picture");
      picture(f.get("picture"));
      f.text("picture", item.picture);
      if (item.width == 0) item.width = 200, item.height = 100;
      f.integer("width", item.width, 1, static_cast<int>(kPageWidth));
      f.integer("height", item.height, 1, static_cast<int>(kPageHeight));
      break;
    case Kind::Progress:
      needs("value");
      needs("max");
      f.number("value", item.number);
      f.number("max", item.max);
      if (!f.error && !(item.max > 0)) f.wrong("max", "must be above 0");
      break;
    case Kind::Seek:
      needs("value");
      needs("max");
      f.number("value", item.number);
      f.number("max", item.max);
      f.number("step", item.step);
      f.text("left", item.text, 16);
      f.text("right", item.value, 16);
      if (!f.error && !(item.max > 0)) f.wrong("max", "must be above 0");
      if (!f.error && !(item.step > 0)) f.wrong("step", "must be above 0");
      handler("onChange", true);
      break;
    case Kind::Icons: {
      needs("buttons");
      f.flag("large", item.large);
      if (const Value* buttons = f.get("buttons")) {
        const Value::List* list = buttons->list();
        if (list == nullptr || list->empty() || list->size() > 8) {
          f.wrong("buttons", "must be a list of 1 to 8 buttons");
        } else {
          item.buttons.assign(list->size(), {});
          for (std::size_t i = 0; i < list->size() && !f.error; ++i) {
            Fields b{(*list)[i], f.where + ", button " + std::to_string(i + 1)};
            auto& [id, name, help] = item.buttons[i];
            b.text("id", id, Limits::kId);
            b.text("picture", name);
            b.text("help", help);
            if (id.empty()) b.wrong("id", "is missing");
            if (name.empty()) b.wrong("picture", "is missing");
            if (!b.error) picture(b.get("picture"));
            if (b.error && !f.error) f.error = b.error;
          }
        }
      }
      handler("onPress", true);
      break;
    }
    case Kind::Map: {
      needs("picture");
      needs("places");
      picture(f.get("picture"));
      f.text("picture", item.picture);
      f.flag("frame", item.framed);
      shapes(f, Limits::kShapes, item.draw);
      if (const Value* places = f.get("places")) {
        const Value::List* list = places->list();
        if (list == nullptr || list->empty() || list->size() > Limits::kPlaces) {
          f.wrong("places", "must be a list of 1 to " + std::to_string(Limits::kPlaces) + " places");
        } else {
          std::vector<Item::Place> read(list->size());
          for (std::size_t i = 0; i < list->size() && !f.error; ++i) {
            Fields p{(*list)[i], f.where + ", place " + std::to_string(i + 1)};
            Item::Place& place = read[i];
            p.text("id", place.id, Limits::kId);
            p.text("label", place.label, Limits::kTitle);
            p.text("help", place.help);
            p.text("picture", place.picture);
            if (place.id.empty()) p.wrong("id", "is missing");
            for (const char* name : {"x", "y", "width", "height"})
              if (p.get(name) == nullptr) p.wrong(name, "is missing");
            p.integer("x", place.x, 0, kScreenWidth - 1);
            p.integer("y", place.y, 0, kScreenHeight - 1);
            p.integer("width", place.w, 1, kScreenWidth);
            p.integer("height", place.h, 1, kScreenHeight);
            if (!p.error && (place.x + place.w > kScreenWidth || place.y + place.h > kScreenHeight))
              p.wrong("width", "and height must keep the place on the screen");
            if (!p.error && std::any_of(read.begin(), read.begin() + static_cast<std::ptrdiff_t>(i), [&](const Item::Place& o) { return o.id == place.id; }))
              p.wrong("id", "is used twice");
            if (!p.error && !place.picture.empty()) picture(p.get("picture"));
            if (!p.error) shapes(p, Limits::kPlaceShapes, place.draw);
            if (p.error && !f.error) f.error = p.error;
          }
          if (!f.error) item.places = std::move(read);
        }
      }
      if (f.get("chosen") != nullptr && !f.error) {
        std::string id;
        f.text("chosen", id, Limits::kId);
        const auto it = std::find_if(item.places.begin(), item.places.end(), [&](const Item::Place& p) { return p.id == id; });
        if (it == item.places.end()) f.wrong("chosen", "must be the id of a place");
        else item.chosen = item.index = static_cast<int>(it - item.places.begin()), item.choose = true;
      }
      if (item.index >= static_cast<int>(item.places.size())) item.chosen = item.index = 0;
      if (f.get("onChoose") != nullptr) item.choosable = true;
      handler("onChoose", false);
      handler("onPress", true);
      break;
    }
    case Kind::Cards: {
      needs("cards");
      if (const Value* cards = f.get("cards")) {
        const Value::List* list = cards->list();
        if (list == nullptr || list->empty() || list->size() > Limits::kFlyers) {
          f.wrong("cards", "must be a list of 1 to " + std::to_string(Limits::kFlyers) + " cards");
        } else {
          std::vector<Item::Flyer> read(list->size());
          for (std::size_t i = 0; i < list->size() && !f.error; ++i) {
            Fields c{(*list)[i], f.where + ", card " + std::to_string(i + 1)};
            Item::Flyer& card = read[i];
            c.text("id", card.id, Limits::kId);
            c.text("picture", card.picture);
            c.text("title", card.title, Limits::kTitle);
            c.text("help", card.help);
            c.text("badge", card.badge);
            c.flag("disabled", card.disabled);
            if (card.id.empty()) c.wrong("id", "is missing");
            if (card.picture.empty()) c.wrong("picture", "is missing");
            if (!c.error && std::any_of(read.begin(), read.begin() + static_cast<std::ptrdiff_t>(i), [&](const Item::Flyer& o) { return o.id == card.id; }))
              c.wrong("id", "is used twice");
            if (!c.error) picture(c.get("picture"));
            if (!c.error && !card.badge.empty()) picture(c.get("badge"));
            if (c.error && !f.error) f.error = c.error;
          }
          if (!f.error) item.flyers = std::move(read);
        }
      }
      if (f.get("chosen") != nullptr && !f.error) {
        std::string id;
        f.text("chosen", id, Limits::kId);
        const auto it = std::find_if(item.flyers.begin(), item.flyers.end(), [&](const Item::Flyer& c) { return c.id == id; });
        if (it == item.flyers.end()) f.wrong("chosen", "must be the id of a card");
        else item.index = static_cast<int>(it - item.flyers.begin()), item.choose = true;
      }
      if (item.index >= static_cast<int>(item.flyers.size())) item.index = 0;
      handler("onPress", true);
      break;
    }
    case Kind::Table: {
      needs("rows");
      f.texts("head", item.head, 1, Limits::kColumns);
      if (const Value* rows = f.get("rows")) {
        const Value::List* list = rows->list();
        if (list == nullptr || list->size() > Limits::kRows) {
          f.wrong("rows", "must be a list of at most " + std::to_string(Limits::kRows) + " rows");
        } else {
          item.rows.assign(list->size(), {});
          for (std::size_t i = 0; i < list->size() && !f.error; ++i) f.check_texts("rows", (*list)[i], item.rows[i], 1, Limits::kColumns);
        }
      }
      f.integer("marked", item.marked, -1, static_cast<int>(Limits::kRows));
      handler("onPress", false);
      break;
    }
    case Kind::Cars:
      needs("cars");
      if (const Value* cars = f.get("cars"); cars != nullptr && !f.error) f.error = read_cars(*cars, f.where, item.cars);
      handler("onPress", true);
      break;
    case Kind::Canvas: {
      needs("width");
      needs("height");
      needs("draw");
      f.integer("width", item.width, 1, static_cast<int>(kPageWidth));
      f.integer("height", item.height, 1, static_cast<int>(kPageHeight));
      shapes(f, Limits::kShapes, item.draw);
      break;
    }
  }
  item.revision = ++revision_;
  return f.error;
}

// Each car is its id, or {carId, colour} as the car of a page.
Error PageModel::read_cars(const Value& from, const std::string& where, std::vector<Item::Car>& out) {
  const Value::List* list = from.list();
  if (list == nullptr || list->size() > Limits::kCars) return invalid(where + ": cars must be a list of at most " + std::to_string(Limits::kCars) + " cars");
  std::vector<Item::Car> read(list->size());
  for (std::size_t i = 0; i < list->size(); ++i) {
    const Value& one = (*list)[i];
    Fields f{one, where + ", car " + std::to_string(i + 1)};
    if (one.map() == nullptr) {
      f.check_text("cars", one, read[i].id);
    } else {
      if (f.get("carId") == nullptr) f.wrong("carId", "is missing");
      f.text("carId", read[i].id, Limits::kId);
      f.integer("colour", read[i].colour, 0, 255);
    }
    if (f.error) return f.error;
  }
  out = std::move(read);
  return {};
}

Error PageModel::read_stage(const Value& from, Stage& stage) {
  if (from.map() == nullptr) return invalid("page: car must be an object");
  Fields f{from, "page: car"};
  // Of another car: its first colour, unless the change names one.
  if (const Value* car = f.get("carId"); car != nullptr && car->text() != nullptr && *car->text() != stage.car) stage.colour = 0;
  f.text("carId", stage.car, Limits::kId);
  f.integer("colour", stage.colour, 0, 255);
  f.text("text", stage.text, Limits::kTitle);
  const bool boxed = std::any_of(std::begin(kBox), std::end(kBox), [&](const char* name) { return f.get(name) != nullptr; });
  if (boxed && stage.w == 0)
    for (const char* name : kBox)
      if (f.get(name) == nullptr) f.wrong(name, "is missing");
  f.integer("x", stage.x, 0, kScreenWidth - 1);
  f.integer("y", stage.y, 0, kScreenHeight - 1);
  f.integer("width", stage.w, kStageLeastWidth, kScreenWidth);
  f.integer("height", stage.h, kStageLeastHeight, kScreenHeight);
  if (!f.error && (stage.x + stage.w > kScreenWidth || stage.y + stage.h > kScreenHeight))
    f.wrong("width", "and height must keep the car on the screen");
  return f.error;
}

// What the script puts on the screen: the car, its line of text and the commands that aim the stage's camera.
Value PageModel::stage_view(const Page& page) {
  const Stage& s = page.stage;
  const bool whole = s.w == 0, bands = screen_of(page) != nullptr;
  const auto x = static_cast<float>(whole ? 0 : s.x), w = static_cast<float>(whole ? kScreenWidth : s.w);
  const float y = !whole ? static_cast<float>(s.y) : bands ? kStageTop : 40, h = !whole ? static_cast<float>(s.h) : bands ? kStageHeight : 207;
  const float size = std::min(w / kScreenWidth, h / kStageHeight);
  // The car keeps its distance, so that it is seen as in the dealership; a wider view makes it smaller. The camera looks
  // past it by as much as the box is off the middle of the screen: `right` and `down` in metres, at the car.
  const float half = std::tan(kStageFov / 2 * std::numbers::pi_v<float> / 180) / size;
  const float drop = kStageUp - kStageAim, far = std::hypot(kStageFar, drop), metres = far * half / (kScreenHeight / 2.0f);
  const float right = (x + w / 2 - kScreenWidth / 2.0f) * metres;
  const float down = (y + h / 2 - (kStageTop + kStageHeight / 2.0f)) * metres;
  const auto line = [](const char* form, float a, float b = 0, float c = 0) {
    char out[80];
    std::snprintf(out, sizeof out, form, static_cast<double>(a), static_cast<double>(b), static_cast<double>(c));
    return Value(std::string(out));
  };
  return Value::Map{{"carId", s.car}, {"colour", s.colour}, {"text", s.text}, {"x", x + (bands ? 18 : 4)}, {"y", y + h - 28}, {"w", w - (bands ? 36 : 8)},
                    {"camera", Value::List{line("setCameraPosition %.3f %.3f %.3f", -kStageFar, kStageUp),
                                           // The camera's own up leans with its look down on the car.
                                           line("setCameraLookAt %.3f %.3f %.3f", down * drop / far, kStageAim + down * kStageFar / far, 0 - right),
                                           line("setCameraFovY %.3f", 2 * std::atan(half) * 180 / std::numbers::pi_v<float>)}}};
}

Error PageModel::read_page(const Value& from, Page& page, bool change) {
  if (from.map() == nullptr) return invalid("the page must be an object");
  Fields f{from, "page"};
  if (!change && f.get("title") == nullptr) f.wrong("title", "is missing");
  if (!change && f.get("items") == nullptr) f.wrong("items", "is missing");
  f.text("title", page.title, Limits::kTitle);
  f.text("subtitle", page.subtitle, Limits::kTitle);
  f.text("help", page.help);
  f.integer("columns", page.columns, 1, 3);
  f.text("background", page.background);
  if (!f.error && page.background != "dark" && page.background != "menu" && !picture_(page.mod, page.background))
    return PageError{"unknown_picture", "page: the background is neither \"dark\" nor \"menu\" nor a picture of the mod: " + page.background};
  if (const Value* car = f.get("car"); car != nullptr && !f.error) {
    if (Error error = read_stage(*car, page.stage)) return error;
    if (!change && page.stage.car.empty()) return invalid("page: car: carId is missing");
  }
  for (const char* name : {"onBack", "onClose", "onFrame"})
    if (const Value* v = f.get(name); v != nullptr && v->object() == nullptr) f.wrong(name, "must be a function");
  if (const Value* items = f.get("items"); items != nullptr && !f.error) {
    const Value::List* list = items->list();
    if (list == nullptr || list->size() > Limits::kItems) return invalid("page: items must be a list of at most " + std::to_string(Limits::kItems));
    std::vector<std::string> seen;
    for (std::size_t i = 0; i < list->size(); ++i) {
      const Value& one = (*list)[i];
      const std::string number = std::to_string(i + 1);
      if (one.map() == nullptr) return invalid("item " + number + " must be an object");
      std::string id = change ? "" : "item" + number;
      if (!one["id"].nil()) {
        if (one["id"].text() == nullptr || one["id"].text()->empty() || one["id"].text()->size() > Limits::kId)
          return invalid("item " + number + ": id must be a text of 1 to " + std::to_string(Limits::kId));
        id = *one["id"].text();
      }
      if (id.empty()) return invalid("item " + number + ": a change needs the id of the item");
      if (std::find(seen.begin(), seen.end(), id) != seen.end()) return invalid("two items have the id " + id);
      seen.push_back(id);
      auto known = std::find_if(page.items.begin(), page.items.end(), [&](const Item& it) { return it.id == id; });
      const bool changes = known != page.items.end();
      if (!changes) {
        if (page.items.size() == Limits::kItems) return invalid("page: more than " + std::to_string(Limits::kItems) + " items");
        known = page.items.insert(page.items.end(), Item{});
        known->id = id;
      }
      if (Error error = read_item(one, *known, page.mod, changes)) return error;
    }
    if (page.items.size() > 1 && std::any_of(page.items.begin(), page.items.end(), [](const Item& i) { return fills_screen(i.kind); }))
      return invalid("page: a map or a card row must be the only item");
  }
  for (std::size_t i = 0; i < page.items.size() && !f.error; ++i)
    if (std::exchange(page.items[i].choose, false)) page.focus = static_cast<int>(i) * kStride + page.items[i].index;
  if (const Value* focus = f.get("focus"); focus != nullptr && !f.error) {
    const auto it = std::find_if(page.items.begin(), page.items.end(), [&](const Item& i) { return focus->text() != nullptr && i.id == *focus->text(); });
    if (it == page.items.end()) f.wrong("focus", "must be the id of an item");
    else page.focus = static_cast<int>(it - page.items.begin()) * kStride +
                      (it->kind == Kind::Icons && it->large ? static_cast<int>(it->buttons.size()) / 2  // play, in a player
                       : fills_screen(it->kind)             ? it->index
                                                            : 0);
  }
  return f.error;
}

Error PageModel::open(int mod, const Value& from, std::string& told) {
  if (std::count_if(pages_.begin(), pages_.end(), [&](const Page& p) { return p.mod == mod; }) == Limits::kPages)
    return PageError{"too_many_pages", "a mod may have " + std::to_string(Limits::kPages) + " pages open"};
  Page page;
  page.mod = mod;
  if (Error error = read_page(from, page, false)) return error;
  page.id = told = "page" + std::to_string(++count_);
  pages_.push_back(std::move(page));
  return {};
}

Error PageModel::update(int mod, std::string_view id, const Value& changes) {
  const auto it = std::find_if(pages_.begin(), pages_.end(), [&](const Page& p) { return p.mod == mod && p.id == id; });
  if (it == pages_.end()) return PageError{"unknown_page", "the mod has no such page open"};
  Page next = *it;
  if (Error error = read_page(changes, next, true)) return error;
  *it = std::move(next);
  return {};
}

Error PageModel::close(int mod, std::string_view id, std::string& closed) {
  for (std::size_t i = pages_.size(); i-- > 0;) {
    if (pages_[i].mod != mod || (!id.empty() && pages_[i].id != id)) continue;
    closed = pages_[i].id;
    pages_.erase(pages_.begin() + static_cast<std::ptrdiff_t>(i));
    return {};
  }
  return PageError{"unknown_page", "the mod has no such page open"};
}

void PageModel::close_mod(int mod) {
  std::erase_if(pages_, [&](const Page& p) { return p.mod == mod; });
}

PageModel::Item* PageModel::item_of(int line) {
  if (pages_.empty() || line < 0 || static_cast<std::size_t>(line / kStride) >= pages_.back().items.size()) return nullptr;
  return &pages_.back().items[static_cast<std::size_t>(line / kStride)];
}

// All lines from the top to the end of the page, as if it were not scrolled.
std::vector<PageModel::Line> PageModel::lines(const Page& page) const {
  std::vector<Line> out;
  float y = 0, row = 0;  // of the lines beside each other
  int column = 0;
  const float cell = (kPageWidth - kColumnGap * static_cast<float>(page.columns - 1)) / static_cast<float>(page.columns);
  const auto end_row = [&] {
    if (column > 0) y += row + kGap;
    column = 0;
    row = 0;
  };
  for (std::size_t i = 0; i < page.items.size(); ++i) {
    const Item& item = page.items[i];
    if (item.hidden) continue;
    const int number = static_cast<int>(i) * kStride;
    const bool live = !item.disabled;
    const auto whole = [&](float h, bool focus) {
      end_row();
      out.push_back({number, 0, y, kPageWidth, h, focus});
      y += h + kGap;
    };
    switch (item.kind) {
      case Kind::Button:
      case Kind::Toggle:
      case Kind::Choice:
      case Kind::Slider:
      case Kind::Input:
      case Kind::Progress: {
        const float h = page.columns == 1 || item.kind == Kind::Button ? kRow : kCell;
        out.push_back({number, static_cast<float>(column) * (cell + kColumnGap), y, cell, h, live && item.kind != Kind::Progress});
        row = std::max(row, h);
        if (++column == page.columns) end_row();
        break;
      }
      case Kind::Label: whole(static_cast<float>(wrapped(item.text, kPageWidth - 8).size()) * kLineHeight + kLabelSpace, false); break;
      case Kind::Heading: whole(kRow, false); break;
      case Kind::Gap: whole(10, false); break;
      case Kind::Picture: whole(static_cast<float>(item.height), false); break;
      case Kind::Canvas: whole(static_cast<float>(item.height), false); break;
      case Kind::Seek: {
        end_row();
        // The bar with its times, then over the bar the places that can be chosen.
        out.push_back({number + kTextLine, 0, y, kPageWidth, kRow, false});
        const float wide = (kPageWidth - 2 * kSeekTimes) / kSegments;
        for (int k = 0; k < kSegments; ++k) out.push_back({number + k, kSeekTimes + wide * static_cast<float>(k), y, wide, kRow, live});
        y += kRow + kGap;
        break;
      }
      case Kind::Icons: {
        end_row();
        const float w = item.large ? 64.0f : 44.0f, h = item.large ? 40.0f : 28.0f, n = static_cast<float>(item.buttons.size());
        float x = std::floor((kPageWidth - n * w - (n - 1) * kIconGap) / 2);
        for (std::size_t b = 0; b < item.buttons.size(); ++b, x += w + kIconGap)
          out.push_back({number + static_cast<int>(b), x, y, w, h, live});
        y += h + 2 * kGap;
        break;
      }
      case Kind::Table:
        end_row();
        if (!item.text.empty()) out.push_back({number + kTextLine, 0, y, kPageWidth, kRow, false}), y += kRow;
        if (!item.head.empty()) out.push_back({number + kHeadLine, 0, y, kPageWidth, kTableHead, false}), y += kTableHead;
        for (std::size_t r = 0; r < item.rows.size(); ++r) {
          out.push_back({static_cast<int>(r), 0, y, kPageWidth, kTableRow, live && item.pressable});
          out.back().number += number;
          y += kTableRow;
        }
        y += kGap;
        break;
      case Kind::Cars:
        end_row();
        if (!item.text.empty()) out.push_back({number + kTextLine, 0, y, kPageWidth, kRow, false}), y += kRow;
        for (std::size_t c = 0; c < item.cars.size(); ++c)
          out.push_back({number + static_cast<int>(c), static_cast<float>(c % 5) * kCard, y + static_cast<float>(c / 5) * kCardHeight, kCard, kCardHeight, live});
        y += static_cast<float>((item.cars.size() + 4) / 5) * kCardHeight + kGap;
        break;
      case Kind::Map:  // its places stand where the mod has put them on the screen
        for (std::size_t p = 0; p < item.places.size(); ++p) {
          const Item::Place& at = item.places[p];
          out.push_back({number + static_cast<int>(p), static_cast<float>(at.x) - kPageLeft, static_cast<float>(at.y) - kPageTop,
                         static_cast<float>(at.w), static_cast<float>(at.h), live});
          if (page.focus == number + static_cast<int>(p) && !at.draw.empty())
            out.push_back({number + kCoverLines + static_cast<int>(p), -kPageLeft, -kPageTop, kScreenWidth, kScreenHeight, false});
        }
        if (!item.draw.empty()) out.push_back({number + kSheetLine, -kPageLeft, -kPageTop, kScreenWidth, kScreenHeight, false});
        break;
      case Kind::Cards:  // only the three in view: the chosen one and its neighbours
        for (int c = std::max(item.index - 1, 0); c <= item.index + 1 && c < static_cast<int>(item.flyers.size()); ++c) {
          const bool middle = c == item.index;
          const float x = middle ? kMidX : c < item.index ? kSideLeft : kSideRight;
          out.push_back({number + c, x - kPageLeft, (middle ? kMidY : kSideY) - kPageTop, middle ? kMidW : kSideW, middle ? kMidH : kSideH, live});
        }
        break;
    }
  }
  end_row();
  return out;
}

float PageModel::height(const std::vector<Line>& all) {
  float h = 0;
  for (const Line& line : all) h = std::max(h, line.y + line.h);
  return h;
}

// Scrolls until the line is in view, and what stands right above it when it is the first of its kind.
void PageModel::show(const std::vector<Line>& all, int number) {
  Page& page = pages_.back();
  const auto it = std::find_if(all.begin(), all.end(), [&](const Line& l) { return l.number == number; });
  if (it == all.end() || screen_of(page) != nullptr) return;
  float top = it->y;
  for (auto above = it; above != all.begin() && !std::prev(above)->focus;) top = (--above)->y;
  if (it->y + it->h - top > kPageHeight) top = it->y;
  if (it->y + it->h > page.scroll + kPageHeight) page.scroll = it->y + it->h - kPageHeight;
  if (top < page.scroll) page.scroll = top;
}

const PageModel::Item* PageModel::screen_of(const Page& page) {
  const auto it = std::find_if(page.items.begin(), page.items.end(), [](const Item& i) { return fills_screen(i.kind) && !i.hidden; });
  return it == page.items.end() ? nullptr : &*it;
}

// Only places within about 70 degrees of the arrow's way count; of those, straight ahead beats close by.
const PageModel::Line* PageModel::nearest(const std::vector<Line>& all, const Line& from, std::string_view way) {
  const float dx = way == "right" ? 1.0f : way == "left" ? -1.0f : 0.0f, dy = way == "down" ? 1.0f : way == "up" ? -1.0f : 0.0f;
  const Line* best = nullptr;
  float least = 0;
  for (const Line& l : all) {
    if (!l.focus || l.number == from.number) continue;
    const float x = l.x + l.w / 2 - (from.x + from.w / 2), y = l.y + l.h / 2 - (from.y + from.h / 2);
    const float along = x * dx + y * dy, across = std::fabs(x * dy - y * dx);
    if (along <= 0 || across > 3 * along) continue;
    const float score = along + 2 * across;
    if (best == nullptr || score < least) best = &l, least = score;
  }
  return best;
}

bool PageModel::key(std::string_view name) {
  if (pages_.empty()) return false;
  Page& page = pages_.back();
  const std::vector<Line> all = lines(page);
  const float bottom = std::max(0.0f, height(all) - kPageHeight), before = page.scroll;
  const bool down = name == "down" || name == "pagedown", up = name == "up" || name == "pageup";
  const float way = name == "pageup" || name == "pagedown" ? kPageHeight - 2 * kRow : 0;
  const auto now = std::find_if(all.begin(), all.end(), [&](const Line& l) { return l.number == page.focus; });
  const Line* best = nullptr;
  const Item* screen = screen_of(page);
  if (screen != nullptr && screen->kind == Kind::Cards) {
    const auto at = static_cast<int>(screen - page.items.data()) * kStride;
    Item& row = page.items[static_cast<std::size_t>(at / kStride)];
    if (row.disabled) return false;
    if (name == "up" || name == "down") {
      if ((page.focus == kBack) == (name == "up")) return false;
      page.focus = name == "up" ? kBack : at + row.index;
      return true;
    }
    const int way = name == "left" ? -1 : name == "right" ? 1 : name == "pageup" ? -5 : name == "pagedown" ? 5 : 0;
    if (way == 0 || page.focus == kBack) return false;
    const int next = std::clamp(row.index + way, 0, static_cast<int>(row.flyers.size()) - 1);
    if (next == row.index && page.focus == at + next) return false;
    row.index = next;
    page.focus = at + next;
    return true;
  }
  if (const Item* map = screen) {
    if (name != "up" && name != "down" && name != "left" && name != "right") return false;
    if (now != all.end()) {
      best = nearest(all, *now, name);
    } else if (name == "down") {  // from the way back, to where the player was
      const auto item = static_cast<int>(map - page.items.data()) * kStride;
      const auto was = std::find_if(all.begin(), all.end(), [&](const Line& l) { return l.focus && l.number == item + map->index; });
      best = was != all.end() ? &*was : nullptr;
    }
    if (best != nullptr) {
      focus(best->number);
      return true;
    }
    if (name != "up" || page.focus == kBack || !map->framed) return false;  // without the bars there is no button for it
    page.focus = kBack;
    return true;
  }
  if (now == all.end()) {  // the way back, above the page
    if (down)
      for (const Line& l : all)
        if (l.focus && (best == nullptr || l.y < best->y)) best = &l;
  } else if (down || up) {
    // The next row of lines on that side, or for a whole page the last one within it; in it, the closest one.
    const auto side = [&](const Line& l) { return down ? l.y - now->y : now->y - l.y; };
    float row = -1;
    for (const Line& l : all)
      if (l.focus && side(l) > 0 && (row < 0 || (side(l) <= way ? side(l) > row || row > way : side(l) < row))) row = side(l);
    for (const Line& l : all)
      if (l.focus && row > 0 && side(l) == row && (best == nullptr || std::fabs(l.x - now->x) < std::fabs(best->x - now->x))) best = &l;
  } else {
    for (const Line& l : all) {
      const float side = name == "right" ? l.x - now->x : now->x - l.x;
      if (l.focus && l.y == now->y && side > 0 && (best == nullptr || side < std::fabs(best->x - now->x))) best = &l;
    }
  }
  if (best != nullptr && (now == all.end() || std::fabs(best->y - page.scroll) <= 2 * kPageHeight)) {
    page.focus = best->number;
    show(all, page.focus);
    return true;
  }
  // Nothing more to choose: what is written there still scrolls into view, then the way back is above it.
  if (down) page.scroll = std::min(bottom, page.scroll + std::max(way, 2 * kRow));
  if (up) page.scroll = std::max(0.0f, page.scroll - std::max(way, 2 * kRow));
  if (page.scroll != before) return true;
  if (name != "up" || page.focus == kBack) return false;
  page.focus = kBack;
  return true;
}

void PageModel::focus(int line) {
  if (pages_.empty()) return;
  pages_.back().focus = line < 0 ? kBack : line;
  if (Item* item = item_of(line); item != nullptr && item->kind == Kind::Map) item->index = line % kStride;
}

namespace {
Value told(const std::string& id, const char* call, Value::Map more) {
  Value::Map payload{{"id", id}};
  for (auto& field : more) payload.push_back(std::move(field));
  return Value::Map{{"id", id}, {"call", call}, {"payload", std::move(payload)}};
}
}  // namespace

Value PageModel::chosen() {
  Item* item = pages_.empty() ? nullptr : item_of(pages_.back().focus);
  if (item == nullptr || item->kind != Kind::Map || !item->choosable || item->index == item->chosen) return {};
  item->chosen = item->index;
  return told(item->id, "onChoose", {{"place", item->places[static_cast<std::size_t>(item->index)].id}});
}

std::string PageModel::number_text(const Item& item, float value) {
  // As many digits after the point as the step and the least value need, at most 4.
  int digits = 0;
  for (float part : {item.step, item.min}) {
    int n = 0;
    for (; n < 4 && std::fabs(part - std::round(part)) > 1e-3f * std::max(1.0f, std::fabs(part)); part *= 10) ++n;
    digits = std::max(digits, n);
  }
  char text[48];
  std::snprintf(text, sizeof text, "%.*f", digits, static_cast<double>(value));
  return text;
}

std::string PageModel::slider_text(int line, int index) const {
  const Item* item = item_of(line);
  if (item == nullptr || item->kind != Kind::Slider) return "";
  return number_text(*item, std::min(item->max, item->min + static_cast<float>(index) * item->step));
}

Value PageModel::press(int line) {
  Item* item = item_of(line);
  if (item == nullptr || item->disabled || item->hidden) return {};
  const auto sub = static_cast<std::size_t>(line % kStride);
  switch (item->kind) {
    case Kind::Button: return told(item->id, "onPress", {});
    case Kind::Toggle:
      item->on = !item->on;
      item->revision = ++revision_;
      return told(item->id, "onChange", {{"on", item->on}});
    case Kind::Table: return item->pressable && sub < item->rows.size() ? told(item->id, "onPress", {{"row", static_cast<std::int32_t>(sub)}}) : Value();
    case Kind::Cars:
      return sub < item->cars.size() ? told(item->id, "onPress", {{"carId", item->cars[sub].id}, {"colour", item->cars[sub].colour}}) : Value();
    case Kind::Icons: return sub < item->buttons.size() ? told(item->id, "onPress", {{"button", item->buttons[sub].id}}) : Value();
    case Kind::Map: return sub < item->places.size() ? told(item->id, "onPress", {{"place", item->places[sub].id}}) : Value();
    case Kind::Cards:
      if (sub >= item->flyers.size()) return {};
      // A card at a side comes to the middle; the one in the middle is opened.
      if (static_cast<int>(sub) != item->index) {
        item->index = static_cast<int>(sub);
        pages_.back().focus = line;
        return {};
      }
      return item->flyers[sub].disabled ? Value() : told(item->id, "onPress", {{"card", item->flyers[sub].id}});
    case Kind::Seek:
      if (sub >= kSegments) return {};
      item->number = item->max * (static_cast<float>(sub) + 0.5f) / kSegments;
      item->revision = ++revision_;
      return told(item->id, "onChange", {{"value", item->number}});
    default: return {};
  }
}

Value PageModel::nudge(std::string_view name) {
  if (pages_.empty() || (name != "left" && name != "right")) return {};
  Page& page = pages_.back();
  Item* item = page.focus < 0 ? nullptr : item_of(page.focus);
  if (item == nullptr || item->kind != Kind::Seek || item->disabled || item->hidden) return {};
  item->number = std::clamp(item->number + (name == "right" ? item->step : -item->step), 0.0f, item->max);
  item->revision = ++revision_;
  // The pointer goes with it.
  page.focus = page.focus / kStride * kStride +
               std::min(static_cast<int>(item->number / item->max * kSegments), kSegments - 1);
  return told(item->id, "onChange", {{"value", item->number}});
}

Value PageModel::set(int line, int index) {
  Item* item = item_of(line);
  if (item == nullptr || item->disabled || item->hidden || index == item->index || index < 0) return {};
  if (item->kind == Kind::Choice && static_cast<std::size_t>(index) < item->options.size()) {
    item->index = index;
    item->revision = ++revision_;
    return told(item->id, "onChange", {{"index", index}});
  }
  if (item->kind != Kind::Slider || index > steps(*item)) return {};
  item->index = index;
  item->number = std::min(item->max, item->min + static_cast<float>(index) * item->step);
  item->revision = ++revision_;
  return told(item->id, "onChange", {{"value", item->number}});
}

const std::string* PageModel::input(int line, int* max) const {
  const Item* item = item_of(line);
  if (item == nullptr || item->kind != Kind::Input || item->disabled) return nullptr;
  *max = item->max_length;
  return &item->value;
}

Value PageModel::typed(int line, std::string text) {
  Item* item = item_of(line);
  if (item == nullptr || item->kind != Kind::Input || item->value == text) return {};
  item->value = std::move(text);
  item->revision = ++revision_;
  return told(item->id, "onChange", {{"value", item->value}});
}

Value PageModel::view() {
  if (pages_.empty()) return {};
  Page& page = pages_.back();
  std::vector<Line> all = lines(page);
  const Item* screen = screen_of(page);
  const float whole = screen != nullptr ? 0 : height(all);
  const auto there = [&](int number) { return std::any_of(all.begin(), all.end(), [&](const Line& l) { return l.number == number && l.focus; }); };
  if (page.focus != kBack && !there(page.focus)) {
    // The chosen line is new, gone or cannot be chosen now: the first of its item, else the first of the page.
    const auto first = std::find_if(all.begin(), all.end(), [&](const Line& l) { return l.focus && l.number / kStride == page.focus / kStride; });
    const auto any = first != all.end() ? first : std::find_if(all.begin(), all.end(), [](const Line& l) { return l.focus; });
    page.focus = any != all.end() ? any->number : kBack;
    // In a card row that is the card in the middle, not the first one in view.
    if (screen != nullptr && screen->kind == Kind::Cards && page.focus != kBack)
      page.focus = static_cast<int>(screen - page.items.data()) * kStride + screen->index;
    show(all, page.focus);
    if (screen != nullptr) all = lines(page);  // a map draws what belongs to the chosen place
  }
  page.scroll = std::clamp(page.scroll, 0.0f, std::max(0.0f, whole - kPageHeight));

  Value::List shown;
  for (const Line& l : all) {
    if (screen == nullptr && (l.y + l.h <= page.scroll || l.y >= page.scroll + kPageHeight)) continue;
    const Item& item = page.items[static_cast<std::size_t>(l.number / kStride)];
    const int sub = l.number % kStride;
    // A map's places and a row's cards are told where they are on the screen; all else, within the page. A card is drawn
    // otherwise in the middle than at a side, so there it counts as another revision.
    const bool placed = fills_screen(item.kind), middle = item.kind == Kind::Cards && sub == item.index;
    const bool dull = item.disabled || (item.kind == Kind::Cards && item.flyers[static_cast<std::size_t>(sub)].disabled);
    Value::Map out{{"line", l.number}, {"revision", item.kind == Kind::Cards ? item.revision * 2 + (middle ? 1 : 0) : item.revision},
                   {"x", placed ? l.x + kPageLeft : l.x}, {"y", placed ? l.y + kPageTop : l.y - page.scroll}, {"w", l.w}, {"h", l.h},
                   {"text", item.text}, {"value", item.value}, {"dull", dull}, {"focus", l.focus}};
    const auto put = [&](const char* name, Value value) { out.emplace_back(name, std::move(value)); };
    const char* kind = "";
    switch (item.kind) {
      case Kind::Button:
        kind = "button";
        put("picture", item.picture);
        put("split", split(item.text, item.value, item.picture.empty() ? 12 : 44, l.w));
        break;
      case Kind::Toggle:
        kind = "toggle";
        put("on", item.on);
        break;
      case Kind::Choice: {
        kind = "choice";
        put("options", texts(item.options));
        put("index", item.index);
        break;
      }
      case Kind::Slider:
        kind = "slider";
        put("index", item.index);
        put("last", steps(item));
        put("unit", item.unit);
        put("least", number_text(item, item.min));
        put("most", number_text(item, item.max));
        break;
      case Kind::Input: kind = "input"; break;
      case Kind::Label: {
        kind = "label";
        put("lines", texts(wrapped(item.text, kPageWidth - 8)));
        break;
      }
      case Kind::Heading: kind = "heading"; break;
      case Kind::Gap: continue;
      case Kind::Picture:
        kind = "picture";
        put("picture", item.picture);
        put("width", item.width);
        put("height", item.height);
        break;
      case Kind::Progress:
        kind = "progress";
        put("part", std::clamp(item.number / item.max, 0.0f, 1.0f));
        break;
      case Kind::Seek:
        if (sub != kTextLine) {
          kind = "segment";
          break;
        }
        kind = "seek";
        put("part", std::clamp(item.number / item.max, 0.0f, 1.0f));
        break;
      case Kind::Icons:
        kind = "icon";
        put("picture", item.buttons[static_cast<std::size_t>(sub)].picture);
        put("large", item.large);
        break;
      case Kind::Map: {
        if (sub >= kCoverLines) {
          kind = sub == kSheetLine ? "sheet" : "cover";
          put("draw", sub == kSheetLine ? item.draw : item.places[static_cast<std::size_t>(sub - kCoverLines)].draw);
          break;
        }
        kind = "place";
        const Item::Place& at = item.places[static_cast<std::size_t>(sub)];
        put("label", at.label);
        put("labelWidth", width_of(at.label));
        put("picture", at.picture);
        break;
      }
      case Kind::Cards: {
        kind = "flyer";
        const Item::Flyer& card = item.flyers[static_cast<std::size_t>(sub)];
        put("picture", card.picture);
        put("badge", card.badge);
        put("middle", middle);
        break;
      }
      case Kind::Table: {
        if (sub == kTextLine) {
          kind = "heading";
          break;
        }
        kind = sub == kHeadLine ? "head" : "row";
        const std::vector<std::string>& cells = sub == kHeadLine ? item.head : item.rows[static_cast<std::size_t>(sub)];
        // As wide as their longest text; numbers stand on the right.
        std::size_t count = item.head.size();
        for (const auto& row : item.rows) count = std::max(count, row.size());
        std::vector<float> wide(count, 24);
        std::vector<bool> numbers(count, true);
        const auto take = [&](const std::vector<std::string>& row, bool head) {
          for (std::size_t c = 0; c < row.size(); ++c) {
            wide[c] = std::max(wide[c], std::min(width_of(row[c]), 260.0f));
            if (!head && !row[c].empty() && !is_number(row[c])) numbers[c] = false;
          }
        };
        take(item.head, true);
        for (const auto& row : item.rows) take(row, false);
        float all_wide = 0, x = 0;
        for (float w : wide) all_wide += w + 20;
        Value::List places;
        for (std::size_t c = 0; c < count; ++c) {
          const float w = kPageWidth * (wide[c] + 20) / all_wide;
          places.push_back(Value::List{c < cells.size() ? cells[c] : "", x, w, numbers[c] ? 5 : 3});
          x += w;
        }
        put("cells", std::move(places));
        put("odd", sub % 2 == 1);
        put("marked", sub == item.marked);
        break;
      }
      case Kind::Cars:
        kind = sub == kTextLine ? "heading" : "car";
        if (sub != kTextLine) {
          const Item::Car& car = item.cars[static_cast<std::size_t>(sub)];
          put("carId", car.id);
          put("colour", car.colour);
        }
        break;
      case Kind::Canvas:
        kind = "canvas";
        put("width", item.width);
        put("height", item.height);
        put("draw", item.draw);
        break;
    }
    put("kind", kind);
    shown.emplace_back(std::move(out));
  }
  const Item* chosen = item_of(page.focus);
  std::string help = chosen != nullptr && !chosen->help.empty() ? chosen->help : page.help;
  // A button of a row of pictures says what it is.
  if (chosen != nullptr && chosen->kind == Kind::Icons) {
    const auto b = static_cast<std::size_t>(page.focus % kStride);
    if (b < chosen->buttons.size() && !chosen->buttons[b].help.empty()) help = chosen->buttons[b].help;
  }
  if (chosen != nullptr && chosen->kind == Kind::Map) {
    const auto p = static_cast<std::size_t>(page.focus % kStride);
    if (p < chosen->places.size() && !chosen->places[p].help.empty()) help = chosen->places[p].help;
  }
  if (chosen != nullptr && chosen->kind == Kind::Cards) {
    const std::string& own = chosen->flyers[static_cast<std::size_t>(chosen->index)].help;
    if (!own.empty()) help = own;
  }
  Value::Map out{{"id", page.id},       {"mod", page.mod},
                 {"title", page.title}, {"subtitle", page.subtitle},
                 {"help", help},
                 {"background", page.background}, {"focus", page.focus}, {"lines", std::move(shown)}};
  if (screen != nullptr && screen->kind == Kind::Map) out.emplace_back("map", screen->picture), out.emplace_back("bare", !screen->framed);
  if (!page.stage.car.empty()) out.emplace_back("stage", stage_view(page));
  // Under a card row: the middle card's name, its place in the row, and whether there are more on either side.
  if (screen != nullptr && screen->kind == Kind::Cards) {
    const int count = static_cast<int>(screen->flyers.size());
    out.emplace_back("caption", screen->flyers[static_cast<std::size_t>(screen->index)].title);
    out.emplace_back("count", std::to_string(screen->index + 1) + " / " + std::to_string(count));
    out.emplace_back("before", screen->index > 0);
    out.emplace_back("after", screen->index < count - 1);
  }
  if (chosen != nullptr && chosen->kind == Kind::Cars && chosen->help.empty())
    out.emplace_back("car", chosen->cars[static_cast<std::size_t>(page.focus % kStride)].id);
  if (whole > kPageHeight) {
    out.emplace_back("barTop", page.scroll / whole);
    out.emplace_back("barPart", kPageHeight / whole);
  }
  return out;
}

}  // namespace gt::mod
