// Race tracks of mods in the game's tables: a course row, a label, names, an entry of courselist.xml and the menu's
// pictures, made at the start from the folders the launcher made of each track (--tracks-dir), against the player's
// own disc.
//
// A track is named from outside as "<mod id>:<track id>", in reverse "<mod id>:r_<track id>". Its label and its row
// numbers come from that name alone, so the save, ghosts and replays keep meaning the same track at every start.
// What a start has once seen is remembered beside the save ("@tracks"): a track that is gone keeps its row, under its
// own name and "not installed", with the files of a course of the game behind it. So the save never names a course
// that is not there, and nothing in it has to be changed.
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "mod/tables/content.hpp"

namespace gt::mod::tables {

// The owner of the remembered tracks in the mods' save store (save_store.hpp), the key being the outside name.
inline constexpr const char* kCourseOwner = "@tracks";
// The category of a track that is not installed in courselist.xml: no tab of the course menu has it.
inline constexpr const char* kGoneCategory = "gone";
inline constexpr std::size_t kMaxCourses = 256;

struct CourseTime {
  std::string id;  // "t0", "t1", ...; the first is the one a race has without asking
  std::map<std::string, std::string> name;
};

struct Course {
  std::string id;                           // "<mod>:<track>"
  std::map<std::string, std::string> name;  // by language, "en" is there
  std::string kind = "circuit";             // or "a_to_b"
  std::string surface = "tarmac";           // or "dirt", "snow"
  std::string road_key;                     // 64 hex digits
  double length = 0, climb = 0;             // metres
  bool reverse = false;
  std::vector<CourseTime> times;
  std::filesystem::path folder;  // of the made files; empty: not installed
  std::filesystem::path track;   // the .gttrack our renderer draws it from
  std::uint32_t row = 0, reverse_row = 0;
  // Of an installed track: the file names (crs/<name>x, .ad and so on) of each layout at each time of day.
  std::array<std::vector<std::string>, 2> files{};
};

// "<mod>:<track>", both of the form ^[a-z][a-z0-9-]{1,39}$.
bool valid_course_id(std::string_view id);
// The game's label of a track: 26 characters or more, behind all of the game's own, so the player's records stay in
// their places. "r_" in front for the reverse layout.
std::string course_label(std::string_view id, bool reverse);
// The track.json of a made folder. `id` is the name the folder was looked up by; the file must say the same.
bool read_course(const std::string& json, std::string_view id, Course* out, std::string* why);
// What is remembered of a track, and back. The folder is not part of it.
std::string course_record(const Course& course);
bool course_from_record(std::string_view id, const std::string& json, Course* out);

// Whether the folder of a track has every file the game will ask for.
bool complete_course(const Course& course, std::string* missing);

// The tracks of one start: `installed` with those only `known` (not installed), each with its row numbers and file
// names, sorted by name. A remembered track keeps its numbers.
std::vector<Course> join_courses(std::vector<Course> installed, const std::vector<Course>& known);

// A file of a track: what the game calls it in its volume, and where it lies on the PC.
struct CourseFile {
  std::string path;
  std::filesystem::path source;
  // Of a pack: what our renderer draws with it (mod/track_scenery.hpp), at which time of day by its number.
  std::filesystem::path track{};
  std::uint32_t time = 0;
};

// Puts `courses` into the game's tables. A track that cannot be put there is named in `warnings` and left out.
std::vector<CourseFile> add_courses(const std::vector<Course>& courses, const ContentFiles& files,
                                    std::vector<std::string>* warnings);

// What the running game has of them, for the library's names.
void set_courses(std::vector<Course> courses);
const std::vector<Course>& courses();
// "<mod>:r_<track>" -> "r_gtb_track_..."; "" when it names no installed track.
std::string label_of_course(std::string_view id);
// The other way round, for every track the tables have; "" when `label` is a course of the game.
std::string course_of_label(std::string_view label);
// The file name of the installed layout `label` is, at its first time of day; "" for any other label.
std::string file_of_label(std::string_view label);

// The first course of the game, read from its list of courses; and whether a course label names an installed course.
struct CourseFallback {
  std::string id;     // the game's id in courselist.xml ("apricot")
  std::string label;  // its label in SpecDB ("apricot_ps2")
};
CourseFallback fallback_course();
bool label_installed(std::string_view label);
// A row of COURSE: the game's own rows, or a row of a mod's track that is installed now.
bool row_installed(std::uint32_t row);
// The row of the first course of the game; 0 when it has none.
std::uint32_t fallback_row();

}  // namespace gt::mod::tables
