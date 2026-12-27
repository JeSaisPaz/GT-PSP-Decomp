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
      {"gtts:ui", "setHudText", "gtts_ui_setHudText"},
      {"gtts:ui", "clearHudText", "gtts_ui_clearHudText"},
      {"gtts:ui", "notify", "gtts_ui_notify"},
      {"gtts:ui", "showMessage", "gtts_ui_showMessage"},
      {"gtts:ui", "confirm", "gtts_ui_confirm"},
      {"gtts:ui", "dialogResult", "gtts_ui_dialogResult"},
      {"gtts:ui", "closeDialog", "gtts_ui_closeDialog"},
      {"gtts:ui", "definePage", "gtts_ui_definePage"},
      {"gtts:ui", "showPage", "gtts_ui_showPage"},
      {"gtts:ui", "hidePage", "gtts_ui_hidePage"},
      {"gtts:ui", "defineMenu", "gtts_ui_defineMenu"},
      {"gtts:ui", "showMenu", "gtts_ui_showMenu"},
      {"gtts:ui", "hideMenu", "gtts_ui_hideMenu"},
      {"gtts:ui", "menuState", "gtts_ui_menuState"},
      {"gtts:ui", "selectMenuItem", "gtts_ui_selectMenuItem"},
      {"gtts:ui", "setFocus", "gtts_ui_setFocus"},
      {"gtts:ui", "focused", "gtts_ui_focused"},
      {"gtts:ui", "isButtonPressed", "gtts_ui_isButtonPressed"},
      {"gtts:ui", "isButtonHeld", "gtts_ui_isButtonHeld"},
      {"gtts:ui", "setListItems", "gtts_ui_setListItems"},
      {"gtts:ui", "selectListItem", "gtts_ui_selectListItem"},
      {"gtts:ui", "selectedListItem", "gtts_ui_selectedListItem"},
      {"gtts:ui", "onSelect", "gtts_ui_onSelect"},
      {"gtts:ui", "onChange", "gtts_ui_onChange"},
      {"gtts:ui", "onBack", "gtts_ui_onBack"},
      {"gtts:ui", "back", "gtts_ui_back"},
      {"gtts:ui", "drawPicture", "gtts_ui_drawPicture"},
      {"gtts:ui", "clearPicture", "gtts_ui_clearPicture"},
      {"gtts:ui", "registerMenuTile", "gtts_ui_registerMenuTile"},
      {"gtts:ui", "removeMenuTile", "gtts_ui_removeMenuTile"},
      {"gtts:ui", "menuTiles", "gtts_ui_menuTiles"},
      {"gtts:devtools", "log", "gtts_devtools_log"},
      {"gtts:devtools", "mark", "gtts_devtools_mark"},
      {"gtts:devtools", "assert", "gtts_devtools_assert"},
      {"gtts:devtools", "state", "gtts_devtools_state"},
      {"gtts:devtools", "snapshot", "gtts_devtools_snapshot"},
      {"gtts:unsafe/fs", "readText", "gtts_unsafe_fs_readText", "fs", true},
      {"gtts:unsafe/fs", "writeText", "gtts_unsafe_fs_writeText", "fs", true},
      {"gtts:unsafe/fs", "list", "gtts_unsafe_fs_list", "fs", true},
      {"gtts:unsafe/fs", "exists", "gtts_unsafe_fs_exists", "fs", true},
      {"gtts:unsafe/json", "parse", "gtts_unsafe_json_parse", "json", true},
      {"gtts:unsafe/json", "stringify", "gtts_unsafe_json_stringify", "json", true},
      {"gtts:unsafe/mem", "readInt", "gtts_unsafe_mem_readInt", "mem", true},
      {"gtts:unsafe/mem", "writeInt", "gtts_unsafe_mem_writeInt", "mem", true},
      {"gtts:unsafe/mem", "readBytes", "gtts_unsafe_mem_readBytes", "mem", true},
      {"gtts:unsafe/net", "tcpConnect", "gtts_unsafe_net_tcpConnect", "net", true},
      {"gtts:unsafe/net", "tcpSend", "gtts_unsafe_net_tcpSend", "net", true},
      {"gtts:unsafe/net", "tcpReceive", "gtts_unsafe_net_tcpReceive", "net", true},
      {"gtts:unsafe/net", "tcpClose", "gtts_unsafe_net_tcpClose", "net", true},
      {"gtts:unsafe/net", "tcpListen", "gtts_unsafe_net_tcpListen", "net", true},
      {"gtts:unsafe/net", "tcpAccept", "gtts_unsafe_net_tcpAccept", "net", true},
      {"gtts:unsafe/net", "tcpCloseListener", "gtts_unsafe_net_tcpCloseListener", "net", true},
      {"gtts:unsafe/net", "udpBind", "gtts_unsafe_net_udpBind", "net", true},
      {"gtts:unsafe/net", "udpSend", "gtts_unsafe_net_udpSend", "net", true},
      {"gtts:unsafe/net", "udpReceive", "gtts_unsafe_net_udpReceive", "net", true},
      {"gtts:unsafe/net", "udpClose", "gtts_unsafe_net_udpClose", "net", true},
      {"gtts:cars", "garageCars", "gtts_cars_garageCars"},
      {"gtts:cars", "currentCar", "gtts_cars_currentCar"},
      {"gtts:cars", "selectCar", "gtts_cars_selectCar"},
      {"gtts:cars", "addGarageCar", "gtts_cars_addGarageCar"},
      {"gtts:cars", "removeGarageCar", "gtts_cars_removeGarageCar"},
      {"gtts:cars", "carSpec", "gtts_cars_carSpec"},
      {"gtts:cars", "carPrice", "gtts_cars_carPrice"},
      {"gtts:gameplay", "racePhase", "gtts_gameplay_racePhase"},
      {"gtts:gameplay", "rules", "gtts_gameplay_rules"},
      {"gtts:gameplay", "setLapLimit", "gtts_gameplay_setLapLimit"},
      {"gtts:gameplay", "setTimeLimit", "gtts_gameplay_setTimeLimit"},
      {"gtts:gameplay", "setAiDifficulty", "gtts_gameplay_setAiDifficulty"},
      {"gtts:gameplay", "telemetry", "gtts_gameplay_telemetry"},
      {"gtts:gameplay", "assists", "gtts_gameplay_assists"},
      {"gtts:gameplay", "setAssists", "gtts_gameplay_setAssists"},
      {"gtts:gameplay", "setOpponents", "gtts_gameplay_setOpponents"},
      {"gtts:gameplay", "opponents", "gtts_gameplay_opponents"},
      {"gtts:gameplay", "clearOpponents", "gtts_gameplay_clearOpponents"},
      {"gtts:gameplay", "launchRace", "gtts_gameplay_launchRace"},
      {"gtts:career", "credits", "gtts_career_credits"},
      {"gtts:career", "addCredits", "gtts_career_addCredits"},
      {"gtts:career", "setCredits", "gtts_career_setCredits"},
      {"gtts:career", "licenceRank", "gtts_career_licenceRank"},
      {"gtts:career", "calendarStatus", "gtts_career_calendarStatus"},
      {"gtts:career", "defineChampionship", "gtts_career_defineChampionship"},
      {"gtts:career", "championshipRounds", "gtts_career_championshipRounds"},
      {"gtts:career", "recordRoundResult", "gtts_career_recordRoundResult"},
      {"gtts:career", "championshipStandings", "gtts_career_championshipStandings"},
      {"gtts:career", "claimPrize", "gtts_career_claimPrize"},
      {"gtts:career", "championshipUnlocks", "gtts_career_championshipUnlocks"},
      {"gtts:save", "getString", "gtts_save_getString"},
      {"gtts:save", "setString", "gtts_save_setString"},
      {"gtts:save", "getInt", "gtts_save_getInt"},
      {"gtts:save", "setInt", "gtts_save_setInt"},
      {"gtts:save", "getRecord", "gtts_save_getRecord"},
      {"gtts:save", "setRecord", "gtts_save_setRecord"},
      {"gtts:save", "remove", "gtts_save_remove"},
      {"gtts:save", "keys", "gtts_save_keys"},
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
