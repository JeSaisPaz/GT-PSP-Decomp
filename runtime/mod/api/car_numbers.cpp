#include "mod/api/car_numbers.hpp"

#include "mod/api/race_memory.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>

namespace gt::mod::race {
namespace {

constexpr float kDegrees = 57.29578f, kGravity = 9.8f, kFuelWeight = 0.74f;
constexpr float kSlideOf1 = 13.888889f;  // m/s: what the game takes for a tyre that slides fully (50 km/h, 0x004da66f)
constexpr float kSlow = 0.1f, kFast = 1.0f;  // m/s, where a damper's force is told

// A game address in a word of the block: the words are what the 32-bit game keeps.
struct Spec {
  SpecBlock& words;
  float operator[](std::uint32_t at) const { return std::bit_cast<float>(words[at / 4]); }
  void set(std::uint32_t at, float v) { words[at / 4] = std::bit_cast<std::uint32_t>(v); }
  std::uint8_t byte(std::uint32_t at) const { return static_cast<std::uint8_t>(words[at / 4] >> (8 * (at % 4))); }
  void set_byte(std::uint32_t at, std::uint8_t v) {
    words[at / 4] = (words[at / 4] & ~(0xffu << (8 * (at % 4)))) | static_cast<std::uint32_t>(v) << (8 * (at % 4));
  }
};

// Per axle, four bytes apart.
constexpr std::uint32_t kRadius = 0x318, kWidth = 0x328, kRide = 0x60, kDiffKind = 0x284, kPreloadAt = 0x28c, kAccelAt = 0x294,
                        kDecelAt = 0x29c, kGripAt = 0x1350, kCamberAt = 0x136c, kCamberGainAt = 0x1374, kToeAt = 0x1398,
                        kSprungWeight = 0x13d0;
constexpr std::uint32_t kCentreKind = 0x270, kCentreFactor = 0x278;
constexpr std::uint32_t row(int axle) { return 0x360 + 0x74 * static_cast<std::uint32_t>(axle); }
constexpr std::uint32_t of(std::uint32_t at, int axle) { return at + 4 * static_cast<std::uint32_t>(axle); }
// In a row: where the bump stop begins, the ends of the way, the height, the car's rest; the spring.
constexpr std::uint32_t kStopFrom = 0x00, kShortest = 0x04, kLongest = 0x08, kHeight = 0x0c, kRest = 0x10, kSpringAt = 0x14, kBumpAt = 0x18,
                        kReboundAt = 0x28, kAntiRollAt = 0x38, kStopAt = 0x3c, kUnsprungWeight = 0x44, kStopDamperAt = 0x48,
                        kLongestEven = 0x4c;

// Which of the three sorts of ground each of the game's surfaces is for the tyres of an axle, and that sort's numbers.
constexpr std::uint32_t kSortOf = 0x1318, kTyres = 0x4a8, kTyreSize = 0x268, kGripOf = 0x08;
constexpr std::uint32_t kGroundSurface[kGrounds] = {0, 5, 6};  // the surface that stands for the sort: tarmac, dirt, water
constexpr std::uint32_t kCurveAt[kGroundCurves] = {0x6c, 0xf8, 0x1ac, 0xbc, 0x224};
constexpr std::uint32_t kCamberCurveAt = 0x448;
constexpr std::uint8_t kGameSurface[kSurfaceCount] = {0, 1, 2, 3, 4, 5, 6, 15};

std::uint32_t tyre(const Spec& s, int axle, std::uint32_t surface) {
  return kTyres + kTyreSize * std::min<std::uint32_t>(s.byte(kSortOf + 0x18 * static_cast<std::uint32_t>(axle) + surface), 5);
}
std::uint32_t curve_at(const Spec& s, int axle, int curve) {
  if (curve == kCamberCurve) return kCamberCurveAt + 0xc * static_cast<std::uint32_t>(axle);
  return tyre(s, axle, kGroundSurface[curve / kGroundCurves]) + kCurveAt[curve % kGroundCurves];
}

// How a curve's numbers are told: x and y times these; the slip along the wheel the other way round, drive above 0.
float x_scale(const Spec& s, int axle, int curve) {
  if (curve == kCamberCurve) return kDegrees;
  switch (curve % kGroundCurves) {
    case 0: return kDegrees;
    case 1: return -1;
    case 4: return s[of(kWidth, axle)];
    default: return 1 / kSlideOf1;
  }
}

// F(v) = a + b * sqrt(v - c), through 0 at 0: 0x0013d784, by the forces at 0.1 and at 1 m/s.
struct Damper {
  float c, a, b;
  float at(float v) const { return a + b * std::sqrt(v - c); }
};
Damper damper(float slow, float fast) {
  const double f1 = slow, f2 = fast, v1 = kSlow, v2 = kFast;
  const double d = f1 * v2 - f2 * v1;
  if (!(f1 > 0) || !(f2 > f1) || !(d > 0)) return {0, 0, 0};
  const double h = std::min(0.0, (v2 * f1 * f1 - v1 * f2 * f2) / (2 * d)), bb = f1 * f2 * (f2 - f1) / d;
  const double c = -h * h / bb, b = std::sqrt(bb);
  return {static_cast<float>(c), static_cast<float>(-b * std::sqrt(-c)), static_cast<float>(b)};
}
Damper damper_at(const Spec& s, std::uint32_t at) { return {s[at], s[at + 4], s[at + 8]}; }

// The mass on one spring.
float carried(const Spec& s, int axle) { return s[of(kSprungWeight, axle)] / (2 * kGravity); }

bool limited(std::uint8_t kind) { return kind == 3 || kind == 4; }
// A differential that is open or locked becomes one with limited slip when a mod gives it the numbers of one.
bool can_limit(std::uint8_t kind) { return kind >= 1 && kind <= 4; }
bool splits(std::uint8_t kind) { return kind == 4 || kind == 8 || kind == 9; }
bool couples(std::uint8_t kind) { return kind == 2 || kind == 3; }

std::vector<float> read_curve(const Spec& s, int axle, int curve) {
  const std::uint32_t at = curve_at(s, axle, curve);
  const int count = static_cast<std::int16_t>(s.words[at / 4] & 0xffff);
  const std::uint32_t xs = s.words[at / 4 + 1], ys = s.words[at / 4 + 2];
  if (count < 2 || count > static_cast<int>(kMostPoints) || xs == 0 || ys == 0) return {};
  const float by = x_scale(s, axle, curve);
  std::vector<float> out(2 * static_cast<std::size_t>(count));
  for (int i = 0; i < count; ++i) {
    const std::uint32_t k = 4 * static_cast<std::uint32_t>(by < 0 ? count - 1 - i : i);
    out[2 * static_cast<std::size_t>(i)] = race::at<float>(xs + k) * by + 0.0f;  // no -0
    out[2 * static_cast<std::size_t>(i) + 1] = race::at<float>(ys + k);
  }
  return out;
}

}  // namespace

const std::vector<float>* find(const CarSettings& all, std::uint16_t key) {
  const auto it = std::lower_bound(all.begin(), all.end(), key, [](const Setting& s, std::uint16_t k) { return s.key < k; });
  return it != all.end() && it->key == key ? &it->value : nullptr;
}

bool takes(const SpecBlock& spec, std::uint16_t key) {
  const Spec s{const_cast<SpecBlock&>(spec)};
  if (key == kTorqueSplit) return splits(s.byte(kCentreKind));
  if (key == kCoupling) return couples(s.byte(kCentreKind));
  const int axle = key / kAxleSettings, setting = key % kAxleSettings;
  if (setting >= kPreload && setting <= kDecel) return can_limit(s.byte(kDiffKind + static_cast<std::uint32_t>(axle)));
  if (setting >= kCurves && setting < kModel) return !read_curve(s, axle, setting - kCurves).empty();
  return true;
}

CarSettings read_settings(const SpecBlock& spec) {
  const Spec s{const_cast<SpecBlock&>(spec)};
  CarSettings out;
  for (int axle = 0; axle < 2; ++axle) {
    const std::uint32_t r = row(axle);
    const auto put = [&](int setting, std::vector<float> value) { out.push_back({axle_setting(axle, setting), std::move(value)}); };
    const Damper bump = damper_at(s, r + kBumpAt), rebound = damper_at(s, r + kReboundAt);
    const float spring = s[r + kSpringAt], m = carried(s, axle);
    put(kSpring, {spring});
    put(kFrequency, {std::sqrt(spring / m) / 6.2831855f});
    put(kBumpSlow, {bump.at(kSlow)});
    put(kBumpFast, {bump.at(kFast)});
    put(kReboundSlow, {rebound.at(kSlow)});
    put(kReboundFast, {rebound.at(kFast)});
    put(kDampingRatio, {(bump.at(kSlow) + rebound.at(kSlow)) / (4 * kSlow * std::sqrt(spring * m))});
    put(kAntiRoll, {s[r + kAntiRollAt]});
    put(kRideHeight, {s[of(kRide, axle)]});
    put(kTravelBump, {s[r + kRest] - s[r + kShortest]});
    put(kTravelRebound, {s[r + kLongest] - s[r + kRest]});
    put(kBumpStop, {s[r + kStopAt]});
    put(kBumpStopStart, {s[r + kRest] - s[r + kStopFrom]});
    put(kBumpStopDamper, {s[r + kStopDamperAt]});
    put(kCamber, {s[of(kCamberAt, axle)] * kDegrees + 0.0f});
    put(kCamberGain, {-s[of(kCamberGainAt, axle)] * kDegrees + 0.0f});
    put(kToe, {s[of(kToeAt, axle)] * kDegrees + 0.0f});
    if (const std::uint8_t kind = s.byte(kDiffKind + static_cast<std::uint32_t>(axle)); can_limit(kind)) {
      put(kPreload, {limited(kind) ? s[of(kPreloadAt, axle)] : 0});
      put(kAccel, {limited(kind) ? s[of(kAccelAt, axle)] : kind == 1 ? 1.0f : 0});
      put(kDecel, {limited(kind) ? s[of(kDecelAt, axle)] : kind == 1 ? 1.0f : 0});
    }
    put(kGrip, {s[of(kGripAt, axle)]});
    for (int i = 0; i < kSurfaceCount; ++i) put(kSurfaces + i, {s[tyre(s, axle, kGameSurface[i]) + kGripOf + 4 * kGameSurface[i]]});
    for (int i = 0; i < kAxleCurves; ++i)
      if (std::vector<float> points = read_curve(s, axle, i); !points.empty()) put(kCurves + i, std::move(points));
    put(kModel, {0});
  }
  if (const std::uint8_t kind = s.byte(kCentreKind); splits(kind))
    out.push_back({kTorqueSplit, {kind == 9 ? 1 - s[kCentreFactor] : s[kCentreFactor]}});
  else if (couples(kind))
    out.push_back({kCoupling, {s[kCentreFactor]}});
  return out;
}

void apply_settings(SpecBlock& spec, const CarSettings& settings, CurveRoom& room) {
  Spec s{spec};
  const float height_before = s[of(kRide, 0)] * s[0x24] + s[of(kRide, 1)] * s[0x20] + s[0x13f8];
  for (int axle = 0; axle < 2; ++axle) {
    const std::uint32_t r = row(axle);
    const auto number = [&](int setting) -> const float* {
      const std::vector<float>* v = find(settings, axle_setting(axle, setting));
      return v != nullptr ? v->data() : nullptr;
    };
    const auto put = [&](int setting, std::uint32_t at, float by = 1) {
      if (const float* v = number(setting)) s.set(at, *v * by);
    };

    // Told from where the car rests, which hangs on the spring.
    const float rest = s[r + kRest], unsprung = s[r + kUnsprungWeight];
    float shortest = rest - s[r + kShortest], longest = s[r + kLongest] - rest, stop = rest - s[r + kStopFrom], ride = s[of(kRide, axle)];
    const float own_ride = ride, m = carried(s, axle);
    put(kSpring, r + kSpringAt);
    if (const float* f = number(kFrequency)) s.set(r + kSpringAt, *f * *f * (6.2831855f * 6.2831855f) * m);
    const float spring = s[r + kSpringAt];
    const bool moved = number(kSpring) != nullptr || number(kFrequency) != nullptr || number(kRideHeight) != nullptr ||
                       number(kTravelBump) != nullptr || number(kTravelRebound) != nullptr || number(kBumpStopStart) != nullptr;
    if (moved) {  // as 0x0013e6c4 does it
      const float now = s[of(kSprungWeight, axle)] * -0.5f / spring;
      if (const float* v = number(kRideHeight)) {  // the same room to the ground is left
        ride = *v;
        shortest = std::max(shortest + ride - own_ride, 0.005f), stop = std::max(stop + ride - own_ride, 0.0f);
      }
      if (const float* v = number(kTravelBump)) shortest = *v;
      if (const float* v = number(kTravelRebound)) longest = *v;
      if (const float* v = number(kBumpStopStart)) stop = *v;
      // The floor may not meet the ground, and a wheel hangs no lower than its weight pulls it.
      shortest = std::min(shortest, ride);
      stop = std::min(stop, shortest);
      const float lowest = std::min(now + longest, unsprung / spring);
      if (ride != own_ride) s.set(of(kRide, axle), ride);
      s.set(r + kRest, now);
      s.set(r + kHeight, s[of(kRadius, axle)] - ride + now);
      s.set(r + kShortest, now - shortest);
      s.set(r + kStopFrom, now - stop);
      s.set(r + kLongest, lowest);
      s.set(r + kLongestEven, lowest);
    }

    const Damper bump = damper_at(s, r + kBumpAt), rebound = damper_at(s, r + kReboundAt);
    float scale = 1;
    if (const float* v = number(kDampingRatio)) {
      const float now = (bump.at(kSlow) + rebound.at(kSlow)) / (4 * kSlow * std::sqrt(spring * m));
      scale = now > 0 ? *v / now : 1;
    }
    const auto damp = [&](std::uint32_t at, const Damper& own, const float* slow, const float* fast) {
      if (slow == nullptr && fast == nullptr) {
        if (scale != 1) s.set(at + 4, own.a * scale), s.set(at + 8, own.b * scale);
        return;
      }
      // Of one alone the other follows.
      const float ratio = own.at(kSlow) > 0 ? own.at(kFast) / own.at(kSlow) : 6;
      const Damper d = damper(slow != nullptr ? *slow : *fast / ratio, fast != nullptr ? *fast : *slow * ratio);
      s.set(at, d.c), s.set(at + 4, d.a), s.set(at + 8, d.b);
    };
    damp(r + kBumpAt, bump, number(kBumpSlow), number(kBumpFast));
    damp(r + kReboundAt, rebound, number(kReboundSlow), number(kReboundFast));

    put(kAntiRoll, r + kAntiRollAt);
    put(kBumpStop, r + kStopAt);
    put(kBumpStopDamper, r + kStopDamperAt);
    put(kCamber, of(kCamberAt, axle), 1 / kDegrees);
    put(kCamberGain, of(kCamberGainAt, axle), -1 / kDegrees);
    put(kToe, of(kToeAt, axle), 1 / kDegrees);
    if (const std::uint32_t at = kDiffKind + static_cast<std::uint32_t>(axle); can_limit(s.byte(at)) && (number(kPreload) || number(kAccel) || number(kDecel))) {
      if (!limited(s.byte(at))) {
        const float lock = s.byte(at) == 1 ? 1.0f : 0.0f;
        s.set(of(kPreloadAt, axle), 0), s.set(of(kAccelAt, axle), lock), s.set(of(kDecelAt, axle), lock);
        s.set_byte(at, 3);
      }
      put(kPreload, of(kPreloadAt, axle));
      put(kAccel, of(kAccelAt, axle));
      put(kDecel, of(kDecelAt, axle));
    }
    put(kGrip, of(kGripAt, axle));
    for (int i = 0; i < kSurfaceCount; ++i) put(kSurfaces + i, tyre(s, axle, kGameSurface[i]) + kGripOf + 4 * kGameSurface[i]);
    if (const float* v = number(kSurfaces + 1))  // the kerbs of some courses are other numbers
      for (const std::uint32_t kerb : {10u, 11u, 12u}) s.set(tyre(s, axle, kerb) + kGripOf + 4 * kerb, *v);

    for (int i = 0; i < kAxleCurves; ++i) {
      const std::vector<float>* points = find(settings, axle_setting(axle, kCurves + i));
      if (points == nullptr || points->size() < 4 || points->size() > 2 * kMostPoints) continue;
      const std::size_t count = points->size() / 2;
      const float by = x_scale(s, axle, i);
      float* to = room[axle][i];
      for (std::size_t k = 0; k < count; ++k) {
        const std::size_t from = by < 0 ? count - 1 - k : k;
        to[k] = (*points)[2 * from] / by;
        to[kMostPoints + k] = (*points)[2 * from + 1];
      }
      const std::uint32_t at = curve_at(s, axle, i) / 4;
      s.words[at] = (s.words[at] & 0xffff0000u) | static_cast<std::uint32_t>(count);
      s.words[at + 1] = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(to));
      s.words[at + 2] = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(to + kMostPoints));
    }
  }
  // The centre of the mass goes up and down with the body, and with it how much weight goes over in a bend.
  const float middle = s[of(kRide, 0)] * s[0x24] + s[of(kRide, 1)] * s[0x20], height = middle + s[0x13f8];
  if (height != height_before && height_before > 0) {
    s.set(0x5c, middle);
    s.set(0x54, s[0x54] * (height / height_before));
    s.set(0x58, s[0x58] * (height / height_before));
  }
  const std::uint8_t kind = s.byte(kCentreKind);
  if (const auto* v = find(settings, kTorqueSplit); v != nullptr && splits(kind)) s.set(kCentreFactor, kind == 9 ? 1 - (*v)[0] : (*v)[0]);
  if (const auto* v = find(settings, kCoupling); v != nullptr && couples(kind)) s.set(kCentreFactor, (*v)[0]);
}

CarTelemetry read_telemetry(const std::uint8_t* spec, const std::uint8_t* state, const std::uint8_t* contacts) {
  const auto real = [](const std::uint8_t* from, std::uint32_t at) {
    float v;
    std::memcpy(&v, from + at, 4);
    return std::isfinite(v) ? v : 0.0f;
  };
  const auto s = [&](std::uint32_t at) { return real(state, at); };
  CarTelemetry t{};
  t.velocity[0] = s(0x6cc), t.velocity[1] = s(0x6d4), t.velocity[2] = 0.0f - s(0x6d0);  // z is up there
  t.speed = std::sqrt(t.velocity[0] * t.velocity[0] + t.velocity[1] * t.velocity[1] + t.velocity[2] * t.velocity[2]);
  t.yaw_rate = -s(0x6f8) * kDegrees + 0.0f;
  t.pitch = s(0x6fc) * kDegrees, t.roll = s(0x700) * kDegrees;
  t.g_long = s(0x6b4) / kGravity, t.g_lat = s(0x6b8) / kGravity, t.g_up = s(0x6bc) / kGravity;
  t.throttle = s(0x534), t.brake = s(0x538), t.hand_brake = s(0x53c), t.steering = -s(0x520) * kDegrees + 0.0f;
  t.gear = state[0x5f8], t.rpm = s(0x590) * 9.549297f, t.engine_torque = s(0x5a8);
  t.clutch = state[0x5f9] == 0 ? 0.0f : state[0x5f9] == 1 ? 1.0f : 0.5f;
  t.fuel = s(0x5d4), t.mass = s(0x5d8);

  float half[4] = {};  // of the axle's torque, and what the differential moves from one side to the other
  for (int axle = 0; axle < 2; ++axle) {
    const std::uint8_t kind = spec[kDiffKind + static_cast<std::uint32_t>(axle)];
    if (kind == 0) continue;
    const float into = s(of(0x604, axle));
    const std::uint32_t left = 0x70 + 0x230 * static_cast<std::uint32_t>(axle), right = left + 0x118;
    DiffTelemetry d{};
    float moved = 0;  // to the right
    if (limited(kind))  // 0x001597cc
      d.lock_torque = std::max(into >= 0 ? into * real(spec, of(kAccelAt, axle)) : -into * real(spec, of(kDecelAt, axle)), real(spec, of(kPreloadAt, axle)));
    d.locked = kind == 1 || (limited(kind) && state[0x60c + axle] != 0);
    if (d.locked) {  // each side gets what keeps both at one speed
      moved = (s(left + 0x9c) - s(right + 0x9c)) / 2;
    } else if (limited(kind)) {
      const float faster = s(left + 0x34) - s(right + 0x34);
      moved = faster > 0 ? d.lock_torque : faster < 0 ? -d.lock_torque : 0;
    }
    d.left = into / 2 - moved, d.right = into / 2 + moved;
    half[2 * axle] = d.left, half[2 * axle + 1] = d.right;
    t.diffs[static_cast<std::size_t>(axle)] = d;
  }

  for (int i = 0; i < 4; ++i) {
    const int axle = i / 2;
    const std::uint32_t at = 0x70 + 0x118 * static_cast<std::uint32_t>(i);
    const auto w = [&](std::uint32_t field) { return s(at + field); };
    const std::uint8_t* contact = contacts + 0x24 * i;
    WheelTelemetry& out = t.wheels[static_cast<std::size_t>(i)];
    const float sine = real(contact, 0x0c), cosine = real(contact, 0x10), radius = real(spec, of(kRadius, axle));
    const float along = w(0x88) + w(0x8c), limit = w(0x58) * w(0x68);
    out.slip_ratio = -w(0x3c) + 0.0f;
    out.slip_angle = -w(0x24) * kDegrees + 0.0f;
    out.load = w(0x54);
    // What a sliding tyre rubs off (+0x44, +0x48) is kept along the car; the rest along the wheel.
    out.force_long = along - w(0x48) * cosine + w(0x44) * sine;
    out.force_lat = -(w(0x74) + w(0x48) * sine + w(0x44) * cosine) + 0.0f;
    out.grip = limit;
    const float want_long = w(0x64) * w(0x58), want_lat = w(0x6c) * w(0x70) * w(0x58);
    out.used = limit > 0 ? std::sqrt(want_long * want_long + want_lat * want_lat) / limit : 0;
    out.spin = radius > 0 ? w(0x34) / radius : 0;
    out.drive_torque = half[i];
    out.brake_torque = w(0x90);
    out.compression = -w(0xcc) + 0.0f, out.compression_speed = -w(0xd4) + 0.0f;
    out.spring_force = w(0xdc), out.damper_force = w(0xe0);
    out.camber = w(0x1c) * kDegrees + 0.0f;
    out.steer = -w(0x10) * kDegrees + 0.0f;
    out.dirt = w(0xa4);
    out.surface = state[at + 0xe9];
    out.on_ground = w(0x54) > 0;
  }
  return t;
}

const char* surface_name(int surface) {
  static constexpr const char* kNames[] = {"tarmac", "kerb", "grass", "sand", "gravel", "dirt", "water", "stone",
                                           "wood",   "pavement", "kerb", "kerb", "kerb", "pebbles", "beach", "snow"};
  if (surface >= 0 && surface < 16) return kNames[surface];
  return surface == 20 ? "tarmac" : surface == 21 ? "kerb" : surface == 22 ? "pavement" : "other";  // wet ones
}

}  // namespace gt::mod::race
