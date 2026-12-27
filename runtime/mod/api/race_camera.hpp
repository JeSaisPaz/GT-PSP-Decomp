// gtts:camera: the game's own cameras on a car, or one of a mod's own anywhere, during a race and its replay.
//
// The game moves all its cameras once a frame and then shows what the chosen one sees. A view is that choice, held
// against the player's camera button; a shot is written over the chosen camera after it has moved (race_hooks.c),
// so the frame after the shot is taken back is the game's own again.
#pragma once

#include <cstdint>
#include <optional>
#include <string>

namespace gt::mod::race {

struct View {
  int type = 0, mount = 0;  // the game's CameraType and the place on the car
  int car = 0;              // as in race_physics.hpp
  bool operator==(const View&) const = default;
};
struct Shot {
  float x, y, z, look_x, look_y, look_z;  // metres, y is up
  std::optional<float> fov;               // height of the picture, degrees
  float roll = 0;                         // degrees
};

// What mod `mod` wants to see; the last one wins, and the one before is back when it resets. Returns the mod it was
// taken from, -1 for none.
int set_view(int mod, const View& view);
int set_shot(int mod, const Shot& shot);
void reset_camera(int mod);
void leave_camera();
void up_of(const Shot& shot, float up[3]);  // which way is up in the picture

// The game's side: before the race's step, when the cars are put on the grid, and when a camera has moved.
// The photo mode, while the race stands still: a camera anywhere; its end leaves nothing of it. False without a race.
void ask_photo(bool open);
bool photo_asked();  // it is to open once the race runs
bool set_photo(const Shot& shot);
// What the game shows now; from a place on the player's car, a view of the car from outside.
std::optional<Shot> photo_start();
void end_photo();
struct PhotoNames {
  std::string car, course;  // "AC Cars 427 S/C '66", "suzuka_east"
};
const PhotoNames& photo_names();  // of the last one
bool photo_on();
void photo_shown();  // the picture of this frame is worked out

// Returns the only camera the game may move in this frame, 0 for all.
std::uint32_t camera_frame(std::uint32_t organizer);
void camera_grid();
void camera_moved(std::uint32_t camera);

}  // namespace gt::mod::race
