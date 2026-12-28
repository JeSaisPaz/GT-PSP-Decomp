// The further pages of the main menu, what the host does for them; the pages themselves are gtts/tiles.ts.
//
// Without mods the library and the parts of the game (mod/gtts, mod/parts) are only loaded as the player turns the page,
// because whatever the game does more moves its clock, and with it the races. Until then the host draws the arrow over the
// finished picture and the game does not know of it. Afterwards the arrow is a widget of the game, at the same place.
#pragma once

#include "ge/engine.hpp"
#include "mod/menu_mouse.hpp"

#include <cstdint>
#include <utility>
#include <vector>

namespace gt::mod {

class MenuPages {
 public:
  static constexpr std::uint32_t kMemory = 0x10000;  // of the guest's address space, for draw(): its texture is read up to a power of two

  // A texture file of pictures.hpp. With one the arrow is there, until wake().
  void set_picture(std::vector<std::uint8_t> file) { file_ = std::move(file), turns.asleep = asleep(); }
  bool asleep() const { return !file_.empty(); }
  void wake() { file_.clear(), turns = {}; }
  // At each reading of the pad by a menu (pc::kMenuInput).
  void tick(pc::Engine& e, std::uint32_t device);
  // Onto the picture at `top`. `memory`: kMemory bytes that the game does not use.
  void draw(gt::ge::GeEngine& ge, const gt::GuestView& guest, std::uint32_t memory, std::uint32_t top, std::uint32_t stride);

  // The script shows `sheet` of `total` pages; `moves` while they move, when the menu gets no keys. -1: it is not there.
  void show(int sheet, int total, bool moves);
  // The steps to turn since the last call.
  int take() { pending_ = std::exchange(turns.steps, 0); return pending_; }
  // How far a page has moved that set off `us` microseconds ago, 0 to 1: that of the map of the licences, whose MoveEffect
  // has easeInOutQuart in 0.6 seconds (projects/gt5m/arcade LicenseMapRoot).
  static float moved(std::uint64_t us);

  // The main menu's page when it is the one on top in this MRenderContext, else 0; `moving`: also while a page comes or goes.
  static std::uint32_t main_menu(pc::Engine& e, std::uint32_t context, bool moving = false);

  pc::MenuTurns turns;

 private:
  std::vector<std::uint8_t> file_;
  bool moves_ = false;
  bool ended_ = false;  // a movement ended since the last tick: a press now is kept
  int pending_ = 0;     // the steps take() last returned, until the turn they start begins
  int age_ = 0;  // pictures since the last tick: without one no menu is there
};

MenuPages& menu_pages();

}  // namespace gt::mod
