#include "mod/api/race_physics.hpp"

#include "mod/api/race_camera.hpp"
#include "mod/api/race_memory.hpp"
#include "mod/api/race_scene.hpp"
#include "mod/engine_sound.hpp"
#include "native/race_hooks.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace gt::mod::race {
namespace {

// The world of the cars (R3LeafArray4) and a car in it (R3RaceCarRecord).
constexpr std::uint32_t kWorldCars = 0x04, kWorldCount = 0x08;
constexpr std::uint32_t kCarShown = 0x1d60;  // where it is drawn, y is up
constexpr std::uint32_t kCarSize = 0x2100, kCarOnCourse = 0x08, kCarSpec = 0x0c, kCarState = 0x14e0;
// The car's state (R3CarPhysics).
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

// A place in the world: the game's own numbers and what was written over them. A block the game has built anew
// since then holds neither, so its numbers are taken as the new own ones.
struct Slot {
  bool changed = false;
  std::array<std::uint32_t, kNumberCount> own{}, written{};
};
std::array<Slot, kCars> g_slots;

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
  std::vector<Push> pushes;
  std::vector<Placing> placings;
};
std::vector<Moment> g_moments;
constexpr std::size_t kMostMoments = 200'000;  // shortcut: a mod that changes something at every step for an hour gets a wrong replay
std::size_t g_moment = 0;    // the one the replay is at
std::uint32_t g_at = 0;      // steps since the cars were put on the grid
bool g_on_grid = false;      // and none of them yet
bool g_replay = false;

int g_cars = 0;
int g_player = 0;  // the place of the player's car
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
float runs_for(float speed) { return std::ceil(speed); }

void apply(Slot& slot, std::uint32_t car, const float* factors) {
  const bool none = std::all_of(factors, factors + kCarFactors, [](float f) { return f == 1; });
  if (none && !slot.changed) return;
  const std::uint32_t spec = car + kCarSpec, state = car + kCarState;
  for (std::size_t i = 0; i < kNumberCount; ++i) {
    const Number n = number(i);
    auto& bits = at<std::uint32_t>(spec + n.offset);
    if (!slot.changed || bits != slot.written[i]) slot.own[i] = bits;
    const float by = n.factor(factors);
    bits = by == 1.0f ? slot.own[i] : std::bit_cast<std::uint32_t>(std::bit_cast<float>(slot.own[i]) * by);
    slot.written[i] = bits;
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
  if (!g_replay) return {g_at, wanted(), {}, {}};
  while (g_moment + 1 < g_moments.size() && g_moments[g_moment + 1].from <= g_at) ++g_moment;
  Moment now = g_moments.empty() || g_moments[g_moment].from > g_at ? Moment{} : g_moments[g_moment];
  if (now.from != g_at) now.pushes.clear(), now.placings.clear();
  return now;
}

// What takes effect now, in the game's log: the first 50 changes of a race.
void log(const Moment& now, const Wanted& before) {
  static constexpr const char* kNames[] = {"power", "weight", "grip", "brakes", "downforce"};
  if (now.wanted[kGravity] != before[kGravity]) std::fprintf(stderr, "[gtts] physics gravity=%g\n", static_cast<double>(now.wanted[kGravity]));
  if (now.wanted[kGameSpeed] != before[kGameSpeed]) std::fprintf(stderr, "[gtts] physics gameSpeed=%g\n", static_cast<double>(now.wanted[kGameSpeed]));
  for (int car = 0; car < g_cars; ++car)
    for (std::size_t i = 0; i < kCarFactors; ++i)
      if (const std::size_t f = factor_of(car, i); now.wanted[f] != before[f])
        std::fprintf(stderr, "[gtts] physics car %d %s=%g\n", car, kNames[i], static_cast<double>(now.wanted[f]));
  for (const Push& p : now.pushes)
    std::fprintf(stderr, "[gtts] physics push car %d by %g %g %g\n", p.car, static_cast<double>(p.x), static_cast<double>(p.y), static_cast<double>(p.z));
  for (const Placing& p : now.placings) std::fprintf(stderr, "[gtts] physics place car %d at %g m\n", p.car, static_cast<double>(p.distance));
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
    // The step was set before the grid was known: in the replay it has to be that of the race's first.
    const float speed = moment().wanted[kGameSpeed];
    if (g_replay) g_step = speed / runs_for(speed);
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
    const bool same = now.pushes.empty() && now.placings.empty() &&
                      now.wanted == (g_moments.empty() ? kNormal : g_moments.back().wanted);
    if (!same && g_moments.size() < kMostMoments) {
      if (g_moments.size() < 50) log(now, g_moments.empty() ? kNormal : g_moments.back().wanted);
      g_moments.push_back(now);
    }
  }
  g_pushes.clear();
  g_placings.clear();
  ++g_at;
  g_gravity = now.wanted[kGravity];
  for (const Placing& p : now.placings)
    if (p.car < g_cars) put_down(world, slot_of(p.car), p.distance);
  for (int car = 0; car < g_cars; ++car) {
    const int slot = slot_of(car);
    apply(g_slots[static_cast<std::size_t>(slot)], car_at(world, slot), &now.wanted[factor_of(car, 0)]);
  }
  for (const Push& p : now.pushes) {
    if (p.car >= g_cars) continue;
    const std::uint32_t velocity = car_at(world, slot_of(p.car)) + kCarState + kVelocity;  // z is up there
    at<float>(velocity) += p.x;
    at<float>(velocity + 4) -= p.z;
    at<float>(velocity + 8) += p.y;
  }
  if (g_step == 1.0f) return;
  for (int slot = 0; slot < g_cars; ++slot) {  // each car has its own time already: the game's help for the slow
    const std::uint32_t state = car_at(world, slot) + kCarState;
    std::memcpy(g_rates[static_cast<std::size_t>(slot)].data(), &at<std::uint32_t>(state + kPeriod), 8);
    at<float>(state + kPeriod) *= g_step;
    at<float>(state + kFrames) /= g_step;
  }
}

void after_the_cars_moved(std::uint32_t world) {
  if (g_step == 1.0f) return;
  for (int slot = 0; slot < g_cars; ++slot)
    std::memcpy(&at<std::uint32_t>(car_at(world, slot) + kCarState + kPeriod), g_rates[static_cast<std::size_t>(slot)].data(), 8);
}

// Runs of the race's step in this frame. A replay has to take the steps of its race, so what a mod wants on top of
// that leaves out whole steps or adds some; in the race itself slow motion makes them smaller and stays smooth.
std::uint32_t steps(std::uint32_t session, std::uint32_t step, std::uint32_t clock_part) {
  g_session = session;
  g_online = at<std::uint32_t>(session + kSessionOnline) != 0;
  const float speed = moment().wanted[kGameSpeed];
  const float extra = g_replay ? wanted()[kGameSpeed] : 1.0f;
  const bool paused = at<float>(step) == 0.0f;
  g_step = 1;
  g_step_seconds = 0;
  if (paused || g_online) return 1;
  float runs = 1;
  if (speed != 1.0f) {
    runs = runs_for(speed);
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

void reset_physics(int mod) {
  for (auto& all : g_wanted) std::erase_if(all, [mod](const auto& w) { return w.first == mod; });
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
bool altered() { return !g_moments.empty() || !g_pushes.empty() || !g_waiting.empty() || !g_placings.empty() || (!g_replay && wanted() != kNormal); }
bool replaying() { return g_replay; }
bool online() { return g_online; }

void leave() {
  leave_camera();
  leave_scene();
  g_wanted = {};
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
      step_done(a, b, c, g_frames_before);
      g_frames_before = at<std::uint32_t>(a + kSessionFrames);
      // A race that stands still moves no camera: what is in the picture has to be worked out for ours.
      if (photo_on() && at<std::uint8_t>(a + kSessionPaused) != 0 && at<std::uint32_t>(a + kSessionView) != 0)
        game_function<void(void*, std::uint32_t, void*)>(0x00114370)(&at<std::uint8_t>(at<std::uint32_t>(a + kSessionView)), a, &at<std::uint8_t>(b));
      photo_shown();
      break;
    case GT_RACE_WORLD: before_the_cars_move(a); break;
    case GT_RACE_WORLD_DONE: after_the_cars_moved(a); break;
    case GT_RACE_FALL:
      // The game's own 9.8 m/s2 come right after this: the rest of what the mod wants goes in before it.
      if (g_gravity != 1.0f) {
        const std::uint32_t state = at<std::uint32_t>(a + 0x08);
        at<float>(state + kVelocity + 8) += at<float>(state + kPeriod) * (kFall * (1.0f - g_gravity));
      }
      break;
    case GT_CAR_SOUND: car_sound(a, static_cast<int>(b)); break;
    default: break;
  }
  return 0;
}

}  // namespace gt::mod::race
