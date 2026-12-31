#include "mod/pc_natives.hpp"

#include "mod/api/gtts_host.hpp"
#include "mod/menu_mouse.hpp"
#include "mod/script_values.hpp"

#include <algorithm>
#include <cstdio>

namespace gt::pc {

void apply_pedals(std::uint8_t* state, std::uint8_t accel, std::uint8_t brake) {
  // What the game's 0x1269e4 (accelerator) and 0x126a38 (brake) store for a channel of the pad: a
  // halfword of 0..4096 and a flag that says it is one. A button stores 1 without the flag: full.
  const auto store = [state](std::size_t at, std::uint8_t analog, std::uint8_t flags, std::uint32_t value) {
    const bool pressed = (state[at] | state[at + 1]) != 0 && !(state[0] & analog);
    if (value == 0 || pressed) return;
    value = value * 4096u / 255u;
    state[at] = static_cast<std::uint8_t>(value);
    state[at + 1] = static_cast<std::uint8_t>(value >> 8);
    state[0] |= analog | flags;
  };
  // Bits 5 and 6 choose the curve from pedal to throttle (0x15007c): 0x60 is none, a straight line; the
  // others give a third of the throttle for most of the way.
  store(8, 0x02, 0x60, accel);
  store(10, 0x04, 0, brake);

  const auto half = [state](std::size_t at) { return static_cast<std::int16_t>(state[at] | state[at + 1] << 8); };
  const auto pedal = [&](std::size_t at, std::uint8_t analog) {
    return (state[0] & analog) != 0 ? static_cast<float>(half(at)) / 4096.0f : half(at) != 0 ? 1.0f : 0.0f;
  };
  // The game counts to the left.
  g_race_pad = {(state[0] & 1) != 0 ? static_cast<float>(-half(4)) / 8192.0f : static_cast<float>(std::clamp<int>(-half(4), -1, 1)),
                pedal(8, 0x02), pedal(10, 0x04)};
}

RacePad g_race_pad;

namespace {

constexpr std::uint32_t kDefine = at(kDefineStatic);
constexpr std::uint32_t kMaxKey = 32;

struct Key {
  std::string_view name;
  std::int32_t min, max;  // max < min: the range is the list's size
  bool listed;
};
constexpr Key kKeys[] = {
    {"screen_mode", 0, 2, false},  // window, borderless, fullscreen
    {"monitor", 0, -1, true},
    {"renderer", 0, 1, false},     // Original, Enhanced
    {"resolution", 0, -1, true},
    {"clear_air", 0, 1, false},
    {"antialiasing", 0, 2, false},  // off, FXAA, SMAA
    {"colour_grade", 0, 1, false},
    {"bloom", 0, 1, false},
    {"vignette", 0, 1, false},
    {"track_detail", 0, 1, false},  // full, lower
    {"car_lighting", 0, 1, false},  // original, modern
    {"anisotropy", 0, -1, true},
    {"fps", 0, -1, true},
    {"upscale_textures", 0, 2, false},  // off, text and 2D images, everything
    {"hd_art", 0, 1, false},
    {"hd_tracks", 0, 1, false},
    {"pad_deadzone", 0, -1, true},
    {"steer_sensitivity", 0, -1, true},
    {"pedal_full_at", 0, -1, true},
    {"mouse_menu", 0, 1, false},
    {"movie", 0, 1, false},  // write only: the opening movie plays
    {"spare_memory", 0, -1, false},  // read only: whether Options fits over a race
    {"bindings", 0, 2, false},  // remember them, put them back, the built-in ones
};
// The save's key map: per PSP button the name of its list on the game's Controls page, its name in
// controls.ini and what it does in a race, a gtengine::ButtonCode. As the game starts, its default.
struct Mapped {
  std::string_view list, button;
  std::uint32_t code;
};
Mapped g_key_map[] = {
    {"cross_button", "cross", 3}, {"circle_button", "circle", 3}, {"square_button", "square", 5},
    {"triangle_button", "triangle", 7}, {"R_button", "r", 6}, {"L_button", "l", 14}, {"up_button", "up", 9},
    {"down_button", "down", 8}, {"left_button", "left", 1}, {"right_button", "right", 2},
    {"select_button", "select", 28}, {"start_button", "start", 36}};
constexpr std::int32_t kButtonAction = 1024;  // the bit that tells ButtonCode from AnalogCode in the lists

struct Action {
  std::string_view name, usual;  // the button that has it by default, which wins when others do the same
  std::uint32_t code;
};
constexpr Action kActions[] = {
    {"accelerate", "cross", 3}, {"brake", "square", 5}, {"handbrake", "r", 6}, {"steerLeft", "left", 1},
    {"steerRight", "right", 2}, {"reverse", "triangle", 7}, {"gearUp", "down", 8}, {"gearDown", "up", 9},
    {"view", "select", 28}, {"rearView", "l", 14}, {"pause", "start", 36}};

std::string_view button_of(const Action& action) {
  std::string_view found;
  for (const Mapped& m : g_key_map)
    if (m.code == action.code && (found.empty() || m.button == action.usual)) found = m.button;
  return found;
}

constexpr std::string_view kTracePrefix = "gtts:";
constexpr std::string_view kStoppedMod = "gtts?stopped";
constexpr std::uint32_t kMaxTrace = 512;

const Key* find_key(std::string_view name) {
  const auto* key = std::find_if(std::begin(kKeys), std::end(kKeys), [&](const Key& k) { return k.name == name; });
  return key != std::end(kKeys) ? key : nullptr;
}

const Key* key_arg(Engine& e, std::uint32_t obj) {
  const auto name = string_arg(e, obj, kMaxKey);
  return name ? find_key(*name) : nullptr;
}

std::uint32_t cstring(Engine& e, std::string_view s) {
  const std::uint32_t p = e.scratch(s.size() + 1);
  e.write(p, s.data(), s.size());
  e.write(p + static_cast<std::uint32_t>(s.size()), "", 1);
  return p;
}

bool set_value(Engine& e, Host& host, std::uint32_t key_obj, std::uint32_t value_obj) {
  const auto name = string_arg(e, key_obj, kMaxKey);
  if (!name || !value_obj || e.load32(value_obj) != kIntVtbl) return false;
  const auto value = static_cast<std::int32_t>(e.load32(value_obj + 0x14));
  for (Mapped& m : g_key_map) {
    if (m.list != *name) continue;
    if (value < kButtonAction || value >= 2 * kButtonAction) return false;
    m.code = static_cast<std::uint32_t>(value - kButtonAction);
    return true;
  }
  const Key* key = find_key(*name);
  if (!key) return false;
  const std::int32_t max = key->max < key->min ? static_cast<std::int32_t>(host.list(key->name).size()) - 1 : key->max;
  if (value < key->min || value > max) return false;
  if (key->name == "movie") {
    g_menu_mouse.movie(value != 0);
    return true;
  }
  return host.set(key->name, value);
}

const Action* action_arg(Engine& e, std::uint32_t argc, std::uint32_t argv) {
  const auto name = argc == 1 ? string_arg(e, e.load32(argv), kMaxKey) : std::nullopt;
  if (name)
    for (const Action& action : kActions)
      if (action.name == *name) return &action;
  return nullptr;
}

}  // namespace

void invoke(Engine& e, Host& host, Native which, std::uint32_t out, std::uint32_t argc, std::uint32_t argv) {
  const auto arg = [&](std::uint32_t i) { return e.load32(argv + 4 * i); };
  switch (which) {
    case Native::Get: {
      const Key* key = argc == 1 ? key_arg(e, arg(0)) : nullptr;
      const auto value = key ? host.get(key->name) : std::nullopt;
      if (value) give_value(e, out, *value);  // else the result stays nil
      return;
    }
    case Native::Capture: {
      const Action* action = action_arg(e, argc, argv);
      const std::string_view button = action ? button_of(*action) : std::string_view();
      give_value(e, out, !button.empty() && host.capture(button));
      return;
    }
    case Native::CaptureState:
      give_value(e, out, host.capture_state());
      return;
    case Native::Text: {
      // The gtts prelude reports what mods did through this native: "gtts:<line>" goes to the log.
      if (argc == 1) {
        if (const auto line = string_arg(e, e.load32(argv), kMaxTrace); line && line->starts_with(kTracePrefix)) {
          host.trace(std::string_view(*line).substr(kTracePrefix.size()));
          return;
        } else if (line == kStoppedMod) {
          std::vector<std::string>& stopped = gt::mod::untold_stops();
          if (stopped.empty()) return;  // nil
          give_value(e, out, stopped.front());
          stopped.erase(stopped.begin());
          return;
        }
      }
      if (const Action* action = action_arg(e, argc, argv)) {
        const std::string text = host.text(button_of(*action), action->name);
        give_value(e, out, text.empty() ? "—" : text);
      }
      return;
    }
    case Native::Set:
      give_value(e, out, argc == 2 && set_value(e, host, arg(0), arg(1)));
      return;
    case Native::List: {
      const Key* key = argc == 1 ? key_arg(e, arg(0)) : nullptr;
      if (key && key->listed) {
        const std::vector<std::string> names = host.list(key->name);
        give_value(e, out, gt::mod::Value::List(names.begin(), names.end()));
      }
      return;
    }
    case Native::Host:
      gt::mod::host_invoke(e, out, argc, argv);
      return;
  }
}

void script_fault(std::string_view source, std::uint32_t line, std::string words, std::string_view name) {
  // script_mods.cpp: byte 1, the mod's character, its name, byte 2, "<id>: <file>".
  const std::size_t split = source.find('\2');
  if (const std::size_t at = words.find("%s"); at != words.npos) words.replace(at, 2, name);
  if (split == source.npos || split < 2) {  // not a mod's: the game goes on, as it does on the PSP
    static int told = 0;
    if (++told <= 20)
      std::fprintf(stderr, "[script] %.*s line %u: %s\n", static_cast<int>(source.size()), source.data(), line, words.c_str());
    return;
  }
  const std::string_view file = source.substr(split + 1);
  std::fprintf(stderr, "[mods] %.*s line %u: %s. The mod is off until the next start.\n", static_cast<int>(file.size()),
               file.data(), line, words.c_str());
  gt::mod::mod_failed(source[1] - gt::mod::kFirstMark, std::string(file) + " line " + std::to_string(line) + ": " + words);
}

void add_natives(Engine& e, std::uint32_t module, const std::uint32_t (&fns)[kNatives]) {
  if (!module) return;
  const char* const names[kNatives] = {"pcGet", "pcSet", "pcList", "pcCapture", "pcCaptureState", "pcText", "pcHost"};
  for (int i = 0; i < kNatives; ++i) e.call(kDefine, module, cstring(e, names[i]), fns[i]);
}

}  // namespace gt::pc
