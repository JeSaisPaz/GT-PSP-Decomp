// gtts:scene: the arguments of a mod, checked, for race_scene.cpp.
#include "mod/api/host_drive.hpp"
#include "mod/api/race_physics.hpp"
#include "mod/api/race_scene.hpp"

#include <cstdlib>

namespace gt::mod {
namespace {

// "#rrggbb" of `value` into the three fields from `at` on; what is wrong with it, nil when nothing is.
Value colour(const Value& value, std::string_view name, race::Scene& to, std::size_t at) {
  if (value.nil()) return {};
  const std::string* text = value.text();
  if (text == nullptr || text->size() != 7 || (*text)[0] != '#' || text->find_first_not_of("0123456789abcdefABCDEF", 1) != text->npos)
    return invalid(name, "a colour like \"#ff8800\" is needed");
  const unsigned long rgb = std::strtoul(text->c_str() + 1, nullptr, 16);
  for (std::size_t i = 0; i < 3; ++i) to[at + i] = static_cast<float>(rgb >> (16 - 8 * i) & 0xffu) / 255.0f;
  return {};
}

// [change, whether the race screen is open]
Value set(HostContext& c, std::span<const Value> args) {
  const Value& change = arg(args, 0);
  if (change.map() == nullptr) return invalid("change", "an object like { fog: \"#808080\", fogEnd: 300 } is needed");
  if (Value wrong = only(change, {"sun", "ambient", "fog", "fogStart", "fogEnd", "sky"}); !wrong.nil()) return wrong;
  race::Scene scene;
  if (Value wrong = colour(change["sun"], "sun", scene, race::kSun); !wrong.nil()) return wrong;
  if (Value wrong = colour(change["ambient"], "ambient", scene, race::kAmbient); !wrong.nil()) return wrong;
  if (Value wrong = colour(change["fog"], "fog", scene, race::kFog); !wrong.nil()) return wrong;
  if (Value wrong = colour(change["sky"], "sky", scene, race::kSky); !wrong.nil()) return wrong;
  if (const Value& start = change["fogStart"]; !start.nil()) {
    scene[race::kFogStart] = start.number();
    if (!scene[race::kFogStart] || *scene[race::kFogStart] < -10000 || *scene[race::kFogStart] > 10000)
      return invalid("fogStart", "-10000 to 10000 metres are needed");
  }
  if (const Value& end = change["fogEnd"]; !end.nil()) {
    scene[race::kFogEnd] = end.number();
    if (!scene[race::kFogEnd] || *scene[race::kFogEnd] < 1 || *scene[race::kFogEnd] > 20000)
      return invalid("fogEnd", "1 to 20000 metres are needed");
    if (scene[race::kFogStart] && *scene[race::kFogStart] >= *scene[race::kFogEnd]) return invalid("fogEnd", "it has to lie beyond fogStart");
  }
  if (scene == race::Scene{}) return invalid("change", "nothing to change is in it");
  const bool* racing = arg(args, 1).boolean();
  if (racing == nullptr || !*racing || race::online()) return failure("wrong_place", "only in a race or its replay");
  watch_race();
  took_over(c.mod, race::change_scene(c.mod, scene), "light, fog or sky");
  return success();
}

Value reset(HostContext& c, std::span<const Value>) {
  race::reset_scene(c.mod);
  return success();
}

}  // namespace

void register_scene_host() {
  host_register("scene.set", &set);
  host_register("scene.reset", &reset);
}

}  // namespace gt::mod
