// The program names makers and tuners from two lists of its own data, not from the MAKER and TUNER tables:
// {id, name} pairs at 0x486e9c (96) and 0x486b0c (114), reached through {pointer, count} at 0x4ee960 and 0x4ee958
// (rewrite/g2x_extra/gen_g2x_extra_00128974.c). A new brand's car names an id neither list has, and the game then
// reads no name at all (0x1889c): the lists are replaced by longer copies before the menus come.
#include "mod/tables/maker_names.hpp"

#include <cstdio>

namespace gt::mod {
namespace {

constexpr std::uint32_t kImageBase = 0x08804000u;
// The maps and the lists as the program has them. The game counts a list to its first entry without a name, which
// runs past its end: only the first `count` entries are lists.
struct List {
  std::uint32_t map, table, count;
};
constexpr List kLists[] = {{0x4ee960u, 0x486e9cu, 96}, {0x4ee958u, 0x486b0cu, 114}};
constexpr std::uint32_t kAllocate = 0x3274d8u;  // gt_mem_alloc(alignment, size)

std::vector<tables::NewMaker> g_makers;

}  // namespace

void set_new_makers(std::vector<tables::NewMaker> makers) { g_makers = std::move(makers); }

void add_maker_names(gt::pc::Engine& engine) {
  if (g_makers.empty()) return;
  for (const auto& [map, table, have] : kLists) {
    if (engine.load32(kImageBase + map) != kImageBase + table) {
      std::fprintf(stderr, "[mods] new brands have no names: the maker lists are not as expected\n");
      return;
    }
    const auto total = static_cast<std::uint32_t>(have + g_makers.size());
    std::size_t bytes = total * 8;
    for (const auto& maker : g_makers) bytes += maker.label.size() + 1;
    const std::uint32_t copy = engine.call(kImageBase + kAllocate, 0x10u, static_cast<std::uint32_t>(bytes));
    std::vector<std::uint8_t> old(have * 8);
    engine.read(kImageBase + table, old.data(), old.size());
    engine.write(copy, old.data(), old.size());
    std::uint32_t text = copy + total * 8, at = copy + have * 8;
    for (const auto& maker : g_makers) {
      const std::uint32_t entry[2] = {maker.id, text};
      engine.write(at, entry, sizeof entry);
      engine.write(text, maker.label.c_str(), maker.label.size() + 1);
      at += 8;
      text += static_cast<std::uint32_t>(maker.label.size() + 1);
    }
    const std::uint32_t pair[2] = {copy, total};
    engine.write(kImageBase + map, pair, sizeof pair);
  }
}

}  // namespace gt::mod
