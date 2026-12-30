// What the host sees to on a mod's track, which nobody has driven before its author: a race on it always goes on.
// Only numbers here, the game's side is race_track.cpp.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace gt::mod::race {

struct CarNow {
  double driven = 0;       // metres from the line where lap 1 begins
  std::int32_t clock = 0;  // since the cars were put on the grid, ms
  bool below = false;      // the road's lowest point
  bool others = false;     // the game drives it, not a person
};

// One car of a race. An opponent that has come no 10 m further in 60 s, and any car that fell below the road, is put on
// the racing line again. Where that did not help, the next place is 25 m further on, so that nothing on the road can hold a
// car for good.
class CarRescue {
 public:
  static constexpr std::int32_t kStands = 60'000;
  static constexpr double kFurther = 10, kStep = 25, kFree = 50, kBeforeLine = 5;

  // The metres it is to stand at, counted as `driven`, or nothing.
  std::optional<double> step(CarNow now, double lap) {
    if (!known_ || now.clock < since_) begin(now);  // the clock starts again with each run
    // Back over the line, or put behind it: the game keeps the lap counted, and the car seems a whole lap ahead.
    if (std::abs(now.driven - at_ - lap) < kFree) now.driven -= lap;
    at_ = now.driven;
    if (now.driven > furthest_ + kFurther) {
      furthest_ = now.driven;
      since_ = now.clock;
    }
    if (now.driven > last_ + kFree) again_ = false;
    if (now.below) return put(now, trail_[(next_ + 1) % trail_.size()], lap);
    if (now.clock >= sampled_ + 1000) {
      next_ = (next_ + 1) % trail_.size();
      trail_[next_] = now.driven;
      sampled_ = now.clock;
    }
    if (now.others && now.clock - since_ >= kStands) {
      again_ = true;  // what holds it may still be there
      return put(now, furthest_, lap);
    }
    return std::nullopt;
  }

 private:
  void begin(const CarNow& now) {
    known_ = true;
    again_ = false;
    furthest_ = at_ = now.driven;
    last_ = -1e9;
    since_ = sampled_ = now.clock;
    trail_.fill(now.driven);
  }
  std::optional<double> put(const CarNow& now, double from, double lap) {
    double at = from + (again_ ? kStep : 0);
    again_ = true;
    // The game counts a lap when a car drives over the line, not when it is put behind it.
    const double line = (std::floor(from / lap) + 1) * lap - kBeforeLine;
    at = std::min(at, std::max(from, line));
    last_ = furthest_ = at_ = at;
    since_ = sampled_ = now.clock;
    trail_.fill(at);
    return at;
  }

  bool known_ = false, again_ = false;
  double at_ = 0, furthest_ = 0, last_ = -1e9;
  std::int32_t since_ = 0, sampled_ = 0;
  std::array<double, 4> trail_{};  // where it was in the last seconds: a fall lasts some
  std::size_t next_ = 0;
};

// Behind the finish of a road from A to B, 400 m at least: the racing line slows the cars to a walk, and would let them go
// on into the end wall. The one that was home first stops 300 m behind the finish, each of the next 25 m before it.
// The part of its speed (m/s) a car keeps in a step of `seconds`; 0: it stands.
inline float kept_speed(double behind_finish, int place, float speed, float seconds) {
  constexpr float kBrakes = 6.0f;
  const double left = 300.0 - 25.0 * place - behind_finish;
  if (speed < 0.5f && left < 5.0) return 0.0f;
  if (left > 0.5 && speed * speed < 2.0 * kBrakes * left) return 1.0f;
  return speed <= 0.0f ? 0.0f : std::max(0.0f, 1.0f - kBrakes * 1.5f * seconds / speed);
}

}  // namespace gt::mod::race
