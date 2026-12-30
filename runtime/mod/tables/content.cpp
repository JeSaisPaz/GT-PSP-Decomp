#include "mod/tables/content.hpp"
#include "mod/tables/game_tables.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <climits>
#include <cstdio>
#include <cstring>
#include <list>
#include <map>
#include <set>
#include <unordered_set>

#include "mod/tables/safe_path.hpp"
#include "mod/tables/strdb.hpp"

namespace gt::mod::tables {
namespace {


constexpr const char* kNameLanguages[] = {"american", "big5",     "british", "french", "german",
                                          "italian",  "japanese", "korean",  "spanish"};
constexpr const char* kTextLanguages[] = {"DE", "ES", "FR", "GB", "IT", "NL", "PT", "RU"};
// The program's country list (0x486aa4): the number GENERIC_CAR keeps.
constexpr std::pair<const char*, std::uint8_t> kCountries[] = {
    {"JP", 2}, {"US", 3}, {"GB", 4}, {"DE", 5}, {"FR", 6}, {"IT", 7},
    {"AU", 8}, {"KR", 9}, {"BE", 10}, {"NL", 11}, {"SE", 12}, {"ES", 13}};
// The program's maker list ends at 96 and its tuner list at 114; the bytes in GENERIC_CAR are unsigned.
constexpr std::uint32_t kFirstNewMaker = 128, kNewMakers = 256 - kFirstNewMaker;
constexpr std::uint32_t kFirstEngine = 90000;  // sounds of mods' engines; the game's names have five digits, all below
constexpr std::uint32_t kPartRows = 0x100000;  // rows of a new car's own parts, past every part of the game

std::uint32_t get32(const std::uint8_t* p) {
  std::uint32_t v;
  std::memcpy(&v, p, 4);
  return v;
}
void put32(std::uint8_t* p, std::uint32_t v) { std::memcpy(p, &v, 4); }
void put16(std::uint8_t* p, std::uint16_t v) { std::memcpy(p, &v, 2); }

bool valid_label(std::string_view s, std::size_t most) {
  return !s.empty() && s.size() <= most &&
         std::all_of(s.begin(), s.end(), [](char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_'; });
}

const Json* field(const ContentOp& op, std::string_view name) {
  for (const auto& [k, v] : op.fields)
    if (k == name) return &v;
  return nullptr;
}
std::string text_field(const ContentOp& op, std::string_view name) {
  const Json* v = field(op, name);
  return v != nullptr && v->is_string() ? v->string : std::string();
}
bool whole_field(const ContentOp& op, std::string_view name, double low, double high, std::uint32_t* out,
                 std::vector<std::string>* warnings, const std::string& what) {
  const Json* v = field(op, name);
  if (v == nullptr) return false;
  if (!v->is_number() || v->number < low || v->number > high || v->number != static_cast<double>(static_cast<long long>(v->number))) {
    warnings->push_back(what + ": " + std::string(name) + " must be a whole number from " +
                        std::to_string(static_cast<long long>(low)) + " to " + std::to_string(static_cast<long long>(high)));
    return false;
  }
  *out = static_cast<std::uint32_t>(v->number);
  return true;
}

struct Colour {
  std::string name, picture;
  std::uint32_t rgb = 0;  // as VARIATION keeps it: R in the low byte
};

// The car's own colours, fields colourName0, colourRgb0 ("#rrggbb"), colourPicture0, colourName1 and so on (gtts:data
// addCar `colours`). None without them: the donor's.
bool read_colours(const ContentOp& op, std::vector<Colour>* out, std::string* error) {
  for (std::size_t i = 0;; ++i) {
    const std::string at = std::to_string(i);
    if (field(op, "colourName" + at) == nullptr) return true;
    Colour colour{text_field(op, "colourName" + at), text_field(op, "colourPicture" + at)};
    const std::string rgb = text_field(op, "colourRgb" + at);
    std::uint32_t value = 0;
    if (i == kCarColours) *error = "colours: at most " + std::to_string(kCarColours);
    else if (colour.name.empty() || colour.name.size() > 64 || colour.name.find('\0') != std::string::npos)
      *error = "colours: a name of 1 to 64 bytes is needed";
    else if (rgb.size() != 7 || rgb[0] != '#' ||
             std::from_chars(rgb.data() + 1, rgb.data() + 7, value, 16).ptr != rgb.data() + 7)
      *error = "colours: " + colour.name + ": colour must be #rrggbb";
    else if (field(op, "colourPicture" + at) != nullptr &&
             !colour.picture.starts_with(kMade) && (!safe_relative_path(colour.picture) || !colour.picture.ends_with(".png")))
      *error = "colours: " + colour.name + ": picture must be a .png file of the mod";
    if (!error->empty()) return false;
    colour.rgb = (value >> 16) | (value & 0xff00u) | (value & 0xffu) << 16;
    out->push_back(std::move(colour));
  }
}

using Fields = std::vector<std::pair<std::string, Json>>;

// `row` with the named fields of a table's schema set.
bool set_fields(const std::string& table, const SpecdbSchema& schema, const Fields& fields, Bytes* row,
                std::string* error) {
  if (fields.empty()) return true;
  DbtTable one;
  one.row_size = static_cast<std::uint32_t>(row->size());
  one.rows.push_back(DbtRow{1, *row});
  SpecdbPatch patch;
  patch.table = table;
  SpecdbPatchOp op;
  op.op = "upsert";
  op.row_key = 1;
  op.fields = fields;
  patch.ops.push_back(std::move(op));
  std::vector<TableError> errors;
  apply_specdb_patch(&one, patch, schema, nullptr, {}, &errors);
  if (!errors.empty()) {
    *error = errors.front().message;
    return false;
  }
  *row = one.rows.front().data;
  return true;
}

// PartsInfo: the parts each car may have, by the car's row (GTST v2: 16 bytes per car into PartsInfo.tbd).
struct PartsInfo {
  Bytes index, data;
  bool loaded = false, dirty = false;

  bool load(const ContentFiles& files) {
    if (loaded) return true;
    const Bytes* i = files.read(kSpecdb + "PartsInfo.tbi");
    const Bytes* d = files.read(kSpecdb + "PartsInfo.tbd");
    if (i == nullptr || d == nullptr || i->size() < 0x20 || std::memcmp(i->data(), "GTST", 4) != 0 ||
        get32(i->data() + 8) != 2 || i->size() < 0x20 + std::size_t{get32(i->data() + 0x14)} * 16)
      return false;
    index = *i;
    data = *d;
    return loaded = true;
  }
  // The donor's parts for the new car, `replaced` codes (old, new) swapped.
  bool add(std::uint32_t donor, std::uint32_t key, const std::vector<std::pair<std::uint64_t, std::uint64_t>>& replaced) {
    const std::uint32_t count = get32(index.data() + 0x14);
    std::uint32_t offset = 0, length = 0, at = 0;
    bool found = false;
    for (std::uint32_t i = 0; i < count; ++i) {
      const std::uint8_t* e = index.data() + 0x20 + i * 16;
      if (get32(e) == donor) {
        offset = get32(e + 4);
        length = get32(e + 8);
        found = true;
      }
      if (get32(e) < key) at = i + 1;
    }
    if (!found || offset > data.size() || length > data.size() - offset) return false;
    if (!replaced.empty()) {
      Bytes slice(data.begin() + offset, data.begin() + offset + length);
      for (std::size_t i = 0; i + 8 <= slice.size(); i += 4) {
        std::uint64_t code;
        std::memcpy(&code, slice.data() + i, 8);
        for (const auto& [from, to] : replaced)
          if (code == from) std::memcpy(slice.data() + i, &to, 8);
      }
      offset = static_cast<std::uint32_t>(data.size());
      data.insert(data.end(), slice.begin(), slice.end());
    }
    std::array<std::uint8_t, 16> entry{};
    put32(entry.data(), key);
    put32(entry.data() + 4, offset);
    put32(entry.data() + 8, length);
    index.insert(index.begin() + 0x20 + at * 16, entry.begin(), entry.end());
    put32(index.data() + 0x14, count + 1);
    return dirty = true;
  }
};

// The engine sounds mods give to cars: files of their own under a sound number of their own, so that the game plays
// them for that car alone.
class Engines {
 public:
  Engines(const ContentFiles& files, Tables& tables, Content& result) : files_(files), tables_(tables), result_(result) {}

  // The sound of a car of the game, as the game's tables had it before any mod's engine.
  std::optional<std::uint32_t> sound_of(std::string_view car) {
    const auto row = engine_row(car);
    Bytes engine;
    if (!row || !read_dbt_row(*tables_.dbt("ENGINE"), *row, &engine) || engine.size() < 4) return std::nullopt;
    const auto it = before_.find(*row);
    return it != before_.end() ? it->second : get32(engine.data());
  }

  // Makes the files of `op`'s engine for a car that comes from the game's `car`. Its sound number, or nothing with a warning.
  std::optional<std::uint32_t> make(const ContentOp& op, const std::string& car, const std::string& what) {
    Engine engine;
    std::string why;
    if (!parse_engine(text_field(op, "engine"), &engine, &why)) return refuse(what, why);
    const std::string from = engine.own() ? car : engine.like;
    const auto sound = sound_of(from);
    if (!sound) return refuse(what, "the game has no car " + from);
    engine.mod = op.mod_id;
    engine.id = kFirstEngine + static_cast<std::uint32_t>(result_.engines.size());
    char number[16], name[16];
    std::snprintf(number, sizeof number, "/%05u", *sound);
    std::snprintf(name, sizeof name, "/%05u", engine.id);

    const Bytes* file = files_.read(std::string("carsound/engine") + number);
    Bytes made;
    if (file == nullptr || !make_engine_file(*file, engine, false, &made)) return refuse(what, "the engine sound of " + from + " cannot be read");
    // Not every engine has a sound for every muffler, with and without a turbo: the nearest there is stands in.
    std::array<Bytes, 8> exhausts;
    const auto folder = [](int kind) { return std::string("carsound/") + (kind < 4 ? "normal" : "turbo") + std::to_string(kind % 4); };
    for (int kind = 0; kind < 8; ++kind) {
      const Bytes* exhaust = nullptr;
      for (int step = 0; step < 8 && exhaust == nullptr; ++step)
        exhaust = files_.read(folder((step % 2 == 0 ? kind : kind ^ 4) / 4 * 4 + (kind % 4 + 4 - step / 2) % 4) + number);
      if (exhaust == nullptr) exhaust = file;
      if (!make_engine_file(*exhaust, engine, true, &exhausts[static_cast<std::size_t>(kind)]))
        return refuse(what, "the exhaust sound of " + from + " cannot be read");
    }
    files_.write(std::string("carsound/engine") + name, std::move(made));
    for (int kind = 0; kind < 8; ++kind) files_.write(folder(kind) + name, std::move(exhausts[static_cast<std::size_t>(kind)]));
    result_.engines.push_back(std::move(engine));
    return kFirstEngine + static_cast<std::uint32_t>(result_.engines.size()) - 1;
  }

  // Gives a car of the game another sound. Each has an engine row of its own.
  bool set(std::string_view car, std::uint32_t sound) {
    const auto row = engine_row(car);
    DbtTable* engines = tables_.dbt("ENGINE");
    if (!row) return false;
    for (DbtRow& r : engines->rows)
      if (r.key == *row && r.data.size() >= 4) {
        before_.emplace(*row, get32(r.data.data()));
        put32(r.data.data(), sound);
        return engines->dirty = true;
      }
    return false;
  }

 private:
  std::nullopt_t refuse(const std::string& what, const std::string& why) {
    result_.warnings.push_back(what + ": engine: " + why);
    return std::nullopt;
  }
  std::optional<std::uint32_t> engine_row(std::string_view car) {
    const auto key = tables_.key_of("GENERIC_CAR", car);
    DbtTable *cars = tables_.dbt("GENERIC_CAR"), *lists = tables_.dbt("DEFAULT_PARTS");
    const IdiTable* names = tables_.idi("ENGINE");
    Bytes generic, list;
    if (!key || *key >= 0x4000 || !cars || !lists || !names || !tables_.dbt("ENGINE") || !read_dbt_row(*cars, *key, &generic) ||
        generic.size() < 8 || !read_dbt_row(*lists, get32(generic.data()), &list))
      return std::nullopt;
    for (std::size_t i = 0; i + 8 <= list.size(); i += 8)
      if (get32(list.data() + i + 4) == names->table_id && get32(list.data() + i) != 0xffffffffu) return get32(list.data() + i);
    return std::nullopt;
  }

  const ContentFiles& files_;
  Tables& tables_;
  Content& result_;
  std::map<std::uint32_t, std::uint32_t> before_;  // engine rows changed by set(): the game's sound
};

std::filesystem::path made_folder(const ContentOp& op, const std::string& name) {
  return op.made_car ? op.made_car(name.substr(kMade.size())) : std::filesystem::path();
}

// Gives the VARIATION rows of a car with a model of its own names of its own for its files. `games`: which of the game's
// files each such name stands for.
void name_model(const ContentOp& op, std::uint32_t car, const std::vector<Bytes*>& rows, Tables& tables, Content& result,
                std::map<std::string, std::string>& games) {
  const std::string what = "mod " + op.mod_id + ": car " + op.id + ": model: ", file = text_field(op, "model");
  std::filesystem::path made;
  if (file.starts_with(kMade)) {
    if ((made = made_folder(op, file)).empty()) {
      result.warnings.push_back(what + "the launcher has not painted " + file);
      return;
    }
    made /= "car.gtcar";
  } else if (!file.starts_with("cars/") || !file.ends_with(".gtcar") || file.find("..") != std::string::npos) {
    result.warnings.push_back(what + "no .gtcar file in the folder cars: " + file);
    return;
  }
  StrTable* strings = tables.strings("UnistrDB");
  CarModelFile model{op.mod_id, op.id, file, {}, made};
  std::map<std::uint32_t, std::uint32_t> named;  // string of the game's name -> of the new one
  for (const Bytes* row : rows)
    if (!strings || row->size() < 4 || get32(row->data()) >= strings->strings.size()) {
      result.warnings.push_back(what + "the names of its files cannot be read");
      return;
    }
  for (Bytes* row : rows) {
    const std::uint32_t id = get32(row->data());
    const auto [it, added] = named.emplace(id, static_cast<std::uint32_t>(strings->strings.size()));
    if (added) {
      char name[16];  // as long as the game's, which are 8 characters
      std::snprintf(name, sizeof name, "gm%04x%02x", car & 0xffffu, static_cast<unsigned>((named.size() - 1) & 0xffu));
      const auto known = games.find(strings->strings[id]);  // of a car that is like another mod's
      model.names.push_back({name, known != games.end() ? known->second : strings->strings[id]});
      games.emplace(name, model.names.back().second);
      strings->strings.push_back(name);
    }
    put32(row->data(), it->second);
  }
  tables.changed_strings("UnistrDB");
  result.models.push_back(std::move(model));
}

// Gives a car like one of another mod that one's pictures where it has none.
void inherit_pictures(const CarPictures& from, CarPictures* to) {
  constexpr std::string_view kTheirs = "theirs:";
  if (to->colours.empty()) {
    to->colours = from.colours;
    to->read_asset = from.read_asset;
    return;
  }
  for (std::size_t i = 0; i < to->colours.size() && !from.colours.empty(); ++i)
    if (const std::string& theirs = from.colours[i < from.colours.size() ? i : 0]; to->colours[i].empty() && !theirs.empty())
      to->colours[i] = std::string(kTheirs) + theirs;
  to->read_asset = [mine = to->read_asset, theirs = from.read_asset, kTheirs](const std::string& name, Bytes* out) {
    return name.starts_with(kTheirs) ? theirs && theirs(name.substr(kTheirs.size()), out) : mine && mine(name, out);
  };
}

std::string xml_attribute(std::string_view s) {
  std::string out;
  for (char c : s) {
    if (c == '&') out += "&amp;";
    else if (c == '<') out += "&lt;";
    else if (c == '"') out += "&quot;";
    else out += c;
  }
  return out;
}

// makerlist.xml: `cars` more cars of `label`, in a new entry when the list has none. False, and the list as it was,
// when it cannot be read there.
bool count_maker(std::string* xml, const std::string& label, int cars) {
  const std::string open = "<maker code=\"" + xml_attribute(label) + "\"";
  if (const std::size_t at = xml->find(open); at != std::string::npos) {
    // The element ends before the next one begins, or it is cut short.
    const std::size_t end = xml->find_first_of("<>", at + open.size()), count = xml->find("car_count=\"", at);
    if (end == std::string::npos || (*xml)[end] != '>') return false;
    if (count == std::string::npos || count > end) return true;  // the brand keeps no count
    const std::size_t from = count + 11, to = xml->find('"', from);
    if (to >= end) return false;
    int had = 0;
    const auto [read, error] = std::from_chars(xml->data() + from, xml->data() + to, had);
    if (error != std::errc{} || read != xml->data() + to || had < 0 || had > INT_MAX - cars) return false;
    xml->replace(from, to - from, std::to_string(had + cars));
    return true;
  }
  // The list is in the order of the labels.
  std::size_t at = 0;
  for (std::size_t next = xml->find("<maker code=\""); next != std::string::npos; next = xml->find("<maker code=\"", next + 1)) {
    const std::size_t from = next + 13;
    if (xml->substr(from, xml->find('"', from) - from) > label) {
      at = next;
      break;
    }
  }
  if (at == 0) at = xml->find("</MakerData>");
  if (at == std::string::npos) return false;
  xml->insert(at, open + " car_count=\"" + std::to_string(cars) + "\"/>\n\t");
  return true;
}

// The colours of the visible pixels, at most `most` of them by a median cut, and each pixel changed to one. The first of
// the palette is clear.
std::vector<std::uint32_t> reduce(std::vector<std::uint32_t>* pixels, std::size_t most) {
  std::map<std::uint32_t, std::uint32_t> count;
  for (const std::uint32_t p : *pixels)
    if (p >> 24) ++count[p];
  std::vector<std::pair<std::uint32_t, std::uint32_t>> all(count.begin(), count.end());
  struct Box {
    std::size_t from, to;
    std::uint32_t range = 0;
    int shift = 0;  // of the channel with that range
  };
  const auto measure = [&](std::size_t from, std::size_t to) {
    Box box{from, to};
    for (int shift = 0; shift < 32; shift += 8) {
      std::uint32_t low = 255, high = 0;
      for (std::size_t i = from; i < to; ++i) {
        const std::uint32_t v = (all[i].first >> shift) & 0xff;
        low = std::min(low, v);
        high = std::max(high, v);
      }
      if (high > low && high - low > box.range) box.range = high - low, box.shift = shift;
    }
    return box;
  };
  std::vector<Box> boxes;
  if (!all.empty()) boxes.push_back(measure(0, all.size()));
  while (!boxes.empty() && boxes.size() < most) {
    const auto widest = std::max_element(boxes.begin(), boxes.end(), [](const Box& a, const Box& b) {
      return a.range * (a.to - a.from) < b.range * (b.to - b.from);
    });
    const Box box = *widest;
    if (box.range == 0) break;  // each box is one colour
    const auto channel = [&](const auto& c) { return (c.first >> box.shift) & 0xff; };
    std::sort(all.begin() + static_cast<std::ptrdiff_t>(box.from), all.begin() + static_cast<std::ptrdiff_t>(box.to),
              [&](const auto& a, const auto& b) { return channel(a) < channel(b); });
    std::uint64_t half = 0, seen = 0;
    for (std::size_t i = box.from; i < box.to; ++i) half += all[i].second;
    std::size_t cut = box.from;
    while (cut + 1 < box.to && (seen += all[cut].second) * 2 < half) ++cut;
    *widest = measure(box.from, cut + 1 < box.to ? cut + 1 : cut);
    boxes.push_back(measure(cut + 1 < box.to ? cut + 1 : cut, box.to));
  }
  std::vector<std::uint32_t> palette(1, 0);
  std::map<std::uint32_t, std::uint32_t> made;
  for (const Box& box : boxes) {
    std::uint64_t sum[4] = {}, n = 0;
    for (std::size_t i = box.from; i < box.to; ++i) {
      for (int c = 0; c < 4; ++c) sum[c] += std::uint64_t{(all[i].first >> (c * 8)) & 0xff} * all[i].second;
      n += all[i].second;
    }
    std::uint32_t mean = 0;
    for (int c = 0; c < 4; ++c) mean |= static_cast<std::uint32_t>((sum[c] + n / 2) / n) << (c * 8);
    palette.push_back(mean);
    for (std::size_t i = box.from; i < box.to; ++i) made[all[i].first] = mean;
  }
  for (std::uint32_t& p : *pixels)
    p = (p >> 24) ? made[p] : 0;
  return palette;
}

struct Rt2Group {
  std::size_t header, count, entries;
};

bool rt2_group(const Bytes& file, std::string_view group, Rt2Group* out) {
  if (file.size() < 16 || std::memcmp(file.data(), "RT03", 4) != 0) return false;
  const std::size_t groups = get32(file.data() + 12);
  if (groups > (file.size() - 16) / 16) return false;
  for (std::size_t i = 0; i < groups; ++i) {
    const std::size_t at = 16 + i * 16, name = get32(file.data() + at);
    if (name + group.size() >= file.size()) continue;
    if (std::memcmp(file.data() + name, group.data(), group.size()) != 0 || file[name + group.size()] != 0) continue;
    *out = {at, get32(file.data() + at + 4), get32(file.data() + at + 8)};
    return out->entries <= file.size() && out->count <= (file.size() - out->entries) / 8;
  }
  return false;
}

std::string_view rt2_text(const Bytes& file, std::size_t at) {
  if (at >= file.size()) return {};
  const auto* p = reinterpret_cast<const char*>(file.data() + at);
  return {p, strnlen(p, file.size() - at)};
}

}  // namespace

bool palette_picture(const Bytes& like, const Image& image, Bytes* out, Image* shown) {
  if (like.size() < 0x40 || std::memcmp(like.data(), "3SXT", 4) != 0) return false;
  const auto word = [&](std::size_t at) { return at + 4 <= like.size() ? get32(like.data() + at) : 0u; };
  const std::size_t info = word(0x1c), data = word(info), size = word(info + 4), extent = word(info + 12),
                    palette = word(word(0x2c) + 4);
  const std::size_t width = extent & 0xffff, height = extent >> 16, stride = width <= 128 ? 128 : 256;
  // 8 bits a pixel, or 4 as the course maps of the menus have it (GE pixel formats 5 and 4).
  const bool four = ((word(info + 8) >> 8) & 0xff) == 4;
  const std::size_t row = four ? stride / 2 : stride, colours_in = four ? 16 : 256;
  if (width == 0 || height == 0 || width > stride || data + size > like.size() || size < row * ((height + 7) / 8 * 8) ||
      palette == 0 || palette + colours_in * 4 > like.size() || image.width == 0 || image.height == 0)
    return false;

  // Into the visible area, the shape kept, centred.
  const double scale = std::min(static_cast<double>(width) / image.width, static_cast<double>(height) / image.height);
  const std::size_t w = std::max<std::size_t>(1, static_cast<std::size_t>(image.width * scale)),
                    h = std::max<std::size_t>(1, static_cast<std::size_t>(image.height * scale));
  std::vector<std::uint32_t> pixels(width * height, 0);
  for (std::size_t y = 0; y < h; ++y)
    for (std::size_t x = 0; x < w; ++x) {
      // The mean of what the pixel covers, weighted by how opaque it is.
      const std::size_t x0 = x * image.width / w, x1 = std::max(x0 + 1, (x + 1) * image.width / w),
                        y0 = y * image.height / h, y1 = std::max(y0 + 1, (y + 1) * image.height / h);
      std::uint64_t r = 0, g = 0, b = 0, a = 0, n = 0;
      for (std::size_t sy = y0; sy < y1; ++sy)
        for (std::size_t sx = x0; sx < x1; ++sx, ++n) {
          const std::uint32_t p = image.rgba[sy * image.width + sx];
          const std::uint32_t pa = p >> 24;
          r += (p & 0xff) * pa;
          g += ((p >> 8) & 0xff) * pa;
          b += ((p >> 16) & 0xff) * pa;
          a += pa;
        }
      if (a == 0) continue;
      pixels[(y + (height - h) / 2) * width + x + (width - w) / 2] =
          static_cast<std::uint32_t>(r / a) | static_cast<std::uint32_t>(g / a) << 8 |
          static_cast<std::uint32_t>(b / a) << 16 | static_cast<std::uint32_t>(a / n) << 24;
    }

  const std::vector<std::uint32_t> colours = reduce(&pixels, colours_in - 1);

  *out = like;
  std::memset(out->data() + data, 0, size);
  std::memset(out->data() + palette, 0, colours_in * 4);
  for (std::size_t i = 0; i < colours.size(); ++i) put32(out->data() + palette + i * 4, colours[i]);
  for (std::size_t y = 0; y < height; ++y)
    for (std::size_t x = 0; x < width; ++x) {
      const std::uint32_t p = pixels[y * width + x];
      const auto index = static_cast<std::uint8_t>((p >> 24) ? std::find(colours.begin() + 1, colours.end(), p) - colours.begin() : 0);
      // Swizzled: blocks of 16 bytes by 8 rows.
      const std::size_t column = four ? x / 2 : x;
      std::uint8_t& byte = (*out)[data + (y / 8) * row * 8 + (column / 16) * 128 + (y % 8) * 16 + column % 16];
      byte = static_cast<std::uint8_t>(four ? byte | index << (x % 2 * 4) : index);
    }
  if (shown != nullptr) *shown = {static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height), std::move(pixels)};
  return true;
}

bool rt2_get(const Bytes& file, std::string_view group, std::string_view key, std::string* value) {
  Rt2Group g;
  if (!rt2_group(file, group, &g)) return false;
  for (std::size_t i = 0; i < g.count; ++i)
    if (rt2_text(file, get32(file.data() + g.entries + i * 8)) == key) {
      *value = rt2_text(file, get32(file.data() + g.entries + i * 8 + 4));
      return true;
    }
  return false;
}

bool rt2_set(const Bytes& file, std::string_view group,
             const std::vector<std::pair<std::string, std::string>>& values, Bytes* out) {
  Rt2Group g;
  if (!rt2_group(file, group, &g)) return false;
  *out = file;
  struct Entry {
    std::uint32_t key, value;
    std::string name;
  };
  std::vector<Entry> entries;
  for (std::size_t i = 0; i < g.count; ++i) {
    const std::uint32_t key = get32(file.data() + g.entries + i * 8);
    entries.push_back({key, get32(file.data() + g.entries + i * 8 + 4), std::string(rt2_text(file, key))});
  }
  const auto append = [&](std::string_view text) {
    out->resize((out->size() + 3) & ~std::size_t{3});
    const auto at = static_cast<std::uint32_t>(out->size());
    out->insert(out->end(), text.begin(), text.end());
    out->push_back(0);
    return at;
  };
  for (const auto& [key, value] : values) {
    // The keys are in byte order.
    auto at = std::lower_bound(entries.begin(), entries.end(), key,
                               [](const Entry& e, const std::string& k) { return e.name < k; });
    if (at == entries.end() || at->name != key) at = entries.insert(at, {append(key), 0, key});
    at->value = append(value);
  }
  out->resize((out->size() + 3) & ~std::size_t{3});
  const std::size_t table = out->size();
  out->resize(table + entries.size() * 8);
  for (std::size_t i = 0; i < entries.size(); ++i) {
    put32(out->data() + table + i * 8, entries[i].key);
    put32(out->data() + table + i * 8 + 4, entries[i].value);
  }
  put32(out->data() + g.header + 4, static_cast<std::uint32_t>(entries.size()));
  put32(out->data() + g.header + 8, static_cast<std::uint32_t>(table));
  return true;
}

static std::uint32_t id_hash(std::string_view id) {
  std::uint32_t h = 2166136261u;
  for (unsigned char c : id) h = (h ^ c) * 16777619u;
  return h;
}
std::uint32_t mod_car_number(std::string_view id) { return 0x4000u + id_hash(id) % 0xBF00u; }
std::uint32_t mod_brand_number(std::string_view id) { return kFirstNewMaker + id_hash(id) % kNewMakers; }

bool parse_content_patch(const Json& group, std::vector<ContentOp>* out, std::vector<TableError>* errors) {
  const Json* table = group.get("table");
  const Json* ops = group.get("ops");
  if (!table || !table->is_string() || !ops || !ops->is_array() ||
      (table->string != "car" && table->string != "model" && table->string != "maker" && table->string != "dealer")) {
    errors->push_back({"E_PATCH_FORMAT", "gt.content.v1 needs a table car, model, maker or dealer and a list of ops"});
    return false;
  }
  for (const auto& op : ops->array) {
    const Json* row = op.get("row");
    const Json* fields = op.get("fields");
    if (!row || !row->is_string() || row->string.empty() || !fields || !fields->is_object()) {
      errors->push_back({"E_PATCH_OP", "gt.content.v1 op needs a row and fields"});
      return false;
    }
    out->push_back({{}, table->string, row->string, fields->object, {}, {}});
  }
  return true;
}

Content apply_content(const std::vector<ContentOp>& ops, const SpecdbSchema& schema, const ContentFiles& files,
                      const std::map<std::string, std::uint32_t>& car_numbers,
                      const std::map<std::string, std::uint32_t>& brand_numbers) {
  Content result;
  auto& warnings = result.warnings;
  // A mod's last op of an id wins; ids are taken in byte order, so only which of two mods has a car or gives a brand
  // of one id depends on the order of the mods: the first.
  std::set<std::pair<std::string, std::string>> twice;  // mod, car already refused
  std::map<std::string, const ContentOp*> cars, makers;
  struct Change {
    const ContentOp *model = nullptr, *engine = nullptr, *any = nullptr;
  };
  std::map<std::string, Change> changes;  // of the game's cars: who gives one its model and who its engine
  std::map<std::string, std::vector<const ContentOp*>> dealers;
  for (const auto& op : ops) {
    if (op.kind == "car") {
      const auto [first, added] = cars.emplace(op.id, &op);
      if (added) continue;
      if (first->second->mod_id == op.mod_id)
        first->second = &op;
      else if (twice.insert({op.mod_id, op.id}).second)
        warnings.push_back("mod " + op.mod_id + ": car " + op.id + ": mod " + first->second->mod_id +
                           " has a car of this id already; only one of the two mods can be on");
    }
    else if (op.kind == "model") {
      Change& change = changes[op.id];
      change.any = &op;
      for (const auto& [name, last] : {std::pair{"model", &change.model}, std::pair{"engine", &change.engine}}) {
        if (field(op, name) == nullptr) continue;
        if (*last != nullptr && (*last)->mod_id != op.mod_id)
          warnings.push_back("mod " + op.mod_id + ": car " + op.id + ": its " + name + " is used, not that of mod " + (*last)->mod_id + ", which comes before it");
        *last = &op;  // the last mod wins
      }
    }
    else if (op.kind == "maker") {
      const auto [first, added] = makers.emplace(op.id, &op);
      if (!added && first->second->mod_id == op.mod_id) first->second = &op;
    }
    else dealers[op.id].push_back(&op);
  }
  if (cars.empty() && changes.empty() && makers.empty() && dealers.empty()) return result;

  Tables tables(files, &warnings);
  if (!tables.idi("GENERIC_CAR") || !tables.dbt("GENERIC_CAR") || !tables.idi("TUNER") || !tables.idi("MAKER"))
    return result;

  // Brands.
  struct Maker {
    std::uint8_t id, country;
    std::string name;
    int cars = 0;
  };
  std::map<std::string, Maker> new_makers;
  std::set<std::uint32_t> maker_numbers;
  for (const auto& [label, number] : brand_numbers)
    if (makers.count(label)) maker_numbers.insert(number);
  for (const auto& [label, op] : makers) {
    const std::string what = "mod " + op->mod_id + ": maker " + label;
    const std::string name = text_field(*op, "name"), country = text_field(*op, "country");
    const auto* c = std::find_if(std::begin(kCountries), std::end(kCountries), [&](const auto& p) { return country == p.first; });
    if (!valid_label(label, 24)) warnings.push_back(what + ": an id is 1 to 24 of a-z, 0-9 and _");
    else if (tables.key_of("TUNER", label) || tables.key_of("MAKER", label)) warnings.push_back(what + ": the game has this brand already");
    else if (name.empty() || name.size() > 40) warnings.push_back(what + ": a name of 1 to 40 bytes is needed");
    else if (c == std::end(kCountries)) warnings.push_back(what + ": unknown country " + country);
    else if (new_makers.size() >= kNewMakers) warnings.push_back(what + ": too many new brands");
    else {
      std::uint32_t number;
      if (const auto given = brand_numbers.find(label); given != brand_numbers.end()) {
        number = given->second;
      } else {
        number = mod_brand_number(label);
        for (std::uint32_t step = 1; step < kNewMakers && !maker_numbers.insert(number).second; ++step)
          number = kFirstNewMaker + (number + 1 - kFirstNewMaker) % kNewMakers;
      }
      new_makers[label] = {static_cast<std::uint8_t>(number), c->second, name};
    }
  }

  // Cars.
  std::unordered_set<std::uint32_t> numbers;
  for (const auto& row : tables.dbt("GENERIC_CAR")->rows) numbers.insert(row.key);
  std::map<std::uint32_t, std::string> taken;
  std::map<std::string, std::string> car_maker;  // new car -> brand it is sold as
  std::map<std::string, int> more_cars;          // brand -> cars added
  std::map<std::string, std::vector<std::pair<std::string, std::string>>> descriptions;  // language -> car, text
  std::map<std::string, std::map<std::string, std::string>> liveries;  // brand -> mod -> its painted cars
  PartsInfo parts;
  Engines engines(files, tables, result);
  std::map<std::string, std::string> file_names;  // of the cars' own models -> the game's
  struct Made {
    std::string game;  // the car of the game it comes from
    std::uint32_t number;
    bool painted;
    CarPictures pictures;
  };
  std::map<std::string, Made> made;
  // By their ids, but none before the one it is like. A ring of them ends where it began, and none of it can be made.
  std::vector<std::pair<std::string, const ContentOp*>> in_turn;
  std::set<std::string> placed;
  const std::function<void(const std::string&)> place = [&](const std::string& label) {
    const auto it = cars.find(label);
    if (it == cars.end() || !placed.insert(label).second) return;
    const std::string like = text_field(*it->second, "like");
    if (const std::size_t colon = like.find(':'); colon != std::string::npos) place(like.substr(colon + 1));
    in_turn.emplace_back(label, it->second);
  };
  for (const auto& [label, op] : cars) place(label);
  for (const auto& [label, op] : in_turn) {
    const std::string what = "mod " + op->mod_id + ": car " + label;
    const auto fail = [&](const std::string& why) { warnings.push_back(what + ": " + why); };
    const std::string wanted = text_field(*op, "like"), name = text_field(*op, "name"), maker = text_field(*op, "makerId");
    if (!valid_label(label, 32)) { fail("an id is 1 to 32 of a-z, 0-9 and _"); continue; }
    if (name.empty() || name.size() > 64) { fail("a name of 1 to 64 bytes is needed"); continue; }
    if (tables.key_of("GENERIC_CAR", label)) { fail("the game has a car of this id"); continue; }
    const std::string model = text_field(*op, "model");
    const bool painted = model.starts_with(kMade);
    if (painted && made_folder(*op, model).empty()) { fail("the launcher has not painted " + model + ", the car is left out"); continue; }
    // "<mod id>:<car id>" is a car of another mod.
    const std::size_t colon = wanted.find(':');
    const std::string like = wanted.substr(colon == std::string::npos ? 0 : colon + 1);
    const Made* other = nullptr;
    if (colon != std::string::npos) {
      const std::string of = wanted.substr(0, colon);
      const auto is_of = [&](const ContentOp& one) { return one.mod_id == of; };
      const auto theirs = cars.find(like);
      if (std::none_of(ops.begin(), ops.end(), is_of)) { fail("like: the mod " + of + " is not on, or has no cars"); continue; }
      if (theirs == cars.end() || theirs->second->mod_id != of) { fail("like: the mod " + of + " has no car " + like); continue; }
      const auto it = made.find(like);
      if (it == made.end()) { fail("like: the car " + wanted + " is not in the game"); continue; }
      if (it->second.painted) { fail("like: " + wanted + " is a painted car, take the one it was painted on"); continue; }
      other = &it->second;
    }
    const std::string& game = other != nullptr ? other->game : like;
    const std::optional<std::uint32_t> donor = other != nullptr ? other->number : tables.key_of("GENERIC_CAR", like);
    Bytes generic;
    if (!donor || (other == nullptr && *donor >= 0x4000) || !read_dbt_row(*tables.dbt("GENERIC_CAR"), *donor, &generic) || generic.size() < 25) {
      fail("like: the game has no car " + like);
      continue;
    }
    const auto given = car_numbers.find(label);
    const std::uint32_t number = given != car_numbers.end() ? given->second : mod_car_number(label);
    if (const auto it = taken.find(number); it != taken.end()) {
      fail("its number is that of the car " + it->second + "; give one of the two another id");
      continue;
    }
    if (!numbers.insert(number).second) { fail("its number is used already; give it another id"); continue; }

    // What the mod sets itself: "TABLE.field".
    std::map<std::string, Fields> own;
    bool sound = true;
    for (const auto& [k, v] : op->fields) {
      const std::size_t dot = k.find('.');
      if (dot == std::string::npos) continue;
      const std::string table = k.substr(0, dot);
      if (schema.tables.find(table) == schema.tables.end()) { fail("tables: there is no table " + table); sound = false; break; }
      own[table].push_back({k.substr(dot + 1), v});
    }
    if (!sound) continue;

    std::uint32_t price = 0, year = 0;
    if (whole_field(*op, "price", 0, 100000000, &price, &warnings, what)) put32(generic.data() + 8, price);
    if (whole_field(*op, "year", 1880, 2100, &year, &warnings, what)) put16(generic.data() + 12, static_cast<std::uint16_t>(year));
    if (!maker.empty()) {
      if (const auto it = new_makers.find(maker); it != new_makers.end()) {
        generic[18] = it->second.country;
        generic[19] = generic[20] = it->second.id;
      } else if (const auto tuner = tables.key_of("TUNER", maker)) {
        generic[20] = static_cast<std::uint8_t>(*tuner);
        if (const auto m = tables.key_of("MAKER", maker)) generic[19] = static_cast<std::uint8_t>(*m);
      } else {
        fail("makerId: there is no brand " + maker);
        continue;
      }
    }
    std::string error;
    if (!set_fields("GENERIC_CAR", schema, own["GENERIC_CAR"], &generic, &error)) { fail(error); continue; }
    own.erase("GENERIC_CAR");

    // Colours: every row of the donor, or the mod's own in rows like its first. Their model code names the donor's models.
    std::vector<Bytes> variations;
    if (DbtTable* t = tables.dbt("VARIATION")) {
      for (const auto& row : t->rows)
        if (row.key == *donor) variations.push_back(row.data);
    }
    std::vector<Colour> colours;
    StrTable* colour_names = nullptr;
    if (!read_colours(*op, &colours, &error)) { fail(error); continue; }
    if (!colours.empty() && !variations.empty()) {
      colour_names = tables.strings("UnistrDB");  // of all languages
      if (!colour_names || variations.front().size() < 24) { fail("the game's colour names cannot be read"); continue; }
      variations.assign(colours.size(), Bytes(variations.front()));
      for (std::size_t i = 0; i < colours.size(); ++i) {
        // Which colour, its name in Japanese and in the other languages, no flags, its dot.
        std::uint8_t* row = variations[i].data();
        const auto name_id = static_cast<std::uint32_t>(colour_names->strings.size() + i);
        put32(row + 4, static_cast<std::uint32_t>(i + 1));
        put32(row + 8, name_id);
        put32(row + 12, name_id);
        put32(row + 16, 0);
        put32(row + 20, colours[i].rgb);
      }
    }
    for (auto& v : variations) sound = sound && set_fields("VARIATION", schema, own["VARIATION"], &v, &error);
    if (!sound || variations.empty() || !tables.idi("VARIATION")) { fail(sound ? "the game has no colours of " + like : error); continue; }
    own.erase("VARIATION");

    // Without a sound of its own that can be made it keeps the one of the car it is like.
    if (field(*op, "engine") != nullptr)
      if (const auto sound = engines.make(*op, game, what)) {
        Json number_of_it;
        number_of_it.type = Json::Type::Number;
        number_of_it.number_is_uint = true;
        number_of_it.uint_value = *sound;
        number_of_it.number = *sound;
        own["ENGINE"].push_back({"engine_sound_id", std::move(number_of_it)});
      }

    // Parts of its own: a copy of the donor's part row with the mod's values, in a copy of the donor's parts list.
    std::uint64_t parts_code;
    std::memcpy(&parts_code, generic.data(), 8);
    Bytes list;
    std::vector<std::pair<std::uint64_t, std::uint64_t>> replaced;
    struct Part {
      std::string table;
      Bytes row;
    };
    std::vector<Part> new_parts;
    if (!own.empty()) {
      DbtTable* defaults = tables.dbt("DEFAULT_PARTS");
      if (!defaults || !tables.idi("DEFAULT_PARTS") || !read_dbt_row(*defaults, static_cast<std::uint32_t>(parts_code), &list)) {
        fail("its donor has no parts list");
        continue;
      }
      for (const auto& [table, fields] : own) {
        IdiTable* idi = tables.idi(table);
        DbtTable* t = tables.dbt(table);
        std::size_t at = list.size();
        if (idi)
          for (std::size_t i = 0; i + 8 <= list.size(); i += 8)
            if (get32(list.data() + i + 4) == idi->table_id && get32(list.data() + i) != 0xffffffffu) { at = i; break; }
        Bytes row;
        if (at == list.size() || !t || !read_dbt_row(*t, get32(list.data() + at), &row)) {
          error = "tables: " + like + " has no part in " + table;
          sound = false;
          break;
        }
        if (!(sound = set_fields(table, schema, fields, &row, &error))) break;
        std::uint64_t from, to = (std::uint64_t{idi->table_id} << 32) | (kPartRows + number);
        std::memcpy(&from, list.data() + at, 8);
        std::memcpy(list.data() + at, &to, 8);
        replaced.push_back({from, to});
        new_parts.push_back({table, std::move(row)});
      }
      if (!sound) { fail(error); continue; }
    }
    const auto parts_files = [&] { return files.name(kSpecdb + "PartsInfo.tbi") + " with " + files.name(kSpecdb + "PartsInfo.tbd"); };
    if (!parts.load(files)) { fail(parts_files() + " cannot be read"); continue; }
    if (!parts.add(*donor, number, replaced)) { fail(parts_files() + ": no parts of " + like); continue; }

    // Everything is there: write.
    if (colour_names) {  // before any other string of this car: the rows name them by place
      for (const auto& colour : colours) colour_names->strings.push_back(colour.name);
      tables.changed_strings("UnistrDB");
    }
    for (auto& part : new_parts) {
      tables.add_row(part.table, kPartRows + number, std::move(part.row));
      tables.add_name(part.table, "gtm_" + label, kPartRows + number);
    }
    if (!new_parts.empty()) {
      tables.add_row("DEFAULT_PARTS", kPartRows + number, std::move(list));
      tables.add_name("DEFAULT_PARTS", "df_gtm_" + label, kPartRows + number);
      const std::uint64_t code = (std::uint64_t{tables.idi("DEFAULT_PARTS")->table_id} << 32) | (kPartRows + number);
      std::memcpy(generic.data(), &code, 8);
    }
    tables.add_row("GENERIC_CAR", number, generic);
    tables.add_name("GENERIC_CAR", label, number);
    if (field(*op, "model") != nullptr) {
      std::vector<Bytes*> rows;
      for (auto& v : variations) rows.push_back(&v);
      name_model(*op, number, rows, tables, result, file_names);
    }
    for (auto& v : variations) tables.add_row("VARIATION", number, std::move(v));
    tables.add_name("VARIATION", label, number);
    for (const char* language : kNameLanguages) {
      const std::string table = std::string("CAR_NAME_") + language, strings = std::string(language) + "_StrDB";
      DbtTable* t = tables.dbt(table);
      Bytes row;
      if (!t || !tables.idi(table) || !read_dbt_row(*t, *donor, &row) || row.size() < 12) continue;
      StrTable* s = tables.strings(strings);
      if (!s) continue;
      const auto id = static_cast<std::uint32_t>(s->strings.size());
      const std::uint32_t donors = get32(row.data());
      s->strings.push_back(painted && donors < id ? s->strings[donors] + " · " + name : name);
      tables.changed_strings(strings);
      put32(row.data(), id);
      put32(row.data() + 4, id);
      put32(row.data() + 8, id);
      tables.add_row(table, number, std::move(row));
      tables.add_name(table, label, number);
    }
    CarPictures pictures{op->mod_id, label, game, {}, op->read_asset};
    for (auto& colour : colours) pictures.colours.push_back(std::move(colour.picture));
    if (other != nullptr) inherit_pictures(other->pictures, &pictures);
    result.pictures.push_back(pictures);
    // Description by car id: the donor's.
    for (const char* language : kTextLanguages) {
      const std::string path = std::string("description/gt5m/") + language + ".rt2";
      const Bytes* file = files.read(path);
      std::string text;
      Rt2Group group;
      if (file && rt2_get(*file, "CarDescription", game, &text)) descriptions[language].push_back({label, text});
      else if (file && !rt2_group(*file, "CarDescription", &group)) fail(files.name(path) + " cannot be read");
    }

    std::uint32_t tuner = generic[20];
    std::string brand = maker.empty() && other != nullptr ? car_maker[like] : maker;
    if (brand.empty())
      for (const auto& e : tables.idi("TUNER")->entries)
        if (e.row_key == tuner) brand = e.name;
    car_maker[label] = brand;
    if (painted) liveries[brand][op->mod_id] += (liveries[brand][op->mod_id].empty() ? "" : ",") + label;
    ++more_cars[brand];
    taken[number] = label;
    made.emplace(label, Made{game, number, painted, std::move(pictures)});
    result.cars.push_back({label, op->mod_id, number, 0, static_cast<std::uint32_t>(variations.size())});
  }
  // After the new cars: one that is like a changed car is like the game's.
  for (const auto& [label, change] : changes) {
    const auto number = tables.key_of("GENERIC_CAR", label);
    if (!number || *number >= 0x4000 || !engines.sound_of(label)) {
      warnings.push_back("mod " + change.any->mod_id + ": car " + label + ": the game has no such car");
      continue;
    }
    if (change.engine != nullptr)
      if (const auto sound = engines.make(*change.engine, label, "mod " + change.engine->mod_id + ": car " + label)) engines.set(label, *sound);
    if (DbtTable* t = tables.dbt("VARIATION"); t && change.model != nullptr) {
      std::vector<Bytes*> rows;
      for (DbtRow& row : t->rows)
        if (row.key == *number) rows.push_back(&row.data);
      name_model(*change.model, *number, rows, tables, result, file_names);
      t->dirty = true;
    }
  }
  // The position in the name list is what the garage's records go by.
  for (auto& car : result.cars) {
    const auto& entries = tables.idi("GENERIC_CAR")->entries;
    for (std::size_t i = 0; i < entries.size(); ++i)
      if (entries[i].name == car.label) car.index = static_cast<std::uint32_t>(i);
  }
  if (parts.dirty) {
    files.write(kSpecdb + "PartsInfo.tbi", parts.index);
    files.write(kSpecdb + "PartsInfo.tbd", parts.data);
  }
  tables.write();
  for (const auto& [language, values] : descriptions) {
    const std::string path = "description/gt5m/" + language + ".rt2";
    Bytes out;
    if (const Bytes* file = files.read(path); file && rt2_set(*file, "CarDescription", values, &out)) files.write(path, std::move(out));
  }

  // Brand names, logos and the maker list.
  std::vector<std::pair<std::string, std::string>> names;
  for (const auto& [label, maker] : new_makers) {
    names.push_back({label, maker.name});
    result.makers.push_back({label, maker.id, maker.name});
    const ContentOp& op = *makers[label];
    const std::string logo = text_field(op, "logo");
    Bytes png;
    Image image;
    if (logo.empty() || !op.read_asset || !op.read_asset(logo, &png) || !files.decode_png || !files.decode_png(png, &image)) {
      warnings.push_back("mod " + op.mod_id + ": maker " + label + ": logo: no PNG " + logo);
      continue;
    }
    for (const char* folder : {"piece_gt5m/tunner_logo_S/", "piece_gt5m/tunner_logo_M/"}) {
      const Bytes* like = files.read(folder + std::string("ac.img"));
      Bytes out;
      if (!like) continue;
      if (palette_picture(*like, image, &out)) files.write(folder + label + ".img", std::move(out));
      else warnings.push_back(files.name(folder + std::string("ac.img")) + ": no logo can be made from it for " + label);
    }
  }
  // The program's maker and tuner lists go up by number (maker_names.cpp appends these).
  std::sort(result.makers.begin(), result.makers.end(), [](const NewMaker& a, const NewMaker& b) { return a.id < b.id; });
  if (!names.empty())
    for (const char* language : kTextLanguages) {
      const std::string path = std::string("projects/gt5m/arcade/") + language + "/rtext.rt2";
      Bytes out;
      const Bytes* file = files.read(path);
      if (!file) continue;
      if (rt2_set(*file, "TunerName", names, &out)) files.write(path, std::move(out));
      else warnings.push_back(files.name(path) + " cannot be read, the new brands have no names there");
    }
  const std::string maker_list = "textdata/gt5m/makerlist.xml";
  if (const Bytes* file = files.read(maker_list); file && (!more_cars.empty() || !new_makers.empty())) {
    std::string xml(file->begin(), file->end());
    const auto count_cars = [&](const std::string& label, int count) {
      if (!count_maker(&xml, label, count))
        warnings.push_back(files.name(maker_list) + ": the entry of " + label + " cannot be read, the list is as it was there");
    };
    for (const auto& [label, maker] : new_makers)
      if (!more_cars.count(label)) count_cars(label, 0);
    for (const auto& [label, count] : more_cars) count_cars(label, count);
    files.write(maker_list, Bytes(xml.begin(), xml.end()));
  }

  // A livery is sold where its car is, though the mod says nothing of it; not more often than the mod's other cars.
  std::list<ContentOp> of_liveries;
  for (const auto& [maker, mods] : liveries)
    for (const auto& [mod, sold] : mods) {
      Json labels, days;
      labels.type = Json::Type::String;
      labels.string = sold;
      days.type = Json::Type::Number;
      days.number = dealers[maker].empty() ? 2 : 350;
      dealers[maker].push_back(&of_liveries.emplace_back(ContentOp{mod, "dealer", maker, {{"cars", labels}, {"everyDays", days}}, {}, {}}));
    }

  // Dealers: which cars, and on which of the rotation's days (two days each).
  std::map<std::string, std::pair<std::string, std::uint32_t>> blocks;  // brand -> cardata, step
  for (const auto& [maker, list] : dealers) {
    const std::string what = "mod " + list.front()->mod_id + ": dealer " + maker;
    if (!new_makers.count(maker) && !tables.key_of("TUNER", maker)) {
      warnings.push_back(what + ": there is no such brand");
      continue;
    }
    std::vector<std::string> sold;
    std::uint32_t every = 0;
    for (const ContentOp* op : list) {
      std::uint32_t days = 2;
      whole_field(*op, "everyDays", 1, 350, &days, &warnings, what);
      every = every == 0 ? days : std::min(every, days);
      std::vector<std::string> wanted;
      if (const Json* v = field(*op, "cars"); v && v->is_string()) {
        for (std::size_t from = 0; from < v->string.size();) {
          const std::size_t comma = std::min(v->string.find(',', from), v->string.size());
          wanted.push_back(v->string.substr(from, comma - from));
          from = comma + 1;
        }
      } else {
        for (const auto& car : result.cars)
          if (car.mod == op->mod_id && car_maker[car.label] == maker) wanted.push_back(car.label);
      }
      for (const auto& car : wanted) {
        if (!tables.key_of("GENERIC_CAR", car)) warnings.push_back(what + ": there is no car " + car);
        else if (std::find(sold.begin(), sold.end(), car) == sold.end()) sold.push_back(car);
      }
    }
    if (sold.empty()) {
      warnings.push_back(what + ": no cars to sell");
      continue;
    }
    std::string xml = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<CarData>\n";
    for (const auto& car : sold) xml += "\t<car code=\"" + car + "\"/>\n";
    xml += "</CarData>\n";
    const std::string data = maker + "_gtmod";
    files.write("textdata/gt5m/buy_car/cardata/" + data + ".xml", Bytes(xml.begin(), xml.end()));
    blocks[maker] = {data, std::max(1u, (every + 1) / 2)};
  }
  if (!blocks.empty())
    for (int type = 0; type < 8; ++type) {
      char path[64];
      std::snprintf(path, sizeof path, "textdata/gt5m/buy_car/carsetlist%03d.xml", type);
      const Bytes* file = files.read(path);
      if (!file) continue;
      const std::string xml(file->begin(), file->end());
      std::string out;
      std::size_t done = 0;
      std::uint32_t day = 0;
      for (std::size_t end = xml.find("</carsets>"); end != std::string::npos; end = xml.find("</carsets>", end + 1), ++day) {
        out += xml.substr(done, end - done);
        for (const auto& [maker, block] : blocks)
          if (day % block.second == 0) out += "\t<carset code=\"" + maker + "\" value=\"" + block.first + "\" />\n\t";
        done = end;
      }
      out += xml.substr(done);
      files.write(path, Bytes(out.begin(), out.end()));
    }
  return result;
}

}  // namespace gt::mod::tables
