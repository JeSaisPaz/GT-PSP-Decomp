// Natives the built-in PC Options script calls:
//   main::pdiext::MSystemPatch::pcGet(key) -> Int | nil
//   main::pdiext::MSystemPatch::pcSet(key, Int) -> Bool
//   main::pdiext::MSystemPatch::pcList(key) -> Array of String | nil
// Any script can call them, so the keys are a fixed table and anything else changes nothing.
// Engine-independent: the recompiled build and the native build each give an Engine.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gt::pc {

inline constexpr std::uint32_t kImageBase = 0x08804000u;  // where the EBOOT is loaded
// The natives join MSystemPatch, which the game creates and fills at boot (ELF VAs):
inline constexpr std::uint32_t kModuleSetup = 0x002230acu;     // creates it, a0 = HModule* result
inline constexpr std::uint32_t kDefineStatic = 0x00382fb0u;    // (module, name, code): adds a static
inline constexpr std::uint32_t kInstalledPatch = 0x00223460u;  // one of its own statics
// The course's fog setup (f12 near, f13 far, ELF VA): the draw distance setting scales both.
inline constexpr std::uint32_t kCourseFog = 0x0010a3a4u;
// Called once for every pad report of the race (ELF VA; a2 = what the player does, made from the
// buttons and the stick by the key config): the pedals join there, as the PSP's pad has none.
inline constexpr std::uint32_t kRacePad = 0x001277e8u;
inline constexpr std::uint32_t kRacePadSize = 0x3cu;
// The menus read the pad (ELF VA, a0 = the pad device): the mouse joins there (menu_mouse.hpp).
inline constexpr std::uint32_t kMenuInput = 0x00179118u;
// Pedals of 0..255 into that state. A button that is pressed stays full.
void apply_pedals(std::uint8_t* state, std::uint8_t accel, std::uint8_t brake);

// What the race last made of the pad, for the mods: steering -1 (left) to 1, the pedals 0 to 1.
struct RacePad {
  float steering = 0, throttle = 0, brake = 0;
};
extern RacePad g_race_pad;

struct Engine {
  virtual ~Engine() = default;
  virtual void read(std::uint32_t addr, void* out, std::size_t n) = 0;
  virtual void write(std::uint32_t addr, const void* in, std::size_t n) = 0;
  // 4-aligned guest memory, valid until the native returns.
  virtual std::uint32_t scratch(std::size_t n) = 0;
  // Calls the game function behind a code pointer as the game holds it.
  virtual std::uint32_t call(std::uint32_t code, std::uint32_t a0, std::uint32_t a1 = 0, std::uint32_t a2 = 0,
                             std::uint32_t a3 = 0, std::uint32_t t0 = 0) = 0;
  std::uint32_t load32(std::uint32_t addr) {
    std::uint32_t v = 0;
    read(addr, &v, 4);
    return v;
  }
};

// The PC values. The natives only pass keys of the table, with values inside their range.
struct Host {
  virtual ~Host() = default;
  virtual std::optional<std::int32_t> get(std::string_view key) = 0;
  virtual bool set(std::string_view key, std::int32_t value) = 0;
  virtual std::vector<std::string> list(std::string_view key) = 0;
  // Press-to-set, for hosts that read the keyboard (platform/input.hpp).
  virtual bool capture(std::string_view /*button*/) { return false; }
  virtual std::int32_t capture_state() { return 0; }
  // What a player presses for the button, "" for none, and for "accelerate" and "brake" the pedal too.
  virtual std::string text(std::string_view /*button*/, std::string_view /*action*/) { return {}; }
  // What the gtts prelude says a mod did: the game log has it, and the launcher reads it there.
  virtual void trace(std::string_view line) {
    std::fprintf(stderr, "[gtts] %.*s\n", static_cast<int>(line.size()), line.data());
  }
};

enum class Native { Get, Set, List, Capture, CaptureState, Text, Host };  // Host: the mods' door, api/gtts_host.hpp
inline constexpr int kNatives = 7;

// The natives' body: `out` is the result holder, argv the argument objects. They accept only the
// keys listed in pc_natives.cpp. Capture and Text take what the player does ("accelerate"), and find
// the PSP button that does it by the save's key map, which the script passes on through Set.
void invoke(Engine&, Host&, Native, std::uint32_t out, std::uint32_t argc, std::uint32_t argv);

// A mod's function failed and was ended (gt_native_hle.h, gt_native_script_fault): the log has it, and the
// gtts prelude asks pcText("gtts?stopped") for the names of such mods, to tell the player.
void script_fault(std::string_view source, std::uint32_t line, std::string words, std::string_view name);

// Adds pcGet, pcSet, pcList, pcCapture, pcCaptureState, pcText and pcHost to `module`; fns are their code
// pointers, in Native's order.
void add_natives(Engine&, std::uint32_t module, const std::uint32_t (&fns)[kNatives]);

}  // namespace gt::pc
