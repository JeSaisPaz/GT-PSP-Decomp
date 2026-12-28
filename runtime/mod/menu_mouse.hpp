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
  bool covered = false;  // a page of a mod or a dialog lies over it: clicks and the wheel are that one's
  bool there() const { return open && !covered; }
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

// One way a grid or a list scrolls: its view and one entry in it, from one entry to the next, the
// selected one, how many there are, and where in the box the point of the selected one and the scroll are.
struct MenuScroll {
  float view = 0, size = 0, step = 0;
  int at = 0, count = 0;
  std::uint32_t point = 0, offset = 0;
  bool runs() const { return count > 1 && step > 0 && size + step * static_cast<float>(count - 1) > view + 0.5f && view - size > 1; }
  float kept(float scroll) const { return std::clamp(scroll, view - size - step * static_cast<float>(count - 1), 0.0f); }
  // The point at which the game's own scrolling stays at `scroll`.
  float holding(float scroll) const { return (scroll + step * static_cast<float>(at)) / (view - size); }
};

// Whether a mod's page shows a row of cards, which the wheel turns sideways (mod/api/host_ui.cpp).
inline bool (*g_card_row)() = nullptr;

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
  static constexpr int kNotch = 6;    // of its 8 those a notch's key lasts: after the pointer the game drops a shorter one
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
  Button next_, back_, way_;  // way_: a click on an arrow that moves to the next page, as the key toward_
  std::uint32_t toward_ = 0;
  // The key for a click at (x, y) on a page that fills the screen and lies in a scrolling one (the blocks of
  // the challenges): the pictures of arrows at the middle of its edges, which are no widgets. 0 elsewhere.
  static std::uint32_t edge_key(Engine& e, std::uint32_t widget, float x, float y);
  MenuTurns* turns_ = nullptr;
  static bool inside(Engine& e, std::uint32_t widget, float x, float y);
  static std::uint32_t list_entry(Engine& e, std::uint32_t popup, float x, float y);
  // The focusable widget of the cell under a point, which gets the box's index; 0 for none.
  // `beside`: one next to the selected one may be taken too.
  std::uint32_t take_cell(Engine& e, std::uint32_t context, std::uint32_t box, bool grid, float x, float y, bool beside);
  // A row without ends (the theatre) cannot be kept in place: it slides the selected one to its middle.
  static bool endless(Engine& e, std::uint32_t box, bool grid) {
    return (e.load32(box + (grid ? 0x150 : 0x14c)) & (grid ? 4u : 0xcu)) != 0;
  }
  // A list of whole pages (the manual's topics) shows only the selected one.
  static bool pages(Engine& e, std::uint32_t box, bool grid) {
    MenuScroll way[2];
    axes(e, box, grid, way);
    return way[0].count > 1 && way[0].step > 0 && way[0].size > 0 && way[0].view - way[0].size <= 1;
  }

  // Grids (MIconBox) and lists (MListBox) keep the selected entry at a point of their view, its middle
  // (0x1e1724, 0x1cd908): selecting what lies below the pointer would slide it away. While the mouse has
  // one, it gives it the point with which it stays where it is, and scrolls it itself.
  struct Held {
    std::uint32_t box = 0, kind = 0, record = 0;
    int index = 0, entries = 0;
    float point[2] = {}, scroll[2] = {};  // the game's own points, and where the mouse keeps the box
  };
  // How many entries the box has: its functions for a cell do not look.
  static int entries(Engine& e, std::uint32_t box, bool grid) {
    return static_cast<int>(e.call(kImageBase + (grid ? 0x001e2b00u : 0x001ca0f8u), box));
  }
  static void axes(Engine& e, std::uint32_t box, bool grid, MenuScroll (&out)[2]);
  void grab(Engine& e, std::uint32_t box, bool grid);
  void hold(Engine& e);
  void release(Engine& e, bool snap);
  int arrow(Engine& e, std::uint32_t root, float x, float y);
  // Whether a box is held that scrolls, at the height y: `way` gets how, `r` its place.
  bool holds_at(Engine& e, float y, MenuScroll (&way)[2], float (&r)[4]) const;
  void roll(Engine& e, int steps);  // the grid or list held
  void roll_page(Engine& e, int steps);
  Held held_;
  // What scrolls in a page (MScrollClip). Most centre what has the focus, scroll_mode 0 (follow_focus):
  // what the pointer selects would slide away from it, so under the mouse they are manual. The wheel
  // scrolls them, and those a script scrolls by itself, a text to read.
  static constexpr std::uint32_t kClipClass = kImageBase + 0x004c7e20u;
  std::uint32_t page_ = 0, content_ = 0;  // the one set to manual, to be given back
  std::uint32_t scrolls_ = 0;             // the one under the pointer of which not all shows
  // The widget of a class under a point, of `widget` and its descendants, 0 for none. The engine has
  // nothing below the pointer between a page's controls.
  static std::uint32_t find_at(Engine& e, std::uint32_t widget, std::uint32_t kind, float x, float y, int depth = 0);
  void page(Engine& e, std::uint32_t clip);

  Position position_;
  bool active_ = false;   // the mouse moved last, not the pad
  bool over_ = false;     // something lies below the pointer that takes the focus
  bool dismiss_ = false;  // a list is open, and the pointer is beside it
  bool slider_ = false;   // a slider is open
  bool across_ = false;   // the steps under way go left and right
  bool drags_ = false;    // the left button went down on it and is still held
  bool movie_ = false;
  bool pad_ = false;      // keys or pad were used: they get the box back
  int roll_ = 0;          // notches of the wheel that have not been used yet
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
  const bool mark = pressed && !right && position_ && turns_ != nullptr && turns_->there() &&
                    turns_->on_mark(position_->first, position_->second);
  const int step = pressed && !right && position_ && turns_ != nullptr && turns_->there() ? turns_->at(position_->first, position_->second) : 0;
  if (step != 0) {
    turn(step);
  } else if (pressed && position_ && !mark) {
    b.wanted = true;
    wheel_ = wheel_frame_ = roll_ = 0;  // what is left of its steps would take the focus away again
    if (!right) active_ = true, still_ = 0;  // the focus goes to what is below the pointer now, first
  }
}

inline void MenuMouse::wheel(int steps) {
  if (position_ && turns_ != nullptr && turns_->there() && !slider_) {
    turn(-steps);  // one page for each notch, as the keys pressed while they move
  } else if (position_ && (slider_ || wheel_ != 0)) {  // the steps of a slider, or more of those under way
    wheel_ += steps;
  } else if (position_) {
    roll_ += steps;  // what they scroll is found at the next tick
    active_ = true;
  }
}

inline void MenuMouse::off() {
  const bool movie = movie_;  // the page is still there when the mouse comes back
  MenuTurns* const turns = turns_;
  const Held held = held_;
  const std::uint32_t page = page_, content = content_;
  *this = MenuMouse{};
  movie_ = movie;
  turns_ = turns;
  held_ = held;
  page_ = page;
  content_ = content;
  pad_ = true;  // the next menu gives the box its own point back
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
    left_.held = right_.held = way_.held = 0;
    way_.wanted = false;
    wheel_ = wheel_frame_ = roll_ = 0;
    return 0;
  }
  if (other_input) active_ = left_.wanted = false, pad_ = true, roll_ = 0;
  if (left_.wanted && still_ >= kSettled && !over_) {  // next to everything, or to the open list
    left_.wanted = false;
    right_.wanted |= dismiss_;
  }
  std::uint32_t buttons = button(left_, active_ && still_ >= kSettled, 0x4000u) | button(right_, true, 0x2000u) | button(next_, true, 0x200u) |
                          button(back_, true, 0x100u) | button(way_, true, toward_);
  if (wheel_ != 0) {  // one step for each notch: a tap on right or left for an open slider, else on up or down
    if (!slider_) active_ = false;
    const std::uint32_t up = slider_ ? 0x20u : across_ ? 0x80u : 0x10u, down = slider_ ? 0x80u : across_ ? 0x20u : 0x40u;
    if (++wheel_frame_ <= kNotch) buttons |= wheel_ > 0 ? up : down;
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

// The grid and list boxes, and what of each the mouse reads.
struct MenuBox {
  std::uint32_t kind, cell, record, set, notify;  // class and functions
  std::uint32_t index, moved, snap;               // fields
};
inline constexpr MenuBox kMenuGrid{0x004c53b0u, 0x001e183cu, 0x001e1814u, 0x001e3c4cu, 0x001e7244u, 0x19c, 0x1d8, 0x1a8};
inline constexpr MenuBox kMenuList{0x004c5d60u, 0x001ca23cu, 0x001ca1f4u, 0x001ca914u, 0x001ce91cu, 0x198, 0x1c0, 0x1a4};

inline void MenuMouse::axes(Engine& e, std::uint32_t box, bool grid, MenuScroll (&out)[2]) {
  const auto word = [&](std::uint32_t at) { return static_cast<std::int32_t>(e.load32(box + at)); };
  const auto real = [&](std::uint32_t at) {
    float v = 0;
    e.read(box + at, &v, 4);
    return v;
  };
  const auto half = [&](std::uint32_t at) {
    std::int16_t v = 0;
    e.read(box + at, &v, 2);
    return static_cast<float>(v);
  };
  out[0] = out[1] = {};
  const std::uint32_t place = e.scratch(8);
  e.call(kImageBase + 0x0016635cu, box, 0, 0, place, place + 4);  // its width and height
  float room[2];
  e.read(place, room, sizeof room);
  if (grid) {
    if (word(0x150) & 4) return;  // scrolls without ends
    const int index = word(0x19c), rows = word(0x158);
    if (index < 0 || rows <= 0) return;
    out[0] = {room[0] - half(0x120) - half(0x122), real(0x160), real(0x160) + half(0x128), index / rows, word(0x154), 0x140, 0x194};
    out[1] = {room[1] - half(0x124) - half(0x126), real(0x164), real(0x164) + half(0x12a), index % rows, rows, 0x144, 0x198};
  } else {
    if (word(0x14c) & 0xc) return;
    const bool down = word(0x120) != 0;
    const float size = real(down ? 0x15c : 0x158);
    const int count = entries(e, box, false);
    out[0] = {room[down] - 2 * real(0x124), size, size + real(0x128), word(0x198), count, 0x140, 0x18c};
  }
}

inline void MenuMouse::release(Engine& e, bool snap) {
  const Held held = std::exchange(held_, Held{});
  // Only what is still the box it was: its class, and someone owns it.
  if (held.box == 0 || e.load32(held.box) != held.kind || e.load32(held.box + 4) == 0) return;
  const bool grid = held.kind == kImageBase + kMenuGrid.kind;
  e.write(held.box + 0x140, held.point, grid ? 8 : 4);
  if (snap) {  // new entries: at once where the game puts them
    const std::int32_t pending = -1;
    e.write(held.box + (grid ? kMenuGrid : kMenuList).snap, &pending, 4);
  }
}

// Keeps the box where the mouse has it, or lets it go: keys and pad take it back, and so does
// whatever fills it anew or selects in it.
inline void MenuMouse::hold(Engine& e) {
  if (pad_) page(e, 0);
  const bool pad = std::exchange(pad_, false);
  if (held_.box == 0) return;
  if (e.load32(held_.box) != held_.kind || e.load32(held_.box + 4) == 0) {
    held_ = {};
    return;
  }
  const bool grid = held_.kind == kImageBase + kMenuGrid.kind;
  const MenuBox& of = grid ? kMenuGrid : kMenuList;
  MenuScroll way[2];
  axes(e, held_.box, grid, way);
  if (entries(e, held_.box, grid) != held_.entries ||
      e.call(kImageBase + of.record, held_.box, static_cast<std::uint32_t>(held_.index)) != held_.record)
    return release(e, true);
  if (pad || static_cast<int>(e.load32(held_.box + of.index)) != held_.index) return release(e, false);
  for (int k = 0; k < 2; ++k) {
    if (!way[k].runs()) continue;
    held_.scroll[k] = way[k].kept(held_.scroll[k]);
    const float point = way[k].holding(held_.scroll[k]);
    e.write(held_.box + way[k].point, &point, 4);
    float shown = 0;
    e.read(held_.box + way[k].offset, &shown, 4);
    if (std::abs(shown - held_.scroll[k]) > 1) still_ = 0;  // under way: what comes below the pointer
  }
}

inline void MenuMouse::grab(Engine& e, std::uint32_t box, bool grid) {
  if (held_.box == box) return;
  release(e, false);
  const MenuBox& of = grid ? kMenuGrid : kMenuList;
  if (static_cast<std::int32_t>(e.load32(box + of.snap)) != -2) return;  // not yet where it belongs
  MenuScroll way[2];
  axes(e, box, grid, way);
  if (!way[0].runs() && !way[1].runs()) return;  // all of it is there: it stays by itself
  held_.box = box;
  held_.kind = e.load32(box);
  held_.index = static_cast<int>(e.load32(box + of.index));
  held_.record = e.call(kImageBase + of.record, box, static_cast<std::uint32_t>(held_.index));
  held_.entries = entries(e, box, grid);
  e.read(box + 0x140, held_.point, sizeof held_.point);
  for (int k = 0; k < 2; ++k)
    if (way[k].runs()) {
      float shown = 0;
      e.read(box + way[k].offset, &shown, 4);
      held_.scroll[k] = way[k].kept(shown);
    }
}

inline bool MenuMouse::holds_at(Engine& e, float y, MenuScroll (&way)[2], float (&r)[4]) const {
  if (held_.box == 0) return false;
  axes(e, held_.box, held_.kind == kImageBase + kMenuGrid.kind, way);
  const std::uint32_t place = e.scratch(16);
  e.call(kImageBase + 0x00165b98u, held_.box, place, place + 4, place + 8, place + 12);
  e.read(place, r, sizeof r);
  return way[0].runs() && y >= r[1] && y < r[1] + r[3];
}

// Whether (x, y) is on an arrow of the box held, drawn over its two ends while there is more that way:
// -1 the one back, 1 the one on, 0 neither.
inline int MenuMouse::arrow(Engine& e, std::uint32_t root, float x, float y) {
  MenuScroll way[2];
  float r[4] = {};
  const bool holds = holds_at(e, y, way, r);
  // Without a box held, the game's arrows stay what they show: tick() presses left or right for them.
  const bool back = !holds || held_.scroll[0] < -1, on = !holds || held_.scroll[0] > way[0].kept(-1e9f) + 1;
  // The game draws its own over most rows, pictures in a widget of the page, among two thin bars and in
  // no one order.
  constexpr std::uint32_t kArrows = kImageBase + 0x004c4c48u, kFirst = 0xf4, kNext = 0x54, kFlags = 0xe0, kHidden = 0x1000;
  if (const std::uint32_t arrows = find_at(e, root, kArrows, x, y); arrows != 0)
    for (std::uint32_t child = e.load32(arrows + kFirst); child != 0; child = e.load32(child + kNext)) {
      const std::uint32_t place = e.scratch(16);
      e.call(kImageBase + 0x00165b98u, child, place, place + 4, place + 8, place + 12);
      float a[4];
      e.read(place, a, sizeof a);
      if ((e.load32(child + kFlags) & kHidden) || a[3] < 8 || x < a[0] || y < a[1] || x >= a[0] + a[2] || y >= a[1] + a[3])
        continue;
      return a[0] < 240 ? (back ? -1 : 0) : (on ? 1 : 0);
    }
  if (!holds || std::abs(y - (r[1] + r[3] / 2)) > 18) return 0;
  if (x < r[0] + 24 && x >= r[0] - 18 && back) return -1;
  if (x >= r[0] + r[2] - 24 && x < r[0] + r[2] + 18 && on) return 1;
  return 0;
}

inline std::uint32_t MenuMouse::edge_key(Engine& e, std::uint32_t widget, float x, float y) {
  constexpr std::uint32_t kParent = 0x4c;
  const float dx = x - 240, dy = y - 136;
  const std::uint32_t key = std::abs(dy) <= 22 && std::abs(std::abs(dx) - 180) <= 22   ? (dx > 0 ? 0x20u : 0x80u)
                            : std::abs(dx) <= 22 && std::abs(std::abs(dy) - 102) <= 22 ? (dy > 0 ? 0x40u : 0x10u)
                                                                                       : 0;
  if (key == 0 || widget == 0) return 0;
  const std::uint32_t place = e.scratch(16);
  e.call(kImageBase + 0x00165b98u, widget, place, place + 4, place + 8, place + 12);
  float r[4];
  e.read(place, r, sizeof r);
  if (r[2] < 480 || r[3] < 272) return 0;
  for (std::uint32_t at = widget; at != 0; at = e.load32(at + kParent))
    if (e.load32(at) == kClipClass) return key;
  return 0;
}

inline void MenuMouse::roll(Engine& e, int steps) {
  if (held_.box == 0) return;
  MenuScroll way[2];
  axes(e, held_.box, held_.kind == kImageBase + kMenuGrid.kind, way);
  const int k = way[0].runs() ? 0 : 1;
  if (!way[k].runs()) return;
  held_.scroll[k] = way[k].kept(held_.scroll[k] + static_cast<float>(steps) * way[k].step);
  still_ = 0;
}

// A row of the page for each notch, sideways if it only goes that way.
inline void MenuMouse::roll_page(Engine& e, int steps) {
  float least = 0, at = 0;
  e.read(scrolls_ + 0x148, &least, 4);
  const std::uint32_t way = least < -0.5f ? 4u : 0u;
  e.read(scrolls_ + 0x144 + way, &least, 4);
  e.read(scrolls_ + 0x134 + way, &at, 4);
  const float next = std::clamp(at + 36.0f * static_cast<float>(steps), std::min(least, 0.0f), 0.0f);
  if (next != at) e.write(scrolls_ + 0x134 + way, &next, 4), still_ = 0;
}

inline std::uint32_t MenuMouse::find_at(Engine& e, std::uint32_t widget, std::uint32_t kind, float x, float y, int depth) {
  constexpr std::uint32_t kFirst = 0xf4, kNext = 0x54, kFlags = 0xe0, kHidden = 0x1000, kComposite = 0x19c;
  if (widget == 0 || depth > 16) return 0;
  const std::uint32_t own = e.load32(widget);
  if (own == kind && inside(e, widget, x, y)) return widget;
  if (e.call(e.load32(own + kComposite), widget) == 0) return 0;  // as 0x1a55d0 asks
  for (std::uint32_t child = e.load32(widget + kFirst); child != 0; child = e.load32(child + kNext))
    if (!(e.load32(child + kFlags) & kHidden))
      if (const std::uint32_t found = find_at(e, child, kind, x, y, depth + 1); found != 0) return found;
  return 0;
}

// Of an MScrollClip: 0x120 the scroll mode, 0x130 what is in it.
inline void MenuMouse::page(Engine& e, std::uint32_t clip) {
  // 0x134 and 0x138 how far what is in it is scrolled, 0 or less, 0x144 and 0x148 the least of that.
  constexpr std::uint32_t kMode = 0x120, kContent = 0x130, kLeast = 0x144, kFollows = 0, kManual = 2;
  const auto live = [&] { return page_ != 0 && e.load32(page_) == kClipClass && e.load32(page_ + 4) != 0; };
  const auto back = [&] {
    if (live() && e.load32(page_ + kMode) == kManual) e.write(page_ + kMode, &kFollows, 4);
    page_ = 0;
  };
  if (pad_) return back();
  if (page_ != 0 && (!live() || e.load32(page_ + kContent) != content_)) back();
  float least[2] = {};
  if (clip != 0) e.read(clip + kLeast, least, sizeof least);
  scrolls_ = std::min(least[0], least[1]) < -0.5f ? clip : 0;
  if (scrolls_ == 0 || scrolls_ == page_ || e.load32(scrolls_ + kMode) != kFollows) return;
  back();
  e.write(scrolls_ + kMode, &kManual, 4);
  page_ = scrolls_;
  content_ = e.load32(scrolls_ + kContent);
}

// The cars, makers and courses are cells of one widget, an MIconBox (`grid`) or an MListBox: it has an
// index of its own. Moves that index to the cell under a point, as its key handlers do (0x1e7580,
// 0x1cec68), and gives the cell's focusable widget.
inline std::uint32_t MenuMouse::take_cell(Engine& e, std::uint32_t context, std::uint32_t box, bool grid, float x, float y,
                                          bool beside) {
  constexpr std::uint32_t kFocusable = kImageBase + 0x001a55d0u;  // itself, or the first in it that takes the focus
  const MenuBox& of = grid ? kMenuGrid : kMenuList;
  const auto field = [&](std::uint32_t at) { return static_cast<std::int32_t>(e.load32(box + at)); };
  std::uint32_t cell = 0;
  const auto hit = [&](std::int32_t i) {
    cell = e.call(kImageBase + of.cell, box, static_cast<std::uint32_t>(i));
    return cell != 0 && inside(e, cell, x, y);
  };
  const std::int32_t now = field(of.index), count = entries(e, box, grid);
  if (now < 0 || now >= count) return 0;
  grab(e, box, grid);
  // The selected one first: it can be larger and lie over its neighbours. Not one scrolled away, whose
  // widget stays where it was last.
  const std::int32_t rows = grid ? field(0x158) : 1;
  const bool shows = rows > 0 && now / rows >= field(grid ? 0x1b8 : 0x1b0) && now / rows <= field(grid ? 0x1bc : 0x1b4);
  if (shows && hit(now)) return e.call(kFocusable, cell);
  if (!beside) return 0;
  std::int32_t found = -1;
  if (grid) {  // cells run down the columns; both ranges are what is on the screen
    const std::int32_t columns = field(0x154);
    for (std::int32_t c = field(0x1b8); found < 0 && c <= field(0x1bc) && c < columns; ++c)
      for (std::int32_t r = field(0x1c0); found < 0 && r <= field(0x1c4) && r < rows; ++r)
        if (c * rows + r < count && hit(c * rows + r)) found = c * rows + r;
  } else {
    for (std::int32_t i = field(0x1b0); found < 0 && i <= field(0x1b4); ++i)
      if (i >= 0 && i < count && hit(i)) found = i;
  }
  if (found < 0) return 0;
  const auto i = static_cast<std::uint32_t>(found);
  if ((e.load32(e.call(kImageBase + of.record, box, i) + 0x20) & 0x130000u) != 0x30000u) return 0;  // no choice
  e.call(kImageBase + of.set, box, i);
  e.call(kImageBase + of.notify, box, context);
  const std::uint32_t moved = 1;  // the box gives the focus it has to the cell of its index
  e.write(box + of.moved, &moved, 4);
  if (held_.box == box) {
    held_.index = found;
    held_.record = e.call(kImageBase + of.record, box, i);
    MenuScroll way[2];
    axes(e, box, grid, way);
    for (int k = 0; k < 2; ++k)
      if (way[k].runs()) {
        const float point = way[k].holding(held_.scroll[k]);
        e.write(box + way[k].point, &point, 4);
      }
  }
  return e.call(kFocusable, cell);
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
  hold(e);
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
  // Only the page on top: a dialog leaves the page below it on the screen.
  const std::uint32_t root = e.call(kTopRoot, context);
  std::uint32_t widget = e.load32(context + 0x4c);
  if (widget != 0 && (e.load32(widget + 4) == 0 || e.call(kRootOf, widget) != root)) widget = 0;
  const std::uint32_t clip = find_at(e, popup != 0 ? popup : root, kClipClass, static_cast<float>(position_->first),
                                     static_cast<float>(position_->second));
  page(e, clip);
  // The pointer aims for a moment after a move or a click. Later the page may scroll to the new focus,
  // and what comes below the pointer by that would be the next focus, up to the end of the page.
  const bool aims = ++still_ <= kSettled;
  if (shows == 0) {  // no pointer over what is open: a click anywhere takes it
    over_ = true;
    wheel_ += std::exchange(roll_, 0);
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
    wheel_ += std::exchange(roll_, 0);
    e.call(kSetPicked, context, focus);
    over_ = true;
    return;
  }
  drags_ = false;
  constexpr std::uint32_t kGridClass = kImageBase + kMenuGrid.kind, kListClass = kImageBase + kMenuList.kind;
  std::uint32_t box = popup == 0 ? widget : 0;  // the grid or list below the pointer
  while (box != 0 && e.load32(box) != kGridClass && e.load32(box) != kListClass) box = e.load32(box + kParent);
  const int way = popup == 0 ? arrow(e, root, x, y) : 0;
  if (left_.wanted && still_ > 1 && popup == 0 && box == 0) {
    if (const std::uint32_t key = edge_key(e, widget, x, y); key != 0) {  // as a key, so that the page follows
      left_.wanted = false;
      way_.wanted = true;
      toward_ = key;
      active_ = false;
      pad_ = true;
      return;
    }
  }
  if (roll_ != 0 && still_ > 1) {  // after a move the next picture shows what is below
    const bool grid = box != 0 && e.load32(box) == kGridClass;
    // Those that cannot be scrolled get the keys: an endless row left and right, a whole page up and down.
    const bool round = box != 0 && endless(e, box, grid), keys = round || (box != 0 && pages(e, box, grid));
    if (box != 0 && !keys) grab(e, box, grid);
    across_ = (round && (grid || e.load32(box + 0x120) == 0)) ||  // a list that does not lie down
              (box == 0 && g_card_row != nullptr && g_card_row());
    if (keys) wheel_ += roll_;
    else if (box != 0 || way != 0) roll(e, roll_);
    else if (scrolls_ != 0) roll_page(e, roll_);
    else if (clip == 0) wheel_ += roll_;  // steps on up or down
    roll_ = 0;
  }
  if (way != 0) {  // an arrow selects nothing; a click on it scrolls
    if (left_.wanted && still_ > 1) {
      left_.wanted = false;
      MenuScroll held[2];
      float place[4];
      if (holds_at(e, y, held, place)) roll(e, -way);
      else across_ = true, wheel_ -= way;
    }
    over_ = true;
    e.call(kSetPicked, context, focus);
    return;
  }
  if (!aims) {
    e.call(kSetPicked, context, focus);
    return;
  }
  over_ = widget != 0;
  dismiss_ = false;
  if (box != 0) {
    // In an endless row pointing slides nothing: a click beside the middle brings that one there, the
    // next one there opens it.
    const bool grid = e.load32(box) == kGridClass, turning = endless(e, box, grid);
    const std::uint32_t index = box + (grid ? kMenuGrid : kMenuList).index, before = e.load32(index);
    const std::uint32_t cell = take_cell(e, context, box, grid, x, y, !turning || (left_.wanted && still_ > 1));
    if (turning && e.load32(index) != before) left_.wanted = false;
    over_ = cell != 0;
    e.call(kSetPicked, context, over_ ? cell : focus);
    return;
  }
  if (popup != 0) {  // of that page only the open list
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
