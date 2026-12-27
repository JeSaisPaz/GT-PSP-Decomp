// The cars of the running race, read from the game's own world: what gtts:gameplay::car, race and the events lap,
// sector and overtake are made of. Read only.
//
// The world of a race: the organizer (what main::ORG holds) has the race's state and, beside it, one record per car
// with its place on the course, its lap and its times; each record leads to the car's physics.
#include "mod/api/gtts_host.hpp"
#include "mod/api/host_drive.hpp"
#include "mod/pc_natives.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <vector>

namespace gt::mod {
namespace {

using gt::pc::Engine;
constexpr int kMostCars = 16;
constexpr std::uint32_t kNoTime = 0x481907ffu;  // the game's "no time yet"

struct Memory {
  Engine& e;
  std::uint32_t word(std::uint32_t a) { return e.load32(a); }
  std::int32_t whole(std::uint32_t a) { return static_cast<std::int32_t>(word(a)); }
  float real(std::uint32_t a) {
    const float v = std::bit_cast<float>(word(a));
    return std::isfinite(v) ? v : 0.0f;
  }
  template <class T>
  T small(std::uint32_t a) {
    T v{};
    e.read(a, &v, sizeof v);
    return v;
  }
};

// The race of `org`, main::ORG; no cars when none is on a course.
struct World {
  Memory m;
  std::uint32_t state = 0, records = 0;
  int cars = 0;
  float length = 0.0f;  // of a lap, in metres

  World(HostContext& c, const Value& org) : m{*c.engine} {
    if (org.object() == nullptr) return;
    const std::uint32_t handle = m.word(org.object()->address + 0x18);
    const std::uint32_t organizer = handle != 0 ? m.word(handle) : 0;
    const std::uint32_t race = organizer != 0 ? m.word(organizer + 0x5ac) : 0;
    if (race == 0) return;
    const std::uint32_t list = m.word(race + 0xc0), course = m.word(race + 0x14);
    const int count = m.whole(race + 0x59c);
    if (list == 0 || course == 0 || count < 1 || count > kMostCars) return;
    const std::uint32_t line = m.word(course);
    if (line == 0) return;
    const std::uint32_t path = m.word(line + 4) != 0 ? m.word(line + 4) : m.word(line);
    if (path == 0) return;
    length = m.real(path + 0x14);
    if (!(length > 0.0f) || m.word(list + 0xc) == 0) return;
    state = race;
    records = list;
    cars = count;
  }
  std::uint32_t record(int slot) const { return records + static_cast<std::uint32_t>(slot) * 0x2f8; }
  std::uint32_t lane(int slot) const { return record(slot) + 0x30; }  // its place on the course and its times
  int laps() {
    const auto raw = m.small<std::uint16_t>(m.word(state + 4) + 0xc);  // the race's rules are kept big-endian
    return static_cast<std::int16_t>(static_cast<std::uint16_t>(raw << 8 | raw >> 8));
  }
  int place(int slot) {  // from 1
    for (int i = 0; i < cars; ++i)
      if (m.small<std::uint16_t>(m.word(state + 0x138) + 2 * static_cast<std::uint32_t>(i)) == slot) return i + 1;
    return 0;
  }
  // Metres from the start line of the first lap; before it, below 0.
  double driven(int slot) {
    return (m.whole(lane(slot) + 0x18) - 1) * static_cast<double>(length) + m.real(lane(slot));
  }
  int lap(int slot) {
    const int now = std::max(m.whole(lane(slot) + 0x14), 1), most = laps();
    return most > 0 ? std::min(now, most) : now;
  }
  // Over the line for the last time: its clock stands then.
  bool home(int slot) {
    const int most = laps();
    return most > 0 && m.whole(lane(slot) + 0x14) > most;
  }
  std::int32_t total(int slot) { return m.whole(lane(slot) + 0x194); }  // of its finished laps
  std::int32_t clock(int slot) { return m.whole(lane(slot) + 0x70) + m.whole(lane(slot) + 0x74); }
};

// Where each car was when, to tell how far apart two cars are in time: a point every few metres.
struct Trail {
  struct Point {
    double at;
    std::int32_t time;
  };
  std::vector<Point> points;
  std::size_t next = 0;
};
constexpr double kStep = 4.0;
constexpr std::size_t kPoints = 4096;

int g_player = 0;
std::array<Trail, kMostCars> g_trails;
std::array<std::array<std::int32_t, 16>, kMostCars> g_marks;

// A mod put this car after the line before it ever drove over it: the game counts no lap, but its metres are the lap's.
std::array<bool, kMostCars> g_placed;

int slot_of(int car) { return car == 0 ? g_player : car <= g_player ? car - 1 : car; }

const std::int32_t* whole(const Value& v) { return v.integer(); }

// [slot of the player's car]: the cars stand on the grid.
Value begin(HostContext&, std::span<const Value> args) {
  const std::int32_t* slot = whole(arg(args, 0));
  g_player = slot != nullptr && *slot >= 0 && *slot < kMostCars ? *slot : 0;
  g_placed.fill(false);
  for (Trail& t : g_trails) t = {};
  for (auto& marks : g_marks) marks.fill(0);
  return {};
}

// [main::ORG]: one frame of the race. Answers the sectors ended in it: [car, lap, sector, ms] after each other.
Value frame(HostContext& c, std::span<const Value> args) {
  World w(c, arg(args, 0));
  Value::List ended;
  for (int car = 0; car < w.cars; ++car) {
    const int slot = slot_of(car);
    if (slot >= w.cars) continue;
    const std::uint32_t lane = w.lane(slot);
    Trail& trail = g_trails[static_cast<std::size_t>(slot)];
    const double at = w.driven(slot);
    const std::size_t last = trail.next == 0 ? kPoints - 1 : trail.next - 1;
    if (trail.points.empty() || std::abs(at - trail.points[last].at) >= kStep) {
      const Trail::Point point{at, w.clock(slot)};
      if (trail.points.size() < kPoints) trail.points.push_back(point);
      else trail.points[trail.next] = point;
      trail.next = (trail.next + 1) % kPoints;
    }
    auto& marks = g_marks[static_cast<std::size_t>(slot)];
    for (std::uint32_t i = 0; i < marks.size(); ++i) {
      const std::int32_t mark = w.m.whole(lane + 0x100 + 4 * i);
      if (mark == marks[i]) continue;
      marks[i] = mark;
      if (mark == 0) continue;
      const std::int32_t split = w.m.whole(lane + 0xc0 + 4 * i) - (i > 0 ? w.m.whole(lane + 0xbc + 4 * i) : 0);
      // The last one ends at the line, where the next lap has begun already.
      const int before = mark <= w.m.whole(lane + 0x70) ? 1 : 0;
      ended.insert(ended.end(), {car, w.m.whole(lane + 0x14) - before, static_cast<std::int32_t>(i) + 1, split});
    }
  }
  return ended;
}

// The time since the car on the next place was where this one is; 0 for the first car, and until it is known.
std::int32_t gap_ahead(World& w, int slot) {
  const int place = w.place(slot);
  if (place < 2) return 0;
  const int ahead = w.m.small<std::uint16_t>(w.m.word(w.state + 0x138) + 2 * static_cast<std::uint32_t>(place - 2));
  if (ahead >= w.cars) return 0;
  if (w.home(slot)) return std::max(w.total(slot) - w.total(ahead), 0);
  const Trail& trail = g_trails[static_cast<std::size_t>(ahead)];
  const std::size_t n = trail.points.size();
  const double at = w.driven(slot);
  Trail::Point after{w.driven(ahead), w.clock(ahead)};
  for (std::size_t i = 0; i < n; ++i) {
    const Trail::Point& p = trail.points[(trail.next + n - 1 - i) % n];
    if (p.at <= at) {
      const double part = after.at > p.at ? std::clamp((at - p.at) / (after.at - p.at), 0.0, 1.0) : 0.0;
      return std::max<std::int32_t>(w.clock(slot) - p.time - static_cast<std::int32_t>(part * (after.time - p.time)), 0);
    }
    after = p;
  }
  return 0;
}

Value no_race() { return failure("unavailable", "no cars are on a course"); }

// [main::ORG, car]: 0 the player's.
Value car(HostContext& c, std::span<const Value> args) {
  World w(c, arg(args, 0));
  if (w.cars == 0) return no_race();
  const std::int32_t* index = whole(arg(args, 1));
  if (index == nullptr) return failure("invalid_index", "index must be a whole number");
  if (*index < 0 || *index >= w.cars) return failure("invalid_index", "the race has no such car");
  const int slot = slot_of(*index);
  if (slot >= w.cars) return no_race();
  Memory& m = w.m;
  const std::uint32_t lane = w.lane(slot), vehicle = m.word(w.record(slot) + 0xc);
  const std::uint32_t body = vehicle != 0 ? m.word(vehicle + 0x2c) : 0;
  const std::uint32_t physics = body != 0 ? m.word(body + 8) : 0, shown = body != 0 ? m.word(body + 4) : 0;
  if (physics == 0 || shown == 0) return no_race();
  const std::uint32_t moved = shown + 0x880;  // the car as the picture shows it, between two steps of the physics

  const int lap = m.whole(lane + 0x14);
  const std::uint32_t best = m.word(lane + 0x7c);
  float steering = m.small<std::int16_t>(physics + 0x508) / 8192.0f;
  if (m.small<std::uint8_t>(physics + 3) == 2 || m.small<std::uint8_t>(physics + 0xe) != 0)
    steering = m.real(physics + 0x758) * 0.5729578f;
  Value::List slip;
  for (std::uint32_t i = 0; i < 4; ++i)
    slip.push_back(std::clamp(m.real(moved + 0xf8 + 4 * i) * 0.5f + 0.5f, 0.0f, 1.0f));

  return success(Value::Map{
      {"slot", slot},
      {"position", w.place(slot)},
      {"lap", w.lap(slot)},
      {"lapTimeMs", lap < 1 ? 0 : m.whole(lane + 0x74)},
      {"bestLapMs", best == kNoTime ? 0 : static_cast<std::int32_t>(best)},
      {"gapAheadMs", gap_ahead(w, slot)},
      {"speedKmh", m.real(physics + 0x714) * 3.6f},
      {"rpm", static_cast<std::int32_t>(m.real(physics + 0x594))},
      {"gear", static_cast<std::int32_t>(m.small<std::uint8_t>(physics + 0x5f8))},
      {"boost", m.real(physics + 0x5a4)},
      {"throttle", std::clamp(m.real(physics + 0x534), 0.0f, 1.0f)},
      {"brake", std::clamp(m.real(physics + 0x538), 0.0f, 1.0f)},
      {"steering", std::clamp(steering, -1.0f, 1.0f)},
      {"x", m.real(moved + 0x1c)},
      {"y", m.real(moved + 0x20)},
      {"z", m.real(moved + 0x24)},
      {"heading", m.real(moved + 0x3c)},
      {"distance", lap < 1 && !g_placed[static_cast<std::size_t>(*index)] ? m.real(lane) - w.length : m.real(lane)},
      {"offTrack", m.small<std::uint8_t>(lane + 0x5b) != 0},
      {"slip", std::move(slip)},
  });
}

// [main::ORG]
Value state(HostContext& c, std::span<const Value> args) {
  World w(c, arg(args, 0));
  if (w.cars == 0) return no_race();
  const int slot = std::min(g_player, w.cars - 1);
  return success(Value::Map{{"cars", w.cars},
                            {"laps", w.laps()},
                            {"lap", w.lap(slot)},
                            {"timeMs", w.home(slot) ? w.total(slot) : w.clock(slot)},
                            {"counting", w.m.small<std::uint8_t>(w.state + 0x1d) != 0},
                            {"started", w.m.small<std::uint8_t>(w.state + 0x1c) != 0}});
}

// [main::ORG]: the laps the race goes over.
Value laps(HostContext& c, std::span<const Value> args) {
  World w(c, arg(args, 0));
  return w.cars == 0 ? 0 : w.laps();
}

// [main::ORG, slot]: the time of the lap that just ended, to the crossing of the line as the game shows it (what it tells
// its script is its clock, some ms before), a car's best lap and the sum of its laps, whether that lap does not count,
// and whether the course has a single sector, which the game does not mark.
Value lap(HostContext& c, std::span<const Value> args) {
  World w(c, arg(args, 0));
  const std::int32_t* slot = whole(arg(args, 1));
  if (slot == nullptr || *slot < 0 || *slot >= w.cars) return Value::Map{{"last", 0}, {"best", 0}, {"total", 0}, {"invalid", false}, {"single", false}};
  const std::uint32_t lane = w.lane(*slot);
  bool marked = false;
  for (std::uint32_t i = 0; i < 16; ++i) marked |= w.m.word(lane + 0x100 + 4 * i) != 0;
  return Value::Map{{"last", w.m.whole(lane + 0x78)},
                    {"best", w.m.whole(lane + 0x7c)},
                    {"total", w.total(*slot)},
                    {"invalid", w.m.small<std::uint8_t>(lane + 0x199) != 0},
                    {"single", !marked}};
}

}  // namespace

void car_placed(int car, float distance) {
  if (car >= 0 && car < kMostCars) g_placed[static_cast<std::size_t>(car)] = distance >= 0;
}

void register_race_host() {
  host_register("race.laps", &laps);
  host_register("race.lap", &lap);
  host_register("race.begin", &begin);
  host_register("race.frame", &frame);
  host_register("race.car", &car);
  host_register("race.state", &state);
}

}  // namespace gt::mod
