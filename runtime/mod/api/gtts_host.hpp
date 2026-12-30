// The door between the gtts library's scripts and C++: one native, main::pdiext::MSystemPatch::pcHost(name, args),
// and the host functions registered under names.
//
// In C++, a file runtime/mod/api/host_<area>.cpp (every one is built) and one line in host_modules.inc:
//
//   namespace gt::mod {
//   static Value show(HostContext& c, std::span<const Value> args) {
//     const std::string* text = arg(args, 0).text();
//     if (text == nullptr) return failure("invalid_value", "text: a text is needed");
//     race_scope(c.mod, std::make_unique<HudScope>());   // undone when the race is left, or the mod stops
//     return success();
//   }
//   void register_hud_host() { host_register("hud.show", &show); }
//   }  // namespace gt::mod
//
// In the library: return __var("gtts:events::answer", 0)(__var("main::pdiext::MSystemPatch::pcHost", 1)("hud.show", [text]));
//
// A host function runs on the game's thread inside a script's call. It never calls script code, never blocks, and
// never throws. It gets nil, true/false, numbers, texts, lists and maps as they are, and any other object by address.
#pragma once

#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace gt::pc {
struct Engine;
}

namespace gt::mod {

// Any other object of the game's scripts (main::ORG, a widget), by its address in the game's memory: what it is, only
// the library that passed it knows. Never keep it after the call.
struct GameObject {
  std::uint32_t address = 0;
  bool operator==(const GameObject&) const = default;
};

struct Value {
  using List = std::vector<Value>;
  using Map = std::vector<std::pair<std::string, Value>>;  // in the order they were added; from a script by key
  std::variant<std::monostate, bool, std::int32_t, float, std::string, List, Map, GameObject> v;

  Value() = default;
  Value(bool x) : v(x) {}
  Value(std::int32_t x) : v(x) {}
  Value(float x) : v(x) {}
  Value(std::string x) : v(std::move(x)) {}
  Value(std::string_view x) : v(std::string(x)) {}
  Value(const char* x) : v(std::string(x)) {}
  Value(List x) : v(std::move(x)) {}
  Value(Map x) : v(std::move(x)) {}
  Value(GameObject x) : v(x) {}

  bool nil() const { return v.index() == 0; }
  const bool* boolean() const { return std::get_if<bool>(&v); }
  const std::int32_t* integer() const { return std::get_if<std::int32_t>(&v); }
  // An int or a float that is a number (not NaN or infinite).
  std::optional<float> number() const;
  const std::string* text() const { return std::get_if<std::string>(&v); }
  const List* list() const { return std::get_if<List>(&v); }
  const Map* map() const { return std::get_if<Map>(&v); }
  const GameObject* object() const { return std::get_if<GameObject>(&v); }
  // The field of a map; nil when there is none or this is no map.
  const Value& operator[](std::string_view key) const;
  bool operator==(const Value&) const = default;
};

// The argument `i`, nil past the end.
const Value& arg(std::span<const Value> args, std::size_t i);

enum class Place { Menu, Race, Replay };

// The script objects of an answer that a function gives again and again with other numbers. When the mod has let go of
// them the next answer is written into them: making and dropping a hundred objects costs a frame's time, that does not.
// Objects a mod still holds, alone or whole, are left to it.
struct KeptAnswer {
  std::uint32_t objects[3] = {};
  unsigned next = 0;
};

struct HostContext {
  // Whose code is running (its place in the load order, the game's own parts first), -1 for none. The host reads it from
  // the script's calls before each host function; no number a script passes counts against it.
  int mod = -1;
  bool framed = false;      // a mod's code is among those calls; else the library works by itself, for `told`
  int told = -1;            // whom it said it works for (core.own)
  Place place = Place::Menu;
  std::uint32_t frame = 0;  // counts the frames the scripts have seen
  KeptAnswer* again = nullptr;  // where a function keeps the objects of its answer, set by it
  gt::pc::Engine* engine = nullptr;  // the game's memory and functions (pc_natives.hpp), during a call only
};
const HostContext& host_context();

// Whom the library works for in a call that names a mod: that one, but the running mod where a mod's code called.
int acting(const HostContext& c, const Value& named);

using HostFunction = Value (*)(HostContext&, std::span<const Value>);
// `name`: "<area>.<function>". The same name again replaces it.
void host_register(std::string_view name, HostFunction function);
void register_host_functions();  // all of host_modules.inc; once

// Whether `value` is a function a script can call: check it before you keep a mod's handler.
bool callable(const Value& value);

// What a function that answers Result<T> returns: gtts:events::answer makes the Result of it.
Value success(Value value = {});
Value failure(std::string_view code, std::string_view message);

// What a mod changed for the race it is in. restore() runs once: on every way out of the race, or when the mod stops.
struct RaceScope {
  virtual ~RaceScope() = default;
  virtual void restore() = 0;
};
void race_scope(int mod, std::unique_ptr<RaceScope> scope);
void leave_race();  // restores all, the last first

// Called with the mod's number when it has been switched off: at the next frame, outside every script call.
void host_on_stop(void (*stopped)(int mod));

// The mods with a script, by their number. The first are the parts of the game written as mods are
// (runtime/mod/parts): no list of mods names them.
struct HostMod {
  std::string id, name, version;
  bool is_unsafe = false;
  std::vector<std::string> pictures;
  bool part = false;
  std::string fault{};  // what stopped it
};
std::vector<HostMod>& host_mods();
std::vector<int>& script_slots();  // for each script that runs, in this order, its mod
// Whether the whole library is loaded as the game starts: with a mod, or for a part that asked for it. Else when the
// player turns to the second page of the main menu.
bool scripts_awake();
// Set before the discs are mounted: the parts are loaded from the start (the benchmark's second game).
extern bool g_wake_parts;
inline constexpr int kParts = 4;
inline constexpr int kMaxMods = 32 + kParts;
using ModSet = std::uint64_t;  // a bit for each mod
static_assert(kMaxMods <= 64);
constexpr ModSet mod_bit(int mod) { return ModSet{1} << mod; }
inline constexpr char kFirstMark = '0';  // the first mod's character in its code's source name (script_mods.cpp)
// Switches a mod off until the next start and tells the player; `words` say why, for the log.
void stop_mod(int mod, std::string_view words);
// For reading a mod again (script_mods.hpp): switches it off without telling anybody, so that all it holds is cleared
// away at the next frame as for a stopped one; mod_back() switches it on again.
void unload_mod(int mod);
void mod_back(int mod);
// What stopped mods changed is put back; answers their numbers (host_core.cpp, each frame).
std::vector<int> settle_stops();
bool mod_stopped(int mod);
const std::string& mod_fault(int mod);  // what stopped it, as the log has it, or ""
void mod_failed(int mod, std::string words);  // the guard has switched it off and logged why
void host_off_bits(std::uint32_t* bits);   // the guard's two words: a bit for each mod that is off
// The names of stopped mods the player has not been told of.
std::vector<std::string>& untold_stops();

// The launcher's list for the Mods page (host_mods.cpp), read before the scripts are loaded; the folders of its mods and
// the name of the i-th one's icon among the pictures of the part `mods`.
void read_mods_list(const std::filesystem::path& file);
std::vector<std::filesystem::path> mods_list_folders();
std::string mod_icon(std::size_t i);
inline constexpr const char* kStartAgain = "start again";  // why the runtime stops then (play_exit_status)

// JSON text of a value and back. Numbers without a fraction are ints when they fit, else floats.
std::optional<Value> json_parse(std::string_view text, std::string& error);
std::optional<std::string> json_write(const Value& value, std::string& error);

// The native's body: `out` is the result holder, argv the argument objects, as in pc_natives.hpp.
void host_invoke(gt::pc::Engine& engine, std::uint32_t out, std::uint32_t argc, std::uint32_t argv);

}  // namespace gt::mod
