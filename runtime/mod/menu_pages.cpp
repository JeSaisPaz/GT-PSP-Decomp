#include "mod/menu_pages.hpp"


#include <algorithm>
#include <bit>
#include <cstring>
#include <string_view>

namespace gt::mod {

MenuPages& menu_pages() {
  static MenuPages pages;
  return pages;
}

// MRenderContext: 0x04 event_mask, whose bit 0 is off while a page comes or goes; 0x24 and 0x28 the list of its pages, the
// last one with flag 0x100 at 0x138 is on top (0x1a6c8c). 0x130 of a page: its name.
std::uint32_t MenuPages::main_menu(pc::Engine& e, std::uint32_t context, bool moving) {
  if (context == 0 || (!moving && (e.load32(context + 0x04) & 1u) == 0)) return 0;
  const std::uint32_t first = e.load32(context + 0x24);
  for (std::uint32_t at = e.load32(context + 0x28); at > first; at -= 4) {
    const std::uint32_t page = e.load32(at - 4);
    if (page == 0 || (e.load32(page + 0x138) & 0x100u) == 0) continue;
    constexpr std::string_view kName{"GTTopRoot", 10};  // with its end
    char name[kName.size()];
    const std::uint32_t text = e.load32(page + 0x130);
    if (text == 0) return 0;
    e.read(text, name, sizeof name);
    return std::string_view(name, sizeof name) == kName ? page : 0;
  }
  return 0;
}

void MenuPages::tick(pc::Engine& e, std::uint32_t device) {
  const std::uint32_t pressed = std::exchange(pc::g_ctrl_pressed, 0u);
  const std::uint32_t context = e.load32(device + 0x180);
  age_ = 0;
  turns.covered = !asleep() && main_menu(e, context, true) == 0;
  if (asleep()) turns.open = main_menu(e, context) != 0;
  else if (moves_ || (ended_ && pending_ != 0)) turns.steps += static_cast<int>((pressed & 0x200u) != 0) - static_cast<int>((pressed & 0x100u) != 0);
  ended_ = false;
}

void MenuPages::show(int sheet, int total, bool moves) {
  turns.open = sheet >= 0 && total > 1;
  turns.sheet = sheet;
  turns.total = total;
  if (!turns.open) turns.steps = 0;
  if (moves && !moves_) pc::g_ctrl_pressed = 0;  // the press that began it is not one to keep
  if (!moves && moves_) ended_ = true;  // a movement just ended: a press until the next one begins is kept
  if (moves) ended_ = false, pending_ = 0;
  moves_ = moves;
}

float MenuPages::moved(std::uint64_t us) {
  const float t = std::min(static_cast<float>(us) / 600000.0f, 1.0f), back = 2 - 2 * t;
  return t < 0.5f ? 8 * t * t * t * t : 1 - back * back * back * back / 2;
}

void MenuPages::draw(gt::ge::GeEngine& ge, const gt::GuestView& guest, std::uint32_t memory, std::uint32_t top, std::uint32_t stride) {
  if (!asleep() || !turns.open || ++age_ > 8) return;
  constexpr auto& kPlace = pc::MenuTurns::kNext;
  constexpr std::uint32_t kImage = 0x11c, kPixels = 0x140, kVertices = 32;
  std::uint32_t size = 0;
  std::memcpy(&size, &file_[kImage + 12], 4);
  const std::uint32_t width = size & 0xffffu, height = size >> 16, across = std::bit_ceil(width), down = std::bit_ceil(height);
  const std::size_t bytes = file_.size() - kPixels;
  auto* const at = guest.ptr(memory, kMemory);
  if (at == nullptr || bytes + kVertices > kMemory) return;
  struct Vertex {
    std::uint16_t u, v;
    std::uint32_t colour;
    std::int16_t x, y, z, pad;
  };
  const auto place = [](int v) { return static_cast<std::int16_t>(v); };
  const Vertex corners[2] = {{0, 0, ~0u, place(kPlace[0]), place(kPlace[1]), 0, 0},
                             {static_cast<std::uint16_t>(width), static_cast<std::uint16_t>(height), ~0u,
                              place(kPlace[0] + kPlace[2]), place(kPlace[1] + kPlace[3]), 0, 0}};
  static_assert(sizeof corners == kVertices);
  std::memcpy(at, corners, kVertices);
  std::memcpy(at + kVertices, &file_[kPixels], bytes);
  const std::uint32_t texture = memory + kVertices;
  const std::uint32_t words[] = {
      0x9c000000u | (top & 0xffffffu), 0x9d000000u | (top >> 24 & 0xfu) << 16 | stride,                  // onto the picture
      0x15000000u, 0x16043ddfu, 0xd4000000u, 0xd5043ddfu,                                                // all of it
      0x17000000u, 0x1d000000u, 0x1e000001u, 0x1f000000u, 0x20000000u, 0x21000001u, 0x22000000u,         // texture, blending
      0x23000000u, 0x24000000u, 0x27000000u, 0x28000000u, 0xd3000000u, 0xdf000032u, 0xe7000001u,         // by its alpha
      0xe8000000u, 0xe9000000u,
      0xc0000000u, 0xc2000001u, 0xc3000003u, 0xc6000101u, 0xc7000101u, 0xc8000000u, 0xc9000100u,         // swizzled RGBA8888
      0xa0000000u | (texture & 0xffffffu), 0xa8000000u | (texture >> 24 & 0xfu) << 16 | std::max(across, 4u),
      0xb8000000u | static_cast<std::uint32_t>(std::countr_zero(across)) | static_cast<std::uint32_t>(std::countr_zero(down)) << 8,
      0xcb000000u,
      0x1280011eu, 0x14000000u, 0x10000000u | (memory >> 24 & 0xfu) << 16, 0x01000000u | (memory & 0xffffffu),  // u, v, colour, x, y, z
      0x04060002u};                                                                                      // one sprite
  std::uint32_t before[512];
  ge.save_context(before);
  for (const std::uint32_t word : words) ge.execute(word);
  ge.restore_context(before);
}

}  // namespace gt::mod
