// gtts:hud: what mods show over the race and which parts of the game's display they moved or hid. Here the values are
// checked and compared with what is on the screen; hud.ts gives the game's widgets only what differs.
#include "mod/api/gtts_host.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <optional>

namespace gt::mod {
namespace {

constexpr std::size_t kMostShapes = 32, kLongestText = 200, kLongestId = 64;
constexpr float kFarthest = 2000.0f;

enum class Kind : std::int32_t { Text, Rect, Picture };
struct Shape {
  Kind kind = Kind::Text;
  float x = 0, y = 0, w = 0, h = 0;
  std::string text;  // or the picture's name
  float scale = 1;
  std::int32_t align = 0;
  std::array<float, 4> colour{1, 1, 1, 1};
  bool operator==(const Shape&) const = default;
};
struct Set {
  int mod = -1;
  std::string id;
  std::int32_t number = 0;
  std::vector<Shape> shapes;
};
std::vector<Set> g_sets;
std::int32_t g_number = 0;

constexpr std::string_view kParts[] = {"map",   "position",   "lap",  "times",
                                       "speed", "tachometer", "gear", "pedals"};
constexpr std::size_t kPartCount = std::size(kParts);
struct Change {
  int mod = -1;
  std::size_t part = 0;
  std::optional<bool> visible;
  std::optional<float> x, y;
};
std::vector<Change> g_changes;  // the last one counts

std::array<std::uint32_t, kPartCount> g_told{};  // the mods the log already named for a part

int g_message = -1;  // the mod whose message stands
// What the script does not know yet, as a mod was switched off.
Value::List g_gone;
bool g_parts_changed = false, g_message_gone = false;

void forget(int mod) {
  std::erase_if(g_sets, [&](const Set& s) {
    if (s.mod == mod) g_gone.push_back(s.number);
    return s.mod == mod;
  });
  g_parts_changed |= std::erase_if(g_changes, [&](const Change& c) { return c.mod == mod; }) > 0;
  if (g_message == mod) {
    g_message = -1;
    g_message_gone = true;
  }
}

std::array<bool, kMaxMods + 1> g_scoped{};
struct HudScope : RaceScope {
  int mod;
  explicit HudScope(int m) : mod(m) {}
  void restore() override {
    g_scoped[static_cast<std::size_t>(mod + 1)] = false;
    forget(mod);
  }
};
void keep(int mod) {
  bool& scoped = g_scoped[static_cast<std::size_t>(mod + 1)];
  if (!std::exchange(scoped, true)) race_scope(mod, std::make_unique<HudScope>(mod));
}

std::string g_wrong;
std::nullopt_t wrong(std::size_t i, std::string_view words) {
  g_wrong = "shape " + std::to_string(i) + ": " + std::string(words);
  return std::nullopt;
}

std::optional<std::array<float, 4>> colour_of(const std::string& text) {
  if ((text.size() != 7 && text.size() != 9) || text[0] != '#') return std::nullopt;
  std::array<float, 4> out{0, 0, 0, 1};
  for (std::size_t i = 1; i < text.size(); i += 2) {
    int value = 0;
    for (std::size_t k = i; k < i + 2; ++k) {
      const char c = text[k];
      const int digit = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10
                      : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
      if (digit < 0) return std::nullopt;
      value = value * 16 + digit;
    }
    out[i / 2] = static_cast<float>(value) / 255.0f;
  }
  return out;
}

bool on_paper(float v) { return std::abs(v) <= kFarthest; }

std::optional<Shape> shape_of(const Value& v, std::size_t i, int mod) {
  const std::string* kind = v["shape"].text();
  if (kind == nullptr) return wrong(i, "shape must be \"text\", \"rect\" or \"picture\"");
  Shape s;
  const auto x = v["x"].number(), y = v["y"].number();
  if (!x || !y || !on_paper(*x) || !on_paper(*y)) return wrong(i, "x and y must be numbers");
  s.x = *x;
  s.y = *y;
  if (const Value& c = v["colour"]; !c.nil()) {
    const auto colour = c.text() != nullptr ? colour_of(*c.text()) : std::nullopt;
    if (!colour) return wrong(i, "colour must be a text like \"#ff8800\"");
    s.colour = *colour;
  } else if (*kind == "rect") {
    return wrong(i, "a rect needs a colour like \"#ff8800\"");
  }
  if (*kind == "text") {
    const std::string* text = v["text"].text();
    if (text == nullptr || text->size() > kLongestText) return wrong(i, "text must be a text of at most 200 bytes");
    s.text = *text;
    const Value& size = v["size"];
    const auto points = size.nil() ? std::optional(14.0f) : size.number();
    if (!points || *points < 6 || *points > 60) return wrong(i, "size must be from 6 to 60");
    s.scale = *points / 14.0f;
    const Value& align = v["align"];
    const std::string* side = align.text();
    if (!align.nil() && (side == nullptr || (*side != "left" && *side != "centre" && *side != "right")))
      return wrong(i, "align must be \"left\", \"centre\" or \"right\"");
    s.align = side == nullptr || *side == "left" ? 0 : *side == "centre" ? 1 : 2;
    s.x -= 240.0f * static_cast<float>(s.align);  // the widget of a text is as wide as the screen
    return s;
  }
  const auto w = v["width"].number(), h = v["height"].number();
  if (!w || !h || *w < 0 || *h < 0 || !on_paper(*w) || !on_paper(*h))
    return wrong(i, "width and height must be numbers from 0");
  s.w = *w;
  s.h = *h;
  if (*kind == "rect") {
    s.kind = Kind::Rect;
    return s;
  }
  if (*kind != "picture") return wrong(i, "shape must be \"text\", \"rect\" or \"picture\"");
  s.kind = Kind::Picture;
  const std::string* name = v["picture"].text();
  const std::vector<std::string>* own = nullptr;
  if (mod >= 0 && static_cast<std::size_t>(mod) < host_mods().size())
    own = &host_mods()[static_cast<std::size_t>(mod)].pictures;
  if (name == nullptr || own == nullptr || std::find(own->begin(), own->end(), *name) == own->end())
    return wrong(i, "the mod has no such picture in its folder pictures");
  s.text = *name;
  const Value& opacity = v["opacity"];
  const auto alpha = opacity.nil() ? std::optional(1.0f) : opacity.number();
  if (!alpha || *alpha < 0 || *alpha > 1) return wrong(i, "opacity must be from 0 to 1");
  s.colour[3] = *alpha;
  return s;
}

// What a widget has to be told, of a shape: its number and kind, what follows, and that: 1 x, 2 y, 4 its size (width
// and height, for a text its scale and side), 8 its text, 16 its look (red, green, blue, opacity).
void tell(Value::List& out, std::size_t number, const Shape& s, std::int32_t what) {
  out.insert(out.end(), {static_cast<std::int32_t>(number), static_cast<std::int32_t>(s.kind), what});
  if ((what & 1) != 0) out.push_back(s.x);
  if ((what & 2) != 0) out.push_back(s.y);
  if ((what & 4) != 0 && s.kind == Kind::Text) out.insert(out.end(), {s.scale, s.align});
  if ((what & 4) != 0 && s.kind != Kind::Text) out.insert(out.end(), {s.w, s.h});
  if ((what & 8) != 0) out.push_back(s.text);
  if ((what & 16) != 0) out.insert(out.end(), {s.colour[0], s.colour[1], s.colour[2], s.colour[3]});
}

// [id, shapes]: { set, from, x, y, text, changes }. The widgets from `from` on are of another kind than before and are
// made anew. What a mod changes in every frame has lists of its own, the shape's number and the value in turn: x, y
// and text. changes: what else tell() says of each shape that differs, one after the other.
Value show(HostContext& c, std::span<const Value> args) {
  const std::string* id = arg(args, 0).text();
  if (id == nullptr || id->empty() || id->size() > kLongestId)
    return failure("invalid_id", "id must be a text of 1 to 64 characters");
  const Value::List* list = arg(args, 1).list();
  if (list == nullptr) return failure("invalid_shapes", "shapes must be a list");
  std::size_t others = 0, sets = 0;
  Set* set = nullptr;
  for (Set& s : g_sets) {
    if (s.mod != c.mod) continue;
    if (s.id == *id) set = &s;
    else others += s.shapes.size(), ++sets;
  }
  if (others + list->size() > kMostShapes || sets >= kMostShapes)
    return failure("too_many_shapes", "a mod may show 32 shapes at a time");
  std::vector<Shape> shapes;
  shapes.reserve(list->size());
  for (std::size_t i = 0; i < list->size(); ++i) {
    auto shape = shape_of((*list)[i], i, c.mod);
    if (!shape) return failure("invalid_shape", g_wrong);
    shapes.push_back(std::move(*shape));
  }
  if (set == nullptr) {
    g_sets.push_back({c.mod, *id, ++g_number, {}});
    set = &g_sets.back();
    keep(c.mod);
  }
  std::size_t from = 0;
  while (from < shapes.size() && from < set->shapes.size() && shapes[from].kind == set->shapes[from].kind) ++from;
  Value::List x, y, text, changes;
  for (std::size_t i = 0; i < shapes.size(); ++i) {
    const Shape& s = shapes[i];
    std::int32_t what = 31;
    if (i < from) {
      const Shape& was = set->shapes[i];
      what = (s.x != was.x ? 1 : 0) | (s.y != was.y ? 2 : 0) |
             (s.w != was.w || s.h != was.h || s.scale != was.scale || s.align != was.align ? 4 : 0) |
             (s.text != was.text ? 8 : 0) | (s.colour != was.colour ? 16 : 0);
      if (what == 0) continue;
      if (s.kind == Kind::Picture && (what & 12) != 0) what |= 12;  // the file goes by both
      const auto number = static_cast<std::int32_t>(i);
      if ((what & 1) != 0) x.insert(x.end(), {number, s.x});
      if ((what & 2) != 0) y.insert(y.end(), {number, s.y});
      if ((what & 8) != 0 && s.kind == Kind::Text) {
        text.insert(text.end(), {number, s.text});
        what &= ~8;
      }
      what &= ~3;
      if (what == 0) continue;
    }
    tell(changes, i, s, what);
  }
  set->shapes = std::move(shapes);
  return success(Value::Map{{"set", set->number},
                            {"from", static_cast<std::int32_t>(from)},
                            {"x", std::move(x)},
                            {"y", std::move(y)},
                            {"text", std::move(text)},
                            {"changes", std::move(changes)}});
}

// [id]: the number of the set that goes.
Value hide(HostContext& c, std::span<const Value> args) {
  const std::string* id = arg(args, 0).text();
  if (id == nullptr) return failure("invalid_id", "id must be a text");
  for (auto s = g_sets.begin(); s != g_sets.end(); ++s) {
    if (s->mod != c.mod || s->id != *id) continue;
    const std::int32_t number = s->number;
    g_sets.erase(s);
    return success(number);
  }
  return failure("unknown_id", "nothing is shown under this id");
}

// []: every set as show tells it, for a page that opened anew.
Value all(HostContext&, std::span<const Value>) {
  Value::List out;
  for (const Set& s : g_sets) {
    Value::List changes;
    for (std::size_t i = 0; i < s.shapes.size(); ++i) tell(changes, i, s.shapes[i], 31);
    out.push_back(Value::Map{{"set", s.number}, {"mod", s.mod}, {"from", 0},
                             {"x", Value::List{}}, {"y", Value::List{}}, {"text", Value::List{}},
                             {"changes", std::move(changes)}});
  }
  return out;
}

// [part, { visible, x, y }]
Value part(HostContext& c, std::span<const Value> args) {
  const std::string* name = arg(args, 0).text();
  std::size_t first = 0, last = kPartCount;
  if (name == nullptr) return failure("invalid_part", "part must be a text");
  if (*name != "all") {
    while (first < kPartCount && kParts[first] != *name) ++first;
    if (first == kPartCount) return failure("invalid_part", "the display has no such part");
    last = first + 1;
  }
  const Value& to = arg(args, 1);
  if (to.map() == nullptr) return failure("invalid_change", "change must be an object");
  const Value &visible = to["visible"], &x = to["x"], &y = to["y"];
  if (!visible.nil() && visible.boolean() == nullptr) return failure("invalid_change", "visible must be true or false");
  for (const Value* v : {&x, &y})
    if (!v->nil() && (!v->number() || !on_paper(*v->number())))
      return failure("invalid_change", "x and y must be numbers");
  if (visible.nil() && x.nil() && y.nil()) return failure("invalid_change", "nothing is said: visible, x or y");
  if ((!x.nil() || !y.nil()) && *name == "all")
    return failure("invalid_change", "all parts together can only be shown or hidden");
  // The game sets the height of the gear anew in every frame.
  if (!y.nil() && *name == "gear") return failure("invalid_change", "the gear only moves sideways: it has no y");
  for (std::size_t i = first; i < last; ++i) {
    Change change{c.mod, i, {}, {}, {}};
    for (const Change& other : g_changes) {
      if (other.part != i) continue;
      if (other.mod == c.mod) change = other;
      else if (c.mod >= 0 && other.mod >= 0 && static_cast<std::size_t>(std::max(c.mod, other.mod)) < host_mods().size() &&
               (std::exchange(g_told[i], g_told[i] | 1u << c.mod) & 1u << c.mod) == 0)
        std::fprintf(stderr, "[gtts] %s changes the display's %s after %s: the last one counts\n",
                     host_mods()[static_cast<std::size_t>(c.mod)].id.c_str(), std::string(kParts[i]).c_str(),
                     host_mods()[static_cast<std::size_t>(other.mod)].id.c_str());
    }
    std::erase_if(g_changes, [&](const Change& o) { return o.part == i && o.mod == c.mod; });
    if (visible.boolean() != nullptr) change.visible = *visible.boolean();
    if (x.number()) change.x = x.number();
    if (y.number()) change.y = y.number();
    g_changes.push_back(change);
  }
  keep(c.mod);
  return success();
}

// []: { any, list }: whether any mod changed a part, and for each part in the order above whether it shows, and its
// place, nil for the game's own.
Value parts(HostContext&, std::span<const Value>) {
  Value::List out;
  for (std::size_t i = 0; i < kPartCount; ++i) {
    Value visible = true, x, y;
    for (const Change& c : g_changes) {
      if (c.part != i) continue;
      if (c.visible) visible = *c.visible;
      if (c.x) x = *c.x;
      if (c.y) y = *c.y;
    }
    out.insert(out.end(), {visible, x, y});
  }
  return Value::Map{{"any", !g_changes.empty()}, {"list", std::move(out)}};
}

Value reset(HostContext& c, std::span<const Value>) {
  std::erase_if(g_changes, [&](const Change& o) { return o.mod == c.mod; });
  return success();
}

// [text, seconds]: the seconds it stands.
Value message(HostContext& c, std::span<const Value> args) {
  const std::string* text = arg(args, 0).text();
  if (text == nullptr || text->empty() || text->size() > kLongestText)
    return failure("invalid_text", "text must be a text of 1 to 200 bytes");
  const Value& seconds = arg(args, 1);
  const auto time = seconds.nil() ? std::optional(3.0f) : seconds.number();
  if (!time || *time < 0.5f || *time > 30.0f) return failure("invalid_seconds", "seconds must be from 0.5 to 30");
  g_message = c.mod;
  keep(c.mod);
  return success(*time);
}

// []: what went since the last frame without a call of the script: { sets, parts, message }, or nil.
Value frame(HostContext&, std::span<const Value>) {
  if (g_gone.empty() && !g_parts_changed && !g_message_gone) return {};
  return Value::Map{{"sets", std::exchange(g_gone, {})},
                    {"parts", std::exchange(g_parts_changed, false)},
                    {"message", std::exchange(g_message_gone, false)}};
}

}  // namespace

void register_hud_host() {
  host_register("hud.show", &show);
  host_register("hud.hide", &hide);
  host_register("hud.all", &all);
  host_register("hud.part", &part);
  host_register("hud.parts", &parts);
  host_register("hud.reset", &reset);
  host_register("hud.message", &message);
  host_register("hud.frame", &frame);
}

}  // namespace gt::mod
