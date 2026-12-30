// gtts:physics: the arguments of a mod, checked, for race_physics.cpp.
#include "mod/api/host_drive.hpp"
#include "mod/api/race_physics.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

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

// ---- The settings of a car: the fields a mod gives and gets, and where they lie.
struct Field {
  std::string_view name;
  int setting;
  float least, most;
};
constexpr Field kSuspension[] = {
    {"spring", race::kSpring, 1'000, 1'000'000}, {"frequency", race::kFrequency, 0.3f, 15}, {"dampingRatio", race::kDampingRatio, 0, 5},
    {"antiRoll", race::kAntiRoll, 0, 1'000'000}, {"rideHeight", race::kRideHeight, 0.03f, 0.5f}, {"travelBump", race::kTravelBump, 0.005f, 0.5f},
    {"travelRebound", race::kTravelRebound, 0, 0.5f}, {"bumpStop", race::kBumpStop, 0, 100'000'000}, {"bumpStopStart", race::kBumpStopStart, 0, 0.5f},
    {"bumpStopDamper", race::kBumpStopDamper, 0, 100'000}, {"camber", race::kCamber, -20, 20}, {"camberGain", race::kCamberGain, -200, 200},
    {"toe", race::kToe, -10, 10}};
constexpr Field kDamperFields[] = {{"slow", 0, 0, 50'000}, {"fast", 1, 0, 200'000}};
constexpr Field kDifferential[] = {{"preload", race::kPreload, 0, 10'000}, {"accel", race::kAccel, 0, 1}, {"decel", race::kDecel, 0, 1}};
constexpr Field kCentre[] = {{"torqueSplit", race::kTorqueSplit, 0, 0.9f}, {"coupling", race::kCoupling, 0, 1'000}};
constexpr std::string_view kGrounds[race::kGrounds] = {"road", "loose", "water"};
struct CurveField {
  std::string_view name;
  float least, most, step, highest;  // of x, how far apart two are, and the largest y
};
constexpr CurveField kCurves[race::kGroundCurves] = {
    {"slipLat", 0, 90, 0.001f, 3}, {"slipLong", -1, 1, 0.0001f, 3}, {"limit", 0, 10, 0.0001f, 3}, {"slide", 0, 10, 0.0001f, 3}, {"loadGrip", 0, 1'000'000, 1, 3}};
constexpr CurveField kCamberGrip = {"camberGrip", -45, 45, 0.001f, 2};
constexpr std::string_view kEnds[] = {"front", "rear"};

std::string in(std::string_view where, std::string_view name) { return std::string(where) + "." + std::string(name); }

// Puts the number `v` of the field `f`, named `where`, into `to`; what is wrong with it, or nil.
Value number(const Value& v, const Field& f, std::string_view where, std::uint16_t key, race::CarSettings& to) {
  if (v.nil()) return {};
  const std::optional<float> n = v.number();
  if (!n || *n < f.least || *n > f.most) {
    char range[80];
    std::snprintf(range, sizeof range, "a number from %g to %g is needed", static_cast<double>(f.least), static_cast<double>(f.most));
    return invalid(where, range);
  }
  to.push_back({key, {*n}});
  return {};
}

Value curve(const Value& v, const CurveField& f, const std::string& where, std::uint16_t key, race::CarSettings& to) {
  if (v.nil()) return {};
  const auto wrong = [&] {
    char words[160];
    std::snprintf(words, sizeof words, "2 to 32 points [x, y] are needed, x from %g to %g and each at least %g above the last, y from 0 to %g",
                  static_cast<double>(f.least), static_cast<double>(f.most), static_cast<double>(f.step), static_cast<double>(f.highest));
    return invalid(where, words);
  };
  const Value::List* points = v.list();
  if (points == nullptr || points->size() < 2 || points->size() > race::kMostPoints) return wrong();
  std::vector<float> out;
  for (const Value& point : *points) {
    const Value::List* pair = point.list();
    if (pair == nullptr || pair->size() != 2) return wrong();
    const std::optional<float> x = (*pair)[0].number(), y = (*pair)[1].number();
    if (!x || !y || *x < f.least || *x > f.most || *y < 0 || *y > f.highest) return wrong();
    if (!out.empty() && *x < out[out.size() - 2] + f.step * 0.999f) return wrong();
    out.push_back(*x), out.push_back(*y);
  }
  to.push_back({key, std::move(out)});
  return {};
}

Value fields(const Value& v, std::span<const Field> all, const std::string& where, int axle, race::CarSettings& to) {
  for (const Field& f : all)
    if (Value wrong = number(v[f.name], f, in(where, f.name), axle < 0 ? static_cast<std::uint16_t>(f.setting) : race::axle_setting(axle, f.setting), to); !wrong.nil())
      return wrong;
  return {};
}

// `v[name]`, when it is there: an object with these fields only.
Value part(const Value& v, const std::string& where, std::initializer_list<std::string_view> names) {
  if (v.map() == nullptr) return invalid(where, "an object is needed");
  return only(v, names);
}

Value damper(const Value& v, const std::string& where, int axle, int setting, race::CarSettings& to) {
  if (v.nil()) return {};
  if (Value wrong = part(v, where, {"slow", "fast"}); !wrong.nil()) return wrong;
  if (Value wrong = number(v["slow"], kDamperFields[0], in(where, "slow"), race::axle_setting(axle, setting), to); !wrong.nil()) return wrong;
  if (Value wrong = number(v["fast"], kDamperFields[1], in(where, "fast"), race::axle_setting(axle, setting + 1), to); !wrong.nil()) return wrong;
  const std::optional<float> slow = v["slow"].number(), fast = v["fast"].number();
  if (slow && fast && !(*slow == 0 && *fast == 0) && (*fast < *slow * 3.17f || *fast > *slow * 9.9f))
    return invalid(where, "fast has to be 3.17 to 9.9 times slow: more is no damper the game can reckon");
  return {};
}

// The numbers of a magic tyre, in the order race_physics.cpp takes them.
struct ModelField {
  std::string_view name;
  float least, most, usual;  // usual below least: it has to be given
};
constexpr ModelField kMagicCurve[] = {{"b", 0.1f, 100, -100}, {"c", 0.5f, 2, 0}, {"d", 0, 5, -1}, {"e", -10, 1, -100}};
constexpr ModelField kMagic[] = {{"loadSensitivity", 0, 2, 0}, {"ellipse", 0, 1, 1}, {"relaxationLong", 0, 10, 0}, {"relaxationLat", 0, 10, 0}};

Value model(const Value& v, const std::string& where, std::uint16_t key, race::CarSettings& to) {
  if (v.nil()) return {};
  if (Value wrong = part(v, where, {"kind", "long", "lat", "loadSensitivity", "ellipse", "relaxationLong", "relaxationLat"}); !wrong.nil()) return wrong;
  const std::string* kind = v["kind"].text();
  if (kind == nullptr || (*kind != "game" && *kind != "magic")) return invalid(in(where, "kind"), "\"magic\" or \"game\" is needed");
  std::vector<float> numbers;
  const auto take = [&](const Value& from, std::span<const ModelField> fields, const std::string& at) -> Value {
    for (const ModelField& f : fields) {
      const Value& given = from[f.name];
      std::optional<float> n = given.nil() && f.usual >= f.least ? f.usual : given.number();
      if (!n || *n < f.least || *n > f.most) {
        char range[80];
        std::snprintf(range, sizeof range, "a number from %g to %g is needed", static_cast<double>(f.least), static_cast<double>(f.most));
        return invalid(in(at, f.name), range);
      }
      numbers.push_back(*n);
    }
    return {};
  };
  if (*kind == "game") {
    numbers = {0};
  } else {
    for (const std::string_view way : {"long", "lat"}) {
      const std::string at = in(where, way);
      if (Value wrong = part(v[way], at, {"b", "c", "d", "e"}); !wrong.nil()) return wrong;
      if (Value wrong = take(v[way], kMagicCurve, at); !wrong.nil()) return wrong;
    }
    if (Value wrong = take(v, kMagic, where); !wrong.nil()) return wrong;
  }
  to.push_back({key, std::move(numbers)});
  return {};
}

Value tyres(const Value& v, const std::string& where, int axle, race::CarSettings& to) {
  if (Value wrong = part(v, where, {"grip", "surfaces", "road", "loose", "water", "camberGrip", "model"}); !wrong.nil()) return wrong;
  if (Value wrong = model(v["model"], in(where, "model"), race::axle_setting(axle, race::kModel), to); !wrong.nil()) return wrong;
  if (Value wrong = number(v["grip"], {"", 0, 0.05f, 10}, in(where, "grip"), race::axle_setting(axle, race::kGrip), to); !wrong.nil()) return wrong;
  if (const Value& surfaces = v["surfaces"]; !surfaces.nil()) {
    const std::string at = in(where, "surfaces");
    if (Value wrong = part(surfaces, at, {"tarmac", "kerb", "grass", "sand", "gravel", "dirt", "water", "snow"}); !wrong.nil()) return wrong;
    for (int i = 0; i < race::kSurfaceCount; ++i)
      if (Value wrong = number(surfaces[race::kSurfaceNames[i]], {"", 0, 0.01f, 5}, in(at, race::kSurfaceNames[i]), race::axle_setting(axle, race::kSurfaces + i), to); !wrong.nil())
        return wrong;
  }
  for (int g = 0; g < race::kGrounds; ++g) {
    const Value& ground = v[kGrounds[g]];
    if (ground.nil()) continue;
    const std::string at = in(where, kGrounds[g]);
    if (Value wrong = part(ground, at, {"slipLat", "slipLong", "limit", "slide", "loadGrip"}); !wrong.nil()) return wrong;
    for (int i = 0; i < race::kGroundCurves; ++i)
      if (Value wrong = curve(ground[kCurves[i].name], kCurves[i], in(at, kCurves[i].name), race::axle_setting(axle, race::kCurves + g * race::kGroundCurves + i), to); !wrong.nil())
        return wrong;
  }
  return curve(v["camberGrip"], kCamberGrip, in(where, "camberGrip"), race::axle_setting(axle, race::kCurves + race::kCamberCurve), to);
}

Value settings(const Value& car, race::CarSettings& to) {
  for (int axle = 0; axle < 2; ++axle)
    for (const std::string_view name : {"tyres", "suspension", "differential"}) {
      const Value& whole = car[name];
      if (whole.nil()) continue;
      if (Value wrong = name == "differential" ? part(whole, std::string(name), {"front", "rear", "centre"}) : part(whole, std::string(name), {"front", "rear"}); !wrong.nil()) return wrong;
      const Value& v = whole[kEnds[axle]];
      if (v.nil()) continue;
      const std::string where = in(name, kEnds[axle]);
      Value wrong;
      if (name == "tyres") {
        wrong = tyres(v, where, axle, to);
      } else if (name == "differential") {
        wrong = part(v, where, {"preload", "accel", "decel"});
        if (wrong.nil()) wrong = fields(v, kDifferential, where, axle, to);
      } else {
        wrong = part(v, where, {"spring", "frequency", "damperBump", "damperRebound", "dampingRatio", "antiRoll", "rideHeight", "travelBump",
                                "travelRebound", "bumpStop", "bumpStopStart", "bumpStopDamper", "camber", "camberGain", "toe"});
        if (wrong.nil()) wrong = fields(v, kSuspension, where, axle, to);
        if (wrong.nil()) wrong = damper(v["damperBump"], in(where, "damperBump"), axle, race::kBumpSlow, to);
        if (wrong.nil()) wrong = damper(v["damperRebound"], in(where, "damperRebound"), axle, race::kReboundSlow, to);
      }
      if (!wrong.nil()) return wrong;
    }
  if (const Value& centre = car["differential"]["centre"]; !centre.nil()) {
    if (Value wrong = part(centre, "differential.centre", {"torqueSplit", "coupling"}); !wrong.nil()) return wrong;
    if (Value wrong = fields(centre, kCentre, "differential.centre", -1, to); !wrong.nil()) return wrong;
  }
  std::sort(to.begin(), to.end(), [](const auto& a, const auto& b) { return a.key < b.key; });
  return {};
}

Value name_of(std::uint16_t key) {
  if (key >= race::kTorqueSplit) return "differential.centre";
  const int setting = key % race::kAxleSettings;
  return std::string(setting >= race::kPreload && setting <= race::kDecel ? "differential." : "tyres.") + std::string(kEnds[key / race::kAxleSettings]);
}

using Settings = std::array<race::CarSettings, race::kCars>;

// What of `all` differs from what the car has: a mod may give back all it has read, with one number changed.
Value differing(int car, bool all_cars, race::CarSettings& all) {
  if (all.empty() || car >= race::cars()) return {};
  for (const race::Setting& s : all)
    if (!race::car_takes(car, s.key)) {
      if (all_cars) continue;
      return failure("not_found", *name_of(s.key).text() + ": this car has none, see carSetup()");
    }
  const race::CarSettings now = race::settings_of(car);
  std::erase_if(all, [&](const race::Setting& s) {
    const auto* has = race::find(now, s.key);
    return !race::car_takes(car, s.key) || (has != nullptr && *has == s.value);
  });
  for (int axle = 0; axle < 2; ++axle) {
    const auto both = [&](std::initializer_list<int> a, int b) {
      return race::find(all, race::axle_setting(axle, b)) != nullptr &&
             std::any_of(a.begin(), a.end(), [&](int k) { return race::find(all, race::axle_setting(axle, k)) != nullptr; });
    };
    const std::string where = "suspension." + std::string(kEnds[axle]);
    if (both({race::kSpring}, race::kFrequency)) return invalid(where, "spring and frequency say the same: change one of them");
    if (both({race::kBumpSlow, race::kBumpFast, race::kReboundSlow, race::kReboundFast}, race::kDampingRatio))
      return invalid(where, "the dampers and dampingRatio say the same: change one of them");
  }
  return {};
}

Value read(const Value& spec, race::Physics& to, Settings& cars_to) {
  if (spec.map() == nullptr) return invalid("physics", "an object like { gravity: 0.5 } is needed");
  if (Value wrong = only(spec, {"gravity", "gameSpeed", "stepsPerFrame", "cars"}); !wrong.nil()) return wrong;
  if (Value wrong = factor(spec["gravity"], "gravity", to[race::kGravity]); !wrong.nil()) return wrong;
  if (Value wrong = factor(spec["gameSpeed"], "gameSpeed", to[race::kGameSpeed]); !wrong.nil()) return wrong;
  if (const Value& steps = spec["stepsPerFrame"]; !steps.nil()) {
    const std::optional<float> n = steps.number();
    if (!n || *n < 1 || *n > 8 || *n != std::floor(*n)) return invalid("stepsPerFrame", "a whole number from 1 to 8 is needed, 1 is normal");
    to[race::kStepsPerFrame] = n;
  }
  const Value& cars = spec["cars"];
  if (!cars.nil() && cars.list() == nullptr) return invalid("cars", "a list like [{ car: 0, power: 2 }] is needed");
  bool any = false;
  for (const Value& entry : cars.nil() ? Value::List{} : *cars.list()) {
    if (Value wrong = only(entry, {"car", "power", "weight", "grip", "brakes", "downforce", "tyres", "suspension", "differential"}); !wrong.nil()) return wrong;
    const std::int32_t* car = entry["car"].integer();
    if (car == nullptr || *car < -1 || *car >= race::kCars)
      return invalid("cars", "car: 0 for the player, 1 to 3 for the others or -1 for all is needed");
    for (std::size_t i = 0; i < race::kCarFactors; ++i) {
      std::optional<float> f;
      if (Value wrong = factor(entry[kCarNames[i]], kCarNames[i], f); !wrong.nil()) return wrong;
      for (int c = 0; f && c < race::kCars; ++c)
        if (*car == -1 || *car == c) to[race::factor_of(c, i)] = f;
    }
    race::CarSettings given;
    if (Value wrong = settings(entry, given); !wrong.nil()) return wrong;
    any |= !given.empty();
    for (int c = 0; c < race::kCars; ++c) {
      if (*car != -1 && *car != c) continue;
      race::CarSettings mine = given;
      if (Value wrong = differing(c, *car == -1, mine); !wrong.nil()) return wrong;
      auto& all = cars_to[static_cast<std::size_t>(c)];  // a later entry for the same car counts
      std::erase_if(all, [&](const race::Setting& s) { return race::find(mine, s.key) != nullptr; });
      all.insert(all.end(), std::make_move_iterator(mine.begin()), std::make_move_iterator(mine.end()));
      std::sort(all.begin(), all.end(), [](const auto& a, const auto& b) { return a.key < b.key; });
    }
  }
  if (!any && to == race::Physics{}) return invalid("physics", "nothing to change is in it");
  return {};
}

// [spec]: whether it would be taken.
Value check(HostContext&, std::span<const Value> args) {
  race::Physics physics;
  Settings cars;
  Value wrong = read(arg(args, 0), physics, cars);
  return wrong.nil() ? success() : wrong;
}

// [spec, mod]: the mod counts only where the library works by itself; for the race that opens or runs, until it is left.
Value set(HostContext& c, std::span<const Value> args) {
  race::Physics physics;
  Settings cars;
  if (Value wrong = read(arg(args, 0), physics, cars); !wrong.nil()) return wrong;
  if (race::online()) return failure("wrong_place", "not in a race against other players");
  if (race::replaying()) {
    for (const race::CarSettings& car : cars)
      if (!car.empty()) return failure("wrong_place", "a replay drives as its race did, only gameSpeed can change");
    for (std::size_t i = 0; i < race::kFactors; ++i)
      if (physics[i] && i != race::kGameSpeed)
        return failure("wrong_place", "a replay drives as its race did, only gameSpeed can change");
  }
  const int mod = acting(c, arg(args, 1));
  watch_race();
  ModSet from = race::change_physics(mod, physics);
  for (int c = 0; c < race::kCars; ++c) from |= race::change_settings(mod, c, cars[static_cast<std::size_t>(c)]);
  took_over(mod, from, "how the race drives");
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

// The car of telemetry and setup, which only read.
Value on_track(const Value& value, int& car) {
  const std::int32_t* index = value.integer();
  if (index == nullptr || *index < 0) return invalid("car", "0 for the player or the number of another car is needed");
  if (race::cars() == 0) return failure("wrong_place", "no cars are on a course");
  if (*index >= race::cars()) return failure("not_found", "there is no such car in this race");
  car = *index;
  return {};
}

Value telemetry(HostContext& c, std::span<const Value> args) {
  int car = 0;
  if (Value wrong = on_track(arg(args, 0), car); !wrong.nil()) return wrong;
  static KeptAnswer kept[race::kCars];
  c.again = &kept[car];
  const race::CarTelemetry t = *race::telemetry_of(car);
  Value::List wheels;
  for (const race::WheelTelemetry& w : t.wheels)
    wheels.push_back(Value::Map{{"slipRatio", w.slip_ratio}, {"slipAngle", w.slip_angle}, {"wheelLoad", w.load},
                                {"forceLong", w.force_long}, {"forceLat", w.force_lat}, {"grip", w.grip}, {"used", w.used},
                                {"spin", w.spin}, {"driveTorque", w.drive_torque}, {"brakeTorque", w.brake_torque},
                                {"compression", w.compression}, {"compressionSpeed", w.compression_speed},
                                {"springForce", w.spring_force}, {"damperForce", w.damper_force}, {"camber", w.camber},
                                {"steering", w.steer}, {"dirt", w.dirt}, {"surface", race::surface_name(w.surface)}, {"onGround", w.on_ground}});
  Value::Map out{{"step", static_cast<std::int32_t>(race::steps_done())}, {"stepSeconds", race::step_seconds(car)},
                 {"velocity", Value::List{t.velocity[0], t.velocity[1], t.velocity[2]}}, {"speed", t.speed}, {"yawRate", t.yaw_rate},
                 {"roll", t.roll}, {"pitch", t.pitch}, {"gLong", t.g_long}, {"gLat", t.g_lat}, {"gUp", t.g_up},
                 {"throttle", t.throttle}, {"brake", t.brake}, {"handBrake", t.hand_brake}, {"steering", t.steering},
                 {"gear", t.gear}, {"rpm", t.rpm}, {"engineTorque", t.engine_torque}, {"clutch", t.clutch}, {"fuel", t.fuel}, {"mass", t.mass},
                 {"wheels", std::move(wheels)}};
  for (std::size_t i = 0; i < 2; ++i)
    if (const auto& d = t.diffs[i])
      out.emplace_back(i == 0 ? "diffFront" : "diffRear",
                       Value::Map{{"locked", d->locked}, {"lockTorque", d->lock_torque}, {"left", d->left}, {"right", d->right}});
  return success(std::move(out));
}

// [mod]: it gives the forces of the player's tyres from here on, in the function the library calls.
Value tyres_begin(HostContext&, std::span<const Value>) {
  if (race::online()) return failure("wrong_place", "not in a race against other players");
  if (race::replaying()) return failure("wrong_place", "a replay drives as its race did, only gameSpeed can change");
  watch_race();
  return success();
}

// What it is called with; nil without a car.
Value tyres_met(HostContext& c, std::span<const Value>) {
  const auto wheels = race::wheels_of_player();
  if (!wheels || race::replaying() || race::online()) return {};
  static KeptAnswer kept;
  c.again = &kept;
  Value::List out;
  for (const race::WheelState& w : *wheels)
    out.push_back(Value::Map{{"slipRatio", w.slip_ratio}, {"slipAngle", w.slip_angle}, {"rollSpeed", w.roll_speed}, {"sideSpeed", w.side_speed},
                             {"treadSpeed", w.tread_speed}, {"wheelLoad", w.load}, {"grip", w.grip}, {"camber", w.camber}, {"steering", w.steer},
                             {"surface", race::surface_name(w.surface)}});
  return out;
}

// [mod, what it answered]: nil lets the game's forces act.
Value tyres_give(HostContext& c, std::span<const Value> args) {
  const int mod = acting(c, arg(args, 0));
  const Value& given = arg(args, 1);
  std::optional<race::TyreForces> forces;
  if (!given.nil()) {
    const Value::List* wheels = given.list();
    if (wheels == nullptr || wheels->size() != 4) return invalid("forces", "a list of four { long, lat } is needed, or nil");
    forces.emplace();
    for (std::size_t i = 0; i < 4; ++i)
      for (std::size_t k = 0; k < 2; ++k) {
        const std::optional<float> n = (*wheels)[i][k == 0 ? "long" : "lat"].number();
        if (!n || std::fabs(*n) > 100'000) return invalid("forces", "long and lat of every wheel have to be numbers from -100000 to 100000");
        (*forces)[i][k] = *n;
      }
  }
  race::give_forces(mod, forces);
  return success();
}

// [mod, why]: its forces were none; the game's act again.
Value tyres_refused(HostContext&, std::span<const Value> args) {
  const std::int32_t* mod = arg(args, 0).integer();
  const std::string* why = arg(args, 1).text();
  if (mod != nullptr && why != nullptr && *mod >= 0 && static_cast<std::size_t>(*mod) < host_mods().size())
    std::fprintf(stderr, "[mods] %s: setTyreForces: %s. The game's own forces act again\n", host_mods()[static_cast<std::size_t>(*mod)].id.c_str(), why->c_str());
  return {};
}

Value setup(HostContext& c, std::span<const Value> args) {
  int car = 0;
  if (Value wrong = on_track(arg(args, 0), car); !wrong.nil()) return wrong;
  static KeptAnswer kept[race::kCars];
  c.again = &kept[car];
  const race::CarSettings all = race::settings_of(car);
  const auto put = [&](Value::Map& to, std::string_view name, int axle, int setting) {
    if (const auto* v = race::find(all, axle < 0 ? static_cast<std::uint16_t>(setting) : race::axle_setting(axle, setting))) to.emplace_back(name, (*v)[0]);
  };
  const auto put_curve = [&](Value::Map& to, std::string_view name, int axle, int setting) {
    const auto* v = race::find(all, race::axle_setting(axle, setting));
    if (v == nullptr) return;
    Value::List points;
    for (std::size_t i = 0; i < v->size(); i += 2) points.push_back(Value::List{(*v)[i], (*v)[i + 1]});
    to.emplace_back(name, std::move(points));
  };
  Value::Map tyres, suspension, differential;
  for (int axle = 0; axle < 2; ++axle) {
    Value::Map t, s, d, surfaces;
    put(t, "grip", axle, race::kGrip);
    for (int i = 0; i < race::kSurfaceCount; ++i) put(surfaces, race::kSurfaceNames[i], axle, race::kSurfaces + i);
    t.emplace_back("surfaces", std::move(surfaces));
    for (int g = 0; g < race::kGrounds; ++g) {
      Value::Map ground;
      for (int i = 0; i < race::kGroundCurves; ++i) put_curve(ground, kCurves[i].name, axle, race::kCurves + g * race::kGroundCurves + i);
      t.emplace_back(kGrounds[g], std::move(ground));
    }
    put_curve(t, "camberGrip", axle, race::kCurves + race::kCamberCurve);
    if (const auto* m = race::find(all, race::axle_setting(axle, race::kModel)); m != nullptr && m->size() == race::kModelNumbers) {
      Value::Map is{{"kind", "magic"}};
      std::size_t next = 0;
      for (const std::string_view way : {"long", "lat"}) {
        Value::Map curve;
        for (const ModelField& f : kMagicCurve) curve.emplace_back(f.name, (*m)[next++]);
        is.emplace_back(way, std::move(curve));
      }
      for (const ModelField& f : kMagic) is.emplace_back(f.name, (*m)[next++]);
      t.emplace_back("model", std::move(is));
    } else {
      t.emplace_back("model", Value::Map{{"kind", "game"}});
    }
    for (const Field& f : kSuspension) put(s, f.name, axle, f.setting);
    for (const auto& [name, setting] : {std::pair{"damperBump", race::kBumpSlow}, std::pair{"damperRebound", race::kReboundSlow}}) {
      Value::Map damper;
      put(damper, "slow", axle, setting);
      put(damper, "fast", axle, setting + 1);
      s.emplace_back(name, std::move(damper));
    }
    for (const Field& f : kDifferential) put(d, f.name, axle, f.setting);
    tyres.emplace_back(kEnds[axle], std::move(t));
    suspension.emplace_back(kEnds[axle], std::move(s));
    if (!d.empty()) differential.emplace_back(kEnds[axle], std::move(d));
  }
  Value::Map centre;
  for (const Field& f : kCentre) put(centre, f.name, -1, f.setting);
  if (!centre.empty()) differential.emplace_back("centre", std::move(centre));
  return success(Value::Map{{"car", car}, {"tyres", std::move(tyres)}, {"suspension", std::move(suspension)}, {"differential", std::move(differential)}});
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
  host_register("physics.telemetry", &telemetry);
  host_register("physics.setup", &setup);
  host_register("physics.tyres", &tyres_begin);
  host_register("physics.wheels", &tyres_met);
  host_register("physics.forces", &tyres_give);
  host_register("physics.refused", &tyres_refused);
  host_register("physics.changed", &changed);
  host_register("physics.driving", &driving);
}

}  // namespace gt::mod
