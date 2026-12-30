// gtts:physics: how the cars of a race drive. The numbers the game itself calculates with are changed, in the car's
// own block of them (R3CarSpec, built by 0x0013e6c4 when a car is put on the course), so one factor changes one
// thing, and 1 writes back the game's own number to the last bit.
//
// All of it happens on the race's own thread, right before the cars move (runtime/native/race_hooks.c): what a mod
// asks for waits here until then. Without a mod nothing in the game's memory is touched.
#pragma once

#include "mod/api/car_numbers.hpp"
#include "mod/api/gtts_host.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>

namespace gt::mod::race {

inline constexpr int kCars = 4;

// The factors: of the race, then of each car, 0 being the player's.
inline constexpr std::size_t kGravity = 0, kGameSpeed = 1, kStepsPerFrame = 2, kCarFactors = 5;  // power, weight, grip, brakes, downforce
constexpr std::size_t factor_of(int car, std::size_t which) { return 3 + static_cast<std::size_t>(car) * kCarFactors + which; }
inline constexpr std::size_t kFactors = factor_of(kCars, 0);
using Physics = std::array<std::optional<float>, kFactors>;

// What mod `mod` wants, on top of what it wanted before; an empty one stays. Where two mods set the same factor the
// last one has it, and the other gets it back when that one resets. Returns the mods it was taken from, a bit each.
ModSet change_physics(int mod, const Physics& change);
void reset_physics(int mod);

// The settings of one car (0 the player's) that mod `mod` wants, beside the factors and by the same rules.
ModSet change_settings(int mod, int car, const CarSettings& settings);
// What the car drives with now, with all changes; and what its last step gave. Nothing without a car.
CarSettings settings_of(int car);
bool car_takes(int car, std::uint16_t key);
std::optional<CarTelemetry> telemetry_of(int car);
// The forces mod `mod` gives the player's tyres from the next step on, until it gives others or none: along the wheel and
// to its right for each, in newtons.
using TyreForces = std::array<std::array<float, 2>, 4>;
void give_forces(int mod, const std::optional<TyreForces>& forces);
// What a wheel of the player's car meets in the next step, for who works out its forces.
struct WheelState {
  float slip_ratio, slip_angle, roll_speed, side_speed, tread_speed, load, grip, camber, steer;
  int surface;
};
std::optional<std::array<WheelState, 4>> wheels_of_player();
std::uint32_t steps_done();         // since the cars were put on the grid
float step_seconds(int car);        // how long its last step was

int cars();  // on the course now, 0 outside a race
int place_of(int car);  // its place in the game's own lists
// The race or its replay stops and goes on, as in the pause menu.
bool stand_still(bool still);
bool stands_still();
bool car_place(float place[3]);  // of the player's car, metres, y is up; false without one
std::string car_name();      // of the player's car, for a player to read; "" without a race
std::string course_label();  // "suzuka_east"
std::uint32_t world();  // their address in the game's memory, for tests
// Adds to the speed of a car, in metres per second; y is up.
bool held(int car);  // it still waits for its start: three frames longer than the race, or its own delay
bool started();      // the race has: its clock runs
void push(int car, float x, float y, float z);
// Puts a car on the middle of the track, standing, `distance` metres after the line.
void place(int car, float distance);
// The same at once, for the car on `slot` of the cars' `world`; `distance` on the lap.
void put_down(std::uint32_t world, int slot, float distance);

bool replaying();  // the race is over and is shown again
bool online();     // against other players: nothing is changed then

// Whether a mod has changed how the race drives: it counts for no record then.
bool altered();
void leave();  // the race is over: nothing is left of all this

// The game's side (race_hooks.h).
std::uint32_t hook(std::uint32_t point, std::uint32_t a, std::uint32_t b, std::uint32_t c);

}  // namespace gt::mod::race
