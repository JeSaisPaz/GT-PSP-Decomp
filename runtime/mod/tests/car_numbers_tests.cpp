// The numbers of a car as mods read and change them (car_numbers.cpp), on a block laid out as the game's.
#include "mod/api/car_numbers.hpp"

#include <bit>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <sys/mman.h>

using namespace gt::mod::race;

namespace {
int failures = 0;
void check(bool ok, const char* what) {
  if (ok) return;
  ++failures;
  std::fprintf(stderr, "FAIL %s\n", what);
}
bool near(float a, float b, float by = 1e-3f) { return std::fabs(a - b) <= by * std::max(1.0f, std::fabs(b)); }

struct Low {  // what the game's pointers reach
  SpecBlock spec;
  float curves[2 * kMostPoints];
  CurveRoom room;
};
void put(SpecBlock& s, std::uint32_t at, float v) { s[at / 4] = std::bit_cast<std::uint32_t>(v); }
float get(const SpecBlock& s, std::uint32_t at) { return std::bit_cast<float>(s[at / 4]); }
std::uint32_t address(const void* p) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p)); }

// A car of 1310 kg with rear drive and a limited slip differential.
void car(Low& low) {
  low.spec.fill(0);
  SpecBlock& s = low.spec;
  const float xs[] = {-1, -0.1f, 0, 0.1f, 1}, ys[] = {0.9f, 1, 0, 0.8f, 0.7f};
  std::memcpy(low.curves, xs, sizeof xs), std::memcpy(low.curves + kMostPoints, ys, sizeof ys);
  put(s, 0x20, 0.5f), put(s, 0x24, 0.5f), put(s, 0x13f8, 0.36f), put(s, 0x54, 86.8f), put(s, 0x58, 0.04f);
  std::uint8_t kinds[4] = {0, 4, 0, 0};
  std::memcpy(&s[0x284 / 4], kinds, 4);
  for (std::uint32_t a = 0; a < 2; ++a) {
    const std::uint32_t r = 0x360 + 0x74 * a;
    put(s, 0x60 + 4 * a, 0.13f), put(s, 0x318 + 4 * a, 0.316f), put(s, 0x328 + 4 * a, 0.2f), put(s, 0x13d0 + 4 * a, 5541.9f);
    put(s, 0x1350 + 4 * a, 1), put(s, 0x136c + 4 * a, -0.01f), put(s, 0x1398 + 4 * a, 0.0035f);
    put(s, r + 0x14, 17640), put(s, r + 0x10, -0.1571f), put(s, r + 0x0c, 0.0289f), put(s, r + 0x04, -0.2601f), put(s, r, -0.2471f);
    put(s, r + 0x08, -0.0321f), put(s, r + 0x38, 13328), put(s, r + 0x3c, 4704000), put(s, r + 0x44, 438.55f), put(s, r + 0x48, 4900);
    put(s, r + 0x18, -0.2873f), put(s, r + 0x1c, -2285.85f), put(s, r + 0x20, 4264.27f);
    put(s, r + 0x28, -0.2606f), put(s, r + 0x2c, -3350.93f), put(s, r + 0x30, 6564.69f);
    std::uint8_t sort[24] = {};
    for (std::uint32_t i = 0; i < 24; ++i) sort[i] = static_cast<std::uint8_t>(3 * a + (i == 6 ? 2 : i >= 2 && i <= 5 ? 1 : 0));
    std::memcpy(&s[(0x1318 + 0x18 * a) / 4], sort, 24);
  }
  put(s, 0x290, 49), put(s, 0x298, 0.2f), put(s, 0x2a0, 0.1f);
  for (std::uint32_t t = 0; t < 6; ++t) {
    const std::uint32_t at = 0x4a8 + 0x268 * t;
    for (std::uint32_t i = 0; i < 24; ++i) put(s, at + 8 + 4 * i, 1.45f);
    for (const std::uint32_t c : {0x6cu, 0xf8u, 0x1acu, 0xbcu, 0x224u}) {
      const int from = c == 0xf8 ? 0 : 2;
      s[(at + c) / 4] = static_cast<std::uint32_t>(5 - from);
      s[(at + c) / 4 + 1] = address(low.curves + from), s[(at + c) / 4 + 2] = address(low.curves + kMostPoints + from);
    }
  }
}

float one(const CarSettings& all, std::uint16_t key) {
  const auto* v = find(all, key);
  return v == nullptr ? -1e9f : (*v)[0];
}
}  // namespace

int main() {
  Low& low = *static_cast<Low*>(mmap(nullptr, sizeof(Low), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0));
  if (&low == MAP_FAILED) return 77;
  car(low);
  const SpecBlock own = low.spec;
  const CarSettings all = read_settings(own);

  check(near(one(all, axle_setting(0, kFrequency)), 1.257f, 0.01f), "the frequency of a spring of 17640 N/m under 283 kg");
  check(near(one(all, axle_setting(0, kCamber)), -0.573f, 0.01f), "camber in degrees, the top in below 0");
  check(near(one(all, axle_setting(0, kTravelBump)), 0.103f, 0.01f), "the way up from the rest");
  check(find(all, axle_setting(0, kPreload)) == nullptr && one(all, axle_setting(1, kPreload)) == 49, "only the driven axle has a differential");
  check(find(all, kTorqueSplit) == nullptr && find(all, kCoupling) == nullptr, "no centre with two driven wheels");
  const auto& slip = *find(all, axle_setting(0, kCurves + 1));
  check(slip.size() == 10 && slip[0] == -1 && slip[1] == 0.7f && slip[8] == 1 && slip[9] == 0.9f, "the slip ratio is told with drive above 0");

  // Each setting alone comes back as it was given, and leaves the others. The tyre model is not a number of the
  // spec block: it is held with the race, and read here only as the game's own.
  for (const Setting& s : all) {
    const int k = s.key % kAxleSettings;
    if (k == kModel) continue;
    Setting given = s;
    if (s.value.size() == 1) given.value[0] = s.value[0] == 0 ? 0.25f : k == kBumpFast || k == kReboundFast ? s.value[0] * 1.05f : s.value[0] * 0.95f;
    else for (std::size_t i = 1; i < given.value.size(); i += 2) given.value[i] = 0.5f;
    SpecBlock now = own;
    apply_settings(now, {given}, low.room);
    const CarSettings after = read_settings(now);
    const auto* v = find(after, s.key);
    bool same = v != nullptr && v->size() == given.value.size();
    for (std::size_t i = 0; same && i < v->size(); ++i) same = near((*v)[i], given.value[i], 0.002f);
    if (!same) std::fprintf(stderr, "setting %d of axle %d: gave %g, reads %g\n", k, s.key / kAxleSettings, static_cast<double>(given.value[0]), v == nullptr ? 0.0 : static_cast<double>((*v)[0]));
    check(same, "a setting reads as it was given");
    for (const Setting& other : all)
      if (other.key / kAxleSettings != s.key / kAxleSettings) check(find(after, other.key) != nullptr && *find(after, other.key) == other.value, "the other axle keeps its numbers");
  }

  // The car stands as high on another spring: the rest moves, the body's height over the wheel does not.
  SpecBlock stiff = own;
  apply_settings(stiff, {{axle_setting(0, kSpring), {35280}}}, low.room);
  check(near(get(stiff, 0x370), -0.07855f), "half the way pressed on twice the spring");
  check(near(get(stiff, 0x36c) - get(stiff, 0x370), 0.316f - 0.13f), "the ride height stays");
  check(get(stiff, 0x54) == get(own, 0x54), "and with it the centre of the mass");
  SpecBlock lower = own;
  apply_settings(lower, {{axle_setting(0, kRideHeight), {0.08f}}, {axle_setting(1, kRideHeight), {0.08f}}}, low.room);
  check(near(get(lower, 0x54) / get(own, 0x54), 0.44f / 0.49f), "a lower car moves less load over");
  SpecBlock open = own;
  reinterpret_cast<std::uint8_t*>(&open[0x284 / 4])[1] = 2;
  apply_settings(open, {{axle_setting(1, kAccel), {0.4f}}}, low.room);
  check(reinterpret_cast<std::uint8_t*>(&open[0x284 / 4])[1] == 3 && get(open, 0x298) == 0.4f && get(open, 0x2a0) == 0, "an open differential becomes a limited one");

  // Telemetry: signs and shares.
  std::uint8_t state[kStateSize] = {}, contacts[4 * 0x24] = {};
  const auto set = [](std::uint8_t* to, std::uint32_t at, float v) { std::memcpy(to + at, &v, 4); };
  set(state, 0x6f8, 0.5f), set(state, 0x6cc, 3), set(state, 0x6d0, 4), set(state, 0x608, 1000);
  for (std::uint32_t i = 0; i < 4; ++i) {
    const std::uint32_t w = 0x70 + 0x118 * i;
    set(contacts, 0x24 * i + 0x10, 1), set(state, w + 0x54, 3200), set(state, w + 0x58, 4000), set(state, w + 0x68, 1);
    set(state, w + 0x74, 2000), set(state, w + 0x24, 0.1f), set(state, w + 0x3c, 0.2f), set(state, w + 0x6c, 0.5f), set(state, w + 0x70, 1), set(state, w + 0xcc, -0.1f);
  }
  set(state, 0x70 + 0x118 * 2 + 0x34, 20), set(state, 0x70 + 0x118 * 3 + 0x34, 18);
  const CarTelemetry t = read_telemetry(reinterpret_cast<const std::uint8_t*>(&low.spec), state, contacts);
  check(t.speed == 5 && t.velocity[2] == -4 && near(t.yaw_rate, -28.65f), "y is up, and a turn to the right above 0");
  check(t.wheels[0].force_lat == -2000 && t.wheels[0].slip_angle < 0 && t.wheels[0].slip_ratio == -0.2f, "side force and slip angle have one sign");
  check(near(t.wheels[0].used, 0.5f) && t.wheels[0].grip == 4000 && t.wheels[0].compression == 0.1f && t.wheels[0].on_ground, "the share of the grip");
  check(!t.diffs[0] && t.diffs[1] && !t.diffs[1]->locked && t.diffs[1]->lock_torque == 200 && t.diffs[1]->left == 300 && t.diffs[1]->right == 700,
        "the slower wheel gets what the faster one loses");
  set(state, 0x6b8, std::nanf(""));
  check(read_telemetry(reinterpret_cast<const std::uint8_t*>(&low.spec), state, contacts).g_lat == 0, "no NaN reaches a mod");

  std::printf("car_numbers: %d failures\n", failures);
  return failures != 0;
}
