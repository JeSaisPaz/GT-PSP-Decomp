#include "mod/tables/content.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <climits>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <unordered_set>

#include "mod/tables/strdb.hpp"

namespace gt::mod::tables {
namespace {

using Bytes = std::vector<std::uint8_t>;

const std::string kSpecdb = "specdb/GT_PSP_JP2817/";
constexpr const char* kNameLanguages[] = {"american", "big5",     "british", "french", "german",
                                          "italian",  "japanese", "korean",  "spanish"};
constexpr const char* kTextLanguages[] = {"DE", "ES", "FR", "GB", "IT", "NL", "PT", "RU"};
// The program's country list (0x486aa4): the number GENERIC_CAR keeps.
constexpr std::pair<const char*, std::uint8_t> kCountries[] = {
    {"JP", 2}, {"US", 3}, {"GB", 4}, {"DE", 5}, {"FR", 6}, {"IT", 7},
    {"AU", 8}, {"KR", 9}, {"BE", 10}, {"NL", 11}, {"SE", 12}, {"ES", 13}};
// The program's maker list ends at 96 and its tuner list at 114; the bytes in GENERIC_CAR are unsigned.
constexpr std::uint32_t kFirstNewMaker = 128;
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

// The tables a content op changes: each parsed once, written back once.
class Tables {
 public:
  Tables(const ContentFiles& files, std::vector<std::string>* warnings) : files_(files), warnings_(warnings) {}

  DbtTable* dbt(const std::string& name) {
    auto it = dbt_.find(name);
    if (it != dbt_.end()) return &it->second;
    const Bytes* bytes = files_.read(kSpecdb + name + ".dbt");
    DbtTable table;
    std::vector<TableError> errors;
    if (bytes == nullptr) return missing(name);
    if (!parse_dbt(*bytes, &table, &errors)) return damaged(name + ".dbt", errors);
    return &dbt_.emplace(name, std::move(table)).first->second;
  }
  IdiTable* idi(const std::string& name) {
    auto it = idi_.find(name);
    if (it != idi_.end()) return &it->second;
    const Bytes* bytes = files_.read(kSpecdb + name + ".idi");
    IdiTable table;
    std::vector<TableError> errors;
    if (bytes == nullptr) return missing(name);
    if (!parse_idi(*bytes, &table, &errors)) return damaged(name + ".idi", errors);
    return &idi_.emplace(name, std::move(table)).first->second;
  }
  std::optional<std::uint32_t> key_of(const std::string& table, std::string_view name) {
    IdiTable* t = idi(table);
    return t ? idi_lookup_name(*t, name) : std::nullopt;
  }
  StrTable* strings(const std::string& name) {
    auto it = str_.find(name);
    if (it != str_.end()) return &it->second;
    const Bytes* bytes = files_.read(kSpecdb + name + ".sdb");
    StrTable table;
    std::vector<TableError> errors;
    if (bytes == nullptr) return nullptr;
    if (!parse_sdb(*bytes, &table, &errors)) return damaged(name + ".sdb", errors);
    return &str_.emplace(name, std::move(table)).first->second;
  }

  // Rows stay sorted by key, a new row after those of the same key.
  void add_row(const std::string& name, std::uint32_t key, Bytes data) {
    DbtTable* table = dbt(name);
    const auto at = std::upper_bound(table->rows.begin(), table->rows.end(), key,
                                     [](std::uint32_t k, const DbtRow& r) { return k < r.key; });
    table->rows.insert(at, DbtRow{key, std::move(data)});
    table->dirty = true;
  }
  // Names stay sorted by length, then by bytes: the game finds them by halving.
  void add_name(const std::string& table, const std::string& name, std::uint32_t key) {
    IdiTable* t = idi(table);
    const auto at = std::lower_bound(t->entries.begin(), t->entries.end(), name,
                                     [](const IdiEntry& e, const std::string& n) {
                                       return e.name.size() != n.size() ? e.name.size() < n.size() : e.name < n;
                                     });
    t->entries.insert(at, IdiEntry{name, key});
    dirty_idi_.insert(table);
  }
  void changed_strings(const std::string& name) { dirty_str_.insert(name); }

  void write() {
    for (auto& [name, table] : dbt_)
      if (table.dirty) files_.write(kSpecdb + name + ".dbt", encode_dbt(table));
    for (const auto& name : dirty_idi_) files_.write(kSpecdb + name + ".idi", encode_idi(idi_[name]));
    for (const auto& name : dirty_str_) {
      StrTable& table = str_[name];
      table.dirty = true;
      files_.write(kSpecdb + name + ".sdb", encode_sdb(table));
    }
  }

 private:
  std::nullptr_t missing(const std::string& table) {
    warnings_->push_back("table " + table + " cannot be read");
    return nullptr;
  }
  std::nullptr_t damaged(const std::string& file, const std::vector<TableError>& errors) {
    warnings_->push_back(files_.name(kSpecdb + file) + ": " + errors.front().message);
    return nullptr;
  }

  const ContentFiles& files_;
  std::vector<std::string>* warnings_;
  std::map<std::string, DbtTable> dbt_;
  std::map<std::string, IdiTable> idi_;
  std::map<std::string, StrTable> str_;
  std::set<std::string> dirty_idi_, dirty_str_;
};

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

// A maker's logo as one of the game's (piece_gt5m/tunner_logo_*): the game's own picture file with its pixels and
// palette replaced. 8 bits a pixel, swizzled; index 0 is clear.
bool make_logo(const Bytes& like, const Image& image, Bytes* out) {
  if (like.size() < 0x40 || std::memcmp(like.data(), "3SXT", 4) != 0) return false;
  const auto word = [&](std::size_t at) { return at + 4 <= like.size() ? get32(like.data() + at) : 0u; };
  const std::size_t info = word(0x1c), data = word(info), size = word(info + 4), extent = word(info + 12),
                    palette = word(word(0x2c) + 4);
  const std::size_t width = extent & 0xffff, height = extent >> 16, stride = width <= 128 ? 128 : 256;
  if (width == 0 || height == 0 || width > stride || data + size > like.size() || size < stride * ((height + 7) / 8 * 8) ||
      palette == 0 || palette + 1024 > like.size() || image.width == 0 || image.height == 0)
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

  // At most 255 colours: drop low bits until they fit.
  std::vector<std::uint32_t> colours;
  std::map<std::uint32_t, std::uint8_t> index;
  for (int drop = 0; drop < 8; ++drop) {
    const std::uint32_t keep = 0x01010101u * static_cast<std::uint8_t>(0xff << drop);
    index.clear();
    colours.assign(1, 0);
    for (std::uint32_t& p : pixels) {
      if ((p >> 24) == 0) continue;
      p &= keep;
      p |= (p >> (8 - drop)) & ~keep;  // so that white and opaque stay so
      if (index.emplace(p, static_cast<std::uint8_t>(colours.size())).second) colours.push_back(p);
      if (colours.size() > 256) break;
    }
    if (colours.size() <= 256) break;
  }
  if (colours.size() > 256) return false;

  *out = like;
  std::memset(out->data() + data, 0, size);
  std::memset(out->data() + palette, 0, 1024);
  for (std::size_t i = 0; i < colours.size(); ++i) put32(out->data() + palette + i * 4, colours[i]);
  for (std::size_t y = 0; y < height; ++y)
    for (std::size_t x = 0; x < width; ++x) {
      const std::uint32_t p = pixels[y * width + x];
      (*out)[data + (y / 8) * stride * 8 + (x / 16) * 128 + (y % 8) * 16 + x % 16] = (p >> 24) ? index[p] : 0;
    }
  return true;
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

std::uint32_t mod_car_number(std::string_view id) {
  std::uint32_t h = 2166136261u;
  for (unsigned char c : id) h = (h ^ c) * 16777619u;
  return 0x4000u + h % 0xBF00u;
}

bool parse_content_patch(const Json& group, std::vector<ContentOp>* out, std::vector<TableError>* errors) {
  const Json* table = group.get("table");
  const Json* ops = group.get("ops");
  if (!table || !table->is_string() || !ops || !ops->is_array() ||
      (table->string != "car" && table->string != "maker" && table->string != "dealer")) {
    errors->push_back({"E_PATCH_FORMAT", "gt.content.v1 needs a table car, maker or dealer and a list of ops"});
    return false;
  }
  for (const auto& op : ops->array) {
    const Json* row = op.get("row");
    const Json* fields = op.get("fields");
    if (!row || !row->is_string() || row->string.empty() || !fields || !fields->is_object()) {
      errors->push_back({"E_PATCH_OP", "gt.content.v1 op needs a row and fields"});
      return false;
    }
    out->push_back({{}, table->string, row->string, fields->object, {}});
  }
  return true;
}

Content apply_content(const std::vector<ContentOp>& ops, const SpecdbSchema& schema, const ContentFiles& files) {
  Content result;
  auto& warnings = result.warnings;
  // The last op of an id wins; ids are taken in byte order, so nothing depends on the order of the mods.
  std::map<std::string, const ContentOp*> cars, makers;
  std::map<std::string, std::vector<const ContentOp*>> dealers;
  for (const auto& op : ops) {
    if (op.kind == "car") cars[op.id] = &op;
    else if (op.kind == "maker") makers[op.id] = &op;
    else dealers[op.id].push_back(&op);
  }
  if (cars.empty() && makers.empty() && dealers.empty()) return result;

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
  for (const auto& [label, op] : makers) {
    const std::string what = "mod " + op->mod_id + ": maker " + label;
    const std::string name = text_field(*op, "name"), country = text_field(*op, "country");
    const auto* c = std::find_if(std::begin(kCountries), std::end(kCountries), [&](const auto& p) { return country == p.first; });
    if (!valid_label(label, 24)) warnings.push_back(what + ": an id is 1 to 24 of a-z, 0-9 and _");
    else if (tables.key_of("TUNER", label) || tables.key_of("MAKER", label)) warnings.push_back(what + ": the game has this brand already");
    else if (name.empty() || name.size() > 40) warnings.push_back(what + ": a name of 1 to 40 bytes is needed");
    else if (c == std::end(kCountries)) warnings.push_back(what + ": unknown country " + country);
    else if (new_makers.size() >= 256 - kFirstNewMaker) warnings.push_back(what + ": too many new brands");
    else
      new_makers[label] = {static_cast<std::uint8_t>(kFirstNewMaker + new_makers.size()), c->second, name};
  }

  // Cars.
  std::unordered_set<std::uint32_t> numbers;
  for (const auto& row : tables.dbt("GENERIC_CAR")->rows) numbers.insert(row.key);
  std::map<std::uint32_t, std::string> taken;
  std::map<std::string, std::string> car_maker;  // new car -> brand it is sold as
  std::map<std::string, int> more_cars;          // brand -> cars added
  std::map<std::string, std::vector<std::pair<std::string, std::string>>> descriptions;  // language -> car, text
  PartsInfo parts;
  for (const auto& [label, op] : cars) {
    const std::string what = "mod " + op->mod_id + ": car " + label;
    const auto fail = [&](const std::string& why) { warnings.push_back(what + ": " + why); };
    const std::string like = text_field(*op, "like"), name = text_field(*op, "name"), maker = text_field(*op, "makerId");
    if (!valid_label(label, 32)) { fail("an id is 1 to 32 of a-z, 0-9 and _"); continue; }
    if (name.empty() || name.size() > 64) { fail("a name of 1 to 64 bytes is needed"); continue; }
    if (tables.key_of("GENERIC_CAR", label)) { fail("the game has a car of this id"); continue; }
    const auto donor = tables.key_of("GENERIC_CAR", like);
    Bytes generic;
    if (!donor || *donor >= 0x4000 || !read_dbt_row(*tables.dbt("GENERIC_CAR"), *donor, &generic) || generic.size() < 25) {
      fail("like: the game has no car " + like);
      continue;
    }
    const std::uint32_t number = mod_car_number(label);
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

    // Colours: every row of the donor. Their model code names the donor's models.
    std::vector<Bytes> variations;
    if (DbtTable* t = tables.dbt("VARIATION")) {
      for (const auto& row : t->rows)
        if (row.key == *donor) variations.push_back(row.data);
    }
    for (auto& v : variations) sound = sound && set_fields("VARIATION", schema, own["VARIATION"], &v, &error);
    if (!sound || variations.empty() || !tables.idi("VARIATION")) { fail(sound ? "the game has no colours of " + like : error); continue; }
    own.erase("VARIATION");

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
      s->strings.push_back(name);
      tables.changed_strings(strings);
      put32(row.data(), id);
      put32(row.data() + 4, id);
      put32(row.data() + 8, id);
      tables.add_row(table, number, std::move(row));
      tables.add_name(table, label, number);
    }
    // Pictures and description by car id: the donor's.
    for (const char* folder : {"car/thumbnail/", "car/thumbnail_L/"})
      for (int i = 0; i < 32; ++i) {
        char suffix[8];
        std::snprintf(suffix, sizeof suffix, ".%02d", i);
        if (const Bytes* picture = files.read(folder + like + suffix)) files.write(folder + label + suffix, *picture);
      }
    for (const char* language : kTextLanguages) {
      const std::string path = std::string("description/gt5m/") + language + ".rt2";
      const Bytes* file = files.read(path);
      std::string text;
      Rt2Group group;
      if (file && rt2_get(*file, "CarDescription", like, &text)) descriptions[language].push_back({label, text});
      else if (file && !rt2_group(*file, "CarDescription", &group)) fail(files.name(path) + " cannot be read");
    }

    std::uint32_t tuner = generic[20];
    std::string brand = maker;
    if (brand.empty())
      for (const auto& e : tables.idi("TUNER")->entries)
        if (e.row_key == tuner) brand = e.name;
    car_maker[label] = brand;
    ++more_cars[brand];
    taken[number] = label;
    result.cars.push_back({label, op->mod_id, number, 0});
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
      if (make_logo(*like, image, &out)) files.write(folder + label + ".img", std::move(out));
      else warnings.push_back(files.name(folder + std::string("ac.img")) + ": no logo can be made from it for " + label);
    }
  }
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
