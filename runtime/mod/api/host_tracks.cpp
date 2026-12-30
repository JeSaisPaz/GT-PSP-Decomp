// Of mods' tracks, by the game's label of a layout: what a race on one must know (gtts:launch), and its times of day.
#include "mod/api/gtts_host.hpp"
#include "mod/api/race_track.hpp"
#include "mod/mod_texts.hpp"
#include "mod/tables/courses.hpp"

#include <cstdio>

namespace gt::mod {
namespace {

// The installed track `label` is a layout of, and which.
const tables::Course* track_of(const Value& label, std::size_t& layout) {
  const std::string* text = label.text();
  if (text == nullptr) return nullptr;
  for (const tables::Course& course : tables::courses())
    for (layout = 0; layout < 2; ++layout)
      if (!course.files[layout].empty() && tables::course_label(course.id, layout == 1) == *text) return &course;
  return nullptr;
}

// [label]: it goes from A to B, so that a race on it has one lap.
Value open_road(HostContext&, std::span<const Value> args) {
  std::size_t layout = 0;
  const tables::Course* course = track_of(arg(args, 0), layout);
  return course != nullptr && course->kind == "a_to_b";
}

// [label, language of the game]: the names of its times of day, the first being the one a race has without a choice.
// Empty for a course of the game.
Value times(HostContext&, std::span<const Value> args) {
  std::size_t layout = 0;
  Value::List out;
  const std::string* language = arg(args, 1).text();
  if (const tables::Course* course = track_of(arg(args, 0), layout))
    for (const tables::CourseTime& time : course->times) {
      const auto name = time.name.find(std::string(language_code(language != nullptr ? *language : "GB")));
      out.push_back(Value::Map{{"id", time.id}, {"name", (name != time.name.end() ? name : time.name.find("en"))->second}});
    }
  return out;
}

// [label, number of the time]: the next race on it has that time.
Value choose_time(HostContext&, std::span<const Value> args) {
  std::size_t layout = 0;
  const tables::Course* course = track_of(arg(args, 0), layout);
  const std::int32_t* time = arg(args, 1).integer();
  if (course == nullptr || time == nullptr || *time < 0 || static_cast<std::size_t>(*time) >= course->files[layout].size()) return false;
  if (course->times.size() > 1)
    std::fprintf(stderr, "[gtts] track time %s\n", course->times[static_cast<std::size_t>(*time)].id.c_str());
  return race::name_course(layout == 0 ? course->row : course->reverse_row, course->files[layout][static_cast<std::size_t>(*time)]);
}

}  // namespace

void register_tracks_host() {
  host_register("tracks.open", &open_road);
  host_register("tracks.times", &times);
  host_register("tracks.choose", &choose_time);
}

}  // namespace gt::mod
