#include "mod/api/race_camera.hpp"

#include "mod/api/race_memory.hpp"
#include "mod/api/race_physics.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <variant>
#include <vector>

namespace gt::mod::race {
namespace {

// The cameras of a race and one of them.
constexpr std::uint32_t kCameras = 0x5cc + 8;  // in the organizer
constexpr std::uint32_t kNow = 0x1fa4, kNowType = 0x1fa8, kNowMount = 0x1fac, kTarget = 0x1fb0, kType = 0x1fb8, kLocked = 0x1fcf;
constexpr std::uint32_t kMatrix = 0x10, kFov = 0x80, kEye = 0x1e4;
constexpr int kOnCar = 0, kTv = 3, kChase = 1;

struct Wish {
  int mod;
  std::variant<View, Shot> what;
};
std::vector<Wish> g_wishes;

std::uint32_t g_controller = 0;
// The game's own choice, while a view is held.
struct Own {
  int type, mount, target;
};
std::optional<Own> g_own;
View g_held;
// The photo mode's camera: the game's own ones stand still for it and are put back as they were.
constexpr std::uint32_t kControllerSize = 0x21a4;
std::optional<Shot> g_photo_wanted, g_photo;
PhotoNames g_photo_names;
std::vector<std::uint8_t> g_before_photo;
bool g_photo_asked = false;
bool g_photo_leaves = false;  // one more picture is worked out with what was put back
std::uint32_t g_shot_on = 0;  // the camera a shot is written over
float g_own_fov = 0, g_shot_fov = 0;

void choose(int type, int mount, int target) {
  auto* controller = &at<std::uint8_t>(g_controller);
  at<std::uint8_t>(g_controller + kLocked) = 0;
  game_function<void(void*, std::uint32_t, std::uint32_t)>(0x00123550)(controller, static_cast<std::uint32_t>(type), static_cast<std::uint32_t>(mount));
  at<std::int32_t>(g_controller + kNowMount) = mount;
  game_function<void(void*, std::int32_t)>(0x00123440)(controller, target);
}

void release() {
  if (!g_own) return;
  // The lock is gone when the cameras are new ones.
  if (at<std::uint8_t>(g_controller + kLocked) != 0) choose(g_own->type, g_own->mount, g_own->target);
  g_own.reset();
  std::fprintf(stderr, "[gtts] camera the game's own\n");
}

int set(int mod, std::variant<View, Shot> what) {
  std::erase_if(g_wishes, [mod](const Wish& w) { return w.mod == mod; });
  const int from = g_wishes.empty() ? -1 : g_wishes.back().mod;
  g_wishes.push_back({mod, what});
  return from;
}

using V = std::array<float, 3>;
V minus(const V& a, const V& b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
V cross(const V& a, const V& b) { return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]}; }
V unit(const V& a) {
  const float n = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
  return {a[0] / n, a[1] / n, a[2] / n};
}

// Where a shot has its right and its top, and what is behind it.
void axes(const Shot& s, V& right, V& above, V& back) {
  back = unit(minus({s.x, s.y, s.z}, {s.look_x, s.look_y, s.look_z}));
  const V up = std::fabs(back[1]) > 0.9999f ? V{0, 0, back[1] > 0 ? -1.0f : 1.0f} : V{0, 1, 0};
  const V level = unit(cross(up, back)), top = cross(back, level);
  const float turn = s.roll * 0.017453292f, c = std::cos(turn), n = std::sin(turn);
  for (std::size_t i = 0; i < 3; ++i) {
    right[i] = level[i] * c + top[i] * n;
    above[i] = top[i] * c - level[i] * n;
  }
}

}  // namespace

void up_of(const Shot& shot, float up[3]) {
  V right, above, back;
  axes(shot, right, above, back);
  std::memcpy(up, above.data(), 12);
}

int set_view(int mod, const View& view) { return set(mod, view); }
int set_shot(int mod, const Shot& shot) { return set(mod, shot); }
void reset_camera(int mod) {
  std::erase_if(g_wishes, [mod](const Wish& w) { return w.mod == mod; });
}
// The game keeps its cameras from race to race: they get their own back when the next one begins.
void leave_camera() {
  g_wishes.clear();
  g_photo_wanted.reset();
  g_photo_asked = false;
  g_photo.reset();
  g_photo_leaves = false;
}

bool photo_on() { return g_photo.has_value() || g_photo_leaves; }

void photo_shown() { g_photo_leaves = false; }

std::optional<Shot> photo_start() {
  if (g_controller == 0) return std::nullopt;
  const std::uint32_t camera = at<std::uint32_t>(g_controller + kNow);
  const float *m = &at<float>(camera + kMatrix), *back = m + 8, *eye = m + 12;
  const float fov = at<float>(camera + kFov);
  if (camera == 0 || !std::isfinite(eye[0] + eye[1] + eye[2] + back[0] + back[1] + back[2] + fov)) return std::nullopt;
  float car[3];
  if (at<std::int32_t>(g_controller + kType) == kOnCar && car_place(car)) {
    const float flat = std::max(std::hypot(back[0], back[2]), 0.01f), x = back[0] / flat, z = back[2] / flat;
    return Shot{car[0] - 4.2f * x + 3.0f * z, car[1] + 1.3f, car[2] - 4.2f * z - 3.0f * x, car[0], car[1] + 0.5f, car[2], 45.0f, 0};
  }
  return Shot{eye[0], eye[1], eye[2], eye[0] - back[0], eye[1] - back[1], eye[2] - back[2], std::clamp(fov, 5.0f, 120.0f), 0};
}

void ask_photo(bool open) { g_photo_asked = open; }
bool photo_asked() { return g_photo_asked; }

bool set_photo(const Shot& shot) {
  if (g_controller == 0) return false;
  g_photo_wanted = shot;
  return true;
}
void end_photo() { g_photo_wanted.reset(); }
const PhotoNames& photo_names() { return g_photo_names; }

// On the game's own thread: what it calls may wait for another one.
void photo_frame() {
  if (g_photo_wanted) {
    if (!g_photo) {
      const auto* own = &at<std::uint8_t>(g_controller);
      g_before_photo.assign(own, own + kControllerSize);
      // The camera behind the car: with the player's usual one his car is not drawn.
      choose(kOnCar, kChase, at<std::int32_t>(g_controller + kTarget));
      g_photo_names = {car_name(), course_label()};
    }
    g_photo = g_photo_wanted;
  } else if (g_photo) {
    g_photo.reset();
    std::memcpy(&at<std::uint8_t>(g_controller), g_before_photo.data(), g_before_photo.size());
    g_photo_leaves = stands_still();
  }
}

void mods_camera() {
  // The race's flight over the grid and its other shows are left alone: a view waits for them.
  const int type = at<std::int32_t>(g_controller + kType);
  if (g_wishes.empty()) return release();
  // A shot goes over the camera behind the car: with the player's usual one his car is not drawn.
  const View* asked = std::get_if<View>(&g_wishes.back().what);
  const View view = asked != nullptr ? *asked : View{kOnCar, kChase, 0};
  if (!g_own && type != kOnCar && type != kTv) return;
  if (view.car >= cars() || (g_own && g_held == view)) return;
  if (!g_own) g_own = Own{type, at<std::int32_t>(g_controller + kNowMount), at<std::int32_t>(g_controller + kTarget)};
  choose(view.type, view.mount, place_of(view.car));
  at<std::uint8_t>(g_controller + kLocked) = 1;
  g_held = view;
  std::fprintf(stderr, "[gtts] camera %s car %d\n", asked == nullptr ? "shot" : view.type == kTv ? "beside the track for" : "on", view.car);
}

std::uint32_t camera_frame(std::uint32_t organizer) {
  g_controller = at<std::uint32_t>(organizer + kCameras);
  if (g_controller == 0) return 0;
  if (g_photo_wanted || g_photo) photo_frame();
  if (g_photo_leaves) return 1;
  // The one behind the car moves: it knows what is to be drawn of the car.
  if (g_photo) return at<std::uint32_t>(g_controller + kNow);
  mods_camera();
  return 0;
}

void camera_grid() {
  if (g_controller != 0) release();
}

void camera_moved(std::uint32_t camera) {
  if (g_controller == 0 || camera != at<std::uint32_t>(g_controller + kNow)) return;
  const auto put_back = [] {
    if (g_shot_on != 0 && at<float>(g_shot_on + kFov) == g_shot_fov) at<float>(g_shot_on + kFov) = g_own_fov;
    g_shot_on = 0;
  };
  if (g_shot_on != camera) put_back();
  if (g_photo_leaves) return;
  const Shot* shot = g_photo ? &*g_photo : g_wishes.empty() ? nullptr : std::get_if<Shot>(&g_wishes.back().what);
  if (shot == nullptr) return put_back();
  if (g_shot_on == 0) g_own_fov = at<float>(camera + kFov);
  g_shot_on = camera;
  V right, above, back;
  axes(*shot, right, above, back);
  const V eye = {shot->x, shot->y, shot->z};
  float* m = &at<float>(camera + kMatrix);  // rows: right, up, back, position
  for (std::size_t i = 0; i < 3; ++i) {
    m[i] = right[i];
    m[4 + i] = above[i];
    m[8 + i] = back[i];
    m[12 + i] = eye[i];
    at<float>(camera + kEye + 4 * static_cast<std::uint32_t>(i)) = eye[i];
  }
  g_shot_fov = shot->fov.value_or(g_own_fov);
  at<float>(camera + kFov) = g_shot_fov;
}

}  // namespace gt::mod::race
