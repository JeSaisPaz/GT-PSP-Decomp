// The numbers a car drives with and what its last step gave, in SI units and with plain names, out of the game's own
// block of them (R3CarSpec, 0x0013e6c4) and the car's state (R3CarPhysics). What each one is and how that is known:
// docs/physics-numbers.md. Nothing here knows a race, a mod or a script.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace gt::mod::race {

inline constexpr std::size_t kSpecSize = 0x14a0, kStateSize = 0x790;
using SpecBlock = std::array<std::uint32_t, kSpecSize / 4>;

// The settings of an axle; where two say the same in other words (kSpring and kFrequency, the dampers and
// kDampingRatio) the later one counts.
enum AxleSetting : std::uint16_t {
  kSpring, kFrequency, kBumpSlow, kBumpFast, kReboundSlow, kReboundFast, kDampingRatio, kAntiRoll, kRideHeight,
  kTravelBump, kTravelRebound, kBumpStop, kBumpStopStart, kBumpStopDamper, kCamber, kCamberGain, kToe,
  kPreload, kAccel, kDecel, kGrip,
  kSurfaces,  // one for each of kSurfaceNames
  kCurves = kSurfaces + 8,  // slipLat, slipLong, limit, slide, load of the road, loose ground, water; then camber
  kModel = kCurves + 16,    // the kModelNumbers of a magic tyre, or one 0: the game's own
  kAxleSettings,
};
inline constexpr std::uint16_t kTorqueSplit = 2 * kAxleSettings, kCoupling = kTorqueSplit + 1, kSettings = kCoupling + 1;
constexpr std::uint16_t axle_setting(int axle, int setting) { return static_cast<std::uint16_t>(axle * kAxleSettings + setting); }

inline constexpr int kSurfaceCount = 8, kGrounds = 3, kGroundCurves = 5, kCamberCurve = kGrounds * kGroundCurves, kAxleCurves = 16;
inline constexpr std::size_t kMostPoints = 32, kModelNumbers = 12;
// Room in the game's memory for the curves of a car: 2 axles of kAxleCurves, each kMostPoints x, then y.
using CurveRoom = float[2][kAxleCurves][2 * kMostPoints];

// One number, the points of a curve as x, y, x, y, or a tyre model.
struct Setting {
  std::uint16_t key;
  std::vector<float> value;
  bool operator==(const Setting&) const = default;
};
using CarSettings = std::vector<Setting>;  // by key, each at most once
const std::vector<float>* find(const CarSettings& all, std::uint16_t key);

// All a car has. A setting it does not have (no driven front axle, no such curve) is not there.
CarSettings read_settings(const SpecBlock& spec);
// Whether the car can take this setting at all.
bool takes(const SpecBlock& spec, std::uint16_t key);
// The block with these settings in place of its own. `room`: where the curves go, at an address the game can use.
// Every value has passed the checks of host_physics.cpp.
void apply_settings(SpecBlock& spec, const CarSettings& settings, CurveRoom& room);

struct WheelTelemetry {
  float slip_ratio, slip_angle, load, force_long, force_lat, grip, used, spin, drive_torque, brake_torque;
  float compression, compression_speed, spring_force, damper_force, camber, steer, dirt;
  int surface;  // the game's number
  bool on_ground;
};
struct DiffTelemetry {
  bool locked;
  float lock_torque, left, right;
};
struct CarTelemetry {
  float velocity[3], speed, yaw_rate, roll, pitch, g_long, g_lat, g_up;
  float throttle, brake, hand_brake, steering, rpm, engine_torque, clutch, fuel, mass;
  int gear;
  std::array<WheelTelemetry, 4> wheels;  // front left, front right, rear left, rear right
  std::array<std::optional<DiffTelemetry>, 2> diffs;  // of a driven axle
};
CarTelemetry read_telemetry(const std::uint8_t* spec, const std::uint8_t* state, const std::uint8_t* contacts);

const char* surface_name(int surface);
inline constexpr const char* kSurfaceNames[kSurfaceCount] = {"tarmac", "kerb", "grass", "sand", "gravel", "dirt", "water", "snow"};

}  // namespace gt::mod::race
