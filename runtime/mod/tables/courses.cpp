#include "mod/tables/courses.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <set>

#include "mod/tables/game_tables.hpp"
#include "mod/tables/json.hpp"

namespace gt::mod::tables {
namespace {


constexpr std::size_t kMostJson = 64 * 1024, kMostName = 63, kMostTimes = 8;
// Row numbers of COURSE: far from the game's, and the sign bit clear for any code that reads them as int.
constexpr std::uint32_t kFirstRow = 0x70000000u, kRows = 0x0fffffffu;
constexpr std::uint32_t kFileNames = 36 * 36 * 36;  // "m" and three of 0-9 a-z
constexpr const char* kLayouts[2] = {"forward", "reverse"};

std::uint64_t hash64(std::string_view s) {
  std::uint64_t h = 14695981039346656037ull;
  for (const unsigned char c : s) h = (h ^ c) * 1099511628211ull;
  return h;
}

// [a-z][a-z0-9-]{1,39}
bool valid_part(std::string_view s) {
  return s.size() >= 2 && s.size() <= 40 && s[0] >= 'a' && s[0] <= 'z' &&
         std::all_of(s.begin(), s.end(), [](char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-'; });
}

bool plain_text(const std::string& s) {
  return !s.empty() && s.size() <= kMostName &&
         std::none_of(s.begin(), s.end(), [](char c) { return static_cast<unsigned char>(c) < 0x20 || c == 0x7f; });
}

bool read_names(const Json* v, std::map<std::string, std::string>* out) {
  if (v == nullptr || !v->is_object() || v->object.size() > 16) return false;
  for (const auto& [language, name] : v->object) {
    if (language.size() != 2 || !name.is_string() || !plain_text(name.string)) return false;
    (*out)[language] = name.string;
  }
  return out->count("en") != 0;
}

bool number_of(const Json& object, const char* key, double most, double* out) {
  const Json* v = object.get(key);
  if (v == nullptr || !v->is_number() || !(v->number >= 0 && v->number <= most)) return false;
  *out = v->number;
  return true;
}

// The fields track.json and the remembered record share.
bool read_fields(const Json& json, Course* out, std::string* why) {
  const auto bad = [&](const char* what) {
    *why = what;
    return false;
  };
  if (!read_names(json.get("name"), &out->name)) return bad("name: names by language, with \"en\", of 1 to 63 bytes");
  if (const Json* v = json.get("kind")) out->kind = v->as_string();
  if (out->kind != "circuit" && out->kind != "a_to_b") return bad("kind must be circuit or a_to_b");
  if (const Json* v = json.get("surface")) out->surface = v->as_string();
  if (out->surface != "tarmac" && out->surface != "dirt" && out->surface != "snow") return bad("surface must be tarmac, dirt or snow");
  if (!number_of(json, "length", 1e6, &out->length) || !number_of(json, "climb", 1e5, &out->climb)) return bad("length and climb must be metres");
  const Json* reverse = json.get("reverse");
  out->reverse = reverse != nullptr && reverse->is_bool() && reverse->boolean;
  const Json* key = json.get("road_key");
  out->road_key = key != nullptr ? key->as_string() : "";
  if (out->road_key.size() != 64 || out->road_key.find_first_not_of("0123456789abcdef") != std::string::npos)
    return bad("road_key must be 64 hex digits");
  const Json* times = json.get("times");
  if (times == nullptr || !times->is_array() || times->array.empty() || times->array.size() > kMostTimes) return bad("times: 1 to 8 are needed");
  for (const Json& one : times->array) {
    CourseTime time;
    const Json* id = one.get("id");
    time.id = id != nullptr ? id->as_string() : "";
    if (time.id != "t" + std::to_string(out->times.size())) return bad("times: ids are t0, t1 and so on");
    if (!read_names(one.get("name"), &time.name)) return bad("times: every one needs a name");
    out->times.push_back(std::move(time));
  }
  return true;
}

bool parse(const std::string& text, Json* out, std::string* why) {
  if (text.size() > kMostJson) {
    *why = "larger than 64 KiB";
    return false;
  }
  if (!JsonParser(text).parse(out, why)) return false;
  if (!out->is_object()) *why = "not an object";
  return out->is_object();
}

std::string json_string(std::string_view s) {
  std::string out = "\"";
  for (const char c : s) {
    if (c == '"' || c == '\\') out += '\\';
    out += c;  // names have no control characters (plain_text)
  }
  return out + "\"";
}
std::string names_json(const std::map<std::string, std::string>& names) {
  std::string out = "{";
  for (const auto& [language, name] : names) out += (out.size() > 1 ? "," : "") + json_string(language) + ":" + json_string(name);
  return out + "}";
}

std::string file_name(std::uint32_t n) {
  constexpr char kDigits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
  return {'m', kDigits[n / 1296 % 36], kDigits[n / 36 % 36], kDigits[n % 36]};
}

const std::string& in(const std::map<std::string, std::string>& names, const char* language) {
  const auto it = names.find(language);
  return it != names.end() ? it->second : names.at("en");
}

std::string xml_text(std::string_view s) {
  std::string out;
  for (const char c : s)
    if (c == '&') out += "&amp;";
    else if (c == '<') out += "&lt;";
    else if (c == '>') out += "&gt;";
    else if (c == '"') out += "&quot;";
    else out += c;
  return out;
}

// The course of the game a track's row is made from: it has the right surface.
std::string donor_of(const std::string& surface, bool reverse) {
  const char* label = surface == "dirt" ? "yosemite_dirt_ps2" : surface == "snow" ? "nursnow_ps2" : "20r60r_ps2";
  return std::string(reverse ? "r_" : "") + label;
}

struct Language {
  const char* folder;  // of rtext.rt2
  const char* code;    // of the names
  const char* gone;    // behind the name of a track that is not installed
};
constexpr Language kLanguages[] = {
    {"DE", "de", " (nicht installiert)"}, {"ES", "es", " (no instalado)"},  {"FR", "fr", " (non installé)"},
    {"GB", "en", " (not installed)"},     {"IT", "it", " (non installato)"}, {"NL", "nl", " (niet geïnstalleerd)"},
    {"PT", "pt", " (não instalado)"},     {"RU", "ru", " (не установлена)"}};

std::vector<Course> g_courses;
CourseFallback g_fallback;
std::uint32_t g_fallback_row = 0;

// The first course of the game's list, with its row. Called once against the base tables before any track is added.
void remember_fallback(Tables& tables, const std::string& list) {
  g_fallback = {"20r60r", "20r60r_ps2"};
  const std::string tag = "<course ";
  if (const std::size_t at = list.find(tag); at != std::string::npos) {
    const std::size_t end = list.find('>', at);
    const std::string head = list.substr(at, end == std::string::npos ? std::string::npos : end - at);
    const auto attr = [&](const char* name) {
      const std::string key = std::string(" ") + name + "=\"";
      const std::size_t p = head.find(key);
      if (p == std::string::npos) return std::string();
      const std::size_t q = head.find('"', p + key.size());
      return q == std::string::npos ? std::string() : head.substr(p + key.size(), q - p - key.size());
    };
    const std::string id = attr("id"), code = attr("code");
    if (!id.empty() && !code.empty()) g_fallback = {id, code};
  }
  if (const auto key = tables.key_of("COURSE", g_fallback.label)) g_fallback_row = *key;
}

}  // namespace

bool valid_course_id(std::string_view id) {
  const std::size_t colon = id.find(':');
  return colon != std::string_view::npos && valid_part(id.substr(0, colon)) && valid_part(id.substr(colon + 1));
}

std::string course_label(std::string_view id, bool reverse) {
  char label[40];
  std::snprintf(label, sizeof label, "%sgtb_track_%016llx", reverse ? "r_" : "", static_cast<unsigned long long>(hash64(id)));
  return label;
}

bool read_course(const std::string& text, std::string_view id, Course* out, std::string* why) {
  Json json;
  if (!parse(text, &json, why)) return false;
  const Json* format = json.get("format");
  if (format == nullptr || !format->is_number() || format->number != 1) {
    *why = "format must be 1";
    return false;
  }
  const Json* named = json.get("id");
  if (named == nullptr || named->as_string() != id || !valid_course_id(id)) {
    *why = "id must be " + std::string(id);
    return false;
  }
  *out = {};
  out->id = id;
  return read_fields(json, out, why);
}

std::string course_record(const Course& course) {
  char numbers[160];
  std::snprintf(numbers, sizeof numbers, "{\"row\":%u,\"reverseRow\":%u,\"length\":%.1f,\"climb\":%.1f,\"reverse\":%s", course.row,
                course.reverse_row, course.length, course.climb, course.reverse ? "true" : "false");
  std::string out = numbers;
  out += ",\"kind\":" + json_string(course.kind) + ",\"surface\":" + json_string(course.surface) + ",\"road_key\":" + json_string(course.road_key) +
         ",\"name\":" + names_json(course.name) + ",\"times\":[";
  for (std::size_t i = 0; i < course.times.size(); ++i)
    out += std::string(i ? "," : "") + "{\"id\":" + json_string(course.times[i].id) + ",\"name\":" + names_json(course.times[i].name) + "}";
  return out + "]}";
}

bool course_from_record(std::string_view id, const std::string& text, Course* out) {
  Json json;
  std::string why;
  if (!valid_course_id(id) || !parse(text, &json, &why)) return false;
  *out = {};
  out->id = id;
  double row = 0, reverse_row = 0;
  if (!read_fields(json, out, &why) || !number_of(json, "row", 4294967294.0, &row) ||
      !number_of(json, "reverseRow", 4294967294.0, &reverse_row))
    return false;
  out->row = static_cast<std::uint32_t>(row);
  out->reverse_row = static_cast<std::uint32_t>(reverse_row);
  return out->row >= kFirstRow && (!out->reverse || out->reverse_row >= kFirstRow);
}

std::vector<Course> join_courses(std::vector<Course> installed, const std::vector<Course>& known) {
  std::set<std::uint32_t> taken;
  for (const Course& course : known) {
    taken.insert(course.row);
    if (course.reverse_row != 0) taken.insert(course.reverse_row);
  }
  std::map<std::string, Course> all;
  for (const Course& course : known) all[course.id] = course;
  for (Course& course : installed) {
    if (const auto it = all.find(course.id); it != all.end()) {
      course.row = it->second.row;
      course.reverse_row = it->second.reverse_row;
    }
    all[course.id] = std::move(course);
  }
  const auto number = [&](const std::string& name) {
    auto n = static_cast<std::uint32_t>(hash64(name) % kRows);
    while (!taken.insert(kFirstRow + n).second) n = (n + 1) % kRows;
    return kFirstRow + n;
  };
  std::vector<Course> out;
  std::set<std::uint32_t> names;
  for (auto& [id, course] : all) {
    if (course.row == 0) course.row = number(id);
    if (course.reverse && course.reverse_row == 0) course.reverse_row = number("r_" + id);
    course.files = {};
    for (std::size_t layout = 0; !course.folder.empty() && layout < (course.reverse ? 2u : 1u); ++layout)
      for (const CourseTime& time : course.times) {
        auto n = static_cast<std::uint32_t>(hash64(course_label(id, layout == 1) + "/" + time.id) % kFileNames);
        while (!names.insert(n).second) n = (n + 1) % kFileNames;
        course.files[layout].push_back(file_name(n));
      }
    out.push_back(std::move(course));
    if (out.size() == kMaxCourses) break;
  }
  return out;
}

// Whether the folder has every file the game will ask for.
bool complete_course(const Course& course, std::string* missing) {
  std::vector<std::string> wanted = {"map.png"};
  for (std::size_t layout = 0; layout < (course.reverse ? 2u : 1u); ++layout) {
    const std::string at = std::string(kLayouts[layout]) + "/";
    for (const char* file : {"course.ad", "course.cam", "course.cinf", "map.bin", "map.img"}) wanted.push_back(at + file);
    for (const CourseTime& time : course.times)
      for (const char* kind : {".pack", ".envptr"}) wanted.push_back(at + time.id + kind);
  }
  for (const std::string& file : wanted) {
    std::error_code error;
    // Far above what the maker writes: the game could not hold more, and it is read into memory whole.
    if (!std::filesystem::is_regular_file(course.folder / file, error) ||
        std::filesystem::file_size(course.folder / file, error) > 32u << 20) {
      *missing = file;
      return false;
    }
  }
  return true;
}

std::uint32_t read_be(const Bytes& b, std::size_t at) {
  return std::uint32_t{b[at]} << 24 | std::uint32_t{b[at + 1]} << 16 | std::uint32_t{b[at + 2]} << 8 | b[at + 3];
}
void write_be(Bytes& b, std::size_t at, std::uint32_t v) {
  b[at] = static_cast<std::uint8_t>(v >> 24), b[at + 1] = static_cast<std::uint8_t>(v >> 16),
      b[at + 2] = static_cast<std::uint8_t>(v >> 8), b[at + 3] = static_cast<std::uint8_t>(v);
}

// Adds named pictures to a page package ("3bpg"), where the game's menus look up their image_path pictures: the Track
// Selection tiles and the replay list take no other place. False when `file` is not such a package.
bool gpb_add(Bytes* file, const std::vector<std::pair<std::string, Bytes>>& add) {
  const Bytes& b = *file;
  if (b.size() < 0x20 || std::memcmp(b.data(), "3bpg", 4) != 0) return false;
  const std::uint32_t count = read_be(b, 0x0c), table = read_be(b, 0x10), names = read_be(b, 0x14), data = read_be(b, 0x18);
  if (table != 0x20 || names != table + count * 16 || names > b.size() || data > b.size() || data < names || count > 0xffffu)
    return false;
  std::vector<std::pair<std::string, Bytes>> entries;
  entries.reserve(count + add.size());
  for (std::uint32_t i = 0; i < count; ++i) {
    const std::size_t at = table + i * 16;
    const std::uint32_t no = read_be(b, at), at_data = read_be(b, at + 4), size = read_be(b, at + 8);
    if (no < names || no >= b.size() || at_data < data || size > b.size() || at_data > b.size() - size) return false;
    const auto end = std::find(b.begin() + static_cast<std::ptrdiff_t>(no), b.end(), std::uint8_t{0});
    if (end == b.end()) return false;
    entries.emplace_back(std::string(b.begin() + static_cast<std::ptrdiff_t>(no), end),
                         Bytes(b.begin() + static_cast<std::ptrdiff_t>(at_data), b.begin() + static_cast<std::ptrdiff_t>(at_data + size)));
  }
  for (const auto& [name, bytes] : add) {
    const bool there = std::any_of(entries.begin(), entries.end(), [&](const auto& entry) { return entry.first == name; });
    if (!there) entries.emplace_back(name, bytes);
  }
  // The game finds a picture by binary search over the name table.
  std::sort(entries.begin(), entries.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
  const auto align = [](std::size_t n) { return (n + 127) / 128 * 128; };
  const std::size_t names_at = 0x20 + entries.size() * 16;
  std::size_t names_end = names_at;
  for (const auto& entry : entries) names_end += entry.first.size() + 1;
  const std::size_t data_at = align(names_end);
  Bytes out(data_at, 0);
  std::memcpy(out.data(), "3bpg", 4);
  write_be(out, 0x08, 0x20);
  write_be(out, 0x0c, static_cast<std::uint32_t>(entries.size()));
  write_be(out, 0x10, 0x20);
  write_be(out, 0x14, static_cast<std::uint32_t>(names_at));
  write_be(out, 0x18, static_cast<std::uint32_t>(data_at));
  std::size_t name = names_at, offset = data_at;
  for (std::size_t i = 0; i < entries.size(); ++i) {
    const auto& [text, bytes] = entries[i];
    write_be(out, 0x20 + i * 16, static_cast<std::uint32_t>(name));
    write_be(out, 0x20 + i * 16 + 4, static_cast<std::uint32_t>(offset));
    write_be(out, 0x20 + i * 16 + 8, static_cast<std::uint32_t>(bytes.size()));
    std::copy(text.begin(), text.end(), out.begin() + static_cast<std::ptrdiff_t>(name));
    name += text.size() + 1;
    out.resize(offset + bytes.size());
    if (!bytes.empty()) std::memcpy(out.data() + offset, bytes.data(), bytes.size());
    offset += align(bytes.size());
    out.resize(offset);
  }
  *file = std::move(out);
  return true;
}

// A dark face for the layout screen's photo when a track has no image.png of its own; not the map, which the layout
// screen already draws over it.
Image plain_photo() {
  Image image{160, 128, std::vector<std::uint32_t>(160 * 128)};
  for (std::size_t y = 0; y < 128; ++y) {
    const std::size_t down = y * 255 / 127;
    const std::uint32_t r = 36 - 20 * down / 255, g = 44 - 26 * down / 255, b = 54 - 34 * down / 255;
    for (std::size_t x = 0; x < 160; ++x) image.rgba[y * 160 + x] = 0xff000000u | b << 16 | g << 8 | r;
  }
  return image;
}

// A chequered badge for the logo places when a track has no logo.png: not the map again.
Image badge_mark() {
  Image image{68, 40, std::vector<std::uint32_t>(68 * 40, 0)};
  for (std::size_t y = 4; y < 36; ++y)
    for (std::size_t x = 10; x < 58; ++x) {
      const bool white = ((x - 10) / 8 + (y - 4) / 8) % 2 == 0;
      const std::uint32_t v = white ? 235 : 45;
      image.rgba[y * 68 + x] = 0xff000000u | v << 16 | v << 8 | v;
    }
  return image;
}

std::vector<CourseFile> add_courses(const std::vector<Course>& courses, const ContentFiles& files,
                                    std::vector<std::string>* warnings) {
  std::vector<CourseFile> made;
  if (courses.empty()) return made;
  Tables tables(files, warnings);
  const std::string list_path = "textdata/gt5m/courselist.xml";
  const Bytes* list_file = files.read(list_path);
  if (!tables.idi("COURSE") || !tables.dbt("COURSE") || !tables.strings("UnistrDB") || list_file == nullptr) {
    warnings->push_back("the game's list of courses cannot be read; no track of a mod is there");
    return made;
  }
  std::string list(list_file->begin(), list_file->end());
  remember_fallback(tables, list);
  // By rtext folder: CourseName values.
  std::map<std::string, std::vector<std::pair<std::string, std::string>>> names;
  std::set<std::string> labels;

  const auto copy = [&](const std::string& from, const std::string& to) {
    if (const Bytes* bytes = files.read(from)) files.write(to, Bytes(*bytes));
  };
  // One of a track's menu pictures from its own png (`own`), or from `fallback` when the track has none: the map uses
  // map.png, the layout's photo image.png, its badge logo.png. The map is never put in the other places, or the layout
  // screen would show the same track three times.
  const auto picture = [&](const Course& course, const char* folder, const std::string& logo, const char* own,
                           const Image* fallback, Bytes* made_bytes) {
    const Bytes* like = files.read(std::string("piece_gt5m/") + folder + "/autumn.img");
    Image image;
    bool have = false;
    if (own != nullptr) {
      std::ifstream in(course.folder / own, std::ios::binary);
      if (in) {
        const Bytes png{std::istreambuf_iterator<char>(in), {}};
        have = files.decode_png && files.decode_png(png, &image);
      }
    }
    if (!have && fallback != nullptr) image = *fallback, have = true;
    Bytes out;
    if (like && have && palette_picture(*like, image, &out)) {
      files.write(std::string("piece_gt5m/") + folder + "/" + logo + ".img", out);
      if (made_bytes != nullptr) *made_bytes = std::move(out);
    } else {
      warnings->push_back("track " + course.id + ": no picture can be made for " + folder);
    }
  };
  const Image photo = plain_photo(), badge = badge_mark();

  for (const Course& course : courses) {
    const bool installed = !course.folder.empty();
    const std::size_t layouts = course.reverse ? 2 : 1;
    // All or nothing: what the rows are made from is looked at first.
    std::array<Bytes, 2> rows;
    std::array<std::string, 2> label;
    bool sound = true;
    for (std::size_t i = 0; i < layouts; ++i) {
      label[i] = course_label(course.id, i == 1);
      const auto donor = tables.key_of("COURSE", donor_of(course.surface, i == 1));
      sound = sound && donor && read_dbt_row(*tables.dbt("COURSE"), *donor, &rows[i]) && rows[i].size() >= 22 &&
              !tables.key_of("COURSE", label[i]);
    }
    if (!sound || !labels.insert(label[0]).second) {
      warnings->push_back("track " + course.id + ": the game's tables have no place for it");
      continue;
    }
    StrTable* strings = tables.strings("UnistrDB");
    const auto add_string = [&](const std::string& text) {
      strings->strings.push_back(text);
      tables.changed_strings("UnistrDB");
      return static_cast<std::uint32_t>(strings->strings.size() - 1);
    };
    const std::string english = course.name.at("en") + (installed ? "" : " (not installed)");
    const std::uint32_t name_ja = add_string(installed ? in(course.name, "ja") : english), name_en = add_string(english);
    std::string shown;  // the file name of the first layout: courselist's id and logo
    for (std::size_t layout = 0; layout < layouts; ++layout) {
      std::uint8_t* row = rows[layout].data();
      if (installed) {
        for (std::size_t time = 0; time < course.times.size(); ++time) {
          const std::string& name = course.files[layout][time];
          const std::filesystem::path from = course.folder / kLayouts[layout];
          for (const char* ending : {".ad", ".cam", ".cinf"})
            made.push_back({"crs/" + name + ending, from / (std::string("course") + ending)});
          made.push_back({"crs/" + name + "x", from / (course.times[time].id + ".pack"), course.track, static_cast<std::uint32_t>(time)});
          made.push_back({"crs/" + name + ".envptr", from / (course.times[time].id + ".envptr")});
          if (time == 0) {
            const std::uint32_t code_text = add_string(name);
            std::memcpy(row, &code_text, 4);
            if (layout == 0) shown = name;
          }
        }
        for (const char* ending : {"bin", "img"})
          made.push_back({"piece_gt5m/course_map_race/" + label[layout] + "." + ending,
                          course.folder / kLayouts[layout] / (std::string("map.") + ending)});
      } else {
        for (const char* ending : {".bin", ".img"})
          copy("piece_gt5m/course_map_race/" + donor_of(course.surface, layout == 1) + ending,
               "piece_gt5m/course_map_race/" + label[layout] + ending);
      }
      std::memcpy(row + 4, &name_ja, 4);
      std::memcpy(row + 8, &name_en, 4);
      row[20] = course.surface == "dirt" ? 2 : course.surface == "snow" ? 3 : 0;
      const std::uint32_t key = layout == 0 ? course.row : course.reverse_row;
      tables.add_row("COURSE", key, std::move(rows[layout]));
      tables.add_name("COURSE", label[layout], key);
    }
    for (const Language& language : kLanguages) {
      const std::string name = in(course.name, language.code) + (installed ? "" : language.gone);
      names[language.folder].push_back({label[0], name});
      if (course.reverse) names[language.folder].push_back({label[1], name});
    }
    std::string logo = "20r60r";
    if (installed) {
      logo = shown;
      Bytes map_small, badge_small;
      picture(course, "course_map_menu", logo, "map.png", nullptr, nullptr);
      picture(course, "course_map_menu_S", logo, "map.png", nullptr, &map_small);
      picture(course, "course_image", logo, "image.png", &photo, nullptr);
      picture(course, "course_logo_S", logo, "logo.png", &badge, nullptr);
      picture(course, "course_logo_SS", logo, "logo.png", &badge, &badge_small);
      // The Track Selection tiles and the replay list read the map and the badge from the page's .gpb, not from the
      // piece_gt5m files.
      if (!map_small.empty()) {
        std::vector<std::pair<std::string, Bytes>> add;
        add.emplace_back("image/piece_gt5m/course_map_menu_S/" + shown + ".png", std::move(map_small));
        if (!badge_small.empty()) add.emplace_back("image/piece_gt5m/course_logo_SS/" + logo + ".png", std::move(badge_small));
        for (const Language& language : kLanguages)
          for (const char* page : {"CourseRoot.gpb", "ReplayRoot.gpb"}) {
            const std::string path = std::string("projects/gt5m/arcade/") + language.folder + "/" + page;
            const Bytes* file = files.read(path);
            if (file == nullptr) continue;
            Bytes patched = *file;
            if (gpb_add(&patched, add))
              files.write(path, std::move(patched));
            else
              warnings->push_back("track " + course.id + ": the pictures cannot be added to " + path);
          }
      }
    }
    const char* category = !installed                                                ? kGoneCategory
                           : course.surface != "tarmac"                               ? "snow_dirt"
                           : course.kind == "a_to_b"                                  ? "nature"
                                                                                      : "circuit";
    char numbers[96];
    std::snprintf(numbers, sizeof numbers, "length=\"%.1f\" elevation=\"%.1f\"", course.length, course.climb);
    // The id goes into the save's course_id, 16 bytes there.
    const std::string entry = "\t<course id=\"" + (installed ? shown : std::string("gone")) + "\" code=\"" + label[0] +
                              "\" menu_name=\"" + xml_text(english) + "\" has_reverse=\"" + (course.reverse ? "true" : "false") +
                              "\" category=\"" + category + "\" " + numbers + " logo=\"" + logo + "\"/>\n";
    if (const std::size_t end = list.rfind("</CourseData>"); end != std::string::npos) list.insert(end, entry);
  }
  tables.write();
  files.write(list_path, Bytes(list.begin(), list.end()));
  for (const auto& [language, values] : names)
    for (const char* project : {"arcade", "detail", "race", "ranking"}) {
      const std::string path = std::string("projects/gt5m/") + project + "/" + language + "/rtext.rt2";
      Bytes out;
      if (const Bytes* file = files.read(path); file && rt2_set(*file, "CourseName", values, &out)) files.write(path, std::move(out));
    }
  return made;
}

void set_courses(std::vector<Course> courses) { g_courses = std::move(courses); }
const std::vector<Course>& courses() { return g_courses; }

std::string label_of_course(std::string_view id) {
  const std::size_t colon = id.find(':');
  if (colon == std::string_view::npos) return "";
  const bool reverse = id.substr(colon + 1).starts_with("r_");
  const std::string plain = std::string(id.substr(0, colon + 1)) + std::string(id.substr(colon + (reverse ? 3 : 1)));
  for (const Course& course : g_courses)
    if (course.id == plain && !course.folder.empty() && (!reverse || course.reverse)) return course_label(plain, reverse);
  return "";
}

std::string course_of_label(std::string_view label) {
  const bool reverse = label.starts_with("r_");
  const std::string_view plain = label.substr(reverse ? 2 : 0);
  if (!plain.starts_with("gtb_track_")) return "";
  for (const Course& course : g_courses)
    if (course_label(course.id, false) == plain) {
      const std::size_t colon = course.id.find(':');
      return reverse ? course.id.substr(0, colon + 1) + "r_" + course.id.substr(colon + 1) : course.id;
    }
  return "";
}

std::string file_of_label(std::string_view label) {
  for (const Course& course : g_courses)
    for (std::size_t layout = 0; layout < 2; ++layout)
      if (!course.files[layout].empty() && course_label(course.id, layout == 1) == label) return course.files[layout][0];
  return "";
}

CourseFallback fallback_course() { return g_fallback; }
std::uint32_t fallback_row() { return g_fallback_row; }

bool label_installed(std::string_view label) {
  if (label.empty() || label == "no such course") return false;
  const bool reverse = label.starts_with("r_");
  const std::string_view plain = label.substr(reverse ? 2 : 0);
  if (!plain.starts_with("gtb_track_")) return true;  // a course of the game
  for (const Course& course : g_courses)
    if (course_label(course.id, false) == plain) return !course.folder.empty() && (!reverse || course.reverse);
  return false;
}

bool row_installed(std::uint32_t row) {
  if (row == 0 || row == 0xffffffffu) return false;
  if (row < kFirstRow) return true;  // game's own row
  for (const Course& course : g_courses)
    if ((course.row == row || course.reverse_row == row) && !course.folder.empty()) return true;
  return false;
}

}  // namespace gt::mod::tables
