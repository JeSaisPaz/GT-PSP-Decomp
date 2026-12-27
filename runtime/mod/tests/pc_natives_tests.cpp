// The PC Options natives against a fake game heap: what a script can pass, and what it changes.
#include "mod/menu_mouse.hpp"
#include "mod/pc_natives.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>

using gt::pc::kImageBase;

static int g_failures = 0;
#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);   \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

namespace {

constexpr std::uint32_t kStringVtbl = kImageBase + 0x004b3328u;
constexpr std::uint32_t kIntVtbl = kImageBase + 0x004b4578u;
constexpr std::uint32_t kBoolVtbl = kImageBase + 0x004b8c00u;
constexpr std::uint32_t kArrayVtbl = 0x09000000u;  // fake
constexpr std::uint32_t kArraySet = 0x09000100u;   // fake code address in slot +0x88

// Sparse guest memory and the game helpers the natives call.
struct Fake final : gt::pc::Engine {
  std::map<std::uint32_t, std::uint8_t> mem;
  std::set<std::uint32_t> arrays;
  std::vector<std::uint32_t> elements(std::uint32_t arr) {
    std::vector<std::uint32_t> out;
    for (std::uint32_t p = load32(arr + 0x14); p < load32(arr + 0x18); p += 4) out.push_back(load32(p));
    return out;
  }
  std::map<std::string, std::uint32_t> natives;
  std::vector<std::uint32_t> temporaries;  // std::strings the natives made (their data)
  int freed_strings = 0;
  std::uint32_t heap = 0x09100000u, scratch_top = 0x09800000u;

  Fake() { store32(kArrayVtbl + 0x88, kArraySet); }

  void read(std::uint32_t a, void* out, std::size_t n) override {
    for (std::size_t i = 0; i < n; ++i) static_cast<std::uint8_t*>(out)[i] = mem.count(a + i) ? mem[a + i] : 0;
  }
  void write(std::uint32_t a, const void* in, std::size_t n) override {
    for (std::size_t i = 0; i < n; ++i) mem[a + i] = static_cast<const std::uint8_t*>(in)[i];
  }
  std::uint32_t scratch(std::size_t n) override { return scratch_top -= (n + 3) & ~3u; }
  void store32(std::uint32_t a, std::uint32_t v) { write(a, &v, 4); }
  std::uint32_t alloc(std::size_t n) {
    const std::uint32_t p = heap;
    heap += (n + 15) & ~15u;
    return p;
  }

  std::uint32_t object(std::uint32_t vtbl, std::uint32_t value) {
    const std::uint32_t o = alloc(0x18);
    store32(o, vtbl);
    store32(o + 0x14, value);
    return o;
  }
  std::uint32_t string(const std::string& s) {
    const std::uint32_t rep = alloc(s.size() + 16);
    store32(rep, static_cast<std::uint32_t>(s.size()));  // length sits 12 bytes before the text
    write(rep + 12, s.data(), s.size());
    return object(kStringVtbl, rep + 12);
  }
  std::string text(std::uint32_t o) {
    const std::uint32_t data = load32(o + 0x14);
    std::string s(load32(data - 12), '\0');
    read(data, s.data(), s.size());
    return s;
  }

  std::uint32_t call(std::uint32_t code, std::uint32_t a0, std::uint32_t a1, std::uint32_t a2, std::uint32_t,
                     std::uint32_t) override {
    switch (code - kImageBase) {
      case 0x00281b1cu: store32(a0, object(kIntVtbl, a1)); return 0;
      case 0x00293a6cu: store32(a0, object(kBoolVtbl, a1)); return 0;
      case 0x00381eb8u: {  // std::string from a C string
        std::string s;
        for (std::uint32_t p = a1; mem.count(p) && mem[p]; ++p) s += static_cast<char>(mem[p]);
        store32(a0, load32(string(s) + 0x14));
        temporaries.push_back(load32(a0));
        return 0;
      }
      case 0x002692d4u:  // the object shares the std::string: one more owner
        store32(a0, object(kStringVtbl, load32(a1)));
        store32(load32(a1) - 4, load32(load32(a1) - 4) + 1);
        return 0;
      case 0x0035c804u: {
        const std::uint32_t old = load32(a0);
        store32(a0, old + a1);
        return old;
      }
      case 0x0038142cu: ++freed_strings; return 0;
      case 0x00294a70u: {  // +0x14 and +0x18: a std::vector's begin and end of the elements
        const std::uint32_t arr = object(kArrayVtbl, 0), data = alloc(64 * 4);
        store32(arr + 0x14, data);
        store32(arr + 0x18, data);
        arrays.insert(arr);
        store32(a0, arr);
        return 0;
      }
      case 0x00257ad8u: store32(a0, a1); return 0;
      case 0x002579ecu: return 0;
      case 0x00382fb0u: {
        std::string name;
        for (std::uint32_t p = a1; mem.count(p) && mem[p]; ++p) name += static_cast<char>(mem[p]);
        CHECK(a0 == 0x0900abc0u);
        natives[name] = a2;
        return 0;
      }
    }
    if (code == kArraySet) {
      // As the game's (ELF 0x296fd4): an index past the end grows it to a power of two.
      const std::uint32_t begin = load32(a0 + 0x14), size = (load32(a0 + 0x18) - begin) / 4;
      if (size <= a1) {
        std::uint32_t grown = 1;
        while (grown < a1 + 1) grown *= 2;
        for (std::uint32_t i = size; i < grown; ++i) store32(begin + 4 * i, 0);
        store32(a0 + 0x18, begin + 4 * grown);
      }
      store32(begin + 4 * a1, load32(a2));
      return 0;
    }
    throw std::runtime_error("unexpected call");
  }
};

// The menu engine as the mouse sees it: a page with one widget, below the pointer or not.
struct Menu final : gt::pc::Engine {
  static constexpr std::uint32_t kDevice = 0x09000000u, kContext = 0x09001000u, kWidget = 0x09002000u,
                                 kPage = 0x09003000u, kFocused = 0x09004000u, kMenu = 0x09005000u,
                                 kPopup = 0x09006000u, kBox = 0x09007000u, kEntries[2] = {0x09008000u, 0x09009000u},
                                 kGrid = 0x0900a000u, kBar = 0x0900b000u, kSlider = 0x0900c000u,
                                 kTrack = 0x0900d000u, kPinch = 0x0900e000u, kCells = 0x09100000u;
  Fake memory;
  std::uint32_t top = kPage, picked = 0, greyed = 0, index = 9, notified = 0, focused = kFocused;
  Menu() {
    memory.store32(kDevice + 0x180, kContext);
    memory.store32(kContext + 0xf8, 0x01000101u);  // follows the focus; visible, 0xfa and 0xfb as they were
    memory.store32(kContext + 0xfc, 1);
    memory.store32(kWidget + 4, 1);
    memory.store32(kMenu + 0x120, kPopup);
    memory.store32(kMenu + 0x124, kBox);
    memory.store32(kPopup + 0x4c, kMenu);
    memory.store32(kBox + 0xf4, kEntries[0]);
    memory.store32(kEntries[0] + 0x54, kEntries[1]);
  }
  void below(std::uint32_t widget) { memory.store32(kContext + 0x4c, widget); }
  bool follows() { return (memory.load32(kContext + 0xf8) & 0xffffu) == 0x0101u; }
  float at(std::uint32_t offset) {
    float v = 0;
    read(kContext + offset, &v, 4);
    return v;
  }
  void read(std::uint32_t a, void* out, std::size_t n) override { memory.read(a, out, n); }
  void write(std::uint32_t a, const void* in, std::size_t n) override { memory.write(a, in, n); }
  std::uint32_t scratch(std::size_t n) override { return memory.scratch(n); }
  std::uint32_t call(std::uint32_t code, std::uint32_t a0, std::uint32_t a1, std::uint32_t, std::uint32_t,
                     std::uint32_t) override {
    switch (code - kImageBase) {
      case 0x001a6c8cu: return top;
      case 0x001a7068u: return focused;
      case 0x001b94dcu: return kPage;
      case 0x001ac8e4u: picked = a1; return 0;
      // A grid of 2 rows, its cells of 100 x 90 every 100, and their records.
      case 0x001e183cu: return kCells + a1 * 0x100;
      case 0x001e1814u: return kCells + 0x8000u + a1 * 0x100;
      case 0x001e3c4cu: memory.store32(a0 + 0x19c, a1); return 0;
      case 0x001e7244u: notified = a0; CHECK(a1 == kContext); return 0;
      case 0x001620e8u: return a0 == greyed;
      case 0x0031c7a4u: CHECK(a0 == kMenu + 0x138); index = a1; return 0;
      case 0x001ab5e8u: CHECK(a0 == kContext); memory.store32(kContext + 0xfc, a1); return 0;
      case 0x00165b98u: {  // entries of 100 x 20, one below the other
        if (a0 == kSlider || a0 == kTrack || a0 == kPinch) {  // at 100, 200: 110 x 30, with 100 for 11 places of the pinch
          const float place[4] = {100, 200, a0 == kSlider ? 160.0f : a0 == kTrack ? 110.0f : 10.0f, 30};
          write(a1, place, sizeof place);
          return 0;
        }
        const bool cell = a0 >= kCells;
        const float place[4] = {cell ? 100.0f * ((a0 - kCells) / 0x200) : 10.0f, cell ? 100.0f * ((a0 - kCells) / 0x100 % 2) : a0 == kEntries[0] ? 10.0f : 30.0f, 100, cell ? 90.0f : 20.0f};
        write(a1, place, sizeof place);
        return 0;
      }
    }
    throw std::runtime_error("unexpected call");
  }
};

void test_mouse() {
  constexpr std::uint32_t kCross = 0x4000u, kCircle = 0x2000u, kUp = 0x10u, kDown = 0x40u, kRight = 0x20u, kLeft = 0x80u;
  Menu menu;
  gt::pc::MenuMouse mouse;
  // Pictures of the game: the buttons of each, in turn.
  const auto play = [&](int pictures, bool pad = false) {
    std::vector<std::uint32_t> held;
    for (int i = 0; i < pictures; ++i) {
      held.push_back(mouse.frame(pad));
      mouse.tick(menu, Menu::kDevice);
    }
    return held;
  };
  const auto count = [](const std::vector<std::uint32_t>& held, std::uint32_t button) {
    return std::count(held.begin(), held.end(), button);
  };
  play(2);
  CHECK(menu.follows() && !mouse.in_menu());
  // A move: the pointer is there and no longer follows; a widget of the top page is left to the engine.
  mouse.move({{479, 271}});
  menu.below(Menu::kWidget);
  play(1);
  CHECK(!menu.follows() && menu.at(0xe4) == 479 && menu.at(0xe8) == 271 && menu.at(0x7c) == 479 && menu.at(0x88) == 271);
  CHECK(menu.picked == 0 && mouse.in_menu());
  // A click waits for the focus, is held long enough for the game, and is over.
  mouse.click(false, true);
  mouse.click(false, false);
  auto held = play(12);
  CHECK(held[0] == 0 && count(held, kCross) >= 2 && held.back() == 0);
  // Held: as long as the button is, and in its place.
  mouse.click(false, true);
  held = play(20);
  CHECK(held.back() == kCross);
  mouse.move({{1, 1}});
  play(1);
  CHECK(menu.at(0xe4) == 479);
  mouse.click(false, false);
  CHECK(play(3).back() == 0);
  // Nothing below, or something of the page behind a dialog: the focus stays, the click does nothing.
  for (const std::uint32_t top : {Menu::kPage, Menu::kFocused}) {
    menu.top = top;
    menu.below(top == Menu::kPage ? 0 : Menu::kWidget);
    play(1);
    menu.picked = 0;
    mouse.click(false, true);
    mouse.click(false, false);
    CHECK(count(play(10), kCross) == 0 && menu.picked == Menu::kFocused);
  }
  mouse.click(true, true);
  mouse.click(true, false);
  CHECK(count(play(10), kCircle) >= 2);
  // An open list: a click on an entry takes it, one beside the list or on a grey entry closes it.
  menu.top = Menu::kPage;
  menu.memory.store32(Menu::kContext + 0xc4, Menu::kPopup);
  menu.below(Menu::kWidget);
  const auto list_click = [&](int x, int y) {
    mouse.move({{x, y}});
    mouse.click(false, true);
    mouse.click(false, false);
    held = play(12);
    return std::pair{count(held, kCross) > 0, count(held, kCircle) > 0};
  };
  CHECK((list_click(20, 45) == std::pair{true, false}) && menu.index == 1);
  CHECK((list_click(20, 15) == std::pair{true, false}) && menu.index == 0);
  CHECK((list_click(20, 60) == std::pair{false, true}) && menu.picked == Menu::kFocused);
  menu.greyed = Menu::kEntries[1];
  CHECK((list_click(20, 45) == std::pair{false, true}) && menu.picked == Menu::kFocused);
  // Something in it that the engine's pointer finds is taken as well.
  menu.memory.store32(Menu::kWidget + 0x4c, Menu::kPopup);
  CHECK((list_click(200, 200) == std::pair{true, false}));
  // An open slider hides the pointer.
  menu.below(0);
  menu.memory.store32(Menu::kContext + 0xfc, 0);
  play(6);
  mouse.click(false, true);
  mouse.click(false, false);
  CHECK(count(play(10), kCross) >= 2);
  menu.memory.store32(Menu::kContext + 0xfc, 1);
  menu.memory.store32(Menu::kContext + 0xc4, 0);
  // A slider of 0 to 100 in steps of 1, drawn from -20 to 180: a press on it and a drag set the value, the wheel
  // taps left and right, the pointer stays. A press beside it takes the value.
  const auto real = [&](std::uint32_t at, float v) { menu.memory.write(Menu::kBar + at, &v, 4); };
  const auto value = [&] {
    float v = -1;
    menu.memory.read(Menu::kBar + 0x120, &v, 4);
    return v;
  };
  menu.memory.store32(Menu::kBar, kImageBase + 0x004c75f8u);
  menu.memory.store32(Menu::kSlider + 0x4c, Menu::kBar);
  menu.memory.store32(Menu::kBar + 0x13c, 5);
  menu.memory.store32(Menu::kBar + 0x158, Menu::kTrack);
  menu.memory.store32(Menu::kBar + 0x15c, Menu::kPinch);
  for (const auto& [at, v] : {std::pair{0x120u, 7.0f}, {0x128u, 100.0f}, {0x12cu, -20.0f}, {0x130u, 180.0f}, {0x134u, 1.0f}}) real(at, v);
  menu.memory.store32(Menu::kContext + 0xc4, Menu::kSlider);
  menu.memory.store32(Menu::kContext + 0xfc, 0);
  mouse.move({{140, 210}});
  play(3);
  CHECK(menu.memory.load32(Menu::kContext + 0xfc) == 1 && mouse.in_menu() && value() == 7);
  mouse.click(false, true);
  held = play(5);
  CHECK(value() == 50 && count(held, 0) == 5 && (menu.memory.load32(Menu::kBar + 0x13c) & 0x60u) == 0x60u);
  mouse.move({{120, 10}});  // dragged, and off the slider
  mouse.click(false, true);  // still down is no second press
  play(1);
  CHECK(value() == 10);
  mouse.move({{470, 10}});
  play(1);
  CHECK(value() == 100);
  mouse.click(false, false);
  mouse.move({{120, 210}});
  CHECK(count(play(10), 0) == 10 && value() == 100);
  mouse.wheel(1);
  CHECK(count(play(8), kRight) == 4);
  mouse.wheel(-1);
  held = play(8);
  CHECK(count(held, kLeft) == 4 && !menu.follows());
  mouse.move({{30, 20}});
  mouse.click(false, true);
  mouse.click(false, false);
  CHECK(count(play(10), kCross) >= 2 && value() == 100);
  play(1, true);
  CHECK(menu.memory.load32(Menu::kContext + 0xfc) == 0);  // the pad again: as the game has it
  menu.memory.store32(Menu::kContext + 0xfc, 1);
  menu.memory.store32(Menu::kContext + 0xc4, 0);
  play(1);
  // The wheel taps, and gives the pointer back to the focus as the pad does.
  mouse.wheel(-2);
  held = play(18);
  CHECK(count(held, kDown) == 8 && held[0] == kDown && held[4] == 0 && held[8] == kDown && menu.follows());
  mouse.wheel(1);
  CHECK(count(play(8), kUp) == 4);
  mouse.move({{20, 20}});
  play(1);
  CHECK(!menu.follows());
  play(1, true);
  CHECK(menu.follows());
  // A click while the wheel still steps ends the steps; one that the pad overtakes is dropped.
  menu.below(Menu::kWidget);
  mouse.wheel(-9);
  play(10);
  mouse.click(false, true);
  mouse.click(false, false);
  held = play(12);
  CHECK(count(held, kDown) == 0 && count(held, kCross) >= 2);
  mouse.click(false, true);
  mouse.click(false, false);
  play(1, true);
  mouse.move({{25, 25}});
  CHECK(count(play(10), 0) == 10 && menu.at(0xe4) == 25);
  // A grid of cells: the index moves to the cell below the pointer, if that is one to choose.
  menu.memory.store32(Menu::kContext + 0xc4, 0);
  menu.memory.store32(Menu::kGrid, kImageBase + 0x004c53b0u);
  menu.memory.store32(Menu::kGrid + 4, 1);
  for (const auto& [at, value] : {std::pair{0x154u, 3u}, {0x158u, 2u}, {0x1bcu, 2u}, {0x1c4u, 1u}, {0x19cu, 0u}})
    menu.memory.store32(Menu::kGrid + at, value);
  for (std::uint32_t i = 0; i < 5; ++i) menu.memory.store32(Menu::kCells + 0x8000u + i * 0x100 + 0x20, 0x30000);
  menu.below(Menu::kGrid);
  const auto cell_at = [&](int x, int y) {
    menu.notified = 0;
    mouse.move({{x, y}});
    play(4);
    return menu.memory.load32(Menu::kGrid + 0x19c);
  };
  CHECK(cell_at(150, 150) == 3 && menu.notified == Menu::kGrid && menu.memory.load32(Menu::kGrid + 0x1d8) == 1);
  CHECK(cell_at(151, 150) == 3 && menu.notified == 0);
  CHECK(cell_at(150, 95) == 3 && cell_at(250, 150) == 3);  // between the cells; an empty one
  CHECK(cell_at(250, 50) == 4);
  // From elsewhere the focus goes to the grid; in it, the grid passes it on.
  CHECK(menu.focused == Menu::kFocused && cell_at(50, 50) == 0);
  mouse.move({{51, 50}});
  play(1);
  CHECK(menu.picked == Menu::kGrid);
  menu.focused = Menu::kCells;
  menu.memory.store32(Menu::kCells + 0x4c, Menu::kGrid);
  mouse.move({{52, 50}});
  play(1);
  CHECK(menu.picked == Menu::kCells);
  // Beside the picture, in a race (no pointer) and switched off: no buttons.
  mouse.move(std::nullopt);
  mouse.click(false, true);
  mouse.click(true, true);
  CHECK(count(play(10), 0) == 10 && !mouse.in_menu());
  mouse.move({{20, 20}});
  menu.memory.store32(Menu::kContext + 0xfc, 0);
  play(6);
  mouse.click(true, true);
  CHECK(count(play(10), 0) == 10 && !mouse.in_menu());
  // The opening movie: any click ends it.
  mouse.click(true, false);
  mouse.click(false, false);
  mouse.movie(true);
  mouse.click(false, true);
  mouse.click(false, false);
  CHECK(count(play(10), kCross) >= 2);
  mouse.movie(false);
  mouse.click(false, true);
  mouse.click(false, false);
  CHECK(count(play(10), 0) == 10);
  mouse.off();
  menu.memory.store32(Menu::kContext + 0xfc, 1);
  CHECK(count(play(10), 0) == 10 && menu.follows());
}

struct TestHost final : gt::pc::Host {
  std::map<std::string, std::int32_t> values{{"screen_mode", 1},      {"monitor", 0},
                                              {"renderer", 0},         {"resolution", 0},
                                              {"clear_air", 1},        {"pad_deadzone", 20},
                                              {"steer_sensitivity", 100}};
  int sets = 0;
  std::vector<std::string> captured;
  bool capture(std::string_view button) override {
    captured.emplace_back(button);
    return true;
  }
  std::int32_t capture_state() override { return 2; }
  std::string text(std::string_view button, std::string_view action) override {
    return button.empty() ? "" : std::string(button) + "/" + std::string(action);
  }
  std::optional<std::int32_t> get(std::string_view key) override { return values.at(std::string(key)); }
  bool set(std::string_view key, std::int32_t v) override {
    ++sets;
    values.at(std::string(key)) = v;
    return true;
  }
  std::vector<std::string> list(std::string_view key) override {
    if (key == "monitor") return {"Display 1", "Display 2"};
    if (key == "resolution") return {"Screen", "1280 x 720", "1600 x 900"};
    if (key == "pad_deadzone") return {"0%", "5%", "10%"};
    return {};
  }
};

}  // namespace

int main() {
  test_mouse();
  Fake g;
  TestHost host;
  const std::uint32_t out = 0x09200000u, argv = 0x09200100u;
  // Calls a native with these argument objects; returns the object left in the result slot.
  const auto run = [&](gt::pc::Native which, std::vector<std::uint32_t> args, std::uint32_t argc = ~0u) {
    g.store32(out, 0);
    for (std::size_t i = 0; i < args.size(); ++i) g.store32(argv + 4 * i, args[i]);
    gt::pc::invoke(g, host, which, out, argc == ~0u ? static_cast<std::uint32_t>(args.size()) : argc, argv);
    return g.load32(out);
  };
  const auto integer = [&](std::int32_t v) { return g.object(kIntVtbl, static_cast<std::uint32_t>(v)); };
  const auto is_bool = [&](std::uint32_t o, bool v) {
    return o && g.load32(o) == kBoolVtbl && g.load32(o + 0x14) == (v ? 1u : 0u);
  };
  using gt::pc::Native;

  std::uint32_t r = run(Native::Get, {g.string("screen_mode")});
  CHECK(r && g.load32(r) == kIntVtbl && g.load32(r + 0x14) == 1);
  CHECK(is_bool(run(Native::Set, {g.string("screen_mode"), integer(2)}), true));
  CHECK(host.values["screen_mode"] == 2);
  CHECK(is_bool(run(Native::Set, {g.string("monitor"), integer(1)}), true));

  // Refused: out of range, unknown key, wrong type, wrong argument count. Nothing changes.
  const int sets = host.sets;
  CHECK(is_bool(run(Native::Set, {g.string("screen_mode"), integer(3)}), false));
  CHECK(is_bool(run(Native::Set, {g.string("screen_mode"), integer(-1)}), false));
  CHECK(is_bool(run(Native::Set, {g.string("monitor"), integer(2)}), false));
  CHECK(is_bool(run(Native::Set, {g.string("password"), integer(1)}), false));
  CHECK(is_bool(run(Native::Set, {g.string("screen_mode"), g.string("1")}), false));
  CHECK(is_bool(run(Native::Set, {integer(0), integer(1)}), false));
  CHECK(is_bool(run(Native::Set, {g.string("screen_mode")}), false));
  CHECK(is_bool(run(Native::Set, {g.string("screen_mode"), integer(1), integer(1)}), false));
  CHECK(is_bool(run(Native::Set, {}), false));
  CHECK(is_bool(run(Native::Set, {0, 0}), false));
  CHECK(is_bool(run(Native::Set, {g.string(std::string(5000, 'a')), integer(1)}), false));
  CHECK(is_bool(run(Native::Set, {g.string(std::string("screen_mode\0x", 13)), integer(1)}), false));
  CHECK(host.sets == sets);
  // Only a string object is read as one, and only a short one.
  const std::uint32_t text = g.load32(g.string("screen_mode") + 0x14);
  CHECK(run(Native::Get, {g.object(kIntVtbl, text)}) == 0);
  const std::uint32_t endless = g.string("screen_mode");
  g.store32(g.load32(endless + 0x14) - 12, 0x7fffffffu);
  CHECK(run(Native::Get, {endless}) == 0);
  CHECK(run(Native::Get, {g.string("password")}) == 0);
  CHECK(run(Native::Get, {integer(1)}) == 0);
  CHECK(run(Native::Get, {}) == 0);
  CHECK(run(Native::Get, {g.string("screen_mode")}, 0xffffffffu - 1) == 0);

  g.temporaries.clear();
  r = run(Native::List, {g.string("monitor")});
  CHECK(r && g.arrays.count(r) && g.elements(r).size() == 2);
  // The temporary strings are dropped: only the objects in the array own the text.
  CHECK(g.temporaries.size() == 2);
  for (const std::uint32_t data : g.temporaries) CHECK(g.load32(data - 4) == 0);
  CHECK(g.freed_strings == 0);
  if (r && g.elements(r).size() == 2) CHECK(g.text(g.elements(r)[1]) == "Display 2");
  // Three entries: the game's array grows to four, and the script must not see the fourth.
  r = run(Native::List, {g.string("resolution")});
  CHECK(r && g.elements(r).size() == 3);
  if (r && g.elements(r).size() == 3) CHECK(g.text(g.elements(r)[2]) == "1600 x 900");
  CHECK(run(Native::List, {g.string("screen_mode")}) == 0);
  CHECK(run(Native::List, {g.string("password")}) == 0);

  // Each setting takes its own range.
  for (const auto& [key, lo, hi] : {std::tuple{"renderer", 0, 1}, std::tuple{"resolution", 0, 2},
                                    std::tuple{"clear_air", 0, 1}, std::tuple{"pad_deadzone", 0, 2}}) {
    CHECK(is_bool(run(Native::Set, {g.string(key), integer(lo)}), true));
    CHECK(is_bool(run(Native::Set, {g.string(key), integer(hi)}), true));
    CHECK(is_bool(run(Native::Set, {g.string(key), integer(lo - 1)}), false));
    CHECK(is_bool(run(Native::Set, {g.string(key), integer(hi + 1)}), false));
    CHECK(host.values[key] == hi);
  }

  // The pedals join what the race made of the pad: 0..4096 with a flag; a pressed button stays full.
  {
    std::uint8_t state[gt::pc::kRacePadSize] = {0x01};
    gt::pc::apply_pedals(state, 0, 0);
    CHECK(state[0] == 0x01 && state[8] == 0 && state[10] == 0);
    gt::pc::apply_pedals(state, 128, 255);
    CHECK(state[0] == 0x67 && state[8] + 256 * state[9] == 2056 && state[10] + 256 * state[11] == 4096);
    std::uint8_t pressed[gt::pc::kRacePadSize] = {};
    pressed[8] = 1;
    gt::pc::apply_pedals(pressed, 128, 255);
    CHECK(pressed[0] == 0x04 && pressed[8] == 1 && pressed[9] == 0 && pressed[11] == 16);
  }

  CHECK(is_bool(run(Native::Set, {g.string("spare_memory"), integer(0)}), false));  // read only

  // Capture takes an action and nothing else.
  CHECK(is_bool(run(Native::Capture, {g.string("brake")}), true));
  CHECK(is_bool(run(Native::Capture, {g.string("square")}), false));
  CHECK(is_bool(run(Native::Capture, {integer(1)}), false));
  CHECK(is_bool(run(Native::Capture, {}), false));
  CHECK((host.captured == std::vector<std::string>{"square"}));
  r = run(Native::CaptureState, {});
  CHECK(r && g.load32(r) == kIntVtbl && g.load32(r + 0x14) == 2);
  const auto shown = [&](const char* action) { return g.text(run(Native::Text, {g.string(action)})); };
  CHECK(shown("brake") == "square/brake" && shown("accelerate") == "cross/accelerate" && shown("pause") == "start/pause");
  // A save with a key map of its own: R accelerates, cross brakes, nothing is the handbrake.
  const auto map = [&](const char* list, int code) { return is_bool(run(Native::Set, {g.string(list), integer(code)}), true); };
  CHECK(map("R_button", 1024 + 3) && map("cross_button", 1024 + 5) && map("circle_button", 1024) && map("square_button", 1024));
  CHECK(!map("Lstick", 2048 + 1) && !map("R_button", 3) && !map("R_button", 2048 + 3));
  CHECK(shown("accelerate") == "r/accelerate" && shown("brake") == "cross/brake" && shown("handbrake") == "—");
  CHECK(is_bool(run(Native::Capture, {g.string("handbrake")}), false));
  CHECK(is_bool(run(Native::Capture, {g.string("accelerate")}), true) && host.captured.back() == "r");
  CHECK(run(Native::Text, {g.string("screen_mode")}) == 0);
  CHECK(run(Native::Text, {}) == 0);

  const std::uint32_t fns[gt::pc::kNatives] = {0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38};
  gt::pc::add_natives(g, 0x0900abc0u, fns);
  CHECK((g.natives == std::map<std::string, std::uint32_t>{{"pcGet", 0x20},     {"pcSet", 0x24},
                                                          {"pcList", 0x28},    {"pcCapture", 0x2c},
                                                          {"pcCaptureState", 0x30}, {"pcText", 0x34}, {"pcHost", 0x38}}));

  std::fprintf(stderr, "failures: %d\n", g_failures);
  return g_failures ? 1 : 0;
}
