// Input: SDL gamepad + keyboard mapped to the PSP CtrlState (M2 contract).
// MIT licensed; see THIRD_PARTY.md / LICENSE.
#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace gt {

// PSP sceCtrl button bits (pspsdk pspctrl.h / PPSSPP sceCtrl.h agree).
inline constexpr uint32_t kCtrlSelect   = 0x000001u;
inline constexpr uint32_t kCtrlStart    = 0x000008u;
inline constexpr uint32_t kCtrlUp       = 0x000010u;
inline constexpr uint32_t kCtrlRight    = 0x000020u;
inline constexpr uint32_t kCtrlDown     = 0x000040u;
inline constexpr uint32_t kCtrlLeft     = 0x000080u;
inline constexpr uint32_t kCtrlL        = 0x000100u;
inline constexpr uint32_t kCtrlR        = 0x000200u;
inline constexpr uint32_t kCtrlTriangle = 0x001000u;
inline constexpr uint32_t kCtrlCircle   = 0x002000u;
inline constexpr uint32_t kCtrlCross    = 0x004000u;
inline constexpr uint32_t kCtrlSquare   = 0x008000u;
inline constexpr uint32_t kCtrlHome     = 0x010000u;
inline constexpr uint32_t kCtrlHold     = 0x020000u;
inline constexpr uint32_t kCtrlNote     = 0x800000u;

struct CtrlState {
    uint32_t buttons = 0;
    uint8_t lx = 128;  // 0 left .. 255 right, 128 centre
    uint8_t ly = 128;  // 0 up .. 255 down, 128 centre
    uint8_t accel = 0; // the pedals: 255 is full
    uint8_t brake = 0;
};

// Reads keyboard and the first connected SDL gamepad. Safe to call every frame
// on the thread that owns SDL events; pumps SDL events and never blocks.
CtrlState poll();

// What the photo mode reads: everything, whatever the game's buttons are set to.
struct HostInput {
    float move[3] = {};  // right, up, forward: -1 to 1
    float look[2] = {};  // right, up
    bool fast = false, slow = false;
    enum : uint32_t { Up = 1, Down = 2, Left = 4, Right = 8, Accept = 16, Leave = 32, Hide = 64, Reset = 128, Open = 256, NextTab = 512, LastTab = 1024 };
    uint32_t held = 0;
    bool pad = false;    // the pad was used last, not the keyboard
};
HostInput input_host();

// Loads bindings from a controls.ini (see input_default_controls() for the
// format). Returns false and keeps the current bindings on I/O or parse error.
// Every key and pad button can be bound, menu keys included.
// The right trigger accelerates and the left one brakes unless a button has it. A file whose
// l and r are still those of the first release, which gave them the triggers, loses them there.
// Later captures are written to `path`.
bool input_load_controls(const std::string& path);

// Restores the built-in bindings (also the fallback when controls.ini is
// missing).
void input_use_default_controls();

// Text of the built-in controls.ini.
std::string input_default_controls();

// The PSP button named as in controls.ini; 0 for any other name.
uint32_t input_button_bit(std::string_view name);
// Sets a source on a button: it replaces the button's other key, or its other pad
// button, and whoever else had it loses it. False, changing nothing, for names a
// controls.ini cannot hold.
bool input_bind(uint32_t button, const std::string& source);
// The button's sources as controls.ini spells them, comma separated.
std::string input_binding_text(uint32_t button);
// The same for a player to read, with the pedal that does what the button does: +1 the one that
// accelerates, -1 the one that brakes, 0 none. `button` 0 is no button.
std::string input_control_text(uint32_t button, int pedal);
// Writes the bindings through a temporary file; a damaged file is first copied to
// <path>.bad.
bool input_save_controls(const std::string& path);

// For a page with OK and Cancel, where a binding is stored as soon as it is set: keep them on
// opening, put them back, or set the built-in ones. The controls file follows.
enum class Bindings { Remember, Revert, Defaults };
bool input_bindings(Bindings what);

// Press-to-set: poll() binds the next key or pad button pressed to the button. From
// the start until everything is released, poll() reports nothing pressed. With no
// press for kCaptureTimeoutMs, poll() cancels the capture.
inline constexpr uint32_t kCaptureTimeoutMs = 5000;
enum class CaptureState : uint8_t { Idle, Waiting, Done, Refused, Cancelled };
void input_begin_capture(uint32_t button);
CaptureState input_capture_state();
// What a newly pressed source does while waiting (poll() calls it): it binds it.
bool input_capture_press(const std::string& source);

// The keyboard writes a text now: poll() reports nothing pressed until everything is released.
void input_mute();

// Left stick: dead zone (percent of travel) and sensitivity (percent, 200 is full
// at half travel).
void input_set_stick(uint8_t deadzone_pct, uint16_t sensitivity_pct);
uint8_t stick_to_u8(int raw, uint8_t deadzone_pct, uint16_t sensitivity_pct);
// For mods: whether a key of the keyboard is down that no button and nothing of the window uses, and rumble of the
// controller, `strength` 0 to 1 (false without one).
bool input_free_key(const std::string& name);
bool input_rumble(float strength, uint32_t ms);
// Triggers as pedals: the percentage of their way that is already full, linear up to there.
void input_set_pedals(uint8_t full_at_pct);
uint8_t pedal_to_u8(int raw, uint8_t full_at_pct);

} // namespace gt
