// The engine sound a mod gives a car (gtts:data addCar and setCarModel, `engine`), and the game's files it is made from.
//
// carsound/engine/<sound> is an engine, carsound/{normal,turbo}<0-3>/<sound> its exhaust with each muffler; <sound> is
// ENGINE.engine_sound_id. Each is an ESGX file, worked out from the disc's files and the game's code (0x002cf5c8 makes
// its offsets addresses, 0x002d4094 plays it):
//   0x00 "ESGX"   0x04 its own address, once loaded   0x08 where the first sound begins
//   0x0c, 0x10 how many loops, where their list is   0x14, 0x18 a second list, never used
//   one loop, 16 bytes: u16 engine speed it was recorded at; u16 from, u16 to: it plays alone between them, and between
//   two loops both are heard; u16 volume, 0x4000 = 1; u32 pitch at its engine speed, 0x1000 = 44.1 kHz; u32 where its
//   sound is, an SGXD file of one endless PlayStation ADPCM wave.
#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace gt::mod::tables {

struct EngineLoop {
  int rpm = 0;
  std::string file;  // sounds/engine/... of the mod
};
struct EngineLoops {
  std::vector<EngineLoop> on, off;  // by engine speed; off may be empty
};

struct Engine {
  std::string mod;
  std::uint32_t id = 0;  // its engine_sound_id, and its tag in the files made for it
  float volume = 1.0f;
  // An engine of the game, changed.
  std::string like;
  float pitch = 1.0f, exhaust = 1.0f, turbo = 1.0f;
  int shift_rpm = 0;
  // Own recordings, when `loops.on` has any.
  EngineLoops loops;
  std::map<int, EngineLoops> gears;
  std::string shift, whistle, blow_off;

  bool own() const { return !loops.on.empty(); }
};

// The limits rust/gtcore/src/engine.rs checks too.
inline constexpr std::size_t kMaxEngineLoops = 16;       // of one set
inline constexpr int kMaxEngineGears = 8;
inline constexpr int kEngineRpmLow = 200, kEngineRpmHigh = 20000;

// `engine` of a patch, a JSON text. False with `why` when something in it is not allowed.
bool parse_engine(std::string_view text, Engine* out, std::string* why);

// What stands behind the loops of a file made for a mod's engine, so that the game's memory tells whose it is.
struct EngineTag {
  std::array<char, 4> magic{'G', 'T', 'B', 'E'};
  std::uint32_t id = 0, size = 0, own = 0;
};
// Where it lies in a file of `loops` loops.
constexpr std::uint32_t engine_tag_at(std::uint32_t loops) { return (0x24u + 16u * loops + 15u) & ~15u; }

// `file` of the game (an engine, or with `exhaust` its exhaust) as `engine` has it. False when the file is damaged.
// For own recordings it is one silent loop, whose voice the game places and our mixer fills (mod/engine_sound.hpp).
bool make_engine_file(const std::vector<std::uint8_t>& file, const Engine& engine, bool exhaust, std::vector<std::uint8_t>* out);

}  // namespace gt::mod::tables
