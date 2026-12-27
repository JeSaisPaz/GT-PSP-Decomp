#include "mod/api/host_drive.hpp"

#include "mod/api/race_camera.hpp"
#include "mod/api/race_physics.hpp"
#include "mod/api/race_scene.hpp"

#include <algorithm>
#include <cstdio>

namespace gt::mod {
namespace {

bool g_watched = false;

struct Race final : RaceScope {
  void restore() override {
    race::leave();
    g_watched = false;
  }
};

}  // namespace

void watch_race() {
  if (!g_watched) race_scope(-1, std::make_unique<Race>());
  g_watched = true;
}

void took_over(int mod, std::uint32_t from, std::string_view what) {
  const auto name = [](int m) {
    return m >= 0 && static_cast<std::size_t>(m) < host_mods().size() ? host_mods()[static_cast<std::size_t>(m)].id : "a race";
  };
  for (int m = 0; m < kMaxMods; ++m)
    if ((from >> m & 1u) != 0)
      std::fprintf(stderr, "[mods] %s: takes %.*s over from %s until it gives it back\n", name(mod).c_str(),
                   static_cast<int>(what.size()), what.data(), name(m).c_str());
}

Value invalid(std::string_view field, std::string_view words) {
  return failure("invalid_value", std::string(field) + ": " + std::string(words));
}

Value only(const Value& change, std::initializer_list<std::string_view> names) {
  if (change.map() == nullptr) return {};
  for (const auto& [name, value] : *change.map()) {
    if (value.nil() || std::ranges::find(names, name) != names.end()) continue;
    std::string known;
    for (const std::string_view n : names) known.append(known.empty() ? "" : ", ").append(n);
    return invalid(name, "there is no such field, only " + known);
  }
  return {};
}

void register_drive_host() {
  host_on_stop([](int mod) {
    race::reset_physics(mod);
    race::reset_camera(mod);
    race::reset_scene(mod);
  });
}

}  // namespace gt::mod
