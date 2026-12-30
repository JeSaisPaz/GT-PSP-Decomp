#include "mod/api/race_track.hpp"

#include "mod/api/race_memory.hpp"
#include "mod/api/race_physics.hpp"
#include "mod/api/track_rules.hpp"

#include <cstdio>
#include <cstring>

namespace gt::mod::race {
namespace {

constexpr int kMostCars = 16;
// The session (RaceState), a car's record in it, and the car itself, as host_race.cpp and race_physics.cpp have them.
constexpr std::uint32_t kCourse = 0x14, kStarted = 0x1c, kRecords = 0xc0, kRules = 0x04, kRecordSize = 0x2f8, kLane = 0x30;
constexpr std::uint32_t kWorldCars = 0x04, kWorldCount = 0x08, kCarSize = 0x2100, kCarState = 0x14e0, kCarShown = 0x1d60;
constexpr std::uint32_t kDriver = 0x03, kHeld = 0x0d, kVelocity = 0x6cc;
constexpr std::int8_t kPerson = 0, kGame = 2;
// The road (RNW4): its length, the metre behind which a car on the grid is on lap 1 already, which only a road from A to B
// has, and its box, 8 m deeper than its lowest point.
constexpr std::uint32_t kLength = 0x14, kBegin = 0x18, kLowest = 0x24;

std::array<CarRescue, kMostCars> g_cars;
std::array<int, kMostCars> g_home;  // the how manieth was home, -1: not yet
int g_homes = 0;
double g_clock = 0;  // ms since the grid; the times in the cars' records count a lap twice for a moment at the line

std::uint32_t road_of(std::uint32_t session) {
  const std::uint32_t course = at<std::uint32_t>(session + kCourse), line = course != 0 ? at<std::uint32_t>(course) : 0;
  if (line == 0) return 0;
  const std::uint32_t other = at<std::uint32_t>(line + 4);
  return other != 0 ? other : at<std::uint32_t>(line);
}

void hold(std::uint32_t state, double behind, int place, float seconds) {
  auto* velocity = &at<float>(state + kVelocity);
  const float speed = std::sqrt(velocity[0] * velocity[0] + velocity[1] * velocity[1] + velocity[2] * velocity[2]);
  const float kept = kept_speed(behind, place, speed, seconds);
  if (kept == 1.0f) return;
  for (int i = 0; i < 3; ++i) velocity[i] *= kept;
  if (kept == 0.0f) at<std::uint8_t>(state + kHeld) = 1;  // as on the grid: it stands whatever its driver does
}

}  // namespace

bool name_course(std::uint32_t row, const std::string& file) {
  // The name stands in the game's own table of texts, once for each of our courses.
  char* name = game_function<char*(std::uint32_t, std::uint32_t)>(0x0012d2dc)(row, 0x22);
  if (name == nullptr || std::strlen(name) != file.size()) return false;
  std::memcpy(name, file.data(), file.size());
  return true;
}

void track_grid() {
  g_cars = {};
  g_home.fill(-1);
  g_homes = 0;
  g_clock = 0;
}

void track_step(std::uint32_t session, std::uint32_t world, float step) {
  if (session == 0 || online() || at<std::uint8_t>(session + kStarted) == 0) return;
  const char* label = game_function<const char*(void*)>(0x000d6458)(&at<std::uint8_t>(session));
  if (label == nullptr) return;
  if (std::strncmp(label, "r_", 2) == 0) label += 2;
  if (std::strncmp(label, "gtb_track_", 10) != 0) return;
  const std::uint32_t road = road_of(session), records = at<std::uint32_t>(session + kRecords);
  if (road == 0 || records == 0) return;
  const double length = at<float>(road + kLength);
  if (!(length > 0)) return;
  const bool open_road = at<float>(road + kBegin) > 0;
  const auto big = at<std::uint16_t>(at<std::uint32_t>(session + kRules) + 0xc);  // the race's rules are kept big-endian
  const int laps = static_cast<std::int16_t>(static_cast<std::uint16_t>(big << 8 | big >> 8));

  g_clock += step * 1000.0 / 60.0;
  const int cars = std::min(at<std::int32_t>(world + kWorldCount), kMostCars);
  for (int number = 0; number < cars; ++number) {  // as mods count them
    const int slot = place_of(number);
    const std::uint32_t car = at<std::uint32_t>(world + kWorldCars) + static_cast<std::uint32_t>(slot) * kCarSize;
    const std::uint32_t state = car + kCarState, lane = records + static_cast<std::uint32_t>(slot) * kRecordSize + kLane;
    const auto driver = at<std::int8_t>(state + kDriver);
    if (driver != kPerson && driver != kGame) continue;  // a ghost drives as it was recorded
    const float metre = at<float>(lane);
    const auto i = static_cast<std::size_t>(slot);
    if (laps > 0 && at<std::int32_t>(lane + 0x14) > laps) {
      if (!open_road) continue;
      if (g_home[i] < 0) g_home[i] = g_homes++;
      hold(state, metre, g_home[i], step / 60.0f);
      continue;
    }
    if (at<std::uint8_t>(state + kHeld) != 0) continue;  // it waits for its start
    const CarNow now{(at<std::int32_t>(lane + 0x18) - 1) * length + metre,
                     static_cast<std::int32_t>(g_clock),
                     at<float>(car + kCarShown + 4) < at<float>(road + kLowest), driver == kGame};
    if (const auto place = g_cars[i].step(now, length)) {
      put_down(world, slot, static_cast<float>(*place - std::floor(*place / length) * length));
      std::fprintf(stderr, "[gtts] track car %d %s, put back at %.0f m\n", number, now.below ? "fell off the road" : "stands", *place);
    }
  }
}

}  // namespace gt::mod::race
