#include "mod/api/race_scene.hpp"

#include "mod/api/race_memory.hpp"

#include <algorithm>
#include <bit>
#include <cstdio>
#include <utility>
#include <vector>

namespace gt::mod::race {
namespace {

std::array<std::vector<std::pair<int, float>>, kSceneFields> g_wanted;

// The block's numbers and what sets them; the fog has two sets, for near things and for the far ones.
struct Number {
  std::uint16_t offset;
  std::size_t field;
};
constexpr std::size_t kNoFogCurve = kSceneFields;  // 0 as soon as a mod sets the metres: the fog then grows evenly
constexpr Number kNumbers[] = {
    {0x5c, kSun},     {0x60, kSun + 1},     {0x64, kSun + 2},     {0x6c, kSun},     {0x70, kSun + 1},  {0x74, kSun + 2},
    {0x4c, kAmbient}, {0x50, kAmbient + 1}, {0x54, kAmbient + 2}, {0x20, kFog},     {0x24, kFog + 1},  {0x28, kFog + 2},
    {0x30, kFogStart}, {0x34, kFogEnd},     {0x38, kNoFogCurve},  {0x49c, kFogStart}, {0x4a0, kFogEnd}, {0x4a4, kNoFogCurve},
};
struct Kept {
  std::uint32_t own = 0, written = 0;
  bool changed = false;
};
std::array<Kept, std::size(kNumbers)> g_kept;
std::uint32_t g_light = 0;
bool g_left = false;  // no picture since the race with what was written was left
float g_night = 0;
int g_told = 0;  // lines in the log of this race

std::optional<float> wanted(std::size_t field) {
  if (field == kNoFogCurve) return own_fog() ? std::optional(0.0f) : std::nullopt;
  if (g_wanted[field].empty()) return std::nullopt;
  return g_wanted[field].back().second;
}

}  // namespace

ModSet change_scene(int mod, const Scene& change) {
  ModSet covered = 0;
  for (std::size_t i = 0; i < kSceneFields; ++i) {
    if (!change[i]) continue;
    std::erase_if(g_wanted[i], [mod](const auto& w) { return w.first == mod; });
    if (!g_wanted[i].empty() && g_wanted[i].back().first >= 0) covered |= mod_bit(g_wanted[i].back().first);
    g_wanted[i].emplace_back(mod, *change[i]);
  }
  return covered;
}

void reset_scene(int mod) {
  for (auto& all : g_wanted) std::erase_if(all, [mod](const auto& w) { return w.first == mod; });
}

// What was written stays known: a course that is still loaded in the next race gets its own numbers back then. Another
// one may lie at the same place: it is told by a number that is not what was written.
void leave_scene() {
  g_wanted = {};
  g_told = 0;
  g_night = 0;
  g_left = true;
}

bool own_fog() { return !g_wanted[kFogStart].empty() || !g_wanted[kFogEnd].empty(); }

void scene_picture(std::uint32_t light) {
  bool other = light != g_light;
  for (std::size_t i = 0; g_left && i < std::size(kNumbers); ++i)
    other |= g_kept[i].changed && at<std::uint32_t>(light + kNumbers[i].offset) != g_kept[i].written;
  if (other) g_kept = {};
  g_light = light;
  g_left = false;
  bool more = false, less = false;
  for (std::size_t i = 0; i < std::size(kNumbers); ++i) {
    Kept& kept = g_kept[i];
    const std::optional<float> want = wanted(kNumbers[i].field);
    if (!want && !kept.changed) continue;
    auto& bits = at<std::uint32_t>(light + kNumbers[i].offset);
    if (!kept.changed || bits != kept.written) kept.own = bits;
    bits = want ? std::bit_cast<std::uint32_t>(*want) : kept.own;
    more |= want && (!kept.changed || bits != kept.written);
    less |= !want;
    kept.written = bits;
    kept.changed = want.has_value();
  }
  if ((more || less) && g_told++ < 50) std::fprintf(stderr, "[gtts] scene %s\n", more ? "changed" : "the course's own");
  // Fog that ends where it begins divides by zero.
  if (own_fog())
    for (const std::uint32_t fog : {0x30u, 0x49cu}) {
      auto& end = at<float>(light + fog + 4);
      end = std::max(end, at<float>(light + fog) + 1.0f);
      g_kept[fog == 0x30u ? 13 : 16].written = at<std::uint32_t>(light + fog + 4);
      g_kept[fog == 0x30u ? 13 : 16].changed = true;
    }
  // How bright the sun and the light without it are together: 1.26 on the darkest course, 0.4 in the night of
  // docs/modding.md. The game knows no night, so only a mod's light turns lamps on; those of the game's cars stay dark.
  const auto both = [&](std::uint32_t colour) { return at<float>(light + 0x4c + colour) + at<float>(light + 0x5c + colour); };
  g_night = !wanted(kSun) && !wanted(kAmbient) ? 0.0f : std::clamp((0.65f - (0.2126f * both(0) + 0.7152f * both(4) + 0.0722f * both(8))) / 0.2f, 0.0f, 1.0f);
}

float night() { return g_night; }

std::uint32_t sky_word() {
  std::uint32_t colour = 0;
  bool own = true;
  for (std::size_t i = 0; i < 3; ++i) {
    const std::optional<float> part = wanted(kSky + i);
    own &= !part;
    // 0 ends the colour, so black is the darkest that is not 0.
    colour |= static_cast<std::uint32_t>(std::clamp(part.value_or(1.0f) * 255.0f + 0.5f, 1.0f, 255.0f)) << (8 * i);
  }
  return own ? 0u : 0x0D000000u | colour;
}

}  // namespace gt::mod::race
