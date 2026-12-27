#include "platform/input.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>

namespace gt {
namespace {

struct ControlSource {
    enum class Kind : uint8_t { Key, PadButton, PadAxisPositive };
    Kind kind = Kind::Key;
    int code = 0;
    bool operator==(const ControlSource &) const = default;
};

struct Slot {
    uint32_t bit = 0;
    const char *name = "";
    std::vector<ControlSource> sources;
    bool operator==(const Slot &) const = default;
};

constexpr int kTriggerThreshold = 8000;

// The keys that drive the menus: always on their buttons, never captured.
struct MenuKeys {
    uint32_t bit;
    const char *key, *pad;
};
constexpr MenuKeys kMenuKeys[] = {
    {kCtrlCross, "Return", "PadA"},       {kCtrlCircle, "Escape", "PadB"},
    {kCtrlUp, "Up", "PadDpadUp"},         {kCtrlDown, "Down", "PadDpadDown"},
    {kCtrlLeft, "Left", "PadDpadLeft"},   {kCtrlRight, "Right", "PadDpadRight"},
};

constexpr const char *kDefaultControls =
    "# controls.ini: PSP button = comma separated sources. Edit and restart.\n"
    "# Keyboard names are SDL scancode names (letters, digits, F1-F12, Up, Down,\n"
    "# Left, Right, Space, Return, Escape, Tab, Backspace, Left Shift, Left Ctrl,\n"
    "# Left Alt, Numpad0-Numpad9, ...). Gamepad names use SDL's Xbox layout:\n"
    "# PadA, PadB, PadX, PadY, PadBack, PadGuide, PadStart, PadLeftStick,\n"
    "# PadRightStick, PadLeftShoulder, PadRightShoulder, PadDpadUp, PadDpadDown,\n"
    "# PadDpadLeft, PadDpadRight, PadLeftTrigger, PadRightTrigger.\n"
    "# The left stick drives CtrlState lx/ly (x: 0 left..255 right, y: 0 up..\n"
    "# 255 down). 'None' clears a binding.\n"
    "# PadRightTrigger accelerates and PadLeftTrigger brakes, as far as it is pressed,\n"
    "# unless it is on a button here.\n"
    "# Return, Escape, the arrows, PadA, PadB and the D-pad stay on cross, circle\n"
    "# and the directions whatever is written here: they drive the menus.\n"
    "[controls]\n"
    "cross = Return, Z, PadA\n"
    "circle = Escape, X, PadB\n"
    "square = A, PadX\n"
    "triangle = S, PadY\n"
    "up = Up, PadDpadUp\n"
    "down = Down, PadDpadDown\n"
    "left = Left, PadDpadLeft\n"
    "right = Right, PadDpadRight\n"
    "l = Q, PadLeftShoulder\n"
    "r = E, PadRightShoulder\n"
    "start = P, PadStart\n"
    "select = Backspace, PadBack\n"
    "home = Home, PadGuide\n"
    "note = N, PadRightStick\n";

struct SlotDef {
    uint32_t bit;
    const char *name;
};

constexpr SlotDef kSlotDefs[] = {
    {kCtrlSelect, "select"}, {kCtrlStart, "start"},
    {kCtrlUp, "up"}, {kCtrlDown, "down"},
    {kCtrlLeft, "left"}, {kCtrlRight, "right"},
    {kCtrlL, "l"}, {kCtrlR, "r"},
    {kCtrlTriangle, "triangle"}, {kCtrlCircle, "circle"},
    {kCtrlCross, "cross"}, {kCtrlSquare, "square"},
    {kCtrlHome, "home"}, {kCtrlHold, "hold"}, {kCtrlNote, "note"},
};

struct PadButtonEntry {
    const char *name;
    int code;
    bool axis;
};

// The first entry of a source is the name a written file gets.
constexpr PadButtonEntry kPadButtons[] = {
    {"PadA", SDL_GAMEPAD_BUTTON_SOUTH, false},
    {"PadSouth", SDL_GAMEPAD_BUTTON_SOUTH, false},
    {"PadB", SDL_GAMEPAD_BUTTON_EAST, false},
    {"PadEast", SDL_GAMEPAD_BUTTON_EAST, false},
    {"PadX", SDL_GAMEPAD_BUTTON_WEST, false},
    {"PadWest", SDL_GAMEPAD_BUTTON_WEST, false},
    {"PadY", SDL_GAMEPAD_BUTTON_NORTH, false},
    {"PadNorth", SDL_GAMEPAD_BUTTON_NORTH, false},
    {"PadBack", SDL_GAMEPAD_BUTTON_BACK, false},
    {"PadGuide", SDL_GAMEPAD_BUTTON_GUIDE, false},
    {"PadStart", SDL_GAMEPAD_BUTTON_START, false},
    {"PadLeftStick", SDL_GAMEPAD_BUTTON_LEFT_STICK, false},
    {"PadRightStick", SDL_GAMEPAD_BUTTON_RIGHT_STICK, false},
    {"PadLeftShoulder", SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, false},
    {"PadRightShoulder", SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, false},
    {"PadL1", SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, false},
    {"PadR1", SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, false},
    {"PadDpadUp", SDL_GAMEPAD_BUTTON_DPAD_UP, false},
    {"PadDpadDown", SDL_GAMEPAD_BUTTON_DPAD_DOWN, false},
    {"PadDpadLeft", SDL_GAMEPAD_BUTTON_DPAD_LEFT, false},
    {"PadDpadRight", SDL_GAMEPAD_BUTTON_DPAD_RIGHT, false},
    {"PadLeftTrigger", SDL_GAMEPAD_AXIS_LEFT_TRIGGER, true},
    {"PadL2", SDL_GAMEPAD_AXIS_LEFT_TRIGGER, true},
    {"PadRightTrigger", SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, true},
    {"PadR2", SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, true},
};

std::string normalize(std::string text) {
    std::string out;
    for (unsigned char c : text) {
        if (c == ' ' || c == '_' || c == '-' || c == '\t') continue;
        out.push_back(static_cast<char>(std::tolower(c)));
    }
    return out;
}

const std::unordered_map<std::string, uint32_t> &button_names() {
    static const std::unordered_map<std::string, uint32_t> names = [] {
        std::unordered_map<std::string, uint32_t> map;
        for (const SlotDef &slot : kSlotDefs) map.emplace(normalize(slot.name), slot.bit);
        map.emplace("l1", kCtrlL);
        map.emplace("r1", kCtrlR);
        map.emplace("ltrigger", kCtrlL);
        map.emplace("rtrigger", kCtrlR);
        return map;
    }();
    return names;
}

const std::unordered_map<std::string, int> &scancode_names() {
    static const std::unordered_map<std::string, int> names = [] {
        std::unordered_map<std::string, int> map;
        for (int i = 1; i < SDL_SCANCODE_COUNT; ++i) {
            const char *name = SDL_GetScancodeName(static_cast<SDL_Scancode>(i));
            if (name == nullptr || *name == '\0') continue;
            const std::string key = normalize(name);
            if (!map.contains(key)) map.emplace(key, i);
        }
        const auto add = [&](const char *alias, SDL_Scancode code) {
            map.emplace(normalize(alias), static_cast<int>(code));
        };
        add("enter", SDL_SCANCODE_RETURN);
        add("return", SDL_SCANCODE_RETURN);
        add("escape", SDL_SCANCODE_ESCAPE);
        add("esc", SDL_SCANCODE_ESCAPE);
        add("space", SDL_SCANCODE_SPACE);
        add("backspace", SDL_SCANCODE_BACKSPACE);
        add("tab", SDL_SCANCODE_TAB);
        add("arrowup", SDL_SCANCODE_UP);
        add("arrowdown", SDL_SCANCODE_DOWN);
        add("arrowleft", SDL_SCANCODE_LEFT);
        add("arrowright", SDL_SCANCODE_RIGHT);
        add("lshift", SDL_SCANCODE_LSHIFT);
        add("rshift", SDL_SCANCODE_RSHIFT);
        add("lctrl", SDL_SCANCODE_LCTRL);
        add("rctrl", SDL_SCANCODE_RCTRL);
        add("lalt", SDL_SCANCODE_LALT);
        add("ralt", SDL_SCANCODE_RALT);
        return map;
    }();
    return names;
}

bool parse_source(const std::string &token, ControlSource &out) {
    const std::string key = normalize(token);
    if (key.empty()) return false;
    if (key.rfind("pad", 0) == 0) {
        for (const PadButtonEntry &entry : kPadButtons) {
            if (key == normalize(entry.name)) {
                out.kind = entry.axis ? ControlSource::Kind::PadAxisPositive
                                      : ControlSource::Kind::PadButton;
                out.code = entry.code;
                return true;
            }
        }
        return false;
    }
    const auto &names = scancode_names();
    const auto it = names.find(key);
    if (it == names.end()) return false;
    out.kind = ControlSource::Kind::Key;
    out.code = it->second;
    return true;
}

std::string trim(std::string text) {
    const auto not_space = [](unsigned char c) { return !std::isspace(c); };
    text.erase(text.begin(), std::find_if(text.begin(), text.end(), not_space));
    text.erase(std::find_if(text.rbegin(), text.rend(), not_space).base(), text.end());
    return text;
}

// What a controls.ini calls the source, empty when the reader would not take it back.
std::string source_name(const ControlSource &source) {
    std::string name;
    if (source.kind == ControlSource::Kind::Key) {
        const char *key = SDL_GetScancodeName(static_cast<SDL_Scancode>(source.code));
        name = key != nullptr ? key : "";
    } else {
        const bool axis = source.kind == ControlSource::Kind::PadAxisPositive;
        for (const PadButtonEntry &entry : kPadButtons) {
            if (entry.code == source.code && entry.axis == axis) {
                name = entry.name;
                break;
            }
        }
    }
    ControlSource back;
    if (name.find_first_of("#;,") != std::string::npos || !parse_source(name, back) || !(back == source)) return {};
    return name;
}

void reset_to_default_slots(std::vector<Slot> &out) {
    out.clear();
    for (const SlotDef &def : kSlotDefs) out.push_back(Slot{def.bit, def.name, {}});
}

Slot *find_slot(std::vector<Slot> &slots, uint32_t bit) {
    for (Slot &slot : slots) {
        if (slot.bit == bit) return &slot;
    }
    return nullptr;
}

ControlSource parsed(const char *name) {
    ControlSource source;
    parse_source(name, source);
    return source;
}

bool is_menu_key(const ControlSource &source) {
    for (const MenuKeys &keys : kMenuKeys)
        if (source == parsed(keys.key) || source == parsed(keys.pad)) return true;
    return false;
}

void fix_menu_keys(std::vector<Slot> &slots) {
    for (const MenuKeys &keys : kMenuKeys) {
        const ControlSource fixed[] = {parsed(keys.key), parsed(keys.pad)};
        for (Slot &slot : slots) {
            if (slot.bit != keys.bit) {
                std::erase_if(slot.sources, [&](const ControlSource &s) { return s == fixed[0] || s == fixed[1]; });
                continue;
            }
            for (size_t i = 0; i < 2; ++i) {
                if (std::find(slot.sources.begin(), slot.sources.end(), fixed[i]) == slot.sources.end())
                    slot.sources.insert(slot.sources.begin() + std::min(i, slot.sources.size()), fixed[i]);
            }
        }
    }
}

// Files written when the triggers were l and r by default: the two untouched, they are pedals now.
void free_old_triggers(std::vector<Slot> &slots) {
    Slot *l = find_slot(slots, kCtrlL), *r = find_slot(slots, kCtrlR);
    const std::vector<ControlSource> old_l{parsed("Q"), parsed("PadLeftShoulder"), parsed("PadLeftTrigger")};
    const std::vector<ControlSource> old_r{parsed("E"), parsed("PadRightShoulder"), parsed("PadRightTrigger")};
    if (l->sources != old_l || r->sources != old_r) return;
    l->sources.pop_back();
    r->sources.pop_back();
}

bool parse_controls_text(const std::string &text, std::vector<Slot> &out, std::string &error) {
    reset_to_default_slots(out);
    std::istringstream stream(text);
    std::string line;
    int line_number = 0;
    while (std::getline(stream, line)) {
        ++line_number;
        const auto comment = line.find_first_of("#;");
        if (comment != std::string::npos) line.erase(comment);
        line = trim(line);
        if (line.empty() || line.front() == '[') continue;
        const auto equals = line.find('=');
        if (equals == std::string::npos) {
            error = "line " + std::to_string(line_number) + ": expected name = sources";
            return false;
        }
        const std::string raw_name = trim(line.substr(0, equals));
        const auto bit_it = button_names().find(normalize(raw_name));
        if (bit_it == button_names().end()) {
            error = "line " + std::to_string(line_number) + ": unknown button '" + raw_name + "'";
            return false;
        }
        Slot *slot = find_slot(out, bit_it->second);
        if (slot == nullptr) {
            error = "line " + std::to_string(line_number) + ": button has no slot";
            return false;
        }
        slot->sources.clear();
        const std::string value = trim(line.substr(equals + 1));
        if (value.empty() || normalize(value) == "none") continue;
        std::istringstream list(value);
        std::string token;
        while (std::getline(list, token, ',')) {
            token = trim(token);
            if (token.empty()) continue;
            ControlSource source;
            if (!parse_source(token, source)) {
                error = "line " + std::to_string(line_number) + ": unknown source '" + token + "'";
                return false;
            }
            slot->sources.push_back(source);
        }
    }
    fix_menu_keys(out);
    free_old_triggers(out);
    return true;
}

std::vector<Slot> g_slots;
bool g_defaults_loaded = false;
bool g_initialized = false;
SDL_Gamepad *g_gamepad = nullptr;
std::string g_controls_path;
uint8_t g_deadzone = 20;
uint16_t g_sensitivity = 100;
uint8_t g_pedal_full_at = 100;
CaptureState g_capture = CaptureState::Idle;
uint32_t g_capture_button = 0;
std::vector<ControlSource> g_capture_held; // pressed when the capture began
bool g_muted = false;                      // until everything is released

void ensure_initialized() {
    if (!g_initialized) {
        SDL_InitSubSystem(SDL_INIT_EVENTS);
        SDL_InitSubSystem(SDL_INIT_GAMEPAD);
        g_initialized = true;
    }
    if (!g_defaults_loaded) {
        input_use_default_controls();
    }
}

void update_gamepad() {
    if (g_gamepad != nullptr && !SDL_GamepadConnected(g_gamepad)) {
        SDL_CloseGamepad(g_gamepad);
        g_gamepad = nullptr;
    }
    if (g_gamepad != nullptr) return;
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    if (ids == nullptr) return;
    if (count > 0) g_gamepad = SDL_OpenGamepad(ids[0]);
    SDL_free(ids);
}

bool source_active(const ControlSource &source) {
    switch (source.kind) {
    case ControlSource::Kind::Key: {
        const bool *keys = SDL_GetKeyboardState(nullptr);
        return keys != nullptr && source.code >= 0 && source.code < SDL_SCANCODE_COUNT &&
               keys[source.code];
    }
    case ControlSource::Kind::PadButton:
        return g_gamepad != nullptr &&
               SDL_GetGamepadButton(g_gamepad, static_cast<SDL_GamepadButton>(source.code));
    case ControlSource::Kind::PadAxisPositive:
        return g_gamepad != nullptr &&
               SDL_GetGamepadAxis(g_gamepad, static_cast<SDL_GamepadAxis>(source.code)) >
                   kTriggerThreshold;
    }
    return false;
}

// A trigger that is on none is a pedal.
bool on_no_button(const ControlSource &source) {
    return std::none_of(g_slots.begin(), g_slots.end(), [&](const Slot &slot) {
        return std::find(slot.sources.begin(), slot.sources.end(), source) != slot.sources.end();
    });
}

// How far a trigger is pressed; 0 when it is on a button.
uint8_t pedal(SDL_GamepadAxis axis) {
    if (!on_no_button({ControlSource::Kind::PadAxisPositive, axis})) return 0;
    return pedal_to_u8(SDL_GetGamepadAxis(g_gamepad, axis), g_pedal_full_at);
}

// Every key, pad button and trigger held now.
std::vector<ControlSource> held_sources() {
    std::vector<ControlSource> out;
    int count = 0;
    const bool *keys = SDL_GetKeyboardState(&count);
    for (int code = 1; keys != nullptr && code < count; ++code)
        if (keys[code]) out.push_back({ControlSource::Kind::Key, code});
    for (const PadButtonEntry &entry : kPadButtons) {
        const ControlSource source{entry.axis ? ControlSource::Kind::PadAxisPositive : ControlSource::Kind::PadButton,
                                   entry.code};
        if (source_active(source) && std::find(out.begin(), out.end(), source) == out.end()) out.push_back(source);
    }
    return out;
}

void capture_step() {
    const std::vector<ControlSource> held = held_sources();
    if (g_capture == CaptureState::Waiting) {
        const auto contains = [](const std::vector<ControlSource> &list, const ControlSource &s) {
            return std::find(list.begin(), list.end(), s) != list.end();
        };
        std::erase_if(g_capture_held, [&](const ControlSource &s) { return !contains(held, s); });
        for (const ControlSource &source : held) {
            if (contains(g_capture_held, source)) continue;
            input_capture_press(source_name(source));
            break;
        }
    } else if (held.empty()) {
        g_muted = false;
    }
}

} // namespace

std::string input_default_controls() {
    return kDefaultControls;
}

void input_use_default_controls() {
    std::string error;
    if (!parse_controls_text(kDefaultControls, g_slots, error)) return;
    g_defaults_loaded = true;
}

uint32_t input_button_bit(std::string_view name) {
    for (const SlotDef &def : kSlotDefs)
        if (name == def.name) return def.bit;
    return 0;
}

bool input_bind(uint32_t button, const std::string &name) {
    ensure_initialized();
    Slot *target = find_slot(g_slots, button);
    ControlSource source;
    if (target == nullptr || !parse_source(name, source) || source_name(source).empty() || is_menu_key(source))
        return false;
    for (Slot &slot : g_slots) std::erase(slot.sources, source);
    const bool pad = source.kind != ControlSource::Kind::Key;
    std::erase_if(target->sources, [&](const ControlSource &s) {
        return !is_menu_key(s) && (s.kind != ControlSource::Kind::Key) == pad;
    });
    target->sources.push_back(source);
    return true;
}

std::string input_binding_text(uint32_t button) {
    ensure_initialized();
    std::string text;
    if (const Slot *slot = find_slot(g_slots, button)) {
        for (const ControlSource &source : slot->sources) {
            if (!text.empty()) text += ", ";
            text += source_name(source);
        }
    }
    return text;
}

std::string input_control_text(uint32_t button, int pedal) {
    std::string text = input_binding_text(button);
    if (pedal == 0) return text;
    const ControlSource trigger{ControlSource::Kind::PadAxisPositive,
                                pedal > 0 ? SDL_GAMEPAD_AXIS_RIGHT_TRIGGER : SDL_GAMEPAD_AXIS_LEFT_TRIGGER};
    if (!on_no_button(trigger)) return text;
    if (text.empty()) return source_name(trigger);
    // After the first key, before the other names.
    if (text.starts_with("Pad")) return source_name(trigger) + ", " + text;
    return text.insert(std::min(text.find(", "), text.size()), ", " + source_name(trigger));
}

bool input_save_controls(const std::string &path) {
    ensure_initialized();
    std::error_code ec;
    if (std::ifstream old(path); old) {
        std::ostringstream buffer;
        buffer << old.rdbuf();
        std::vector<Slot> ignored;
        std::string error;
        if (!parse_controls_text(buffer.str(), ignored, error)) {
            std::filesystem::copy_file(path, path + ".bad", std::filesystem::copy_options::overwrite_existing, ec);
            if (ec) return false;
        }
    }
    std::string text = "# Written by GT Beyond. PSP button = keys and pad buttons; 'None' clears a button.\n[controls]\n";
    for (const char *name : {"cross", "circle", "square", "triangle", "up", "down", "left", "right", "l", "r",
                             "start", "select", "home", "note", "hold"}) {
        const std::string sources = input_binding_text(input_button_bit(name));
        text += std::string(name) + " = " + (sources.empty() ? "None" : sources) + "\n";
    }
    const std::filesystem::path target(path);
    if (target.has_parent_path()) std::filesystem::create_directories(target.parent_path(), ec);
    std::ofstream file(path + ".new", std::ios::trunc);
    file << text;
    file.close();
    if (!file) return false;
    std::filesystem::rename(path + ".new", target, ec);
    return !ec;
}

bool input_bindings(Bindings what) {
    static std::vector<Slot> remembered;
    ensure_initialized();
    if (what == Bindings::Remember) {
        remembered = g_slots;
        return true;
    }
    std::vector<Slot> next = remembered;
    std::string error;
    if (what == Bindings::Defaults && !parse_controls_text(kDefaultControls, next, error)) return false;
    // Nothing to put back leaves the file alone.
    if (next.empty() || next == g_slots) return true;
    g_slots = std::move(next);
    return g_controls_path.empty() || input_save_controls(g_controls_path);
}

void input_begin_capture(uint32_t button) {
    ensure_initialized();
    g_capture = CaptureState::Waiting;
    g_capture_button = button;
    g_capture_held = held_sources();
    g_muted = true;
}

CaptureState input_capture_state() { return g_capture; }

bool input_capture_press(const std::string &source) {
    if (g_capture != CaptureState::Waiting) return false;
    ControlSource pressed;
    if (parse_source(source, pressed) && pressed == parsed("Escape"))
        g_capture = CaptureState::Cancelled;
    else
        g_capture = input_bind(g_capture_button, source) ? CaptureState::Done : CaptureState::Refused;
    if (g_capture == CaptureState::Done && !g_controls_path.empty() && !input_save_controls(g_controls_path))
        SDL_Log("controls.ini: %s cannot be written", g_controls_path.c_str());
    return true;
}

void input_mute() { g_muted = true; }

void input_set_stick(uint8_t deadzone_pct, uint16_t sensitivity_pct) {
    g_deadzone = deadzone_pct;
    g_sensitivity = sensitivity_pct;
}

bool input_free_key(const std::string &name) {
    ControlSource source;
    return parse_source(name, source) && source.kind == ControlSource::Kind::Key &&
           source.code != SDL_SCANCODE_F11 && on_no_button(source) && source_active(source);
}

bool input_rumble(float strength, uint32_t ms) {
    const auto power = static_cast<Uint16>(strength * 65535.0f);
    return g_gamepad != nullptr && SDL_RumbleGamepad(g_gamepad, power, power, ms);
}

uint8_t stick_to_u8(int raw, uint8_t deadzone_pct, uint16_t sensitivity_pct) {
    const int value = std::clamp(raw, -32768, 32767);
    if (std::abs(value) * 100 <= 32767 * deadzone_pct) return 128;
    // Each side reaches its end: 0 and 255.
    const double side = value < 0 ? 128.0 / 32768.0 : 127.0 / 32767.0;
    const long scaled = std::lround(128.0 + value * side * sensitivity_pct / 100.0);
    return static_cast<uint8_t>(std::clamp(scaled, 0L, 255L));
}

void input_set_pedals(uint8_t full_at_pct) { g_pedal_full_at = full_at_pct; }

uint8_t pedal_to_u8(int raw, uint8_t full_at_pct) {
    // A worn trigger does not come back all the way: its first 2 % are nothing.
    if (raw * 50 < 32767) return 0;
    return static_cast<uint8_t>(std::min(std::lround(raw * 100.0 / full_at_pct * 255.0 / 32767.0), 255L));
}

bool input_load_controls(const std::string &path) {
    ensure_initialized();
    g_controls_path = path;
    std::ifstream file(path);
    if (!file) return false;
    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::vector<Slot> parsed;
    std::string error;
    if (!parse_controls_text(buffer.str(), parsed, error)) {
        SDL_Log("controls.ini: %s", error.c_str());
        return false;
    }
    g_slots = std::move(parsed);
    g_defaults_loaded = true;
    return true;
}

HostInput input_host() {
    ensure_initialized();
    update_gamepad();
    HostInput in;
    const bool* keys = SDL_GetKeyboardState(nullptr);
    const auto key = [&](SDL_Scancode c) { return keys != nullptr && keys[c]; };
    const auto both = [&](SDL_Scancode less, SDL_Scancode more) { return static_cast<float>(key(more)) - static_cast<float>(key(less)); };
    in.move[0] = both(SDL_SCANCODE_A, SDL_SCANCODE_D);
    in.move[1] = both(SDL_SCANCODE_Q, SDL_SCANCODE_E);
    in.move[2] = both(SDL_SCANCODE_S, SDL_SCANCODE_W);
    in.look[0] = both(SDL_SCANCODE_J, SDL_SCANCODE_L);
    in.look[1] = both(SDL_SCANCODE_K, SDL_SCANCODE_I);
    in.fast = key(SDL_SCANCODE_LSHIFT) || key(SDL_SCANCODE_RSHIFT);
    in.slow = key(SDL_SCANCODE_LCTRL) || key(SDL_SCANCODE_RCTRL);
    const std::pair<SDL_Scancode, uint32_t> on_keys[] = {
        {SDL_SCANCODE_UP, HostInput::Up}, {SDL_SCANCODE_DOWN, HostInput::Down}, {SDL_SCANCODE_LEFT, HostInput::Left},
        {SDL_SCANCODE_RIGHT, HostInput::Right}, {SDL_SCANCODE_RETURN, HostInput::Accept}, {SDL_SCANCODE_SPACE, HostInput::Accept},
        {SDL_SCANCODE_ESCAPE, HostInput::Leave}, {SDL_SCANCODE_H, HostInput::Hide}, {SDL_SCANCODE_R, HostInput::Reset}, {SDL_SCANCODE_F8, HostInput::Open}, {SDL_SCANCODE_TAB, in.fast ? HostInput::LastTab : HostInput::NextTab}};
    for (const auto& [code, bit] : on_keys)
        if (key(code)) in.held |= bit;
    static bool pad_last = false;
    if (in.held != 0 || in.move[0] != 0 || in.move[1] != 0 || in.move[2] != 0 || in.look[0] != 0 || in.look[1] != 0) pad_last = false;
    if (g_gamepad != nullptr) {
        const auto stick = [](SDL_GamepadAxis axis) {
            const float v = static_cast<float>(SDL_GetGamepadAxis(g_gamepad, axis)) / 32767.0f, dead = std::max(static_cast<float>(g_deadzone) / 100.0f, 0.08f);
            return std::fabs(v) < dead ? 0.0f : std::copysign((std::min(std::fabs(v), 1.0f) - dead) / (1.0f - dead), v);
        };
        const float moved[3] = {stick(SDL_GAMEPAD_AXIS_LEFTX), stick(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) - stick(SDL_GAMEPAD_AXIS_LEFT_TRIGGER), -stick(SDL_GAMEPAD_AXIS_LEFTY)};
        const float looked[2] = {stick(SDL_GAMEPAD_AXIS_RIGHTX), -stick(SDL_GAMEPAD_AXIS_RIGHTY)};
        uint32_t held = 0;
        const std::pair<SDL_GamepadButton, uint32_t> on_pad[] = {
            {SDL_GAMEPAD_BUTTON_DPAD_UP, HostInput::Up}, {SDL_GAMEPAD_BUTTON_DPAD_DOWN, HostInput::Down}, {SDL_GAMEPAD_BUTTON_DPAD_LEFT, HostInput::Left},
            {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, HostInput::Right}, {SDL_GAMEPAD_BUTTON_SOUTH, HostInput::Accept}, {SDL_GAMEPAD_BUTTON_EAST, HostInput::Leave},
            {SDL_GAMEPAD_BUTTON_WEST, HostInput::Hide}, {SDL_GAMEPAD_BUTTON_NORTH, HostInput::Reset}, {SDL_GAMEPAD_BUTTON_RIGHT_STICK, HostInput::Open},
            {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, HostInput::NextTab}, {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, HostInput::LastTab}};
        for (const auto& [button, bit] : on_pad)
            if (SDL_GetGamepadButton(g_gamepad, button)) held |= bit;
        bool used = held != 0;
        for (int i = 0; i < 3; ++i) used |= moved[i] != 0, in.move[i] += moved[i];
        for (int i = 0; i < 2; ++i) used |= looked[i] != 0, in.look[i] += looked[i];
        in.held |= held;
        in.fast |= SDL_GetGamepadButton(g_gamepad, SDL_GAMEPAD_BUTTON_LEFT_STICK);
        pad_last |= used;
    } else {
        pad_last = false;
    }
    in.pad = pad_last;
    return in;
}

CtrlState poll() {
    ensure_initialized();
    SDL_PumpEvents();
    update_gamepad();

    CtrlState state{};
    if (g_muted) {
        capture_step();
        return state;
    }
    for (const Slot &slot : g_slots) {
        for (const ControlSource &source : slot.sources) {
            if (source_active(source)) {
                state.buttons |= slot.bit;
                break;
            }
        }
    }
    if (g_gamepad != nullptr) {
        state.lx = stick_to_u8(SDL_GetGamepadAxis(g_gamepad, SDL_GAMEPAD_AXIS_LEFTX), g_deadzone, g_sensitivity);
        state.ly = stick_to_u8(SDL_GetGamepadAxis(g_gamepad, SDL_GAMEPAD_AXIS_LEFTY), g_deadzone, g_sensitivity);
        state.accel = pedal(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
        state.brake = pedal(SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
    }
    return state;
}

} // namespace gt
