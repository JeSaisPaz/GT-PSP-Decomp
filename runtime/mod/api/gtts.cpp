// GTTS library registry: one native registration for all modules.
#include "mod/api/gtts.hpp"

namespace gtts {

namespace {

const char* const kEventNames[] = {"game_start", "menu_open", "race_start", "race_end", "tile_press", "frame"};
constexpr EventKind kEventKinds[] = {EventKind::GameStart, EventKind::MenuOpen,
                                     EventKind::RaceStart, EventKind::RaceEnd, EventKind::TilePress,
                                     EventKind::Frame};

}  // namespace

bool ModGrant::has_permission(std::string_view permission) const {
  for (const auto& p : permissions) {
    if (p == permission) return true;
  }
  return false;
}

bool ModGrant::allows(std::string_view permission, bool binding_unsafe) const {
  if (!binding_unsafe) return permission.empty();
  if (permission.empty() || !unsafe || !player_granted) return false;
  return has_permission(permission);
}

bool binding_allowed(const NativeBinding& binding, const ModGrant& grant) {
  const std::string_view permission = binding.permission ? std::string_view(binding.permission)
                                                         : std::string_view();
  return grant.allows(permission, binding.unsafe);
}

const NativeBinding* resolve_gtts_native(const ModGrant& grant, std::string_view module,
                                         std::string_view name) {
  for (const auto& binding : native_bindings()) {
    if (module == binding.module && name == binding.name) {
      return binding_allowed(binding, grant) ? &binding : nullptr;
    }
  }
  return nullptr;
}

const NativeBinding* resolve_gtts_native_id(const ModGrant& grant, std::string_view native_id) {
  for (const auto& binding : native_bindings()) {
    if (native_id == binding.native_id) {
      return binding_allowed(binding, grant) ? &binding : nullptr;
    }
  }
  return nullptr;
}

const std::vector<NativeBinding>& native_bindings() {
  static const std::vector<NativeBinding> bindings = {
      {"gtts:events", "on", "gtts_events_on"},
      {"gtts:events", "once", "gtts_events_once"},
      {"gtts:events", "off", "gtts_events_off"},
      {"gtts:cars", "currentCar", "gtts_cars_currentCar"},
      {"gtts:cars", "selectCar", "gtts_cars_selectCar"},
      {"gtts:cars", "addGarageCar", "gtts_cars_addGarageCar"},
      {"gtts:cars", "removeGarageCar", "gtts_cars_removeGarageCar"},
      {"gtts:cars", "carSpec", "gtts_cars_carSpec"},
      {"gtts:cars", "carPrice", "gtts_cars_carPrice"},
      {"gtts:gameplay", "setLapLimit", "gtts_gameplay_setLapLimit"},
      {"gtts:gameplay", "setTimeLimit", "gtts_gameplay_setTimeLimit"},
      {"gtts:gameplay", "setAssists", "gtts_gameplay_setAssists"},
      {"gtts:gameplay", "setOpponents", "gtts_gameplay_setOpponents"},
      {"gtts:gameplay", "opponents", "gtts_gameplay_opponents"},
      {"gtts:gameplay", "clearOpponents", "gtts_gameplay_clearOpponents"},
      {"gtts:gameplay", "launchRace", "gtts_gameplay_launchRace"},
      {"gtts:career", "credits", "gtts_career_credits"},
      {"gtts:career", "addCredits", "gtts_career_addCredits"},
  };
  return bindings;
}

bool parse_event_name(std::string_view name, EventKind* out) {
  for (size_t i = 0; i < sizeof(kEventNames) / sizeof(kEventNames[0]); ++i) {
    if (name == kEventNames[i]) {
      if (out) *out = kEventKinds[i];
      return true;
    }
  }
  return false;
}

const char* event_name(EventKind kind) {
  for (size_t i = 0; i < sizeof(kEventKinds) / sizeof(kEventKinds[0]); ++i) {
    if (kEventKinds[i] == kind) return kEventNames[i];
  }
  return "unknown";
}

}  // namespace gtts
