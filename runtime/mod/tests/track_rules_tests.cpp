// What the host sees to on a mod's track (mod/api/track_rules.hpp).
#include "mod/api/track_rules.hpp"

#include <cstdio>
#include <vector>

using namespace gt::mod::race;

static int g_failed = 0;
#define CHECK(what)                                                  \
  do {                                                               \
    if (!(what)) ++g_failed, std::printf("line %d: %s\n", __LINE__, #what); \
  } while (0)

constexpr double kLap = 3000;
constexpr int kStepMs = 20;

// Drives a car whose way is blocked at `wall` until it is behind `end`; the places it was put at.
static std::vector<double> blocked(double from, double wall, double wide, double end, std::int32_t& clock) {
  CarRescue rescue;
  std::vector<double> places;
  double at = from;
  for (clock = 0; clock < 3'600'000 && at < end; clock += kStepMs) {
    if (!(at >= wall && at < wall + wide)) at += 20.0 * kStepMs / 1000;
    if (const auto place = rescue.step({at, clock, false, true}, kLap)) places.push_back(at = *place);
  }
  return places;
}

static void an_opponent_that_stands() {
  std::int32_t clock = 0;
  const auto once = blocked(0, 400, 10, 2900, clock);
  CHECK(once.size() == 1 && once[0] > 400 && once[0] < 440);
  CHECK(clock > 60'000 + 2900 * 1000 / 20 - 2000 && clock < 60'000 + 2900 * 1000 / 20 + 2000);
  // A blocked piece longer than one step: every further try goes further, so the race ends.
  const auto often = blocked(0, 400, 90, 2900, clock);
  CHECK(often.size() == 4 && clock < 600'000);
  // The line is driven over, never skipped: the game would not count the lap.
  const auto line = blocked(0, 2985, 5, 3100, clock);
  CHECK(!line.empty() && line[0] < 3000);

  // A player may stand as long as he likes, and an opponent that goes on slowly is left alone.
  CarRescue player, slow;
  for (std::int32_t t = 0; t < 600'000; t += kStepMs) {
    CHECK(!player.step({500, t, false, false}, kLap));
    CHECK(!slow.step({t * 0.0003, t, false, true}, kLap));
  }
  // One that drives to and fro does not go on.
  CarRescue shaking;
  bool put = false;
  for (std::int32_t t = 0; t < 61'000; t += kStepMs) put |= shaking.step({500 + t / 1000 % 2 * 6.0, t, false, true}, kLap).has_value();
  CHECK(put);
}

// The game does not take a lap back: a car pushed back over the line is on lap 2 at the end of the lap.
static void back_over_the_line() {
  CarRescue rescue;
  std::int32_t t = 0;
  const auto goes = [&](double driven, bool counted) {
    return rescue.step({driven + (counted && driven < kLap ? kLap : 0), t += kStepMs, false, true}, kLap);
  };
  for (double at = 2900; at < 3004; at += 0.4) CHECK(!goes(at, at >= kLap));
  for (double at = 3004; at > 2980; at -= 0.1) CHECK(!goes(at, true));
  for (double at = 2980; at < 3000 + 2900; at += 0.4) CHECK(!goes(at, true));  // 145 s, all of them further than before
}

static void a_car_below_the_road() {
  // It drives at 50 m/s into a hole at metre 1000 and is below the road two seconds later.
  CarRescue rescue;
  std::optional<double> place;
  double at = 500;
  std::int32_t t = 0;
  for (; !place; t += kStepMs) {
    at += 50.0 * kStepMs / 1000;
    place = rescue.step({at, t, at > 1100, false}, kLap);
  }
  CHECK(*place < 1000 && *place > 850);
  // Still in the hole: the next places come further on, and do not wait 60 s.
  double last = *place;
  int tries = 0;
  for (; last < 1100 && tries < 50; ++tries, t += 2000) {
    const auto next = rescue.step({last, t, true, false}, kLap);
    CHECK(next && *next > last);
    if (!next) return;
    last = *next;
  }
  CHECK(tries < 10);
  // A new run begins at the clock's beginning and knows nothing of the last.
  CHECK(!rescue.step({-20, 0, false, true}, kLap));
  CHECK(!rescue.step({-20, 59'000, false, true}, kLap));
  CHECK(rescue.step({-20, 60'000, false, true}, kLap));
}

static void behind_the_finish() {
  // From 50 m/s, slowed to 7 m/s by the racing line after 100 m: four cars stop one behind the other, before the wall.
  double before = 400;
  for (int place = 0; place < 4; ++place) {
    double at = 0;
    float speed = 50;
    int steps = 0;
    for (; steps < 60 * 120; ++steps) {
      const float kept = kept_speed(at, place, speed, 1.0f / 60);
      if (kept == 0.0f) break;
      speed *= kept;
      if (kept == 1.0f) speed = at < 100 ? std::max(speed - 0.2f, 7.0f) : std::max(speed, 7.0f);
      at += speed / 60;
    }
    CHECK(steps < 60 * 120);
    CHECK(at < before - 15 && at > 180);
    before = at;
  }
  // Nothing slows a car that has the whole way before it, and none is held right behind the finish.
  CHECK(kept_speed(0, 0, 50, 1.0f / 60) == 1.0f);
  CHECK(kept_speed(5, 3, 0.1f, 1.0f / 60) == 1.0f);
}

int main() {
  an_opponent_that_stands();
  back_over_the_line();
  a_car_below_the_road();
  behind_the_finish();
  std::printf(g_failed == 0 ? "track_rules_tests: ok\n" : "track_rules_tests: %d failed\n", g_failed);
  return g_failed != 0;
}
