// Which mod a host function works for (HostContext::mod): the one whose code calls, by the script's own calls, whatever
// number is passed. The library's host functions as they are, on calls laid out as the game's script threads keep them.
#include "core/core.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/api/host_drive.hpp"
#include "mod/api/race_camera.hpp"
#include "mod/api/race_physics.hpp"
#include "mod/api/race_scene.hpp"
#include "mod/save_store.hpp"
#include "mod/script_values.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <map>

#include <sys/mman.h>

// What the functions under test need of the rest of the runtime.
namespace gt::mod {
int g_changed = -2;  // the mod whose physics were set last
void sample_input() {}
const char* library_script(std::size_t) { return nullptr; }
void car_placed(int, float) {}
std::vector<int> take_reload() { return {}; }
void reload_done(int) {}
namespace race {
ModSet change_physics(int mod, const Physics&) { g_changed = mod; return 0; }
void give_forces(int, const std::optional<TyreForces>&) {}
std::optional<std::array<WheelState, 4>> wheels_of_player() { return std::nullopt; }
void reset_physics(int) {}
ModSet change_settings(int, int, const CarSettings&) { return 0; }
CarSettings settings_of(int) { return {}; }
bool car_takes(int, std::uint16_t) { return true; }
std::optional<CarTelemetry> telemetry_of(int) { return CarTelemetry{}; }
std::uint32_t steps_done() { return 0; }
float step_seconds(int) { return 0; }
void reset_camera(int) {}
void leave() {}
void push(int, float, float, float) {}
void place(int, float) {}
bool online() { return false; }
bool replaying() { return false; }
bool started() { return true; }
bool altered() { return false; }
int cars() { return 1; }
}  // namespace race
void register_core_host();
void register_save_host();
void register_physics_host();
#define HOST_MODULE(area) __attribute__((weak)) void register_##area##_host() {}
#include "mod/api/host_modules.inc"
#undef HOST_MODULE
}  // namespace gt::mod

namespace {

using namespace gt::mod;
namespace pc = gt::pc;

int failures = 0;
void check(bool ok, const char* what) {
  if (ok) return;
  ++failures;
  std::fprintf(stderr, "FAIL %s\n", what);
}

struct Fake final : pc::Engine {
  std::map<std::uint32_t, std::uint8_t> memory;
  std::uint32_t top = 0x09000000u;
  std::vector<std::string> texts;  // those a host function answered with

  void read(std::uint32_t a, void* out, std::size_t n) override {
    for (std::size_t i = 0; i < n; ++i) static_cast<std::uint8_t*>(out)[i] = memory.contains(a + i) ? memory[a + i] : 0;
  }
  void write(std::uint32_t a, const void* in, std::size_t n) override {
    for (std::size_t i = 0; i < n; ++i) memory[a + i] = static_cast<const std::uint8_t*>(in)[i];
  }
  std::uint32_t scratch(std::size_t n) override { return make(n); }
  std::uint32_t call(std::uint32_t code, std::uint32_t a0, std::uint32_t a1, std::uint32_t, std::uint32_t, std::uint32_t) override {
    if (code == pc::at(0x00258b28u)) return kept;
    if (code == pc::at(0x0027d3f4u)) put(a0, make(0x20));  // a map, whose texts are then made
    if (code == pc::at(0x00381eb8u)) {  // a text begins as a C string
      std::string text;
      for (char c; read(a1++, &c, 1), c != 0;) text += c;
      texts.push_back(text);
    }
    return 0;
  }

  std::uint32_t make(std::size_t n) { return (top += static_cast<std::uint32_t>((n + 15) & ~std::size_t{15})) - static_cast<std::uint32_t>((n + 15) & ~std::size_t{15}); }
  void put(std::uint32_t at, std::uint32_t value) { write(at, &value, 4); }
  std::uint32_t object(std::uint32_t kind, std::uint32_t value) {
    const std::uint32_t o = make(0x20);
    put(o, kind);
    put(o + 0x14, value);
    return o;
  }
  std::uint32_t text(const std::string& s) {
    const std::uint32_t at = make(s.size() + 13);
    put(at, static_cast<std::uint32_t>(s.size()));
    write(at + 12, s.c_str(), s.size() + 1);
    return object(pc::kStringVtbl, at + 12);
  }
  std::uint32_t number(int n) { return object(pc::kIntVtbl, static_cast<std::uint32_t>(n)); }

  // A script thread in these functions, by their source names, the one that runs first.
  std::uint32_t kept = make(16);
  std::uint32_t thread(const std::vector<std::string>& sources, std::uint32_t waits = 0) {
    const std::uint32_t t = make(0x60), stack = make(8 * sources.size() + 8);
    std::vector<std::uint32_t> codes;
    for (const std::string& source : sources) {
      const std::uint32_t code = make(0x34), inst = make(0x3c), name = make(source.size() + 1);
      write(name, source.c_str(), source.size() + 1);
      put(inst + 0x28, name);
      put(code + 0x30, inst);
      codes.push_back(code);
    }
    codes.push_back(0);
    put(t + 0x34, codes[0]);
    std::uint32_t end = stack;
    for (std::size_t i = codes.size() - 1; i > 0; --i, end += 8) {  // each call keeps its caller's code; a scope lies between two
      const std::uint32_t call = make(0x24), scope = make(8);
      put(call, pc::at(0x004cf6c0u));
      put(call + 8, codes[i]);
      put(scope, 0x1234);
      put(end, call);
      put(end + 4, scope);
    }
    put(t + 0x24, stack);
    put(t + 0x28, end);
    put(t + 0x1c, waits);
    return t;
  }
  void run(std::uint32_t t) { put(kept, t); }

  std::vector<std::string> host(const std::string& name, const std::vector<std::uint32_t>& args) {
    const std::uint32_t items = make(4 * args.size() + 4), argv = make(8);
    for (std::size_t i = 0; i < args.size(); ++i) put(items + 4 * static_cast<std::uint32_t>(i), args[i]);
    const std::uint32_t list = object(pc::at(0x004b3108u), items);
    put(list + 0x18, items + 4 * static_cast<std::uint32_t>(args.size()));
    put(argv, text(name));
    put(argv + 4, list);
    texts.clear();
    host_invoke(*this, make(4), 2, argv);
    return texts;
  }
};

bool holds(const std::vector<std::string>& all, std::string_view one) { return std::find(all.begin(), all.end(), one) != all.end(); }

void work(int ms) {
  const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(ms);
  while (std::chrono::steady_clock::now() < end) {
  }
}

}  // namespace

int main() {
  const auto folder = std::filesystem::temp_directory_path() / "gt_host_identity";
  std::filesystem::remove_all(folder);
  std::filesystem::create_directories(folder);
  const std::string career(gt::save::kCareer);
  auto& store = gt::save::mod_store();
  store.open(folder);
  register_core_host();
  register_save_host();
  register_physics_host();
  host_mods() = {{.id = "zero", .name = "Zero"}, {.id = "one", .name = "One"}, {.id = "two", .name = "Two"}};
  Fake game;
  const std::string library = "runtime/mod/gtts/events.ts", zero = "\1" "0Zero\2zero: a.ts", one = "\1" "1One\2one: b.ts", run = "\2";
  int seen = -2;
  static int* told = &seen;
  host_register("test.who", [](HostContext& c, std::span<const Value>) -> Value { *told = c.mod; return {}; });
  const auto who = [&] { game.host("test.who", {}); return seen; };

  game.run(0);
  check(who() == -1, "no script, no mod");
  game.run(game.thread({library, "game.ad"}));
  check(who() == -1, "the library by itself works for none");
  game.host("core.own", {game.number(1)});
  check(who() == 1, "or for the one it names");
  game.run(game.thread({one, library}));
  check(who() == 1, "a mod's own call");
  game.run(game.thread({library, library, zero, library, one, library}));
  check(who() == 0, "the innermost mod's function counts");
  game.run(game.thread({"game.ad"}, game.thread({library, zero})));
  check(who() == 0, "a script thread works for the one that waits for it");
  game.run(game.thread({library, run, library}));
  game.host("core.own", {game.number(2)});
  check(who() == 2, "the script that calls main() is no mod");

  // Mod 0 names mod 1.
  game.run(game.thread({library, zero, library}));
  game.host("core.own", {game.number(1)});
  check(who() == 0, "a mod that says it is another stays itself");
  game.host("save.set", {game.text("key"), game.text("mine"), game.text("string")});
  check(store.get("zero", "key") != nullptr && store.get("one", "key") == nullptr, "storage");
  game.host("cup.store", {game.number(1), game.text("cup"), game.number(3)});
  check(store.get(career, "zero/cup") != nullptr && store.get(career, "one/cup") == nullptr, "a championship's record");
  check(holds(game.host("mods.send", {game.text("two"), game.text("hello"), game.text(""), game.number(0)}), "zero"), "the sender of a message");
  const std::uint32_t spec = game.make(0x40), node = game.make(24);  // { gravity: 2 }
  game.put(spec, pc::at(0x004b4798u));
  game.put(spec + 0x18 + 8, node);
  game.put(spec + 0x18 + 16, 1);
  game.put(node + 4, spec + 0x18);
  game.put(node + 16, game.text("gravity"));
  game.put(node + 20, game.number(2));
  game.host("physics.set", {spec, game.number(1)});
  check(g_changed == 0, "physics");

  // The library itself may name one.
  game.run(game.thread({library}));
  game.host("core.own", {game.number(-1)});
  game.host("physics.set", {spec, game.number(1)});
  game.host("cup.store", {game.number(1), game.text("cup"), game.number(3)});
  check(g_changed == 1 && store.get(career, "one/cup") != nullptr, "for the library the number counts");

  // The last of 36 mods is known by its own number to those that take something from it.
  race::Scene fog;
  fog[race::kFogStart] = 1.0f;
  race::change_scene(kMaxMods - 1, fog);
  check(race::change_scene(3, fog) == mod_bit(kMaxMods - 1) && mod_bit(kMaxMods - 1) != mod_bit(3), "which mod another takes the scene from");

  // Head and tail lights: out in the light of the darkest course and of a menu, on in the night of the manual's example,
  // some way in between. The game's block of a course, which it reaches with 32 bits.
  auto* light = static_cast<float*>(mmap(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0));
  check(light != MAP_FAILED, "a page for the light");
  const auto night = [&](std::array<float, 3> ambient, std::array<float, 3> sun) {
    std::copy(ambient.begin(), ambient.end(), light + 0x4c / 4);
    std::copy(sun.begin(), sun.end(), light + 0x5c / 4);
    race::scene_picture(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(light)));
    return race::night();
  };
  check(night({0.38f, 0.40f, 0.41f}, {1.0f, 0.85f, 0.6f}) == 0.0f && night({0, 0, 0}, {0.7f, 0.7f, 0.7f}) == 0.0f, "no lamps by day");
  race::Scene dark;
  const float sun[3] = {0x40 / 255.0f, 0x44 / 255.0f, 0x68 / 255.0f}, ambient[3] = {0x20 / 255.0f, 0x20 / 255.0f, 0x2c / 255.0f};
  std::copy_n(sun, 3, dark.begin() + race::kSun);
  std::copy_n(ambient, 3, dark.begin() + race::kAmbient);
  race::change_scene(3, dark);
  check(night({0.4f, 0.4f, 0.4f}, {0.95f, 0.95f, 0.95f}) == 1.0f, "a mod's night lights the lamps");
  race::leave_scene();
  check(race::night() == 0.0f, "not past the race");
  check(night({0.05f, 0.05f, 0.05f}, {0.1f, 0.1f, 0.1f}) == 0.0f, "no light of the game's own turns them on");
  std::fill_n(dark.begin() + race::kSun, 3, 0.4f);
  std::fill_n(dark.begin() + race::kAmbient, 3, 0.15f);
  race::change_scene(3, dark);
  const float dusk = night({0.4f, 0.4f, 0.4f}, {0.95f, 0.95f, 0.95f});
  check(dusk > 0.2f && dusk < 0.8f, "at dusk they come on slowly");
  race::reset_scene(3);
  check(night({0.05f, 0.05f, 0.05f}, {0.1f, 0.1f, 0.1f}) == 0.0f, "out again with the course's own light");

  // Mod 0 takes long and says that it was mod 1; 60 frames make the second after which one is switched off.
  for (int i = 0; i < 60; ++i) {
    gt::core::g_virtual_time_ns += 20'000'000;
    game.run(game.thread({library}));
    game.host("core.frame", {});
    game.host("core.own", {game.number(0)});
    game.run(game.thread({library, zero, library}));
    game.host("core.own", {game.number(1)});
    work(4);
    game.run(game.thread({library}));
    game.host("core.own", {game.number(-1)});
  }
  check(mod_stopped(0) && !mod_stopped(1), "the time budget");

  std::filesystem::remove_all(folder);
  std::fprintf(stderr, "host_identity_tests: %d failure(s)\n", failures);
  return failures != 0;
}
