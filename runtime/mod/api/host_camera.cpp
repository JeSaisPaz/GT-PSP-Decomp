// gtts:camera: the arguments of a mod, checked, for race_camera.cpp, and the camera of the page where a dealer shows a car.
#include "mod/api/host_drive.hpp"
#include "mod/api/race_camera.hpp"
#include "mod/api/race_physics.hpp"

#include <cmath>
#include <cstdio>

namespace gt::mod {
namespace {

constexpr float kMostMetres = 100'000.0f, kLeastFov = 5.0f, kMostFov = 120.0f;
struct Name {
  std::string_view name;
  int type, mount;
};
constexpr Name kViews[] = {{"bumper", 0, 0}, {"chase", 0, 1}, {"roof", 0, 6}, {"bonnet", 0, 7}, {"cockpit", 0, 26}, {"tv", 3, 0}};

// The shots of the mods on the page where a dealer shows a car; the last one wins. They end with the page.
std::vector<std::pair<int, race::Shot>> g_menu;
bool g_menu_changed = false;

// From the opening of the race screen on: a wish waits for the cars.
bool on_race_screen(const Value& racing) {
  const bool* yes = racing.boolean();
  return yes != nullptr && *yes && !race::online();
}
bool no_such_car(int car) { return car >= (race::cars() > 0 ? race::cars() : race::kCars); }

// [view, car, whether the race screen is open]
Value view(HostContext& c, std::span<const Value> args) {
  const std::string* name = arg(args, 0).text();
  const Name* found = nullptr;
  for (const Name& v : kViews)
    if (name != nullptr && *name == v.name) found = &v;
  if (found == nullptr) return invalid("view", "bumper, bonnet, roof, cockpit, chase or tv is needed");
  const std::int32_t* car = arg(args, 1).integer();
  if (!arg(args, 1).nil() && (car == nullptr || *car < 0)) return invalid("car", "0 for the player or the number of another car is needed");
  if (!on_race_screen(arg(args, 2))) return failure("wrong_place", "only in a race or its replay");
  if (car != nullptr && no_such_car(*car)) return failure("not_found", "there is no such car in this race");
  watch_race();
  const int from = race::set_view(c.mod, {found->type, found->mount, car == nullptr ? 0 : *car});
  if (from >= 0) took_over(c.mod, mod_bit(from), "the camera");
  return success();
}

// [shot, whether a dealer shows a car, whether the race screen is open]
Value shot(HostContext& c, std::span<const Value> args) {
  const Value& from = arg(args, 0);
  if (from.map() == nullptr) return invalid("shot", "an object like { x, y, z, lookX, lookY, lookZ } is needed");
  race::Shot s{};
  const std::pair<std::string_view, float*> places[] = {{"x", &s.x}, {"y", &s.y}, {"z", &s.z}, {"lookX", &s.look_x}, {"lookY", &s.look_y}, {"lookZ", &s.look_z}};
  for (const auto& [name, to] : places) {
    const std::optional<float> v = from[name].number();
    if (!v || std::fabs(*v) > kMostMetres) return invalid(name, "a number of metres is needed");
    *to = *v;
  }
  if (std::hypot(s.x - s.look_x, s.y - s.look_y, s.z - s.look_z) < 0.01f)
    return invalid("lookX", "the camera has to look at another place than its own");
  if (const Value& fov = from["fov"]; !fov.nil()) {
    s.fov = fov.number();
    if (!s.fov || *s.fov < kLeastFov || *s.fov > kMostFov) return invalid("fov", "5 to 120 degrees are needed");
  }
  if (const Value& roll = from["roll"]; !roll.nil()) {
    const std::optional<float> v = roll.number();
    if (!v || std::fabs(*v) > 180.0f) return invalid("roll", "-180 to 180 degrees are needed");
    s.roll = *v;
  }
  if (const bool* menu = arg(args, 1).boolean(); menu != nullptr && *menu) {
    std::erase_if(g_menu, [&c](const auto& m) { return m.first == c.mod; });
    g_menu.emplace_back(c.mod, s);
    g_menu_changed = true;
    return success();
  }
  if (!on_race_screen(arg(args, 2))) return failure("wrong_place", "only in a race, its replay or where a dealer shows a car");
  watch_race();
  const int before = race::set_shot(c.mod, s);
  if (before >= 0) took_over(c.mod, mod_bit(before), "the camera");
  return success();
}

void reset_menu(int mod) {
  if (std::erase_if(g_menu, [mod](const auto& m) { return m.first == mod; }) != 0) g_menu_changed = true;
}

Value reset(HostContext& c, std::span<const Value>) {
  race::reset_camera(c.mod);
  reset_menu(c.mod);
  return success();
}

// [whether a dealer shows a car]: every frame, the commands its scene has to get, nil for none.
Value menu(HostContext&, std::span<const Value> args) {
  const bool* open = arg(args, 0).boolean();
  if (open == nullptr || !*open) {  // the next page starts with the game's own camera
    g_menu.clear();
    g_menu_changed = false;
    return {};
  }
  if (!std::exchange(g_menu_changed, false)) return {};
  // The game's own, as its script sets it (MenuCarUtil::setCamera).
  const race::Shot s = g_menu.empty() ? race::Shot{-9.0f, 1.3f, 0, 0, 0.4f, 0, 21.0f, 0} : g_menu.back().second;
  float up[3];
  race::up_of(s, up);
  char lines[4][96];
  const auto d = [](float f) { return static_cast<double>(f); };
  std::snprintf(lines[0], sizeof lines[0], "setCameraPosition %.4f %.4f %.4f", d(s.x), d(s.y), d(s.z));
  std::snprintf(lines[1], sizeof lines[1], "setCameraLookAt %.4f %.4f %.4f", d(s.look_x), d(s.look_y), d(s.look_z));
  std::snprintf(lines[2], sizeof lines[2], "setCameraFovY %.4f", d(s.fov.value_or(21.0f)));
  std::snprintf(lines[3], sizeof lines[3], "setCameraUp %.5f %.5f %.5f", d(up[0]), d(up[1]), d(up[2]));
  return Value::List{lines[0], lines[1], lines[2], lines[3]};
}

// photo.open(): the photo mode opens as soon as the race that is about to start has started.
Value open_photo(HostContext&, std::span<const Value>) {
  race::ask_photo(true);
  return success();
}

}  // namespace

void register_camera_host() {
  host_register("camera.view", &view);
  host_register("camera.shot", &shot);
  host_register("camera.reset", &reset);
  host_register("camera.menu", &menu);
  host_register("photo.open", &open_photo);
  host_on_stop(&reset_menu);
}

}  // namespace gt::mod
