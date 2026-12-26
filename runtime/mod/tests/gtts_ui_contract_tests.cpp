// Shared contract test: the gtts:ui double and the live UiCore must produce
// identical results, observations and call records for the same scenario.
// After M2/M3 this scenario is also run against the real native in gt_headless.
#include <cstdio>
#include <set>
#include <string>
#include <vector>

#include "mod/api/gtts_ui.hpp"

static int g_failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gtts;

struct Observation {
  std::vector<std::string> outcomes;
  std::vector<std::string> actions;
  bool operator==(const Observation&) const = default;
};

static std::string describe(const Result& r) {
  return r.ok ? "ok" : "error:" + r.code;
}

static void note(Observation& obs, const Result& r, const std::string& value = {}) {
  obs.outcomes.push_back(describe(r) + (value.empty() ? "" : ":" + value));
}

// Records the same UiCallRecord shape as UiDouble around the live core so the
// contract can compare call-for-call (including failures and value details).
class LoggingUi final : public IUi {
 public:
  explicit LoggingUi(UiCore& core) : core_(core) {}

  const std::vector<UiCallRecord>& calls() const { return calls_; }

  Result set_hud_text(std::string_view id, std::string_view text) override {
    Result r = core_.set_hud_text(id, text);
    record("setHudText", id, text, 0, r);
    return r;
  }
  Result clear_hud_text(std::string_view id) override {
    Result r = core_.clear_hud_text(id);
    record("clearHudText", id, {}, 0, r);
    return r;
  }
  Result notify(std::string_view message) override {
    Result r = core_.notify(message);
    record("notify", message, {}, 0, r);
    return r;
  }
  Result show_message(std::string_view title, std::string_view body) override {
    Result r = core_.show_message(title, body);
    record("showMessage", title, body, 0, r);
    return r;
  }
  Result confirm(std::string_view title, std::string_view body, std::string_view confirm_label,
                 std::string_view cancel_label, std::string* out_dialog_id) override {
    Result r = core_.confirm(title, body, confirm_label, cancel_label, out_dialog_id);
    record("confirm", title, body, 0, r);
    return r;
  }
  Result dialog_result(std::string_view dialog_id, DialogResult* out) override {
    Result r = core_.dialog_result(dialog_id, out);
    std::string b = r.ok && out ? dialog_status_name(out->status) : "";
    record("dialogResult", dialog_id, b, 0, r);
    return r;
  }
  Result close_dialog(std::string_view dialog_id) override {
    Result r = core_.close_dialog(dialog_id);
    std::string b;
    if (r.ok) {
      DialogResult dr;
      if (core_.dialog_result(dialog_id, &dr).ok) b = dialog_status_name(dr.status);
    }
    record("closeDialog", dialog_id, b, 0, r);
    return r;
  }
  Result define_page(const PageSpec& spec) override {
    Result r = core_.define_page(spec);
    record("definePage", spec.id, spec.title, r.ok ? static_cast<int>(spec.lines.size()) : 0, r);
    return r;
  }
  Result show_page(std::string_view id) override {
    Result r = core_.show_page(id);
    record("showPage", id, {}, 0, r);
    return r;
  }
  Result hide_page(std::string_view id) override {
    Result r = core_.hide_page(id);
    record("hidePage", id, {}, 0, r);
    return r;
  }
  Result define_menu(const MenuSpec& spec) override {
    Result r = core_.define_menu(spec);
    record("defineMenu", spec.id, spec.title, r.ok ? static_cast<int>(spec.items.size()) : 0, r);
    return r;
  }
  Result show_menu(std::string_view id) override {
    Result r = core_.show_menu(id);
    record("showMenu", id, {}, 0, r);
    return r;
  }
  Result hide_menu(std::string_view id) override {
    Result r = core_.hide_menu(id);
    record("hideMenu", id, {}, 0, r);
    return r;
  }
  Result menu_state(std::string_view id, MenuState* out) override {
    Result r = core_.menu_state(id, out);
    std::string b = r.ok && out ? out->chosen.value_or("") : "";
    int index = r.ok && out ? out->selected : 0;
    record("menuState", id, b, index, r);
    return r;
  }
  Result select_menu_item(std::string_view id, int index) override {
    Result r = core_.select_menu_item(id, index);
    std::string b;
    if (r.ok) {
      MenuState ms;
      if (core_.menu_state(id, &ms).ok) b = ms.chosen.value_or("");
    }
    record("selectMenuItem", id, b, index, r);
    return r;
  }
  Result set_focus(std::string_view container_id, std::string_view target_id) override {
    Result r = core_.set_focus(container_id, target_id);
    record("setFocus", container_id, target_id, 0, r);
    return r;
  }
  Result focused(std::string_view container_id, std::optional<std::string>* out) override {
    Result r = core_.focused(container_id, out);
    std::string b = r.ok && out ? out->value_or("") : "";
    record("focused", container_id, b, 0, r);
    return r;
  }
  Result is_button_pressed(PadButton button, bool* out) override {
    Result r = core_.is_button_pressed(button, out);
    record("isButtonPressed", pad_button_name(button), out && *out ? "true" : "false", 0, r);
    return r;
  }
  Result is_button_held(PadButton button, bool* out) override {
    Result r = core_.is_button_held(button, out);
    record("isButtonHeld", pad_button_name(button), out && *out ? "true" : "false", 0, r);
    return r;
  }
  Result set_list_items(std::string_view list_id, const std::vector<ListItem>& items) override {
    Result r = core_.set_list_items(list_id, items);
    record("setListItems", list_id, {}, static_cast<int>(items.size()), r);
    return r;
  }
  Result select_list_item(std::string_view list_id, int index) override {
    Result r = core_.select_list_item(list_id, index);
    record("selectListItem", list_id, {}, index, r);
    return r;
  }
  Result selected_list_item(std::string_view list_id, int* out_index) override {
    Result r = core_.selected_list_item(list_id, out_index);
    record("selectedListItem", list_id, {}, r.ok && out_index ? *out_index : 0, r);
    return r;
  }
  Result on_select(std::string_view container_id, UiActionHandler handler, int* out_subscription) override {
    Result r = core_.on_select(container_id, std::move(handler), out_subscription);
    record("onSelect", container_id, {}, r.ok && out_subscription ? *out_subscription : 0, r);
    return r;
  }
  Result on_change(std::string_view container_id, UiActionHandler handler, int* out_subscription) override {
    Result r = core_.on_change(container_id, std::move(handler), out_subscription);
    record("onChange", container_id, {}, r.ok && out_subscription ? *out_subscription : 0, r);
    return r;
  }
  Result on_back(std::string_view container_id, UiActionHandler handler, int* out_subscription) override {
    Result r = core_.on_back(container_id, std::move(handler), out_subscription);
    record("onBack", container_id, {}, r.ok && out_subscription ? *out_subscription : 0, r);
    return r;
  }
  Result back(std::string_view container_id) override {
    Result r = core_.back(container_id);
    record("back", container_id, {}, 0, r);
    return r;
  }
  Result register_svg(const SvgIconSpec& spec) override {
    Result r = core_.register_svg(spec);
    record("registerSvg", spec.id, {}, 0, r);
    return r;
  }
  Result remove_svg(std::string_view id) override {
    Result r = core_.remove_svg(id);
    record("removeSvg", id, {}, 0, r);
    return r;
  }
  Result draw_svg(const SvgPlacement& placement) override {
    Result r = core_.draw_svg(placement);
    record("drawSvg", placement.slot_id, placement.icon_id, 0, r);
    return r;
  }
  Result clear_svg(std::string_view slot_id) override {
    Result r = core_.clear_svg(slot_id);
    record("clearSvg", slot_id, {}, 0, r);
    return r;
  }
  Result register_menu_tile(const MenuTileSpec& spec) override {
    Result r = core_.register_menu_tile(spec);
    record("registerMenuTile", spec.id, r.ok ? spec.title : (r.code == "unknown_svg" ? spec.icon_id : std::string{}), spec.page, r);
    return r;
  }
  Result remove_menu_tile(std::string_view id) override {
    Result r = core_.remove_menu_tile(id);
    record("removeMenuTile", id, {}, 0, r);
    return r;
  }
  Result menu_tiles(int page, std::vector<MenuTileSpec>* out) override {
    Result r = core_.menu_tiles(page, out);
    record("menuTiles", {}, {}, page, r);
    return r;
  }

 private:
  void record(const char* op, std::string_view a, std::string_view b, int index, const Result& r) {
    calls_.push_back(UiCallRecord{op, std::string(a), std::string(b), index, r.ok, r.ok ? "" : r.code});
  }

  UiCore& core_;
  std::vector<UiCallRecord> calls_;
};

struct PadStub final : IPadInput {
  bool pressed(PadButton button) const override { return button == PadButton::Cross; }
  bool held(PadButton button) const override { return button == PadButton::R; }
};

static Observation run_scenario(IUi& ui) {
  Observation obs;
  Result r;
  std::string id;
  DialogResult dr;
  MenuState ms;
  std::optional<std::string> focus;
  bool down = false;
  int selected = -1;

  // HUD + notifications + messages.
  note(obs, call_set_hud_text(ui, "lap_time", "00:00.000"));
  note(obs, call_set_hud_text(ui, "lap_time", "00:01.000"));
  note(obs, call_set_hud_text(ui, "", "x"));  // validation only (not in call log)
  note(obs, call_set_hud_text(ui, "gear", "  "));
  note(obs, call_clear_hud_text(ui, "missing_slot"));
  note(obs, call_clear_hud_text(ui, "lap_time"));
  note(obs, call_clear_hud_text(ui, "lap_time"));
  note(obs, call_notify(ui, "Race started"));
  note(obs, call_notify(ui, ""));
  note(obs, call_show_message(ui, "Saved", "Progress saved"));
  note(obs, call_show_message(ui, "Saved", ""));

  // Dialogs.
  r = call_confirm(ui, "Quit", "Return?", "Yes", "No", &id);
  note(obs, r, id);
  note(obs, call_dialog_result(ui, id, &dr), dialog_status_name(dr.status));
  note(obs, call_close_dialog(ui, id));
  r = call_dialog_result(ui, id, &dr);
  note(obs, r, r.ok ? dialog_status_name(dr.status) : std::string());
  note(obs, call_close_dialog(ui, id));
  note(obs, call_dialog_result(ui, "missing_dialog", &dr));
  note(obs, call_close_dialog(ui, "missing_dialog"));
  std::string pending[5];
  for (int i = 0; i < 4; ++i) {
    r = call_confirm(ui, "Title", "Body", "Yes", "No", &pending[i]);
    note(obs, r, r.ok ? pending[i] : std::string());
  }
  note(obs, call_confirm(ui, "Title", "Body", "Yes", "No", &pending[4]));
  note(obs, call_close_dialog(ui, pending[0]));
  r = call_confirm(ui, "Title", "Body", "Yes", "No", &pending[4]);
  note(obs, r, r.ok ? pending[4] : std::string());

  // Pages, focus.
  PageSpec page{"help_page", "Help", {"Line one", "Line two"}};
  note(obs, call_define_page(ui, page));
  note(obs, call_define_page(ui, page));
  PageSpec empty_page{"empty_page", "Empty", {}};
  note(obs, call_define_page(ui, empty_page));
  note(obs, call_show_page(ui, "missing_page"));
  note(obs, call_show_page(ui, "help_page"));
  note(obs, call_show_page(ui, "help_page"));
  note(obs, call_set_focus(ui, "help_page", "line:1"));
  r = call_focused(ui, "help_page", &focus);
  note(obs, r, r.ok && focus ? *focus : std::string("nil"));
  note(obs, call_set_focus(ui, "help_page", "line:9"));
  note(obs, call_set_focus(ui, "missing_container", "line:0"));
  note(obs, call_hide_page(ui, "help_page"));
  note(obs, call_hide_page(ui, "help_page"));
  r = call_focused(ui, "help_page", &focus);
  note(obs, r, r.ok && focus ? *focus : std::string("nil"));

  // Menus, focus, namespace sharing.
  MenuSpec menu{"pause_menu", "Paused", {{"resume", "Resume", true}, {"quit", "Quit", true}}};
  int action_sub = 0;
  note(obs, call_on_select(ui, "pause_menu", [&obs](const UiAction& a) {
    obs.actions.push_back("select:" + a.container_id + ":" + a.item_id + ":" + std::to_string(a.index));
    return Result::success();
  }, &action_sub));
  note(obs, call_on_change(ui, "pause_menu", [&obs](const UiAction& a) {
    obs.actions.push_back("change:" + a.container_id + ":" + a.item_id + ":" + std::to_string(a.index));
    return Result::success();
  }, &action_sub));
  note(obs, call_on_back(ui, "pause_menu", [&obs](const UiAction& a) {
    obs.actions.push_back("back:" + a.container_id + ":" + a.item_id + ":" + std::to_string(a.index));
    return Result::success();
  }, &action_sub));
  note(obs, call_on_select(ui, "Bad", [](const UiAction&) { return Result::success(); }, &action_sub));
  note(obs, call_on_select(ui, "pause_menu", nullptr, &action_sub));
  note(obs, call_define_menu(ui, menu));
  note(obs, call_define_menu(ui, menu));
  MenuSpec bad_menu{"bad_menu", "Bad", {}};
  note(obs, call_define_menu(ui, bad_menu));
  note(obs, call_define_page(ui, PageSpec{"pause_menu", "Clash", {"x"}}));
  note(obs, call_define_menu(ui, MenuSpec{"help_page", "Clash", {{"a", "A", true}}}));
  note(obs, call_show_menu(ui, "missing_menu"));
  note(obs, call_menu_state(ui, "missing_menu", &ms));
  note(obs, call_select_menu_item(ui, "pause_menu", 0));
  note(obs, call_show_menu(ui, "pause_menu"));
  note(obs, call_back(ui, "pause_menu"));
  note(obs, call_back(ui, "missing_menu"));
  r = call_menu_state(ui, "pause_menu", &ms);
  note(obs, r, r.ok ? ms.id + ":" + (ms.open ? "open" : "closed") + ":" + std::to_string(ms.selected) + ":" +
                          ms.chosen.value_or("nil") : std::string());
  note(obs, call_select_menu_item(ui, "pause_menu", 1));
  r = call_menu_state(ui, "pause_menu", &ms);
  note(obs, r, r.ok ? ms.id + ":" + (ms.open ? "open" : "closed") + ":" + std::to_string(ms.selected) + ":" +
                          ms.chosen.value_or("nil") : std::string());
  note(obs, call_select_menu_item(ui, "pause_menu", 9));
  note(obs, call_set_focus(ui, "pause_menu", "missing_item"));
  note(obs, call_set_focus(ui, "pause_menu", "quit"));
  r = call_focused(ui, "pause_menu", &focus);
  note(obs, r, r.ok && focus ? *focus : std::string("nil"));
  note(obs, call_show_menu(ui, "pause_menu"));
  note(obs, call_hide_menu(ui, "pause_menu"));
  note(obs, call_hide_menu(ui, "pause_menu"));
  note(obs, call_select_menu_item(ui, "pause_menu", 0));

  // Lists.
  std::vector<ListItem> items = {{"auto", "Automatic"}, {"manual", "Manual"}};
  note(obs, call_set_list_items(ui, "gear_choice", items));
  note(obs, call_select_list_item(ui, "gear_choice", 1));
  r = call_selected_list_item(ui, "gear_choice", &selected);
  note(obs, r, std::to_string(selected));
  note(obs, call_select_list_item(ui, "gear_choice", 7));
  note(obs, call_selected_list_item(ui, "missing_list", &selected));
  std::vector<ListItem> one = {{"auto", "Automatic"}};
  note(obs, call_set_list_items(ui, "gear_choice", one));
  r = call_selected_list_item(ui, "gear_choice", &selected);
  note(obs, r, std::to_string(selected));
  note(obs, call_set_list_items(ui, "gear_choice", {}));
  note(obs, call_set_list_items(ui, "gear_choice", {{"a", "A"}, {"a", "B"}}));

  // Input.
  note(obs, call_is_button_pressed(ui, "cross", &down), down ? "true" : "false");
  note(obs, call_is_button_pressed(ui, "circle", &down), down ? "true" : "false");
  note(obs, call_is_button_pressed(ui, "turbo", &down));
  note(obs, call_is_button_held(ui, "r", &down), down ? "true" : "false");
  note(obs, call_is_button_held(ui, "l", &down), down ? "true" : "false");
  note(obs, call_is_button_held(ui, "turbo", &down));

  // SVG vector icons and overlays.
  const std::string svg = "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 64 64\"><circle cx=\"32\" cy=\"32\" r=\"24\"/></svg>";
  note(obs, call_register_svg(ui, SvgIconSpec{"cup_icon", svg, 64, 64}));
  note(obs, call_register_svg(ui, SvgIconSpec{"cup_icon", svg, 64, 64}));
  note(obs, call_draw_svg(ui, SvgPlacement{"slot_1", "cup_icon", 16, 16, 64, 64}));
  note(obs, call_draw_svg(ui, SvgPlacement{"slot_1", "missing_svg", 16, 16, 64, 64}));
  note(obs, call_clear_svg(ui, "slot_1"));
  note(obs, call_clear_svg(ui, "slot_1"));

  // Main-menu tile injection.
  note(obs, call_register_menu_tile(ui, MenuTileSpec{"career_hub", 1, "Career Mode", "Unified GT3-GT6", "cup_icon", ""}));
  note(obs, call_register_menu_tile(ui, MenuTileSpec{"used_lot", 2, "Used Car Dealership", "Daily deals", "", ""}));
  note(obs, call_register_menu_tile(ui, MenuTileSpec{"used_lot", 2, "Dup", "", "", ""}));
  note(obs, call_register_menu_tile(ui, MenuTileSpec{"bad_icon_tile", 2, "Bad", "", "missing_svg", ""}));
  std::vector<MenuTileSpec> tiles;
  r = call_menu_tiles(ui, 2, &tiles);
  note(obs, r, std::to_string(tiles.size()) + ":" + (tiles.empty() ? std::string{} : tiles[0].id));
  note(obs, call_remove_menu_tile(ui, "used_lot"));
  note(obs, call_remove_menu_tile(ui, "used_lot"));
  note(obs, call_remove_svg(ui, "cup_icon"));
  note(obs, call_remove_svg(ui, "cup_icon"));
  return obs;
}

int main() {
  PadStub pad;
  UiCore core(nullptr, &pad);
  LoggingUi logging(core);
  UiDouble dbl;
  dbl.set_button(PadButton::Cross, true, false);
  dbl.set_button(PadButton::R, false, true);

  const Observation live_obs = run_scenario(logging);
  const Observation dbl_obs = run_scenario(dbl);
  CHECK(live_obs == dbl_obs);
  {
    UiCore disabled_core;
    UiDouble disabled_dbl;
    const MenuSpec disabled_menu{"disabled_menu", "Disabled",
        {{"available", "Available", true}, {"locked", "Locked", false}}};
    CHECK(describe(call_define_menu(disabled_core, disabled_menu)) ==
          describe(call_define_menu(disabled_dbl, disabled_menu)));
    CHECK(describe(call_show_menu(disabled_core, "disabled_menu")) ==
          describe(call_show_menu(disabled_dbl, "disabled_menu")));
    CHECK(describe(call_select_menu_item(disabled_core, "disabled_menu", 1)) == "error:item_disabled");
    CHECK(describe(call_select_menu_item(disabled_dbl, "disabled_menu", 1)) == "error:item_disabled");
  }
  if (!(live_obs == dbl_obs)) {
    size_t n = std::min(live_obs.outcomes.size(), dbl_obs.outcomes.size());
    for (size_t i = 0; i < n; ++i) {
      if (live_obs.outcomes[i] != dbl_obs.outcomes[i]) {
        std::fprintf(stderr, "observation %zu: live=%s double=%s\n", i,
                     live_obs.outcomes[i].c_str(), dbl_obs.outcomes[i].c_str());
        break;
      }
    }
  }
  CHECK(logging.calls() == dbl.calls());
  if (!(logging.calls() == dbl.calls())) {
    size_t n = std::min(logging.calls().size(), dbl.calls().size());
    for (size_t i = 0; i < n; ++i) {
      if (!(logging.calls()[i] == dbl.calls()[i])) {
        std::fprintf(stderr, "call %zu mismatch: live=%s/%s/%s idx=%d ok=%d code=%s; double=%s/%s/%s idx=%d ok=%d code=%s\n",
                     i, logging.calls()[i].op.c_str(), logging.calls()[i].a.c_str(),
                     logging.calls()[i].b.c_str(), logging.calls()[i].index, logging.calls()[i].ok ? 1 : 0,
                     logging.calls()[i].code.c_str(), dbl.calls()[i].op.c_str(),
                     dbl.calls()[i].a.c_str(), dbl.calls()[i].b.c_str(), dbl.calls()[i].index,
                     dbl.calls()[i].ok ? 1 : 0, dbl.calls()[i].code.c_str());
        break;
      }
    }
    std::fprintf(stderr, "call counts: live=%zu double=%zu\n", logging.calls().size(), dbl.calls().size());
  }

  // Every exported native is exercised by the contract scenario.
  std::set<std::string> called;
  for (const auto& call : dbl.calls()) called.insert(call.op);
  int ui_bindings = 0;
  for (const auto& b : native_bindings()) {
    if (std::string(b.module) != "gtts:ui") continue;
    ui_bindings++;
    CHECK(called.count(b.name) == 1);
  }
  CHECK(ui_bindings == 33);
  CHECK(called.size() == 33);

  // The double's asserted call contract checks itself and detects a mismatch.
  CHECK(dbl.expect_calls(dbl.calls()).empty());
  auto tampered = dbl.calls();
  tampered[0].a = "wrong";
  CHECK(!dbl.expect_calls(tampered).empty());
  CHECK(dbl.expect_calls({}).find("expected 0 calls") != std::string::npos);

  if (g_failures) {
    std::fprintf(stderr, "gtts_ui_contract_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_ui_contract_tests: PASS (live vs double, %zu calls, 33 natives)\n", dbl.calls().size());
  return 0;
}
