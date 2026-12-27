// The PC's mouse in the game's menus. The menu engine has a pointer of its own, which the PSP game
// lets follow the focus; while the mouse moves it, the engine gives the focus to what lies below.
// The window feeds the mouse, frame() turns clicks into buttons, and tick() runs in the game at the
// menu's own reading of the pad (kMenuInput).
#pragma once

#include "mod/pc_natives.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <optional>
#include <utility>

namespace gt::pc {

inline std::uint32_t g_ctrl_pressed = 0u;  // buttons that went down since these were last taken (menu_pages.cpp)

// What turns the pages of the main menu besides its keys (menu_pages.hpp).
struct MenuTurns {
  bool open = false;    // the main menu is there and has a further page
  bool asleep = false;  // nothing of ours is in the game yet: the first turn has to be a press of R or L
  int sheet = 0, total = 2;  // the page shown, 0 the game's own, and how many there are
  int steps = 0;        // pages to go on, or back, for which the game had no key

  static constexpr int kNext[4] = {444, 114, 28, 40}, kPrev[4] = {8, 114, 28, 40};  // tiles.ts attach()
  static constexpr int kMarkY = 219;
  // The dots of the page mark, around the middle of the screen (tiles.ts mark()).
  int apart() const { return std::min(12, 320 / std::max(total, 1)); }
  int mark_x(int page) const { return 240 + (2 * page - (total - 1)) * apart() / 2; }
  // Whether (x, y) is on a dot of the page mark.
  bool on_mark(int x, int y) const {
    if (asleep || total <= 2 || std::abs(y - kMarkY) > 6) return false;
    for (int page = 0; page < total; ++page)
      if (2 * std::abs(x - mark_x(page)) <= apart()) return true;
    return false;
  }
  // How far a click at (x, y) turns, 0 for not at all.
  int at(int x, int y) const {
    const auto on = [&](const int (&r)[4]) { return x >= r[0] && y >= r[1] && x < r[0] + r[2] && y < r[1] + r[3]; };
    if (on(kNext)) return 1;
    if (sheet > 0 && on(kPrev)) return -1;
    if (!asleep && total > 2 && std::abs(y - kMarkY) <= 6)
      for (int page = 0; page < total; ++page)
        if (2 * std::abs(x - mark_x(page)) <= apart()) return page - sheet;
    return 0;
  }
};

class MenuMouse {
 public:
  using Position = std::optional<std::pair<int, int>>;  // 0..479, 0..271; none outside the picture
  void move(Position at);
  void click(bool right, bool down);
  void wheel(int steps);  // up is positive
  // The mouse is switched off in the settings, or a key is being set.
  void off();
  // Once per picture: the PSP buttons to hold. Pad or keyboard in use takes the menu back.
  std::uint32_t frame(bool other_input);
  // The opening movie: a page without a pointer that any click ends.
  void movie(bool plays) { movie_ = plays; }
  // `device` is the argument of kMenuInput.
  void tick(Engine& e, std::uint32_t device);
  void turns(MenuTurns* turns) { turns_ = turns; }
  // The game shows its own pointer now, so the system's would be a second one.
  bool in_menu() const { return position_.has_value() && idle_ < kIdle; }

 private:
  static constexpr int kIdle = 5;     // pictures without a tick: no menu reads the pad
  static constexpr int kSettled = 3;  // ticks the pointer aims, until the focus is there
  static constexpr int kTap = 4;      // pictures a tap lasts, so that the game reads it
  struct Button {
    bool down = false, wanted = false;
    int held = 0;
  };
  std::uint32_t button(Button& b, bool ready, std::uint32_t psp);
  void slide(Engine& e, std::uint32_t bar, std::uint32_t popup);
  void turn(int step) {
    if (turns_->asleep) (step > 0 ? next_ : back_).wanted = true;
    else turns_->steps += step;
  }
  Button next_, back_;
  MenuTurns* turns_ = nullptr;
  static bool inside(Engine& e, std::uint32_t widget, float x, float y);
  static std::uint32_t list_entry(Engine& e, std::uint32_t popup, float x, float y);
  static bool take_cell(Engine& e, std::uint32_t context, std::uint32_t box, bool grid, bool enters, float x, float y);

  Position position_;
  bool active_ = false;   // the mouse moved last, not the pad
  bool over_ = false;     // something lies below the pointer that takes the focus
  bool dismiss_ = false;  // a list is open, and the pointer is beside it
  bool slider_ = false;   // a slider is open
  bool drags_ = false;    // the left button went down on it and is still held
  bool movie_ = false;
  int still_ = 0;         // ticks since the last move
  int idle_ = kIdle;      // pictures since the last tick with a pointer
  Button left_, right_;
  int wheel_ = 0, wheel_frame_ = 0;
};

inline void MenuMouse::move(Position at) {
  // A held click keeps its place: the button goes down and up on the same thing.
  if (at && (left_.wanted || left_.held > 0 || position_ == at)) return;
  position_ = at;
  active_ = at.has_value();
  still_ = 0;
}

inline void MenuMouse::click(bool right, bool down) {
  Button& b = right ? right_ : left_;
  const bool pressed = down && !b.down;
  b.down = down;
  if (!right && !down && !b.wanted) drags_ = false;
  const bool mark = pressed && !right && position_ && turns_ != nullptr && turns_->open &&
                    turns_->on_mark(position_->first, position_->second);
  const int step = pressed && !right && position_ && turns_ != nullptr && turns_->open ? turns_->at(position_->first, position_->second) : 0;
  if (step != 0) {
    turn(step);
  } else if (pressed && position_ && !mark) {
    b.wanted = true;
    wheel_ = wheel_frame_ = 0;  // what is left of its steps would take the focus away again
    if (!right) active_ = true, still_ = 0;  // the focus goes to what is below the pointer now, first
  }
}

inline void MenuMouse::wheel(int steps) {
  if (position_ && turns_ != nullptr && turns_->open && !slider_) {
    turn(-steps);  // one page for each notch, as the keys pressed while they move
  } else if (position_) {
    wheel_ += steps;
  }
}

inline void MenuMouse::off() {
  const bool movie = movie_;  // the page is still there when the mouse comes back
  MenuTurns* const turns = turns_;
  *this = MenuMouse{};
  movie_ = movie;
  turns_ = turns;
}

inline std::uint32_t MenuMouse::button(Button& b, bool ready, std::uint32_t psp) {
  if (b.wanted && ready) {
    b.wanted = false;
    b.held = kTap;
  }
  if (b.held > 0 && (--b.held > 0 || b.down)) {
    b.held = std::max(b.held, 1);
    return psp;
  }
  b.held = 0;
  return 0;
}

inline std::uint32_t MenuMouse::frame(bool other_input) {
  if (movie_) {
    wheel_ = 0;
    return button(left_, true, 0x4000u) | button(right_, true, 0x2000u);
  }
  if (idle_ < kIdle) ++idle_;
  if (idle_ >= kIdle) {  // no menu with a pointer: a click is nobody's
    left_.wanted = right_.wanted = false;
    left_.held = right_.held = 0;
    wheel_ = wheel_frame_ = 0;
    return 0;
  }
  if (other_input) active_ = left_.wanted = false;
  if (left_.wanted && still_ >= kSettled && !over_) {  // next to everything, or to the open list
    left_.wanted = false;
    right_.wanted |= dismiss_;
  }
  std::uint32_t buttons = button(left_, active_ && still_ >= kSettled, 0x4000u) | button(right_, true, 0x2000u) | button(next_, true, 0x200u) |
                          button(back_, true, 0x100u);
  if (wheel_ != 0) {  // one step for each notch: a tap on right or left for an open slider, else on up or down
    if (!slider_) active_ = false;
    if (++wheel_frame_ <= kTap) buttons |= wheel_ > 0 ? (slider_ ? 0x20u : 0x10u) : (slider_ ? 0x80u : 0x40u);
    if (wheel_frame_ == 2 * kTap) {
      wheel_frame_ = 0;
      wheel_ += wheel_ > 0 ? -1 : 1;
    }
  }
  return buttons;
}

inline bool MenuMouse::inside(Engine& e, std::uint32_t widget, float x, float y) {
  const std::uint32_t place = e.scratch(16);
  e.call(kImageBase + 0x00165b98u, widget, place, place + 4, place + 8, place + 12);
  float r[4];  // left, top, width, height on the screen
  e.read(place, r, sizeof r);
  return x >= r[0] && y >= r[1] && x < r[0] + r[2] && y < r[1] + r[3];
}

// The entry of an open list under a point. The entries are no targets of the engine's own pointer, but
// the list takes the one its index says (0x1b3a08) and shows the one that has the focus.
inline std::uint32_t MenuMouse::list_entry(Engine& e, std::uint32_t popup, float x, float y) {
  // Of an MOptionMenu (0x1b284c): its popup, the box in it and the index. Of a widget: parent, first child, next, flags.
  constexpr std::uint32_t kPopup = 0x120, kBox = 0x124, kIndex = 0x138, kParent = 0x4c, kFirst = 0xf4, kNext = 0x54, kFlags = 0xe0;
  constexpr std::uint32_t kHidden = 0x1000, kInsensitive = kImageBase + 0x001620e8u, kSetIndex = kImageBase + 0x0031c7a4u;
  const std::uint32_t menu = e.load32(popup + kParent);
  if (menu == 0 || e.load32(menu + kPopup) != popup) return 0;
  const std::uint32_t box = e.load32(menu + kBox);
  std::uint32_t index = 0;
  for (std::uint32_t entry = box != 0 ? e.load32(box + kFirst) : 0; entry != 0; entry = e.load32(entry + kNext)) {
    if (e.load32(entry + kFlags) & kHidden) continue;
    if (inside(e, entry, x, y)) {
      if (e.call(kInsensitive, entry) != 0) return 0;
      e.call(kSetIndex, menu + kIndex, index);
      return entry;
    }
    ++index;
  }
  return 0;
}

// The cars, makers and courses are cells of one widget, an MIconBox (`grid`) or an MListBox: it has the
// focus and an index of its own. Moves that index to the cell under a point, as its key handlers do
// (0x1e7580, 0x1cec68).
inline bool MenuMouse::take_cell(Engine& e, std::uint32_t context, std::uint32_t box, bool grid, bool enters, float x, float y) {
  struct Of {
    std::uint32_t cell, record, set, notify;  // functions
    std::uint32_t index, moved;               // fields
  };
  constexpr Of kGrid{0x001e183cu, 0x001e1814u, 0x001e3c4cu, 0x001e7244u, 0x19c, 0x1d8};
  constexpr Of kList{0x001ca23cu, 0x001ca1f4u, 0x001ca914u, 0x001ce91cu, 0x198, 0x1c0};
  const Of& of = grid ? kGrid : kList;
  const auto field = [&](std::uint32_t at) { return static_cast<std::int32_t>(e.load32(box + at)); };
  const auto hit = [&](std::int32_t i) {
    const std::uint32_t cell = e.call(kImageBase + of.cell, box, static_cast<std::uint32_t>(i));
    return cell != 0 && inside(e, cell, x, y);
  };
  const std::int32_t now = field(of.index);
  if (now < 0) return false;
  const auto focus_cell = [&] {  // the box gives the focus it has to the cell of its index
    const std::uint32_t moved = 1;
    e.write(box + of.moved, &moved, 4);
  };
  if (hit(now)) {  // first: it can be larger and lie over its neighbours
    if (enters) focus_cell();
    return true;
  }
  std::int32_t found = -1;
  if (grid) {  // cells run down the columns; both ranges are what is on the screen
    const std::int32_t columns = field(0x154), rows = field(0x158);
    for (std::int32_t c = field(0x1b8); found < 0 && c <= field(0x1bc) && c < columns; ++c)
      for (std::int32_t r = field(0x1c0); found < 0 && r <= field(0x1c4) && r < rows; ++r)
        if (hit(c * rows + r)) found = c * rows + r;
  } else {
    for (std::int32_t i = field(0x1b0); found < 0 && i <= field(0x1b4); ++i)
      if (i >= 0 && hit(i)) found = i;
  }
  if (found < 0) return false;
  const auto i = static_cast<std::uint32_t>(found);
  if ((e.load32(e.call(kImageBase + of.record, box, i) + 0x20) & 0x130000u) != 0x30000u) return false;  // no choice
  e.call(kImageBase + of.set, box, i);
  e.call(kImageBase + of.notify, box, context);
  focus_cell();
  return true;
}

// An open MScaleBar: the value goes to the place in it where the left button is, as its left and right
// keys would leave it (0x19bed4). A press beside it is a click, which takes the value.
inline void MenuMouse::slide(Engine& e, std::uint32_t bar, std::uint32_t popup) {
  // 0x120 the value, 0x124 and 0x128 its limits, 0x12c and 0x130 those of the drawing, 0x134 the step, 0x13c flags,
  // 0x14c where a held key started, 0x158 and 0x15c the track and the pinch on it, drawn at 0x19b8f4.
  const float x = static_cast<float>(position_->first), y = static_cast<float>(position_->second);
  if (left_.wanted && inside(e, popup, x, y)) {
    left_.wanted = false;
    drags_ = true;
  }
  if (!drags_) return;
  drags_ = left_.down;
  const std::uint32_t track = e.load32(bar + 0x158), pinch = e.load32(bar + 0x15c), place = e.scratch(16);
  if (track == 0 || pinch == 0) return;
  const auto across = [&](std::uint32_t widget) {
    std::pair<float, float> r;  // left and width on the screen
    e.call(kImageBase + 0x00165b98u, widget, place, place + 4, place + 8, place + 12);
    e.read(place, &r.first, 4);
    e.read(place + 8, &r.second, 4);
    return r;
  };
  const auto [left, width] = across(track);
  const float half = across(pinch).second / 2;
  float v[6];
  e.read(bar + 0x120, v, sizeof v);
  const auto [now, low, high, first, last, step] = v;
  if (width <= 2 * half || step <= 0) return;
  const float ratio = std::clamp((x - left - half) / (width - 2 * half), 0.0f, 1.0f);
  const float next = std::clamp(step * std::round((first + ratio * (last - first)) / step), low, high);
  if (next == now) return;
  const std::uint32_t flags = e.load32(bar + 0x13c) | 0x60u;  // the value and the step changed
  e.write(bar + 0x120, &next, 4);
  e.write(bar + 0x14c, &next, 4);
  e.write(bar + 0x13c, &flags, 4);
}

inline void MenuMouse::tick(Engine& e, std::uint32_t device) {
  // MRenderContext (ELF VAs of what uses them): 0x48 the widget that gets the focus, 0x4c the one the
  // last picture had below the pointer (0x1a8ee8), 0x74..0x88 where the pointer is drawn from and to
  // (0x1a69bc), 0xc4 the open list or slider (0x1a7114), 0xe4 and 0xe8 where the pointer is, 0xf8 and
  // 0xf9 whether it follows the focus, 0xfa whether it is on its way, 0xfc whether it shows.
  constexpr std::uint32_t kTopRoot = kImageBase + 0x001a6c8cu, kFocus = kImageBase + 0x001a7068u,
                          kSetPicked = kImageBase + 0x001ac8e4u, kRootOf = kImageBase + 0x001b94dcu;
  constexpr std::uint32_t kParent = 0x4c;  // of a widget (0x161ce0); the word at 4 counts its owners
  const std::uint32_t context = e.load32(device + 0x180);
  if (context == 0) return;
  const std::uint32_t popup = e.load32(context + 0xc4);
  std::uint8_t shows = 0;
  e.read(context + 0xfc, &shows, 1);
  if (shows == 0 && popup == 0) return;
  idle_ = 0;
  // A slider that lies across hides the pointer it was opened with (bit 2) until it closes: not the mouse's.
  constexpr std::uint32_t kSliderClass = kImageBase + 0x004c75f8u, kShow = kImageBase + 0x001ab5e8u;
  const std::uint32_t bar = popup != 0 ? e.load32(popup + kParent) : 0;
  slider_ = bar != 0 && e.load32(bar) == kSliderClass && (e.load32(bar + 0x13c) & 5u) == 5u;
  if (slider_ && (shows != 0) != active_) {
    e.call(kShow, context, active_);
    shows = active_;
  }
  const std::uint8_t follow[2] = {!active_, !active_};
  std::uint8_t now[2];
  e.read(context + 0xf8, now, 2);
  if (now[0] != follow[0]) {
    e.write(context + 0xf8, follow, 2);
    // 0xc8 starts the frame it last followed: another one there makes it go back to the focus.
    constexpr float kElsewhere = -1000.0f;
    if (!active_) e.write(context + 0xc8, &kElsewhere, 4);
  }
  if (!active_) return;
  // The pointer aims for a moment after a move or a click. Later the page may scroll to the new focus,
  // and what comes below the pointer by that would be the next focus, up to the end of the page.
  const bool aims = ++still_ <= kSettled;
  if (shows == 0) {  // no pointer over what is open: a click anywhere takes it
    over_ = true;
    return;
  }
  const float x = static_cast<float>(position_->first), y = static_cast<float>(position_->second);
  const float across[3] = {0.0f, 0.0f, x}, down[3] = {0.0f, 0.0f, y}, at[2] = {x, y};
  const std::uint8_t arrived = 0;
  e.write(context + 0x74, across, sizeof across);
  e.write(context + 0x80, down, sizeof down);
  e.write(context + 0xe4, at, sizeof at);
  e.write(context + 0xfa, &arrived, 1);
  const std::uint32_t focus = e.call(kFocus, context);
  if (slider_) {
    slide(e, bar, popup);
    e.call(kSetPicked, context, focus);
    over_ = true;
    return;
  }
  drags_ = false;
  if (!aims) {
    e.call(kSetPicked, context, focus);
    return;
  }
  // Only the page on top: a dialog leaves the page below it on the screen.
  const std::uint32_t root = e.call(kTopRoot, context);
  std::uint32_t widget = e.load32(context + 0x4c);
  over_ = widget != 0 && e.load32(widget + 4) != 0 && e.call(kRootOf, widget) == root;
  dismiss_ = false;
  constexpr std::uint32_t kGridClass = kImageBase + 0x004c53b0u, kListClass = kImageBase + 0x004c5d60u;
  if (popup == 0) {
    while (over_ && widget != 0 && e.load32(widget) != kGridClass && e.load32(widget) != kListClass)
      widget = e.load32(widget + kParent);
    if (over_ && widget != 0) {
      // The cell with the focus passes it on to the one of the new index.
      std::uint32_t inner = focus;
      while (inner != 0 && inner != widget) inner = e.load32(inner + kParent);
      over_ = take_cell(e, context, widget, e.load32(widget) == kGridClass, inner == 0, x, y);
      e.call(kSetPicked, context, over_ && inner == 0 ? widget : focus);
      return;
    }
  } else {  // of that page only the open list
    while (over_ && widget != 0 && widget != popup) widget = e.load32(widget + kParent);
    over_ = over_ && widget == popup;
    if (!over_ && (widget = list_entry(e, popup, x, y)) != 0) {
      e.call(kSetPicked, context, widget);
      over_ = true;
      return;
    }
    dismiss_ = !over_;
  }
  if (!over_) e.call(kSetPicked, context, focus);  // it stays where it is
}

inline MenuMouse g_menu_mouse;

}  // namespace gt::pc
