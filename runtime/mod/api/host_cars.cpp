// gtts:cars' host function: the name the game shows for a brand. The menus translate it from their own text table,
// which a mod's script cannot reach, so it is read from the same file here.
#include "mod/api/gtts_host.hpp"
#include "mod/api/host_cars.hpp"
#include "mod/tables/content.hpp"

#include <algorithm>
#include <iterator>

namespace gt::mod {
namespace {

std::function<bool(const std::string&, std::vector<std::uint8_t>*)> g_read;
std::vector<tables::NewMaker> g_new;
std::vector<std::uint8_t> g_text;

// cars.makerName(label)
Value maker_name(HostContext&, std::span<const Value> args) {
  const std::string* label = arg(args, 0).text();
  if (label == nullptr) return failure("invalid_value", "a brand id is needed");
  for (const auto& maker : g_new)
    if (maker.label == *label) return success(maker.name);
  if (g_text.empty() && g_read && !g_read("projects/gt5m/arcade/GB/rtext.rt2", &g_text)) g_text.clear();
  std::string name;
  if (!tables::rt2_get(g_text, "TunerName", *label, &name)) return failure("unknown", "no name for this brand");
  return success(std::move(name));
}

// cars.unknownSetting(setup): the name of a field no car setting has, nil when all are known. A script cannot walk
// a map's keys.
Value unknown_setting(HostContext&, std::span<const Value> args) {
  constexpr std::string_view kSettings[] = {
      "tyresFront",     "tyresRear",    "powerPercent", "weightPercent", "downforceFront", "downforceRear",
      "rideHeightFront", "rideHeightRear", "springFront", "springRear",    "damperFront",    "damperRear",
      "camberFront",    "camberRear",   "toeFront",     "toeRear",       "traction"};
  if (const Value::Map* setup = arg(args, 0).map())
    for (const auto& [key, value] : *setup)
      if (std::find(std::begin(kSettings), std::end(kSettings), key) == std::end(kSettings)) return success(key);
  return success();
}

}  // namespace

void set_car_host(std::function<bool(const std::string&, std::vector<std::uint8_t>*)> read,
                  std::vector<tables::NewMaker> makers) {
  g_read = std::move(read);
  g_new = std::move(makers);
  g_text.clear();
}

void register_cars_host() {
  host_register("cars.makerName", &maker_name);
  host_register("cars.unknownSetting", &unknown_setting);
}

}  // namespace gt::mod
