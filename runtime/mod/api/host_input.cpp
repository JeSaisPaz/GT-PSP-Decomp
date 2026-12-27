// gtts:input: buttons, pedals and wheel, keys of the PC and rumble.
#include "core/core.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/pc_natives.hpp"

#include <algorithm>

namespace gt::mod {
namespace {

struct Pad {
  std::uint32_t buttons = 0;
  std::uint8_t lx = 128, ly = 128, accel = 0, brake = 0;
};
Pad g_now;
std::uint32_t g_before = 0;

// "accept" and "back" are cross and circle, as on every PSP this game was sold for.
struct Button {
  std::string_view name;
  std::uint32_t bit;
};
constexpr Button kButtons[] = {{"up", 0x10},       {"down", 0x40},   {"left", 0x80},    {"right", 0x20}, {"accept", 0x4000},
                               {"back", 0x2000},   {"triangle", 0x1000}, {"square", 0x8000}, {"l", 0x100},   {"r", 0x200},
                               {"start", 0x8},     {"select", 0x1}};

std::uint32_t bit_of(const Value& name) {
  if (const std::string* text = name.text())
    for (const Button& button : kButtons)
      if (button.name == *text) return button.bit;
  return 0;
}

Value pressed(HostContext&, std::span<const Value> args) { return (g_now.buttons & ~g_before & bit_of(arg(args, 0))) != 0; }
Value held(HostContext&, std::span<const Value> args) { return (g_now.buttons & bit_of(arg(args, 0))) != 0; }

// In a race what the game made of the pad with the player's key settings; elsewhere the stick and the pedals.
Value axis(HostContext& c, std::span<const Value> args) {
  const std::string* name = arg(args, 0).text();
  if (name == nullptr) return 0.0f;
  const gt::pc::RacePad& race = gt::pc::g_race_pad;
  const bool in_race = c.place == Place::Race;
  const auto pedal = [](std::uint8_t value) { return static_cast<float>(value) / 255.0f; };
  if (*name == "steering") {
    if (in_race) return race.steering;
    const float stick = std::clamp((static_cast<float>(g_now.lx) - 128.0f) / 127.0f, -1.0f, 1.0f);
    return stick != 0 ? stick : (g_now.buttons & 0x20u ? 1.0f : 0.0f) - (g_now.buttons & 0x80u ? 1.0f : 0.0f);
  }
  if (*name == "throttle") return in_race ? race.throttle : pedal(g_now.accel);
  if (*name == "brake") return in_race ? race.brake : pedal(g_now.brake);
  return 0.0f;
}

Value key(HostContext&, std::span<const Value> args) {
  const std::string* name = arg(args, 0).text();
  return name != nullptr && gt::core::g_key_hook && gt::core::g_key_hook(*name);
}

Value vibrate(HostContext&, std::span<const Value> args) {
  const std::optional<float> strength = arg(args, 0).number(), ms = arg(args, 1).number();
  if (!strength || *strength < 0 || *strength > 1 || !ms || *ms < 0 || *ms > 5000)
    return failure("invalid_value", "strength must be 0 to 1 and ms 0 to 5000");
  if (!gt::core::g_rumble_hook || !gt::core::g_rumble_hook(*strength, static_cast<std::uint32_t>(*ms)))
    return failure("unavailable", "no controller that can vibrate is connected");
  return success();
}

}  // namespace

// The pad at the beginning of a frame (host_core.cpp).
void sample_input() {
  using namespace gt::core;
  g_before = g_now.buttons;
  g_now = {g_ctrl_buttons, g_ctrl_lx, g_ctrl_ly, g_ctrl_accel, g_ctrl_brake};
  apply_scripted_input(virtual_time_us(), g_now.buttons, g_now.lx, g_now.ly, g_now.accel, g_now.brake);
}

void register_input_host() {
  host_register("input.pressed", &pressed);
  host_register("input.held", &held);
  host_register("input.axis", &axis);
  host_register("input.key", &key);
  host_register("input.vibrate", &vibrate);
}

}  // namespace gt::mod
