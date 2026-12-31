// The scenery of mods' tracks: which .gttrack file a course of the game has, and that it is on the graphics card before a
// race begins. The game reads a course's files in a thread of its own (race_hooks.c); that thread waits here, behind the
// game's loading picture, and when it ends the card gets its memory back.
#pragma once

#include "platform/gpu_ge.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <string_view>

namespace gt::ge {
class HdTextures;
}

namespace gt::mod {

struct TrackScenery {
  std::filesystem::path file, light;  // gt.track.v1; what rust/trackmake made of the time's sky
  std::uint32_t time = 0;             // of day, by its number in the file
};
// The course whose files the game calls `course` ("m001") has this scenery. Its pack holds the mark that stands for it.
void set_track_scenery(const std::string& course, TrackScenery scenery);
// Reads the track and starts putting it on the card while the race page is open, before the game reads the course.
void prepare_track(const std::string& course);

// The HD tracks store, asked for each course's textures before the race reads them.
void set_track_textures(gt::ge::HdTextures* textures);

// Who draws it (GpuGe). Without one there is no race on such a course.
struct TrackRenderer {
  std::function<void(std::shared_ptr<const platform::TrackModel>)> set;  // null: none
  std::function<platform::TrackState(std::string*)> state;
  std::function<platform::TrackRefusal(const gt::track::Table&)> refusal;  // why the card cannot show it
};
void set_track_renderer(TrackRenderer renderer);

// Why no race can start on a course; None on every course of the game. And that as a sentence for the player in the game's
// language, as its scripts name it ("GB", "FR", ...).
platform::TrackRefusal track_refusal(const std::string& course);
std::string_view track_refusal_text(platform::TrackRefusal why, std::string_view language);

// While a mod's track is there: the cars on it are marked, those of the game too, and how dark it is, 0 to 1.
bool track_shown();
float track_night();

// The game's side: GT_TRACK_... of race_hooks.h. track_files() is what GT_TRACK_FILES asks.
bool track_files(std::string_view files, std::uint32_t holder);
std::uint32_t track_hook(std::uint32_t point, std::uint32_t a, std::uint32_t b);

}  // namespace gt::mod
