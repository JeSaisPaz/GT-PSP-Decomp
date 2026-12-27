// gtts:physics: the arguments of a mod, checked, for race_physics.cpp.
#include "mod/api/host_drive.hpp"
#include "mod/api/race_physics.hpp"

#include <cmath>

namespace gt::mod {
namespace {

constexpr float kLeast = 0.1f, kMost = 10.0f, kMostPush = 50.0f, kMostDistance = 1'000'000.0f;
constexpr std::string_view kCarNames[race::kCarFactors] = {"power", "weight", "grip", "brakes", "downforce"};

// `value` as the factor `name` into `to`; the answer of what is wrong with it, nil when nothing is.
Value factor(const Value& value, std::string_view name, std::optional<float>& to) {
  if (value.nil()) return {};
  const std::optional<float> f = value.number();
  if (!f || *f < kLeast || *f > kMost) return invalid(name, "a factor from 0.1 to 10 is needed, 1 is normal");
  to = *f;
  return {};
}

Value read(const Value& spec, race::Physics& to) {
  if (spec.map() == nullptr) return invalid("physics", "an object like { gravity: 0.5 } is needed");
  if (Value wrong = only(spec, {"gravity", "gameSpeed", "cars"}); !wrong.nil()) return wrong;
  if (Value wrong = factor(spec["gravity"], "gravity", to[race::kGravity]); !wrong.nil()) return wrong;
  if (Value wrong = factor(spec["gameSpeed"], "gameSpeed", to[race::kGameSpeed]); !wrong.nil()) return wrong;
  const Value& cars = spec["cars"];
  if (!cars.nil() && cars.list() == nullptr) return invalid("cars", "a list like [{ car: 0, power: 2 }] is needed");
  for (const Value& entry : cars.nil() ? Value::List{} : *cars.list()) {
    if (Value wrong = only(entry, {"car", "power", "weight", "grip", "brakes", "downforce"}); !wrong.nil()) return wrong;
    const std::int32_t* car = entry["car"].integer();
    if (car == nullptr || *car < -1 || *car >= race::kCars)
      return invalid("cars", "car: 0 for the player, 1 to 3 for the others or -1 for all is needed");
    for (std::size_t i = 0; i < race::kCarFactors; ++i) {
      std::optional<float> f;
      if (Value wrong = factor(entry[kCarNames[i]], kCarNames[i], f); !wrong.nil()) return wrong;
      for (int c = 0; f && c < race::kCars; ++c)
        if (*car == -1 || *car == c) to[race::factor_of(c, i)] = f;
    }
  }
  if (to == race::Physics{}) return invalid("physics", "nothing to change is in it");
  return {};
}

// [spec]: whether it would be taken.
Value check(HostContext&, std::span<const Value> args) {
  race::Physics physics;
  Value wrong = read(arg(args, 0), physics);
  return wrong.nil() ? success() : wrong;
}

// [spec, mod]: for the race that opens or runs, until it is left.
Value set(HostContext& c, std::span<const Value> args) {
  race::Physics physics;
  if (Value wrong = read(arg(args, 0), physics); !wrong.nil()) return wrong;
  if (race::online()) return failure("wrong_place", "not in a race against other players");
  if (race::replaying())
    for (std::size_t i = 0; i < race::kFactors; ++i)
      if (physics[i] && i != race::kGameSpeed)
        return failure("wrong_place", "a replay drives as its race did, only gameSpeed can change");
  const std::int32_t* for_mod = arg(args, 1).integer();
  const int mod = for_mod != nullptr ? *for_mod : c.mod;
  watch_race();
  took_over(mod, race::change_physics(mod, physics), "how the race drives");
  return success();
}

Value reset(HostContext& c, std::span<const Value>) {
  race::reset_physics(c.mod);
  return success();
}

// The car of push and place, which act at once; the answer of what is wrong, nil when nothing is.
Value on_course(const Value& value, int& car) {
  const std::int32_t* index = value.integer();
  if (index == nullptr || *index < 0) return invalid("car", "0 for the player or the number of another car is needed");
  if (race::cars() == 0 || race::replaying() || race::online()) return failure("wrong_place", "only while a race is driven");
  if (*index >= race::cars()) return failure("not_found", "there is no such car in this race");
  car = *index;
  return {};
}

Value push(HostContext& c, std::span<const Value> args) {
  float by[3];
  int car = 0;
  for (std::size_t i = 0; i < 3; ++i) {
    const std::optional<float> v = arg(args, i + 1).number();
    if (!v || std::fabs(*v) > kMostPush) return invalid(i == 0 ? "x" : i == 1 ? "y" : "z", "a speed from -50 to 50 m/s is needed");
    by[i] = *v;
  }
  if (Value wrong = on_course(arg(args, 0), car); !wrong.nil()) return wrong;
  if (!race::started()) return failure("wrong_place", "the race has not started: the cars are held");
  watch_race();
  race::push(car, by[0], by[1], by[2]);
  return success();
}

Value place(HostContext& c, std::span<const Value> args) {
  int car = 0;
  const std::optional<float> distance = arg(args, 1).number();
  if (!distance || std::fabs(*distance) > kMostDistance) return invalid("distance", "the metres from the line are needed");
  if (Value wrong = on_course(arg(args, 0), car); !wrong.nil()) return wrong;
  watch_race();
  race::place(car, *distance);
  car_placed(car, *distance);
  return success();
}

Value changed(HostContext&, std::span<const Value>) { return race::altered(); }
Value driving(HostContext&, std::span<const Value>) { return race::cars() > 0 && race::altered(); }

}  // namespace

void register_physics_host() {
  host_register("physics.check", &check);
  host_register("physics.set", &set);
  host_register("physics.reset", &reset);
  host_register("physics.push", &push);
  host_register("physics.place", &place);
  host_register("physics.changed", &changed);
  host_register("physics.driving", &driving);
}

}  // namespace gt::mod
