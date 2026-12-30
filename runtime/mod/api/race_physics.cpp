#include "mod/api/race_physics.hpp"

#include "mod/api/race_camera.hpp"
#include "mod/api/race_memory.hpp"
#include "mod/api/race_scene.hpp"
#include "mod/api/race_track.hpp"
#include "mod/engine_sound.hpp"
#include "native/race_hooks.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

namespace gt::mod::race {
namespace {

// The world of the cars (R3LeafArray4) and a car in it (R3RaceCarRecord).
constexpr std::uint32_t kWorldCars = 0x04, kWorldCount = 0x08;
constexpr std::uint32_t kCarShown = 0x1d60;  // where it is drawn, y is up
constexpr std::uint32_t kCarContacts = 0x1f70;  // of its four wheels with the road
constexpr std::uint32_t kCarSize = 0x2100, kCarOnCourse = 0x08, kCarSpec = 0x0c, kCarState = 0x14e0;
// The car's state (R3CarPhysics).
constexpr std::uint32_t kCarPutBack = 0x2018 - kCarState;  // the state and all that is worked out from it
constexpr std::uint32_t kDriver = 0x03, kHeld = 0x0d, kPeriod = 0x4f4, kFrames = 0x4f8, kFuel = 0x5d4, kMass = 0x5d8, kBodyMass = 0x5dc,
                        kVelocity = 0x6cc;
constexpr float kFuelWeight = 0.74f, kFall = 9.8f;
// The session (RaceState).
constexpr std::uint32_t kSessionView = 0x5c8, kSessionPaused = 0x5b6;  // what moves the cameras; the race stands still
constexpr std::uint32_t kSessionStarted = 0x1c, kSessionFrames = 0x98, kSessionDrivers = 0x14c, kSessionCourse = 0x61c, kSessionOnline = 0x640;
// Who drives: two for each place, and which of them does. A person's plays back what was recorded, or records.
constexpr std::uint32_t kDriverList = 0x04, kDriverChosen = 0x24, kPersonPlaysBack = 0xa8;

// What the mods want of each factor, the last one on top.
std::array<std::vector<std::pair<int, float>>, kFactors> g_wanted;

// And of each setting of each car. Where two settings say the same in other words, the later one counts.
struct WantedSetting {
  int mod;
  std::uint64_t order;
  std::vector<float> value;
};
std::array<std::array<std::vector<WantedSetting>, kSettings>, kCars> g_wanted_settings;
std::uint64_t g_order = 0;
using Shared = std::shared_ptr<const CarSettings>;  // null: none
std::array<Shared, kCars> g_settings;  // what comes of it

// The numbers of a car's block that a factor changes, and which way: power, weight, grip, brakes, downforce.
struct Number {
  std::uint16_t offset;
  std::array<std::int8_t, kCarFactors> ways;
  float factor(const float* factors) const {
    float out = 1;
    for (std::size_t i = 0; i < kCarFactors; ++i) {
      if (ways[i] > 0) out *= factors[i];
      if (ways[i] < 0) out /= factors[i];
    }
    return out;
  }
};
constexpr int kTorquePoints = 24;
constexpr Number kNumbers[] = {
    // Mass, body mass, height of the centre times body mass over the track, moments of inertia
    {0x068, {0, 1, 0, 0, 0}}, {0x06c, {0, 1, 0, 0, 0}}, {0x054, {0, 1, 0, 0, 0}}, {0x140, {0, 1, 0, 0, 0}},
    {0x144, {0, 1, 0, 0, 0}}, {0x148, {0, 1, 0, 0, 0}},
    // One over them, with their levers
    {0x14c, {0, -1, 0, 0, 0}}, {0x150, {0, -1, 0, 0, 0}}, {0x154, {0, -1, 0, 0, 0}}, {0x158, {0, -1, 0, 0, 0}},
    {0x15c, {0, -1, 0, 0, 0}}, {0x160, {0, -1, 0, 0, 0}}, {0x164, {0, -1, 0, 0, 0}},
    // What the car weighs, in all and per axle; two over what stands on an axle
    {0x13cc, {0, 1, 0, 0, 0}}, {0x13d0, {0, 1, 0, 0, 0}}, {0x13d4, {0, 1, 0, 0, 0}}, {0x13d8, {0, 1, 0, 0, 0}},
    {0x13dc, {0, 1, 0, 0, 0}}, {0x13f0, {0, -1, 0, 0, 0}}, {0x13f4, {0, -1, 0, 0, 0}},
    // The tyres' grip per axle: the game's own percentage works here
    {0x1350, {0, 0, 1, 0, 0}}, {0x1354, {0, 0, 1, 0, 0}},
    // Brake torque per axle, the hand brake's, radius over torque, brake force of the car, mass over it
    {0x13a0, {0, 0, 0, 1, 0}}, {0x13a4, {0, 0, 0, 1, 0}}, {0x13a8, {0, 0, 0, 1, 0}}, {0x13c4, {0, 0, 0, -1, 0}},
    {0x13c8, {0, 0, 0, -1, 0}}, {0x13b0, {0, 0, 0, 1, 0}}, {0x13ac, {0, 1, 0, -1, 0}},
    // Downforce per axle, and what the floor sucks
    {0x1404, {0, 0, 0, 0, 1}}, {0x1408, {0, 0, 0, 0, 1}}, {0x141c, {0, 0, 0, 0, 1}},
    // The torque limit of a car that has one; the torque curve follows (kNumberCount)
    {0x24c, {1, 0, 0, 0, 0}},
};
constexpr std::size_t kNumberCount = std::size(kNumbers) + kTorquePoints;
constexpr Number number(std::size_t i) {
  if (i < std::size(kNumbers)) return kNumbers[i];
  return {static_cast<std::uint16_t>(0x1dc + 4 * (i - std::size(kNumbers))), {1, 0, 0, 0, 0}};
}

// A place in the world: the game's own block and what was written over it. What the game itself has written since
// then is taken as its new own numbers.
struct Slot {
  bool changed = false;
  SpecBlock own{}, written{};
  Shared settings;
  std::array<float, kCarFactors> factors{};
  float seconds = 0;  // of its last step
  std::array<std::array<float, 2>, 4> lag{};  // the slip a magic tyre has built up, along and across
  // As it was before the step, for a car that a step throws off; and when that happened last.
  std::array<std::uint8_t, kCarPutBack> before{};
  std::array<std::array<float, 2>, 4> lag_before{};
  std::uint32_t thrown = 0;
};
std::array<Slot, kCars> g_slots;
CurveRoom* g_room = nullptr;  // one for each car and one to try, in the game's memory

struct Push {
  int car;
  float x, y, z;
};
struct Placing {
  int car;
  float distance;
};
std::vector<Push> g_pushes;
std::vector<Push> g_waiting;  // for a car the game still holds at its start
std::vector<Placing> g_placings;
std::vector<std::pair<int, TyreForces>> g_wanted_forces;  // by mod, the last one's count

std::uint32_t g_organizer = 0, g_session = 0, g_world = 0;
using Wanted = std::array<float, kFactors>;
constexpr Wanted kNormal = [] {
  Wanted out;
  out.fill(1);
  return out;
}();

// The game keeps no path of a race for its replay, only what the player pressed at every step, and drives the race
// again. So the replay needs the same physics at the same step: this is what was in effect since step `from`.
struct Moment {
  std::uint32_t from = 0;
  Wanted wanted = kNormal;
  std::array<Shared, kCars> settings{};
  std::vector<Push> pushes;
  std::vector<Placing> placings;
  std::optional<TyreForces> forces{};
};
bool same_settings(const std::array<Shared, kCars>& a, const std::array<Shared, kCars>& b) {
  return std::equal(a.begin(), a.end(), b.begin(), [](const Shared& x, const Shared& y) { return x == y || (x && y && *x == *y); });
}
std::vector<Moment> g_moments;
constexpr std::size_t kMostMoments = 200'000;  // shortcut: a mod that changes something at every step for an hour gets a wrong replay
std::size_t g_moment = 0;    // the one the replay is at
std::uint32_t g_at = 0;      // steps since the cars were put on the grid
bool g_on_grid = false;      // and none of them yet
bool g_replay = false;

int g_cars = 0;
int g_player = 0;  // the place of the player's car
int g_told = 0;        // how often the log has said that one was
bool g_ran = false;     // the cars took a step with the guard in this run
bool g_guard = false;  // a mod has a hand in this race: no car of it may be thrown off
std::optional<TyreForces> g_forces;  // of the player's tyres in the step that runs
bool g_online = false;
float g_gravity = 1;  // in effect in the frame that runs
float g_step = 1;     // the part of a frame that passes in this run of the race
float g_phase = 0;    // of the race's clock, 0 to 1
float g_step_seconds = 0;
float g_credit = 0;     // steps a replay owes
std::array<std::array<std::uint32_t, 2>, kCars> g_rates{};

// The player's car is 0, the others follow in the order they stand in the world.
int slot_of(int car) { return car == 0 ? g_player : car <= g_player ? car - 1 : car; }

Wanted wanted() {
  Wanted out = kNormal;
  for (std::size_t i = 0; i < kFactors; ++i)
    if (!g_wanted[i].empty()) out[i] = g_wanted[i].back().second;
  return out;
}

// Slow motion makes the race's step smaller; faster than normal takes several, none longer than the game's own.
float runs_for(const Wanted& wanted) { return std::ceil(wanted[kGameSpeed]) * wanted[kStepsPerFrame]; }

// What a car with these numbers of its own drives with.
void change(SpecBlock& block, int place, const float* factors, const Shared& settings) {
  if (settings != nullptr && g_room != nullptr) apply_settings(block, *settings, g_room[place]);
  for (std::size_t i = 0; i < kNumberCount; ++i) {
    const Number n = number(i);
    if (const float by = n.factor(factors); by != 1.0f)
      block[n.offset / 4] = std::bit_cast<std::uint32_t>(std::bit_cast<float>(block[n.offset / 4]) * by);
  }
}

// The game's own numbers of a car, whatever is written over them.
SpecBlock own_numbers(const Slot& slot, const SpecBlock& block) {
  SpecBlock own = block;
  for (std::size_t i = 0; slot.changed && i < block.size(); ++i)
    if (block[i] == slot.written[i]) own[i] = slot.own[i];
  return own;
}

void apply(int place, std::uint32_t car, const float* factors, const Shared& settings) {
  Slot& slot = g_slots[static_cast<std::size_t>(place)];
  const bool none = settings == nullptr && std::all_of(factors, factors + kCarFactors, [](float f) { return f == 1; });
  if (none && !slot.changed) return;
  const std::uint32_t spec = car + kCarSpec, state = car + kCarState;
  auto& block = at<SpecBlock>(spec);
  const bool touched = !slot.changed || std::memcmp(&block, &slot.written, sizeof block) != 0;
  if (touched) slot.own = own_numbers(slot, block);
  if (touched || settings != slot.settings || !std::equal(factors, factors + kCarFactors, slot.factors.begin())) {
    slot.written = slot.own;
    change(slot.written, place, factors, settings);
    block = slot.written;
    slot.settings = settings;
    std::copy(factors, factors + kCarFactors, slot.factors.begin());
  }
  // The game adds the two up only when it puts the car down (0x00145984).
  const float fuel = at<float>(state + kFuel) * kFuelWeight;
  at<float>(state + kMass) = fuel + at<float>(spec + 0x68);
  at<float>(state + kBodyMass) = fuel + at<float>(spec + 0x6c);
  slot.changed = !none;
}

std::uint32_t car_at(std::uint32_t world, int slot) {
  return at<std::uint32_t>(world + kWorldCars) + static_cast<std::uint32_t>(slot) * kCarSize;
}

// The car a person drives: the others are driven by the game (2) or replayed as a ghost (4).
int player_slot(std::uint32_t world) {
  for (int slot = 0; slot < g_cars; ++slot)
    if (at<std::int8_t>(car_at(world, slot) + kCarState + kDriver) == 0) return slot;
  return 0;
}

// Whether the player's car is driven from the recording of the race that was just run.
bool plays_back(std::uint32_t session, int slot) {
  const std::uint32_t drivers = at<std::uint32_t>(session + kSessionDrivers);
  const auto chosen = drivers == 0 ? -1 : at<std::int8_t>(drivers + kDriverChosen + static_cast<std::uint32_t>(slot));
  if (chosen < 0) return false;
  const std::uint32_t driver = at<std::uint32_t>(drivers + kDriverList + 8 * static_cast<std::uint32_t>(slot) + 4 * static_cast<std::uint32_t>(chosen));
  return driver != 0 && at<std::uint8_t>(driver + kPersonPlaysBack) != 0;
}

// What is in effect in the step that is about to run: what the mods want, or in a replay what they wanted then.
Moment moment() {
  if (g_online) return {};
  if (!g_replay) return {g_at, wanted(), g_settings, {}, {}, g_wanted_forces.empty() ? std::nullopt : std::optional(g_wanted_forces.back().second)};
  while (g_moment + 1 < g_moments.size() && g_moments[g_moment + 1].from <= g_at) ++g_moment;
  Moment now = g_moments.empty() || g_moments[g_moment].from > g_at ? Moment{} : g_moments[g_moment];
  if (now.from != g_at) now.pushes.clear(), now.placings.clear();
  return now;
}

// What takes effect now, in the game's log: each change of the settings, the first push and the first placing of a race.
bool g_logged_push = false, g_logged_place = false;
void log(const Moment& now, const Moment& last) {
  const Wanted& before = last.wanted;
  static constexpr const char* kNames[] = {"power", "weight", "grip", "brakes", "downforce"};
  if (now.wanted[kGravity] != before[kGravity]) std::fprintf(stderr, "[gtts] physics gravity=%g\n", static_cast<double>(now.wanted[kGravity]));
  if (now.wanted[kGameSpeed] != before[kGameSpeed]) std::fprintf(stderr, "[gtts] physics gameSpeed=%g\n", static_cast<double>(now.wanted[kGameSpeed]));
  if (now.wanted[kStepsPerFrame] != before[kStepsPerFrame]) std::fprintf(stderr, "[gtts] physics stepsPerFrame=%g\n", static_cast<double>(now.wanted[kStepsPerFrame]));
  if (now.forces.has_value() != last.forces.has_value()) std::fprintf(stderr, "[gtts] physics tyre forces %s\n", now.forces ? "of a mod" : "of the game");
  for (int car = 0; car < g_cars; ++car)
    for (std::size_t i = 0; i < kCarFactors; ++i)
      if (const std::size_t f = factor_of(car, i); now.wanted[f] != before[f])
        std::fprintf(stderr, "[gtts] physics car %d %s=%g\n", car, kNames[i], static_cast<double>(now.wanted[f]));
  for (int car = 0; car < g_cars; ++car)
    if (const Shared& s = now.settings[static_cast<std::size_t>(car)]; s != last.settings[static_cast<std::size_t>(car)])
      std::fprintf(stderr, "[gtts] physics car %d: %zu of its settings are changed\n", car, s == nullptr ? 0 : s->size());
  if (!g_logged_push) {
    for (const Push& p : now.pushes) {
      std::fprintf(stderr, "[gtts] physics push car %d by %g %g %g\n", p.car, static_cast<double>(p.x), static_cast<double>(p.y), static_cast<double>(p.z));
      g_logged_push = true;
    }
  }
  if (!g_logged_place) {
    for (const Placing& p : now.placings) {
      std::fprintf(stderr, "[gtts] physics place car %d at %g m\n", p.car, static_cast<double>(p.distance));
      g_logged_place = true;
    }
  }
}

void before_the_cars_move(std::uint32_t world) {
  g_world = world;
  g_cars = std::clamp(at<std::int32_t>(world + kWorldCount), 0, kCars);
  g_player = player_slot(world);
  if (g_on_grid) {
    g_on_grid = false;
    g_at = 0;
    g_moment = 0;
    g_replay = g_session != 0 && plays_back(g_session, g_player);
    if (!g_replay) g_moments.clear();
    g_waiting.clear();
    g_logged_push = g_logged_place = false;
    track_grid();
    // The step was set before the grid was known: in the replay it has to be that of the race's first.
    const Wanted first = moment().wanted;
    if (g_replay) g_step = first[kGameSpeed] / runs_for(first);
    for (Slot& slot : g_slots) slot.lag = {}, slot.thrown = 0;
  }
  std::erase_if(g_waiting, [](const Push& p) {
    if (held(p.car)) return false;
    g_pushes.push_back(p);
    return true;
  });
  Moment now = moment();
  if (!g_replay && !g_online) {
    now.pushes = std::move(g_pushes);
    now.placings = std::move(g_placings);
    static const Moment untouched;
    const Moment& last = g_moments.empty() ? untouched : g_moments.back();
    const bool same = now.pushes.empty() && now.placings.empty() && now.wanted == last.wanted && same_settings(now.settings, last.settings) && now.forces == last.forces;
    if (!same && g_moments.size() < kMostMoments) {
      log(now, last);
      g_moments.push_back(now);
    }
  }
  g_pushes.clear();
  g_placings.clear();
  ++g_at;
  g_gravity = now.wanted[kGravity];
  g_guard = !g_moments.empty() && !g_online;
  g_forces = now.forces;
  for (const Placing& p : now.placings)
    if (p.car < g_cars) put_down(world, slot_of(p.car), p.distance), g_slots[static_cast<std::size_t>(slot_of(p.car))].lag = {};
  for (int car = 0; car < g_cars; ++car) {
    const int slot = slot_of(car);
    apply(slot, car_at(world, slot), &now.wanted[factor_of(car, 0)], now.settings[static_cast<std::size_t>(car)]);
    g_slots[static_cast<std::size_t>(slot)].seconds = at<float>(car_at(world, slot) + kCarState + kPeriod) * g_step;
  }
  for (int slot = 0; g_step != 1.0f && slot < g_cars; ++slot) {  // each car has its own time already: the game's help for the slow
    const std::uint32_t state = car_at(world, slot) + kCarState;
    std::memcpy(g_rates[static_cast<std::size_t>(slot)].data(), &at<std::uint32_t>(state + kPeriod), 8);
    at<float>(state + kPeriod) *= g_step;
    at<float>(state + kFrames) /= g_step;
  }
  for (int slot = 0; g_guard && slot < g_cars; ++slot) {
    Slot& s = g_slots[static_cast<std::size_t>(slot)];
    std::memcpy(s.before.data(), &at<std::uint8_t>(car_at(world, slot) + kCarState), s.before.size());
    s.lag_before = s.lag;
  }
  for (const Push& p : now.pushes) {
    if (p.car >= g_cars) continue;
    const std::uint32_t velocity = car_at(world, slot_of(p.car)) + kCarState + kVelocity;  // z is up there
    at<float>(velocity) += p.x;
    at<float>(velocity + 4) -= p.z;
    at<float>(velocity + 8) += p.y;
  }
  track_step(g_session, world, g_step);
}

// A car whose numbers are none any more, or none a car can have: the next step could not even look up the road below it.
bool thrown_off(std::uint32_t state) {
  const auto within = [&](std::uint32_t from, std::initializer_list<std::uint32_t> fields, float most) {
    return std::all_of(fields.begin(), fields.end(), [&](std::uint32_t f) { return std::fabs(at<float>(from + f)) <= most; });  // no NaN is
  };
  if (!within(state, {0x10, 0x14, 0x18, 0x590, 0x5fc, 0x600, 0x704}, 1e5f) || !within(state, {0x6c4, 0x6c8, 0x6cc, 0x6d0, 0x6d4}, 500) ||
      !within(state, {0x6f0, 0x6f4, 0x6f8, 0x6fc, 0x700}, 100) || !within(state, {0x51c, 0x520, 0x5a8, 0x5d4, 0x6a4, 0x6b4, 0x6b8, 0x6bc}, 1e9f))
    return true;
  for (std::uint32_t wheel = state + 0x70; wheel < state + 0x70 + 4 * 0x118; wheel += 0x118)
    if (!within(wheel, {0x34, 0xcc, 0xd4}, 1e4f) || !within(wheel, {0x2c, 0x30, 0x3c, 0x54, 0x58, 0x74, 0x88, 0x8c, 0x9c, 0xd8, 0xdc, 0xe0}, 1e9f)) return true;
  return false;
}

// Such a car goes back to where the step found it, and drives with the game's own numbers from there. When that does
// not help it stands still there. The replay takes the same steps, so it does the same.
void guard(std::uint32_t world, int slot) {
  if (slot < 0 || slot >= g_cars) return;
  const std::uint32_t car = car_at(world, slot), state = car + kCarState;
  if (!thrown_off(state)) return;
  Slot& s = g_slots[static_cast<std::size_t>(slot)];
  std::memcpy(&at<std::uint8_t>(state), s.before.data(), s.before.size());
  s.lag = s.lag_before;
  static constexpr std::array<float, kCarFactors> kOwn = {1, 1, 1, 1, 1};
  apply(slot, car, kOwn.data(), nullptr);
  if (s.thrown != 0 && g_at - s.thrown < 120) {
    for (std::uint32_t at_ = 0x6b4; at_ < 0x704; at_ += 4) at<float>(state + at_) = 0;  // what it speeds up by, its speeds, its lean
    at<float>(state + 0x5fc) = at<float>(state + 0x600) = 0;
    for (std::uint32_t wheel = state + 0x70; wheel < state + 0x70 + 4 * 0x118; wheel += 0x118)
      for (const std::uint32_t f : {0x2cu, 0x30u, 0x34u, 0x40u, 0x44u, 0x48u, 0xd4u}) at<float>(wheel + f) = 0;
  }
  s.thrown = g_at;
  int number = 0;
  while (slot_of(number) != slot) ++number;
  if (slot == g_player) g_forces.reset();
  if (g_replay) return;
  for (std::size_t i = 0; i < kCarFactors; ++i) g_wanted[factor_of(number, i)].clear();
  for (auto& all : g_wanted_settings[static_cast<std::size_t>(number)]) all.clear();
  g_settings[static_cast<std::size_t>(number)] = nullptr;
  if (slot == g_player) g_wanted_forces.clear();
  if (++g_told <= 1000)
    std::fprintf(stderr, "[gtts] physics car %d was thrown off by its numbers: it drives with the game's again\n", number);
}
int place_at(std::uint32_t state) { return static_cast<int>((state - kCarState - car_at(g_world, 0)) / kCarSize); }

// One side of a tyre by Pacejka's formula: `x` is B times the slip, 1 what the tyre holds at most.
float magic(float x, float c, float e) { return std::sin(c * std::atan(x - e * (x - std::atan(x)))); }

// The forces of the tyres have been worked out and act next: those of a mod go in their place. Below 2 m/s the game's
// own stay, they let a car stand on a hill; up to 4 m/s one goes over into the other.
void tyre_forces(std::uint32_t holder) {
  const std::uint32_t state = at<std::uint32_t>(holder + 0x08), spec = at<std::uint32_t>(holder + 0x0c);
  const int place = place_at(state);
  if (place < 0 || place >= g_cars) return;
  Slot& slot = g_slots[static_cast<std::size_t>(place)];
  const TyreForces* given = place == g_player && g_forces ? &*g_forces : nullptr;
  if (given == nullptr && slot.settings == nullptr) return;
  const float dt = at<float>(state + kPeriod), mass = at<float>(state + kMass);
  for (std::uint32_t i = 0; i < 4; ++i) {
    const std::uint32_t axle = i / 2, wheel = state + 0x70 + 0x118 * i, contact = state - kCarState + kCarContacts + 0x24 * i;
    const std::vector<float>* model = slot.settings == nullptr ? nullptr : find(*slot.settings, axle_setting(static_cast<int>(axle), kModel));
    if (given == nullptr && (model == nullptr || model->size() != kModelNumbers)) continue;
    const auto w = [&](std::uint32_t field) -> float& { return at<float>(wheel + field); };
    const float sine = at<float>(contact + 0x0c), cosine = at<float>(contact + 0x10), tread = w(0x34), holds = w(0x58);
    const float along = w(0x30) * cosine - w(0x2c) * sine, across = w(0x30) * sine + w(0x2c) * cosine, speed = std::hypot(along, across);
    const float share = std::clamp((speed - 2) / 2, 0.0f, 1.0f);
    float force = 0, left = 0;
    if (given != nullptr) {
      force = (*given)[i][0], left = -(*given)[i][1];
    } else if (holds > 0) {
      const float* m = model->data();  // b, c, d, e along, the same across, by load, both together, lag along, across
      const float over = std::max(std::fabs(along), 3.0f), radius = at<float>(spec + 0x318 + 4 * axle);
      const float usual = at<float>(spec + 0x13d8 + 4 * axle) / 2, holds_now = holds * std::clamp(1 - m[8] * (w(0x54) / usual - 1), 0.05f, 4.0f);
      const float slip[2] = {std::clamp((tread - along) / over, -100.0f, 100.0f), std::clamp(across / over, -100.0f, 100.0f)};
      const float moves[2] = {at<float>(spec + 0x340 + 4 * axle) * radius, 8 / mass};  // how fast a newton changes that speed
      float x[2];
      for (std::size_t k = 0; k < 2; ++k) {
        float& now = slot.lag[i][k];
        const float follows = m[10 + k] > 0 ? 1 - std::exp(-speed * dt / m[10 + k]) : 1;
        now += (slip[k] - now) * follows;
        // A tyre too stiff for the length of the step would throw the wheel to and fro: it is as stiff as the step allows.
        const float slope = m[4 * k] * m[4 * k + 1], kick = dt * moves[k] * slope * m[4 * k + 2] * holds_now / over;
        x[k] = now * slope * (follows > 0 && kick * follows > 3 - 1.5f * follows ? (3 - 1.5f * follows) / (kick * follows) : 1.0f);
      }
      const float both = std::hypot(x[0], x[1]);
      float f[2];
      for (std::size_t k = 0; k < 2; ++k) {
        const float c = m[4 * k + 1], e = m[4 * k + 3];
        const float alone = magic(x[k] / c, c, e), shared = both > 0 ? x[k] / both * magic(both / c, c, e) : 0;
        f[k] = m[4 * k + 2] * holds_now * (alone + (shared - alone) * m[9]);
      }
      force = f[0], left = f[1];
      if (share > 0) w(0x68) = std::max(m[2], m[6]) * holds_now / holds;
    } else {
      slot.lag[i] = {};
    }
    const bool drives = at<std::int8_t>(wheel + 0x51) > 0;
    for (const std::uint32_t f : {0x88u, 0x94u}) {
      w(f) = w(f) * (1 - share) + (drives ? force * share : 0);
      w(f + 4) = w(f + 4) * (1 - share) + (drives ? 0 : force * share);
    }
    w(0x74) += (left - w(0x74)) * share;
    w(0x44) *= 1 - share, w(0x48) *= 1 - share;
    if (share > 0 && holds > 0) w(0x64) = std::fabs(force) / holds, w(0x6c) = std::fabs(left) / holds;
  }
}

void after_the_cars_moved(std::uint32_t world) {
  g_ran = g_guard;
  for (int slot = 0; g_guard && slot < g_cars; ++slot) guard(world, slot);
  if (g_step == 1.0f) return;
  for (int slot = 0; slot < g_cars; ++slot)
    std::memcpy(&at<std::uint32_t>(car_at(world, slot) + kCarState + kPeriod), g_rates[static_cast<std::size_t>(slot)].data(), 8);
}

// Runs of the race's step in this frame. A replay has to take the steps of its race, so what a mod wants on top of
// that leaves out whole steps or adds some; in the race itself slow motion makes them smaller and stays smooth.
std::uint32_t steps(std::uint32_t session, std::uint32_t step, std::uint32_t clock_part) {
  g_session = session;
  g_online = at<std::uint32_t>(session + kSessionOnline) != 0;
  const Wanted now = moment().wanted;
  const float speed = now[kGameSpeed];
  const float extra = g_replay ? wanted()[kGameSpeed] : 1.0f;
  const bool paused = at<float>(step) == 0.0f;
  g_step = 1;
  g_step_seconds = 0;
  if (paused || g_online) return 1;
  float runs = 1;
  if (speed != 1.0f || now[kStepsPerFrame] != 1.0f) {
    runs = runs_for(now);
    g_step = speed / runs;
    g_step_seconds = at<float>(step);
    at<float>(step) = g_step_seconds * g_step;
  } else if (g_phase != 0.0f) {
    at<std::uint32_t>(clock_part) = 0;
    g_phase = 0;
  }
  if (extra == 1.0f) return static_cast<std::uint32_t>(runs);
  g_credit += runs * extra;
  const float whole = std::floor(g_credit);
  g_credit -= whole;
  return static_cast<std::uint32_t>(whole);
}

void step_done(std::uint32_t session, std::uint32_t step, std::uint32_t clock_part, std::uint32_t frames_before) {
  if (g_step_seconds == 0.0f) return;
  at<float>(step) = g_step_seconds * g_step;
  auto& frames = at<std::uint32_t>(session + kSessionFrames);
  if (frames != frames_before) {  // it stands still in the pause menu
    g_phase += g_step;
    if (g_phase >= 1.0f) g_phase -= 1.0f;
    else frames = frames_before;
    at<std::uint32_t>(clock_part) = static_cast<std::uint32_t>(g_phase * 50.0f);
  }
}

std::uint32_t g_frames_before = 0;

}  // namespace

void put_down(std::uint32_t world, int slot, float distance) {
  if (g_session == 0) return;
  std::uint32_t course = at<std::uint32_t>(g_session + kSessionCourse);
  if (course == 0) return;
  float position[3], turn[3];
  // The metre on the lap; the place there, and which way the road goes.
  const float on_lap = game_function<float(float, std::uint32_t*)>(0x000cebc8)(distance, &at<std::uint32_t>(course));
  game_function<void(float, float, std::uint32_t*, float*, float*, std::uint32_t)>(0x000cf90c)(
      on_lap, 0.0f, &at<std::uint32_t>(course), position, turn, 6);
  auto* cars = &at<std::uint8_t>(world);
  game_function<std::uint32_t(void*, std::int32_t, float*, float*, std::int32_t)>(0x00149484)(cars, slot, position, turn, 0);
  game_function<std::uint32_t(void*, std::uint32_t)>(0x001495a0)(cars, static_cast<std::uint32_t>(slot));
}

ModSet change_physics(int mod, const Physics& change) {
  ModSet covered = 0;
  for (std::size_t i = 0; i < kFactors; ++i) {
    if (!change[i]) continue;
    std::erase_if(g_wanted[i], [mod](const auto& w) { return w.first == mod; });
    if (!g_wanted[i].empty() && g_wanted[i].back().first >= 0) covered |= mod_bit(g_wanted[i].back().first);
    g_wanted[i].emplace_back(mod, *change[i]);
  }
  return covered;
}

// The settings of a car as the mods want them together: of each the last mod's.
static void settle(int car) {
  const auto& wanted = g_wanted_settings[static_cast<std::size_t>(car)];
  auto all = std::make_shared<CarSettings>();
  const auto order = [&](int axle, std::initializer_list<int> which) {
    std::uint64_t last = 0;
    for (const int k : which)
      if (const auto& w = wanted[axle_setting(axle, k)]; !w.empty()) last = std::max(last, w.back().order);
    return last;
  };
  for (std::uint16_t key = 0; key < kSettings; ++key) {
    if (wanted[key].empty()) continue;
    const int axle = key / kAxleSettings, k = key < kTorqueSplit ? key % kAxleSettings : -1;
    const auto beaten = [&](std::initializer_list<int> by) { return order(axle, by) > wanted[key].back().order; };
    if ((k == kSpring && beaten({kFrequency})) || (k == kFrequency && beaten({kSpring})) ||
        (k >= kBumpSlow && k <= kReboundFast && beaten({kDampingRatio})) ||
        (k == kDampingRatio && beaten({kBumpSlow, kBumpFast, kReboundSlow, kReboundFast})))
      continue;
    all->push_back({key, wanted[key].back().value});
  }
  g_settings[static_cast<std::size_t>(car)] = all->empty() ? nullptr : std::move(all);
}

ModSet change_settings(int mod, int car, const CarSettings& settings) {
  ModSet covered = 0;
  ++g_order;
  for (const Setting& s : settings) {
    auto& all = g_wanted_settings[static_cast<std::size_t>(car)][s.key];
    std::erase_if(all, [mod](const auto& w) { return w.mod == mod; });
    if (!all.empty() && all.back().mod >= 0) covered |= mod_bit(all.back().mod);
    all.push_back({mod, g_order, s.value});
  }
  if (!settings.empty()) settle(car);
  return covered;
}

CarSettings settings_of(int car) {
  if (g_world == 0 || car < 0 || car >= g_cars) return {};
  const int place = slot_of(car);
  const auto& block = at<SpecBlock>(car_at(g_world, place) + kCarSpec);
  const bool as_it_was = g_replay || g_online;
  // What was asked for since the last step counts, too.
  const Shared set = as_it_was ? g_slots[static_cast<std::size_t>(place)].settings : g_settings[static_cast<std::size_t>(car)];
  CarSettings all;
  if (as_it_was) {
    all = read_settings(block);
  } else {
    SpecBlock next = own_numbers(g_slots[static_cast<std::size_t>(place)], block);
    const Wanted factors = wanted();
    change(next, kCars, &factors[factor_of(car, 0)], set);
    all = read_settings(next);
  }
  for (int axle = 0; axle < 2; ++axle)  // no number of the game's
    if (const auto* model = set == nullptr ? nullptr : find(*set, axle_setting(axle, kModel)))
      *std::find_if(all.begin(), all.end(), [&](const Setting& s) { return s.key == axle_setting(axle, kModel); }) = {axle_setting(axle, kModel), *model};
  return all;
}
bool car_takes(int car, std::uint16_t key) {
  return g_world == 0 || car >= g_cars || takes(at<SpecBlock>(car_at(g_world, slot_of(car)) + kCarSpec), key);
}
std::optional<CarTelemetry> telemetry_of(int car) {
  if (g_world == 0 || car < 0 || car >= g_cars) return std::nullopt;
  const std::uint32_t c = car_at(g_world, slot_of(car));
  return read_telemetry(&at<std::uint8_t>(c + kCarSpec), &at<std::uint8_t>(c + kCarState), &at<std::uint8_t>(c + kCarContacts));
}
std::optional<std::array<WheelState, 4>> wheels_of_player() {
  if (g_world == 0 || g_player >= g_cars) return std::nullopt;
  const std::uint32_t car = car_at(g_world, g_player);
  std::array<WheelState, 4> out;
  for (std::uint32_t i = 0; i < 4; ++i) {
    const std::uint32_t wheel = car + kCarState + 0x70 + 0x118 * i, contact = car + kCarContacts + 0x24 * i;
    const auto w = [&](std::uint32_t field) { const float v = at<float>(wheel + field); return std::isfinite(v) ? v : 0.0f; };
    const float sine = at<float>(contact + 0x0c), cosine = at<float>(contact + 0x10);
    const float along = w(0x30) * cosine - w(0x2c) * sine, across = w(0x30) * sine + w(0x2c) * cosine, over = std::max(std::fabs(along), 3.0f);
    constexpr float kDegrees = 57.29578f;
    out[i] = {(w(0x34) - along) / over, std::atan(-across / over) * kDegrees + 0.0f, along, across, w(0x34), w(0x54), w(0x58), w(0x1c) * kDegrees + 0.0f,
              -w(0x10) * kDegrees + 0.0f, at<std::uint8_t>(wheel + 0xe9)};
  }
  return out;
}
void give_forces(int mod, const std::optional<TyreForces>& forces) {
  std::erase_if(g_wanted_forces, [mod](const auto& w) { return w.first == mod; });
  if (forces) g_wanted_forces.emplace_back(mod, *forces);
}
std::uint32_t steps_done() { return g_at; }
float step_seconds(int car) { return car < 0 || car >= g_cars ? 0 : g_slots[static_cast<std::size_t>(slot_of(car))].seconds; }

void reset_physics(int mod) {
  for (auto& all : g_wanted) std::erase_if(all, [mod](const auto& w) { return w.first == mod; });
  for (int car = 0; car < kCars; ++car) {
    bool any = false;
    for (auto& all : g_wanted_settings[static_cast<std::size_t>(car)]) any |= std::erase_if(all, [mod](const auto& w) { return w.mod == mod; }) != 0;
    if (any) settle(car);
  }
  give_forces(mod, std::nullopt);
}

int cars() { return g_cars; }
bool stand_still(bool still) {
  if (g_session == 0 || g_online) return false;
  return game_function<std::uint32_t(void*, std::uint32_t)>(0x000d3744)(&at<std::uint8_t>(g_session), still ? 1 : 0) != 0;
}
bool car_place(float place[3]) {
  if (g_world == 0 || g_player >= g_cars) return false;
  std::memcpy(place, &at<float>(car_at(g_world, g_player) + kCarShown), 12);
  return true;
}
std::string car_name() {
  if (g_session == 0) return {};
  const std::uint32_t entry = game_function<std::uint32_t(void*, std::int32_t)>(0x000da700)(&at<std::uint8_t>(g_session), g_player);
  if (entry == 0) return {};
  const std::uint64_t code = game_function<std::uint64_t(void*)>(0x000a1ee0)(&at<std::uint8_t>(entry + 8));
  char name[256] = {};
  game_function<void(std::uint32_t, std::uint32_t, char*, std::uint32_t)>(0x0012d1ec)(static_cast<std::uint32_t>(code), static_cast<std::uint32_t>(code >> 32), name, sizeof name);
  return name;
}
std::string course_label() {
  if (g_session == 0) return {};
  const char* label = game_function<const char*(void*)>(0x000d6458)(&at<std::uint8_t>(g_session));
  return label == nullptr ? "" : label;
}
bool stands_still() { return g_session != 0 && at<std::uint8_t>(g_session + kSessionPaused) != 0; }
int place_of(int car) { return slot_of(car); }
std::uint32_t world() { return g_world; }

bool held(int car) {
  return g_world != 0 && at<std::uint8_t>(car_at(g_world, slot_of(car)) + kCarState + kHeld) != 0;
}

bool started() { return g_session != 0 && at<std::uint8_t>(g_session + kSessionStarted) != 0; }

void push(int car, float x, float y, float z) {
  if (!held(car)) return g_pushes.push_back({car, x, y, z});
  // It would have no effect: it waits until the car is let go, and the last one counts.
  std::erase_if(g_waiting, [car](const Push& p) { return p.car == car; });
  g_waiting.push_back({car, x, y, z});
}

void place(int car, float distance) {
  g_placings.push_back({car, distance});
}

// A race that nobody changed yet has no moment, its replay has those of the race.
bool altered() { return !g_moments.empty() || !g_pushes.empty() || !g_waiting.empty() || !g_placings.empty() || !g_wanted_forces.empty() || (!g_replay && (wanted() != kNormal || !same_settings(g_settings, {}))); }
bool replaying() { return g_replay; }
bool online() { return g_online; }

void leave() {
  leave_camera();
  leave_scene();
  g_wanted = {};
  for (auto& car : g_wanted_settings)
    for (auto& all : car) all.clear();
  g_settings = {};
  g_wanted_forces.clear();
  g_forces.reset();
  g_guard = g_ran = false;
  g_told = 0;
  g_pushes.clear();
  g_waiting.clear();
  g_placings.clear();
  g_moments.clear();
  g_organizer = g_session = g_world = 0;
  g_replay = g_on_grid = g_online = false;
  g_cars = 0;
}

std::uint32_t hook(std::uint32_t point, std::uint32_t a, std::uint32_t b, std::uint32_t c) {
  switch (point) {
    case GT_RACE_FRAME: g_organizer = a; return camera_frame(a);
    case GT_RACE_GRID:
      // Every start begins with place 0. After each lap of a time trial the ghost alone is put down again, on place 1.
      if (b != 0) break;
      g_on_grid = true;
      camera_grid();
      break;
    case GT_RACE_CAMERA: camera_moved(a); break;
    case GT_RACE_LIGHT: scene_picture(a); break;
    case GT_RACE_SKY: return sky_word();
    case GT_RACE_STEP: {
      const std::uint32_t runs = steps(a, b, c);
      g_frames_before = at<std::uint32_t>(a + kSessionFrames);
      return runs;
    }
    case GT_RACE_STEP_DONE:
      // The walls of the course are met after the cars have moved.
      for (int slot = 0; g_ran && slot < g_cars; ++slot) guard(g_world, slot);
      g_ran = false;
      step_done(a, b, c, g_frames_before);
      g_frames_before = at<std::uint32_t>(a + kSessionFrames);
      // A race that stands still moves no camera: what is in the picture has to be worked out for ours.
      if (photo_on() && at<std::uint8_t>(a + kSessionPaused) != 0 && at<std::uint32_t>(a + kSessionView) != 0)
        game_function<void(void*, std::uint32_t, void*)>(0x00114370)(&at<std::uint8_t>(at<std::uint32_t>(a + kSessionView)), a, &at<std::uint8_t>(b));
      photo_shown();
      break;
    case GT_RACE_WORLD: g_room = reinterpret_cast<CurveRoom*>(static_cast<std::uintptr_t>(b)); before_the_cars_move(a); break;
    case GT_RACE_WORLD_DONE: after_the_cars_moved(a); break;
    case GT_RACE_FALL:
      // The game's own 9.8 m/s2 come right after this: the rest of what the mod wants goes in before it.
      if (g_gravity != 1.0f) {
        const std::uint32_t state = at<std::uint32_t>(a + 0x08);
        at<float>(state + kVelocity + 8) += at<float>(state + kPeriod) * (kFall * (1.0f - g_gravity));
      }
      break;
    case GT_RACE_TYRES: tyre_forces(a); break;
    case GT_RACE_DRIVEN:
    case GT_RACE_FELL:
      if (g_guard) guard(g_world, place_at(at<std::uint32_t>(a + 0x08)));
      break;
    case GT_CAR_SOUND: car_sound(a, static_cast<int>(b)); break;
    default: break;
  }
  return 0;
}

}  // namespace gt::mod::race
