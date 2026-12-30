// The races mods launch (gtts:launch).
#include "mod/api/gtts_host.hpp"
#include "mod/tables/course_park.hpp"
#include "mod/tables/courses.hpp"
#include "mod/track_scenery.hpp"

#include "mod/save_store.hpp"

#include "core/core.hpp"

#include <filesystem>
#include <optional>

namespace gt::mod {
namespace {

// [mod]: the id of a mod by its number, "" for none.
Value owner(HostContext&, std::span<const Value> args) {
  const std::int32_t* mod = arg(args, 0).integer();
  if (mod == nullptr || *mod < 0 || static_cast<std::size_t>(*mod) >= host_mods().size()) return std::string();
  return host_mods()[static_cast<std::size_t>(*mod)].id;
}

// courses.label(courseId): a mod's track is "<mod>:<track>" to mods and a label of ours to the game. "" when the track
// is not there; every other id is returned as it is.
Value course_label_of(HostContext&, std::span<const Value> args) {
  const std::string* id = arg(args, 0).text();
  if (id == nullptr) return std::string();
  return id->find(':') == std::string::npos ? *id : tables::label_of_course(*id);
}

// courses.id(label): the other way round.
Value course_id_of(HostContext&, std::span<const Value> args) {
  const std::string* label = arg(args, 0).text();
  if (label == nullptr) return std::string();
  const std::string id = tables::course_of_label(*label);
  return id.empty() ? *label : id;
}

// The names of saved courses that are not there, kept with the career: what is not saved is forgotten with it.
tables::ParkStore parked() {
  static const std::string kOwner(gt::save::kCareer), kKey = "track_save.";
  auto& store = gt::save::mod_store();
  return {[&store](const std::string& place) -> std::optional<std::string> {
            const std::string* json = store.get(kOwner, kKey + place);
            if (json == nullptr || json->size() < 2) return std::nullopt;
            return json->substr(1, json->size() - 2);
          },
          // Labels and numbers: nothing in them needs an escape.
          [&store](const std::string& place, const std::string& name) { store.set(kOwner, kKey + place, '"' + name + '"'); },
          [&store](const std::string& place) { store.erase(kOwner, kKey + place); }};
}

// courses.mend(place, label): the label to have in this place of the loaded career instead of `label`: the first course
// of the game while its track is gone, the track once it is back. "" when the label stands; so does "", an empty place.
Value course_mend(HostContext&, std::span<const Value> args) {
  const std::string *place = arg(args, 0).text(), *label = arg(args, 1).text();
  if (place == nullptr || label == nullptr || label->empty()) return std::string();
  const std::string now = tables::mend_course(parked(), *place, *label == "no such course" ? "" : *label, &tables::label_installed,
                                              tables::fallback_course().label);
  if (!now.empty()) gt::core::log_line("[tracks] saved " + *place + ": " + now + " in place of " + *label);
  return now;
}

// courses.menu_id(label): what the game's course menu calls the course courses.mend gave; it goes beside it in the career.
Value course_menu_id(HostContext&, std::span<const Value> args) {
  const std::string* label = arg(args, 0).text();
  if (label == nullptr) return std::string();
  const tables::CourseFallback first = tables::fallback_course();
  return *label == first.label ? first.id : tables::file_of_label(label->starts_with("r_") ? label->substr(2) : *label);
}

// courses.mend_calendar(calendar): the same for the runs on courses in the loaded career's diary. How many it changed.
Value course_mend_calendar(HostContext& c, std::span<const Value> args) {
  const GameObject* object = arg(args, 0).object();
  if (object == nullptr || c.engine == nullptr || object->address == 0) return std::int32_t(0);
  const std::uint32_t calendar = c.engine->load32(object->address + 0x14u);
  if (calendar == 0 || tables::fallback_row() == 0) return std::int32_t(0);
  const tables::ParkStore store = parked();
  int changed = 0;
  // rewrite/include/types/calendar.h: a ring of 100 events, a course run has the car at +0x10 and the course at +0x18.
  for (int i = 0; i < 100; ++i) {
    const std::uint32_t event = calendar + 0x14u + static_cast<std::uint32_t>(i) * 0x94u;
    if ((c.engine->load32(event + 0x04u) & 0xffu) != 3u) continue;
    const std::uint32_t row = c.engine->load32(event + 0x18u);
    const std::uint32_t now = tables::mend_run(store, i, c.engine->load32(event), row, &tables::row_installed, tables::fallback_row());
    if (now == row) continue;
    c.engine->write(event + 0x18u, &now, 4);
    ++changed;
  }
  if (changed != 0) gt::core::log_line("[tracks] saved diary: " + std::to_string(changed) + " runs mended");
  return std::int32_t(changed);
}

// tracks.prepare(courseId): the race page is opening; start putting its mod's track on the card before the game reads
// the course, so the start cutscene has it. False for a course of the game or a track that is not there.
Value track_prepare(HostContext&, std::span<const Value> args) {
  const std::string* id = arg(args, 0).text();
  if (id == nullptr || id->empty()) return false;
  const std::string label = id->find(':') != std::string::npos ? tables::label_of_course(*id) : *id;
  if (label.empty()) return false;
  const std::string file = tables::file_of_label(label);
  if (file.empty()) return false;
  prepare_track(file);
  return true;
}

// courses.refusal(label, language): why no race can start on a mod's track, as a sentence in the game's language; "" when
// one can.
Value course_refusal(HostContext&, std::span<const Value> args) {
  const std::string* label = arg(args, 0).text();
  const std::string* language = arg(args, 1).text();
  if (label == nullptr) return std::string();
  const platform::TrackRefusal why =
      tables::label_installed(*label) ? track_refusal(tables::file_of_label(*label)) : platform::TrackRefusal::NotInstalled;
  return std::string(why == platform::TrackRefusal::None ? "" : track_refusal_text(why, language != nullptr ? *language : "GB"));
}

// replay.saved(suffix): whether the player has a replay or a ghost of the course the game calls so in his saves (the
// folders of ReplayDataForLoad, SaveDataUtilPSP); with "", of any course.
Value replay_saved(HostContext&, std::span<const Value> args) {
  const std::string* suffix = arg(args, 0).text();
  if (suffix == nullptr) return false;
  std::error_code error;
  for (std::filesystem::directory_iterator it(gt::save::mod_store().dir(), error), end; !error && it != end; it.increment(error)) {
    const std::string name = it->path().filename().string();
    if (name.starts_with("UCES01245RPLY-F" + *suffix) || name.starts_with("UCES01245RPLY-B" + *suffix)) return true;
  }
  return false;
}

}  // namespace

void register_launch_host() {
  host_register("replay.saved", &replay_saved);
  host_register("courses.refusal", &course_refusal);
  host_register("tracks.prepare", &track_prepare);
  host_register("launch.owner", &owner);
  host_register("courses.label", &course_label_of);
  host_register("courses.id", &course_id_of);
  host_register("courses.mend", &course_mend);
  host_register("courses.menu_id", &course_menu_id);
  host_register("courses.mend_calendar", &course_mend_calendar);
}

}  // namespace gt::mod
