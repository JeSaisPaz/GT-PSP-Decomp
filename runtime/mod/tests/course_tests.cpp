// Race tracks of mods in the game's tables (tables/courses.cpp), against small made-up tables of the game.
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "mod/tables/course_park.hpp"
#include "mod/tables/courses.hpp"
#include "mod/tables/specdb.hpp"
#include "mod/tables/strdb.hpp"

static int g_failures = 0;
#define CHECK(cond)                                                         \
  do {                                                                      \
    if (!(cond)) {                                                          \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                                         \
    }                                                                       \
  } while (0)

using namespace gt::mod::tables;
namespace fs = std::filesystem;
using Bytes = std::vector<std::uint8_t>;

namespace {

const std::string kKey(64, 'a');
const std::string kDb = "specdb/GT_PSP_JP2817/";
const std::vector<std::string> kDisc = {"20r60r_ps2",      "nursnow_ps2",   "r_20r60r_ps2",       "r_nursnow_ps2",
                                        "yosemite_dirt_ps2", "r_yosemite_dirt_ps2", "yosemite_dirt_short_ps2"};

std::string json_of(const std::string& id, const std::string& extra = "") {
  return "{\"format\":1,\"id\":\"" + id +
         "\",\"name\":{\"en\":\"Hill <Ring> & Co\",\"de\":\"Berg\"},\"length\":2100.5,\"climb\":14,\"reverse\":true,\"road_key\":\"" +
         kKey + "\",\"times\":[{\"id\":\"t0\",\"name\":{\"en\":\"Day\"}},{\"id\":\"t1\",\"name\":{\"en\":\"Night\"}}]" + extra + "}";
}

// The game's tables: seven courses with the labels the tracks are made from.
struct Game {
  std::map<std::string, Bytes> files;
  Game() {
    DbtTable rows;
    rows.row_size = 26;
    IdiTable names;
    names.table_id = 0x22;
    StrTable strings;
    strings.strings = {"c041", "name"};
    std::uint32_t key = 1;
    for (const std::string& label : kDisc) {
      Bytes row(26, 0);
      row[4] = row[8] = 1;
      row[20] = label.find("dirt") != std::string::npos ? 2 : label.find("snow") != std::string::npos ? 3 : 0;
      row[21] = 16;
      rows.rows.push_back({key, row});
      names.entries.push_back({label, key});
      ++key;
    }
    std::sort(names.entries.begin(), names.entries.end(), [](const IdiEntry& a, const IdiEntry& b) {
      return a.name.size() != b.name.size() ? a.name.size() < b.name.size() : a.name < b.name;
    });
    files[kDb + "COURSE.dbt"] = encode_dbt(rows);
    files[kDb + "COURSE.idi"] = encode_idi(names);
    files[kDb + "UnistrDB.sdb"] = encode_sdb(strings);
    const std::string list = "<CourseData>\n\t<course id=\"20r60r\" code=\"20r60r_ps2\"/>\n</CourseData>\n";
    files["textdata/gt5m/courselist.xml"] = Bytes(list.begin(), list.end());
    files["piece_gt5m/course_map_race/20r60r_ps2.bin"] = {1, 2, 3};
  }
  std::vector<std::string> warnings;
  std::vector<CourseFile> add(const std::vector<Course>& courses) {
    ContentFiles io;
    io.read = [this](const std::string& path) -> const Bytes* {
      const auto it = files.find(path);
      return it == files.end() ? nullptr : &it->second;
    };
    io.write = [this](const std::string& path, Bytes bytes) { files[path] = std::move(bytes); };
    io.name = [](const std::string& path) { return path; };
    return add_courses(courses, io, &warnings);
  }
  std::string list() const {
    const Bytes& b = files.at("textdata/gt5m/courselist.xml");
    return {b.begin(), b.end()};
  }
  struct Row {
    std::uint32_t key = 0;
    std::string file, name;
    int condition = -1;
  };
  Row row(const std::string& label) const {
    DbtTable t;
    IdiTable i;
    StrTable s;
    std::vector<TableError> errors;
    parse_dbt(files.at(kDb + "COURSE.dbt"), &t, &errors);
    parse_idi(files.at(kDb + "COURSE.idi"), &i, &errors);
    parse_sdb(files.at(kDb + "UnistrDB.sdb"), &s, &errors);
    Row out;
    Bytes data;
    const auto key = idi_lookup_name(i, label);
    if (!key || !read_dbt_row(t, *key, &data)) return out;
    std::uint32_t file, name;
    std::memcpy(&file, data.data(), 4);
    std::memcpy(&name, data.data() + 8, 4);
    return {*key, s.strings.at(file), s.strings.at(name), data[20]};
  }
};

Course made(const std::string& id, const fs::path& folder, const std::string& extra = "") {
  Course course;
  std::string why;
  CHECK(read_course(json_of(id, extra), id, &course, &why));
  course.folder = folder;
  return course;
}

void reading() {
  Course course;
  std::string why;
  CHECK(read_course(json_of("mod-a:hills"), "mod-a:hills", &course, &why));
  CHECK(course.name.at("de") == "Berg" && course.length == 2100.5 && course.reverse && course.times.size() == 2);
  // The folder was looked up for another track than the file says.
  CHECK(!read_course(json_of("mod-a:hills"), "mod-b:hills", &course, &why));
  const std::string good = json_of("mod-a:hills");
  const auto with = [&](const std::string& from, const std::string& to) {
    std::string bad = good;
    bad.replace(bad.find(from), from.size(), to);
    return read_course(bad, "mod-a:hills", &course, &why);
  };
  CHECK(!with("\"format\":1", "\"format\":2"));
  CHECK(!with("Hill <Ring> & Co", std::string(64, 'x')));
  CHECK(!with("Hill <Ring> & Co", "a\\nb"));
  CHECK(!with("\"en\":\"Hill", "\"fr\":\"Hill"));
  CHECK(!with("\"id\":\"t1\"", "\"id\":\"../x\""));  // a time's id is a file name
  CHECK(!with(kKey, "abc"));
  CHECK(!with("\"length\":2100.5", "\"length\":-1"));
  CHECK(!read_course("[", "mod-a:hills", &course, &why));
  CHECK(!read_course(json_of("mod-a:hills", ",\"x\":\"" + std::string(70000, 'x') + "\""), "mod-a:hills", &course, &why));
  CHECK(!valid_course_id("mod:r_hills") && !valid_course_id("mod:../a") && !valid_course_id("hills"));
}

void numbers() {
  const auto two = join_courses({made("mod-b:hills", "x"), made("mod-a:hills", "x")}, {});
  const auto again = join_courses({made("mod-a:hills", "x")}, {});
  CHECK(two.size() == 2 && two[0].id == "mod-a:hills");
  // By the name alone, whatever else is installed.
  CHECK(two[0].row == again[0].row && two[0].reverse_row == again[0].reverse_row);
  CHECK(std::set<std::uint32_t>({two[0].row, two[0].reverse_row, two[1].row, two[1].reverse_row}).size() == 4);
  CHECK(two[0].row < 0x80000000u && two[0].row >= 0x70000000u);
  CHECK(course_label("mod-a:hills", false).size() >= 26);
  CHECK(course_label("mod-a:hills", false) != course_label("mod-b:hills", false));

  // What is remembered comes back as it was, numbers included.
  Course back;
  CHECK(course_from_record("mod-a:hills", course_record(two[0]), &back));
  CHECK(back.row == two[0].row && back.reverse_row == two[0].reverse_row && back.name == two[0].name && back.folder.empty());
  CHECK(!course_from_record("mod-a:hills", "{\"row\":1}", &back));
  // A number once given stays, though another would be given today.
  Course old = back;
  old.row = 0x70000005;
  CHECK(join_courses({made("mod-a:hills", "x")}, {old})[0].row == 0x70000005);
  CHECK(join_courses({}, {old})[0].folder.empty());
}

void tables() {
  Game game;
  const auto courses = join_courses({made("mod-a:hills", "made-a"), made("mod-b:hills", "made-b", ",\"surface\":\"dirt\"")}, {});
  const auto files = game.add(courses);
  const std::string a = course_label("mod-a:hills", false), b = course_label("mod-b:hills", false);
  const auto row = game.row(a), reversed = game.row("r_" + a), dirt = game.row(b);
  CHECK(row.key == courses[0].row && row.condition == 0 && row.name == "Hill <Ring> & Co");
  CHECK(row.file.size() == 4 && row.file[0] == 'm' && reversed.file != row.file && reversed.key == courses[0].reverse_row);
  CHECK(dirt.condition == 2 && dirt.file != row.file);
  // The game's own courses keep their rows.
  CHECK(game.row("20r60r_ps2").file == "c041" && game.row("20r60r_ps2").key == 1);
  const std::string list = game.list();
  CHECK(list.find("code=\"" + a + "\"") != std::string::npos);
  CHECK(list.find("menu_name=\"Hill &lt;Ring&gt; &amp; Co\"") != std::string::npos);
  CHECK(list.find("category=\"snow_dirt\"") != std::string::npos);
  CHECK(list.find("id=\"" + row.file + "\"") != std::string::npos);
  // Every file of both layouts and both times, each once.
  std::set<std::string> paths;
  for (const auto& f : files) CHECK(paths.insert(f.path).second);
  CHECK(paths.count("crs/" + row.file + "x") && paths.count("crs/" + row.file + ".ad") && paths.count("crs/" + reversed.file + ".envptr"));
  CHECK(paths.count("piece_gt5m/course_map_race/r_" + a + ".img"));
  CHECK(files.size() == 2 * (2 * 2 * 5 + 2 * 2));
  const auto pack = std::find_if(files.begin(), files.end(), [&](const auto& f) { return f.path == "crs/" + row.file + "x"; });
  CHECK(pack != files.end() && pack->source == fs::path("made-a/forward/t0.pack"));

  // The same again gives the same: saves and ghosts name these.
  Game second;
  second.add(courses);
  CHECK(second.row(a).file == row.file && second.row(a).key == row.key);
}

void gone() {
  Game game;
  const auto first = join_courses({made("mod-a:hills", "made-a")}, {});
  Course known;
  CHECK(course_from_record("mod-a:hills", course_record(first[0]), &known));
  const auto courses = join_courses({}, {known});
  const auto files = game.add(courses);
  CHECK(files.empty());
  const std::string label = course_label("mod-a:hills", false);
  // The row the save names is there, with a course of the game behind it.
  CHECK(game.row(label).key == first[0].row && game.row(label).file == "c041");
  CHECK(game.row(label).name == "Hill <Ring> & Co (not installed)");
  CHECK(game.row("r_" + label).key == first[0].reverse_row);
  CHECK(game.list().find("category=\"gone\"") != std::string::npos && game.list().find("id=\"gone\"") != std::string::npos);
  CHECK(game.files.at("piece_gt5m/course_map_race/" + label + ".bin") == Bytes({1, 2, 3}));
  set_courses(courses);
  CHECK(label_of_course("mod-a:hills").empty());  // no race on it
  CHECK(course_of_label(label) == "mod-a:hills" && course_of_label("r_" + label) == "mod-a:r_hills");
  set_courses(first);
  CHECK(label_of_course("mod-a:hills") == label && label_of_course("mod-a:r_hills") == "r_" + label);
  // The renderer is told of the same files the game is.
  Game installed;
  installed.add(first);
  CHECK(file_of_label(label) == installed.row(label).file && file_of_label("r_" + label) == installed.row("r_" + label).file);
  CHECK(file_of_label("20r60r_ps2").empty());
  CHECK(label_of_course("mod-b:hills").empty() && course_of_label("20r60r_ps2").empty());
  set_courses({});
}

void completeness() {
  const fs::path dir = fs::temp_directory_path() / "gt-course-tests";
  fs::remove_all(dir);
  Course course = made("mod-a:hills", dir);
  course.reverse = false;
  std::string missing;
  CHECK(!complete_course(course, &missing));
  for (const char* file : {"map.png", "forward/course.ad", "forward/course.cam", "forward/course.cinf", "forward/map.bin",
                           "forward/map.img", "forward/t0.pack", "forward/t0.envptr", "forward/t1.pack", "forward/t1.envptr"}) {
    fs::create_directories((dir / file).parent_path());
    std::ofstream(dir / file) << "x";
  }
  CHECK(complete_course(course, &missing));
  fs::remove(dir / "forward/t1.envptr");
  CHECK(!complete_course(course, &missing) && missing == "forward/t1.envptr");
  course.reverse = true;
  CHECK(!complete_course(course, &missing));
  fs::remove_all(dir);
}

// The course maps of the menus have 4 bits a pixel: two pixels in a byte, the left one low.
void map_picture() {
  Bytes like(0x150 + 64 * 8 + 64, 0);
  const auto put = [&](std::size_t at, std::uint32_t v) { std::memcpy(&like[at], &v, 4); };
  std::memcpy(like.data(), "3SXT", 4);
  put(0x1c, 0x40);                  // the image's description
  put(0x40, 0x150);                 // its pixels,
  put(0x44, 64 * 8);                // their bytes,
  put(0x48, 0x01010408);            // 4 bits a pixel,
  put(0x4c, 8 << 16 | 40);          // 40 by 8
  put(0x2c, 0x60);                  // the palette's description
  put(0x64, 0x150 + 64 * 8);
  Image image{40, 8, std::vector<std::uint32_t>(40 * 8, 0)};
  image.rgba[1] = 0xff0000ffu;      // one red dot at x 1
  image.rgba[33] = 0xff00ff00u;     // one green one at x 33: the second block of 32
  Bytes out;
  CHECK(palette_picture(like, image, &out));
  std::uint32_t first = 0, second = 0;
  std::memcpy(&first, out.data() + 0x150 + 64 * 8 + 4 * (out[0x150] >> 4), 4);
  std::memcpy(&second, out.data() + 0x150 + 64 * 8 + 4 * (out[0x150 + 128] >> 4), 4);
  CHECK((out[0x150] & 15) == 0 && first != 0 && second != 0 && first != second);
  CHECK(std::count_if(out.begin() + 0x150, out.begin() + 0x150 + 64 * 8, [](std::uint8_t b) { return b != 0; }) == 2);
}

}  // namespace

// A saved choice of a track that is gone, and comes back.
void saved_choices() {
  std::map<std::string, std::string> kept;
  const ParkStore store{[&](const std::string& k) { return kept.contains(k) ? std::optional(kept.at(k)) : std::nullopt; },
                        [&](const std::string& k, const std::string& v) { kept[k] = v; }, [&](const std::string& k) { kept.erase(k); }};
  bool there = true;
  const auto installed = [&](const std::string& label) { return !label.empty() && (label != "track" || there); };
  const auto mend = [&](const std::string& now) { return mend_course(store, "course", now, installed, "first"); };
  CHECK(mend("track").empty() && mend("first").empty() && kept.empty());
  there = false;
  CHECK(mend("track") == "first" && kept.at("course") == "track");
  CHECK(mend("first").empty() && kept.at("course") == "track");  // the next starts without it
  there = true;
  CHECK(mend("first") == "track" && kept.empty());
  // Another course chosen in between stays.
  there = false;
  CHECK(mend("track") == "first" && mend("other").empty() && kept.empty());
  there = true;
  CHECK(mend("first").empty());
  // A row that nothing knows any more: the first course, and nothing to keep.
  CHECK(mend("") == "first" && kept.empty());

  // The diary: the run gets its track back, a later run in the same place of the ring keeps its own.
  const auto row_there = [&](std::uint32_t row) { return row != 70000 || there; };
  const auto run = [&](std::uint32_t day, std::uint32_t row) { return mend_run(store, 7, day, row, row_there, 1); };
  there = false;
  CHECK(run(12, 70000) == 1 && run(12, 1) == 1);
  there = true;
  CHECK(run(12, 1) == 70000 && kept.empty());
  there = false;
  CHECK(run(12, 70000) == 1);
  there = true;
  CHECK(run(40, 1) == 1 && kept.empty());
}

int main() {
  saved_choices();
  map_picture();
  reading();
  numbers();
  tables();
  gone();
  completeness();
  if (g_failures) std::fprintf(stderr, "%d failures\n", g_failures);
  return g_failures ? 1 : 0;
}
