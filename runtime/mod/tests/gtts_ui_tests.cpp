// gtts:ui runtime tests: validation, HUD/dialog/page/menu/focus/list/input
// semantics, host forwarding, determinism, bindings and public API hygiene.
#include <cstdio>
#include <fstream>
#include <sstream>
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

struct HostSpy final : IUiHost {
  std::vector<std::string> trace;
  void hud_text(const std::string& id, const std::string& text) override {
    trace.push_back("hud:" + id + "=" + text);
  }
  void hud_clear(const std::string& id) override { trace.push_back("hud_clear:" + id); }
  void notify(const std::string& message) override { trace.push_back("notify:" + message); }
  void message(const std::string& title, const std::string& body) override {
    trace.push_back("message:" + title + "|" + body);
  }
  void confirm(const std::string& id, const std::string& title, const std::string& body,
               const std::string& confirm_label, const std::string& cancel_label) override {
    trace.push_back("confirm:" + id + ":" + title + "|" + body + "|" + confirm_label + "|" + cancel_label);
  }
  void dialog_closed(const std::string& id) override { trace.push_back("dialog_closed:" + id); }
  void page_defined(const PageSpec& spec) override { trace.push_back("page_defined:" + spec.id); }
  void page_shown(const std::string& id) override { trace.push_back("page_shown:" + id); }
  void page_hidden(const std::string& id) override { trace.push_back("page_hidden:" + id); }
  void menu_defined(const MenuSpec& spec) override { trace.push_back("menu_defined:" + spec.id); }
  void menu_shown(const std::string& id) override { trace.push_back("menu_shown:" + id); }
  void menu_hidden(const std::string& id) override { trace.push_back("menu_hidden:" + id); }
  void menu_selected(const std::string& id, int index, const std::string& item_id) override {
    trace.push_back("menu_selected:" + id + ":" + std::to_string(index) + ":" + item_id);
  }
  void focus_set(const std::string& container_id, const std::string& target_id) override {
    trace.push_back("focus_set:" + container_id + ":" + target_id);
  }
  void list_items(const std::string& list_id, const std::vector<ListItem>& items) override {
    trace.push_back("list_items:" + list_id + ":" + std::to_string(items.size()));
  }
  void list_selected(const std::string& list_id, int index) override {
    trace.push_back("list_selected:" + list_id + ":" + std::to_string(index));
  }
  void svg_registered(const SvgIconSpec& spec) override { trace.push_back("svg_registered:" + spec.id); }
  void svg_removed(const std::string& id) override { trace.push_back("svg_removed:" + id); }
  void svg_drawn(const SvgPlacement& p) override { trace.push_back("svg_drawn:" + p.slot_id + ":" + p.icon_id); }
  void svg_cleared(const std::string& slot_id) override { trace.push_back("svg_cleared:" + slot_id); }
  void menu_tile_registered(const MenuTileSpec& spec) override {
    trace.push_back("tile_registered:" + spec.id + ":" + std::to_string(spec.page));
  }
  void menu_tile_removed(const std::string& id) override { trace.push_back("tile_removed:" + id); }
};

struct PadStub final : IPadInput {
  bool down[12] = {};
  bool edges[12] = {};
  bool pressed(PadButton button) const override { return edges[static_cast<size_t>(button)]; }
  bool held(PadButton button) const override { return down[static_cast<size_t>(button)]; }
};

static std::string describe(const Result& r) {
  return r.ok ? "ok" : "error:" + r.code;
}

static std::string read_file(const std::string& path) {
  std::ifstream in(path);
  std::stringstream buffer;
  buffer << in.rdbuf();
  return buffer.str();
}

static std::string module_block(const std::string& text, const std::string& id) {
  const std::string marker = "\"id\": \"" + id + "\"";
  const size_t start = text.find(marker);
  if (start == std::string::npos) return {};
  const size_t next = text.find("\"id\": \"gtts:", start + marker.size());
  return text.substr(start, next == std::string::npos ? std::string::npos : next - start);
}

static std::string declare_block(const std::string& text, const std::string& id) {
  const std::string marker = "declare module \"" + id + "\"";
  const size_t start = text.find(marker);
  if (start == std::string::npos) return {};
  const size_t next = text.find("declare module \"", start + marker.size());
  return text.substr(start, next == std::string::npos ? std::string::npos : next - start);
}

static PageSpec page_two_lines() {
  return PageSpec{"help_page", "Help", {"Line one", "Line two"}};
}

static MenuSpec pause_menu() {
  return MenuSpec{"pause_menu", "Paused", {{"resume", "Resume", true}, {"quit", "Quit", true}}};
}

int main() {
  // Bindings and generated API hygiene.
  std::vector<NativeBinding> bindings;
  for (const auto& b : native_bindings()) {
    if (std::string(b.module) == "gtts:ui") bindings.push_back(b);
  }
  CHECK(bindings.size() == 33);
  std::string ui_decl = declare_block(read_file(std::string(GT_REPO_ROOT) + "/api/gtts.d.ts"), "gtts:ui");
  CHECK(!ui_decl.empty());
  CHECK(ui_decl.find("AdhocGame") == std::string::npos);
  CHECK(ui_decl.find("AdhocVal") == std::string::npos);
  CHECK(ui_decl.find("HObject") == std::string::npos);
  CHECK(ui_decl.find("gtts:unsafe") == std::string::npos);
  CHECK(ui_decl.find("any") == std::string::npos);
  std::string registry = read_file(std::string(GT_REPO_ROOT) + "/api/gtts-registry.json");
  std::string ui_reg = module_block(registry, "gtts:ui");
  CHECK(!ui_reg.empty());
  CHECK(ui_reg.find("\"unsafe\": false") != std::string::npos);
  CHECK(ui_reg.find("\"permissions\": []") != std::string::npos);
  for (const auto& b : bindings) {
    CHECK(std::string(b.module) == "gtts:ui");
    CHECK(std::string(b.native_id) == std::string("gtts_ui_") + b.name);
    CHECK(registry.find(b.native_id) != std::string::npos);
    CHECK(ui_decl.find(std::string("export function ") + b.name + "(") != std::string::npos);
  }
  int registered = 0;
  register_gtts_natives([&](const NativeBinding& b) {
    if (std::string(b.module) == "gtts:ui") registered++;
  });
  CHECK(registered == 33);

  // Id and button parsing.
  CHECK(ui_valid_id("lap_time"));
  CHECK(ui_valid_id("dialog-1"));
  CHECK(ui_valid_id("a"));
  CHECK(!ui_valid_id(""));
  CHECK(!ui_valid_id("Bad"));
  CHECK(!ui_valid_id("bad id"));
  CHECK(!ui_valid_id(std::string(33, 'a')));
  for (const char* name : {"up", "down", "left", "right", "cross", "circle", "square", "triangle", "start", "select", "l", "r"}) {
    PadButton parsed;
    CHECK(parse_pad_button(name, &parsed));
    CHECK(std::string(pad_button_name(parsed)) == name);
  }
  CHECK(!parse_pad_button("turbo", nullptr));
  CHECK(std::string(dialog_status_name(DialogStatus::Pending)) == "pending");
  CHECK(std::string(dialog_status_name(DialogStatus::Confirmed)) == "confirmed");
  CHECK(std::string(dialog_status_name(DialogStatus::Cancelled)) == "cancelled");

  // No-mod baseline: a fresh core has no state and touches no host.
  HostSpy spy;
  UiCore core(&spy);
  CHECK(core.hud_slots().empty());
  CHECK(core.notifications().empty());
  CHECK(core.messages().empty());
  CHECK(spy.trace.empty());

  // HUD text validation and ordering.
  CHECK(describe(call_set_hud_text(core, "", "x")) == "error:invalid_id");
  CHECK(describe(call_set_hud_text(core, "Bad", "x")) == "error:invalid_id");
  CHECK(describe(call_set_hud_text(core, "gear", "")) == "error:invalid_message");
  CHECK(describe(call_set_hud_text(core, "gear", "  ")) == "error:invalid_message");
  CHECK(describe(call_set_hud_text(core, "gear", std::string(257, 'x'))) == "error:text_too_long");
  CHECK(call_set_hud_text(core, "lap_time", "00:00.000").ok);
  CHECK(call_set_hud_text(core, "gear", "3").ok);
  CHECK(call_set_hud_text(core, "lap_time", "00:01.000").ok);  // in-place update keeps order
  CHECK(core.hud_slots().size() == 2);
  CHECK(core.hud_slots()[0].id == "lap_time" && core.hud_slots()[0].text == "00:01.000");
  CHECK(core.hud_text("gear").value_or("") == "3");
  CHECK(describe(call_clear_hud_text(core, "missing_slot")) == "error:unknown_hud");
  CHECK(call_clear_hud_text(core, "lap_time").ok);
  CHECK(!core.hud_text("lap_time").has_value());
  CHECK(describe(call_clear_hud_text(core, "lap_time")) == "error:unknown_hud");

  // Notifications and messages.
  CHECK(describe(call_notify(core, "   ")) == "error:invalid_message");
  CHECK(describe(call_notify(core, std::string(257, 'n'))) == "error:text_too_long");
  CHECK(call_notify(core, "Race started").ok);
  CHECK(core.notifications().size() == 1 && core.notifications()[0] == "Race started");
  CHECK(describe(call_show_message(core, "", "body")) == "error:invalid_message");
  CHECK(describe(call_show_message(core, "Title", "")) == "error:invalid_message");
  CHECK(call_show_message(core, "Saved", "Progress saved").ok);
  CHECK(core.messages().size() == 1 && core.messages()[0].title == "Saved");
  CHECK(spy.trace.back() == "message:Saved|Progress saved");

  // Confirm dialogs: ids, status, close, limit.
  std::string dialog_id;
  CHECK(describe(call_confirm(core, "", "body", "Yes", "No", &dialog_id)) == "error:invalid_message");
  CHECK(describe(call_confirm(core, "Title", "body", "", "No", &dialog_id)) == "error:invalid_message");
  CHECK(describe(call_confirm(core, "Title", "body", "Yes", std::string(257, 'c'), &dialog_id)) == "error:text_too_long");
  CHECK(call_confirm(core, "Quit", "Return to the menu?", "Yes", "No", &dialog_id).ok);
  CHECK(dialog_id == "dialog-1");
  DialogResult dr;
  CHECK(call_dialog_result(core, dialog_id, &dr).ok);
  CHECK(dr.id == dialog_id && dr.status == DialogStatus::Pending);
  CHECK(describe(call_dialog_result(core, "missing_dialog", &dr)) == "error:unknown_dialog");
  CHECK(call_close_dialog(core, dialog_id).ok);
  CHECK(call_dialog_result(core, dialog_id, &dr).ok && dr.status == DialogStatus::Cancelled);
  CHECK(call_close_dialog(core, dialog_id).ok);  // resolved outcome kept
  CHECK(call_dialog_result(core, dialog_id, &dr).ok && dr.status == DialogStatus::Cancelled);
  CHECK(describe(call_close_dialog(core, "missing_dialog")) == "error:unknown_dialog");
  CHECK(describe(call_dialog_result(core, "Bad", &dr)) == "error:invalid_id");
  UiCore dialog_core;
  std::string ids[5];
  for (int i = 0; i < 4; ++i) CHECK(call_confirm(dialog_core, "T", "M", "Y", "N", &ids[i]).ok);
  CHECK(describe(call_confirm(dialog_core, "T", "M", "Y", "N", &ids[4])) == "error:dialog_limit");
  CHECK(call_close_dialog(dialog_core, ids[0]).ok);
  CHECK(call_confirm(dialog_core, "T", "M", "Y", "N", &ids[4]).ok);  // closing frees a slot
  CHECK(ids[4] == "dialog-5");

  // Pages: validation, duplicates, open/close, focus clearing.
  PageSpec bad_page = page_two_lines();
  bad_page.id = "";
  CHECK(describe(call_define_page(core, bad_page)) == "error:invalid_id");
  bad_page = page_two_lines();
  bad_page.title = "";
  CHECK(describe(call_define_page(core, bad_page)) == "error:invalid_message");
  bad_page = page_two_lines();
  bad_page.lines.clear();
  CHECK(describe(call_define_page(core, bad_page)) == "error:invalid_page");
  bad_page = page_two_lines();
  bad_page.lines.assign(17, "line");
  CHECK(describe(call_define_page(core, bad_page)) == "error:invalid_page");
  bad_page = page_two_lines();
  bad_page.lines[0] = " ";
  CHECK(describe(call_define_page(core, bad_page)) == "error:invalid_message");
  bad_page = page_two_lines();
  bad_page.lines[0] = std::string(257, 'l');
  CHECK(describe(call_define_page(core, bad_page)) == "error:text_too_long");
  CHECK(call_define_page(core, page_two_lines()).ok);
  CHECK(describe(call_define_page(core, page_two_lines())) == "error:duplicate_page");
  CHECK(describe(call_show_page(core, "missing_page")) == "error:unknown_page");
  CHECK(call_show_page(core, "help_page").ok);
  CHECK(call_show_page(core, "help_page").ok);  // idempotent
  CHECK(describe(call_hide_page(core, "missing_page")) == "error:unknown_page");
  CHECK(describe(call_set_focus(core, "missing_container", "line:0")) == "error:unknown_container");
  CHECK(call_set_focus(core, "help_page", "line:1").ok);
  std::optional<std::string> focus;
  CHECK(call_focused(core, "help_page", &focus).ok && focus.has_value() && *focus == "line:1");
  CHECK(describe(call_set_focus(core, "help_page", "line:9")) == "error:unknown_target");
  CHECK(describe(call_set_focus(core, "help_page", "line:")) == "error:unknown_target");
  CHECK(describe(call_set_focus(core, "help_page", "x")) == "error:unknown_target");
  CHECK(describe(call_focused(core, "missing_container", &focus)) == "error:unknown_container");
  CHECK(call_hide_page(core, "help_page").ok);
  CHECK(call_focused(core, "help_page", &focus).ok && !focus.has_value());
  CHECK(describe(call_hide_page(core, "help_page")) == "error:page_not_open");
  CHECK(describe(call_set_focus(core, "help_page", "line:0")) == "error:page_not_open");

  // Menus: validation, state transitions, selection, focus, namespace sharing.
  MenuSpec bad_menu = pause_menu();
  bad_menu.id = "";
  CHECK(describe(call_define_menu(core, bad_menu)) == "error:invalid_id");
  bad_menu = pause_menu();
  bad_menu.items.clear();
  CHECK(describe(call_define_menu(core, bad_menu)) == "error:invalid_menu");
  bad_menu = pause_menu();
  bad_menu.items.assign(33, MenuItem{"x", "X", true});
  CHECK(describe(call_define_menu(core, bad_menu)) == "error:invalid_menu");
  bad_menu = pause_menu();
  bad_menu.items[1].id = "resume";
  CHECK(describe(call_define_menu(core, bad_menu)) == "error:invalid_menu");
  bad_menu = pause_menu();
  bad_menu.items[0].label = "";
  CHECK(describe(call_define_menu(core, bad_menu)) == "error:invalid_message");
  bad_menu = pause_menu();
  bad_menu.items[0].id = "Bad";
  CHECK(describe(call_define_menu(core, bad_menu)) == "error:invalid_id");
  CHECK(call_define_menu(core, pause_menu()).ok);
  CHECK(describe(call_define_menu(core, pause_menu())) == "error:duplicate_menu");
  PageSpec clashing = page_two_lines();
  clashing.id = "pause_menu";
  CHECK(describe(call_define_page(core, clashing)) == "error:duplicate_page");
  MenuSpec clashing_menu = pause_menu();
  clashing_menu.id = "help_page";
  CHECK(describe(call_define_menu(core, clashing_menu)) == "error:duplicate_menu");
  CHECK(describe(call_show_menu(core, "missing_menu")) == "error:unknown_menu");
  MenuState ms;
  CHECK(describe(call_menu_state(core, "missing_menu", &ms)) == "error:unknown_menu");
  CHECK(describe(call_select_menu_item(core, "pause_menu", 0)) == "error:menu_not_open");
  CHECK(call_show_menu(core, "pause_menu").ok);
  CHECK(call_menu_state(core, "pause_menu", &ms).ok);
  CHECK(ms.id == "pause_menu" && ms.title == "Paused" && ms.open && ms.items.size() == 2);
  CHECK(ms.selected == 0 && !ms.chosen.has_value());
  CHECK(describe(call_select_menu_item(core, "pause_menu", 5)) == "error:index_out_of_range");
  CHECK(describe(call_select_menu_item(core, "pause_menu", -1)) == "error:index_out_of_range");
  CHECK(call_select_menu_item(core, "pause_menu", 1).ok);
  CHECK(call_menu_state(core, "pause_menu", &ms).ok && ms.selected == 1 && ms.chosen.value_or("") == "quit");
  CHECK(describe(call_set_focus(core, "pause_menu", "missing_item")) == "error:unknown_target");
  CHECK(call_set_focus(core, "pause_menu", "quit").ok);
  CHECK(call_focused(core, "pause_menu", &focus).ok && focus.value_or("") == "quit");
  CHECK(call_show_menu(core, "pause_menu").ok);  // already open keeps selection/chosen
  CHECK(call_menu_state(core, "pause_menu", &ms).ok && ms.selected == 1 && ms.chosen.value_or("") == "quit");
  CHECK(call_hide_menu(core, "pause_menu").ok);
  CHECK(call_menu_state(core, "pause_menu", &ms).ok && !ms.open && ms.selected == 1);
  CHECK(call_focused(core, "pause_menu", &focus).ok && !focus.has_value());
  CHECK(describe(call_hide_menu(core, "pause_menu")) == "error:menu_not_open");
  CHECK(describe(call_select_menu_item(core, "pause_menu", 0)) == "error:menu_not_open");
  CHECK(describe(call_set_focus(core, "pause_menu", "resume")) == "error:menu_not_open");
  CHECK(call_show_menu(core, "pause_menu").ok);
  CHECK(call_menu_state(core, "pause_menu", &ms).ok && ms.selected == 0 && !ms.chosen.has_value());
  CHECK(call_define_menu(core, MenuSpec{"disabled_menu", "Disabled",
      {{"available", "Available", true}, {"locked", "Locked", false}}}).ok);
  CHECK(call_show_menu(core, "disabled_menu").ok);
  CHECK(describe(call_select_menu_item(core, "disabled_menu", 1)) == "error:item_disabled");
  CHECK(call_menu_state(core, "disabled_menu", &ms).ok && ms.selected == 0 && !ms.chosen.has_value());
  CHECK(call_select_menu_item(core, "disabled_menu", 0).ok);

  // Lists: create/replace, selection preservation and errors.
  const std::vector<ListItem> two_items = {{"auto", "Automatic"}, {"manual", "Manual"}};
  CHECK(describe(call_set_list_items(core, "", two_items)) == "error:invalid_id");
  CHECK(describe(call_set_list_items(core, "gear_choice", {})) == "error:invalid_list");
  CHECK(describe(call_set_list_items(core, "gear_choice", {{"a", "A"}, {"a", "B"}})) == "error:invalid_list");
  CHECK(describe(call_set_list_items(core, "gear_choice", {{"a", ""}})) == "error:invalid_message");
  CHECK(describe(call_set_list_items(core, "gear_choice", {{"Bad", "A"}})) == "error:invalid_id");
  CHECK(describe(call_select_list_item(core, "missing_list", 0)) == "error:unknown_list");
  CHECK(describe(call_selected_list_item(core, "missing_list", nullptr)) == "error:unknown_list");
  CHECK(call_set_list_items(core, "gear_choice", two_items).ok);
  int selected = -1;
  CHECK(call_selected_list_item(core, "gear_choice", &selected).ok && selected == 0);
  CHECK(call_select_list_item(core, "gear_choice", 1).ok);
  CHECK(call_selected_list_item(core, "gear_choice", &selected).ok && selected == 1);
  CHECK(describe(call_select_list_item(core, "gear_choice", 7)) == "error:index_out_of_range");
  CHECK(describe(call_select_list_item(core, "gear_choice", -1)) == "error:index_out_of_range");
  CHECK(call_set_list_items(core, "gear_choice", {{"auto", "Automatic"}}).ok);  // shrinks: reset to 0
  CHECK(call_selected_list_item(core, "gear_choice", &selected).ok && selected == 0);
  CHECK(call_set_list_items(core, "gear_choice", two_items).ok);
  CHECK(call_select_list_item(core, "gear_choice", 1).ok);
  CHECK(call_set_list_items(core, "gear_choice", {{"auto", "Automatic"}, {"manual", "Manual"}, {"tiptronic", "Tiptronic"}}).ok);
  CHECK(call_selected_list_item(core, "gear_choice", &selected).ok && selected == 1);

  // Input: headless pad source and button validation.
  PadStub pad;
  pad.edges[static_cast<size_t>(PadButton::Cross)] = true;
  pad.down[static_cast<size_t>(PadButton::R)] = true;
  core.set_pad_input(&pad);
  bool down = false;
  CHECK(call_is_button_pressed(core, "cross", &down).ok && down);
  CHECK(call_is_button_pressed(core, "circle", &down).ok && !down);
  CHECK(call_is_button_held(core, "r", &down).ok && down);
  CHECK(call_is_button_held(core, "l", &down).ok && !down);
  CHECK(describe(call_is_button_pressed(core, "turbo", &down)) == "error:unknown_button");
  CHECK(describe(call_is_button_held(core, "turbo", &down)) == "error:unknown_button");
  core.set_pad_input(nullptr);
  CHECK(call_is_button_pressed(core, "cross", &down).ok && !down);

  // SVG vector icons and overlays.
  const std::string kCupSvg = "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 64 64\"><circle cx=\"32\" cy=\"32\" r=\"28\"/></svg>";
  CHECK(describe(call_register_svg(core, SvgIconSpec{"", kCupSvg, 64, 64})) == "error:invalid_id");
  CHECK(describe(call_register_svg(core, SvgIconSpec{"bad_markup", "not svg", 64, 64})) == "error:invalid_svg");
  CHECK(describe(call_register_svg(core, SvgIconSpec{"bad_dim", kCupSvg, 0, 64})) == "error:invalid_svg");
  CHECK(call_register_svg(core, SvgIconSpec{"sunday_cup", kCupSvg, 64, 64}).ok);
  CHECK(describe(call_register_svg(core, SvgIconSpec{"sunday_cup", kCupSvg, 64, 64})) == "error:duplicate_svg");
  CHECK(describe(call_draw_svg(core, SvgPlacement{"slot_a", "missing", 0, 0, 64, 64})) == "error:unknown_svg");
  CHECK(describe(call_draw_svg(core, SvgPlacement{"slot_a", "sunday_cup", 450, 0, 64, 64})) == "error:invalid_placement");
  CHECK(call_draw_svg(core, SvgPlacement{"slot_a", "sunday_cup", 16, 16, 64, 64}).ok);
  CHECK(call_draw_svg(core, SvgPlacement{"slot_a", "sunday_cup", 24, 24, 64, 64}).ok);  // updates in place
  CHECK(core.svg_slots().size() == 1 && core.svg_slots()[0].x == 24);
  CHECK(call_clear_svg(core, "slot_a").ok);
  CHECK(describe(call_clear_svg(core, "slot_a")) == "error:unknown_svg_slot");
  CHECK(call_draw_svg(core, SvgPlacement{"slot_b", "sunday_cup", 10, 10, 32, 32}).ok);
  CHECK(call_remove_svg(core, "sunday_cup").ok);
  CHECK(core.svgs().empty() && core.svg_slots().empty());
  CHECK(describe(call_remove_svg(core, "sunday_cup")) == "error:unknown_svg");

  // Main-menu tile injection (GTTopRoot pages 1..4).
  CHECK(call_register_svg(core, SvgIconSpec{"used_icon", kCupSvg, 64, 64}).ok);
  CHECK(describe(call_register_menu_tile(core, MenuTileSpec{"t0", 0, "Bad", "", "", ""})) == "error:invalid_tile");
  CHECK(describe(call_register_menu_tile(core, MenuTileSpec{"t1", 2, "", "", "", ""})) == "error:invalid_message");
  CHECK(describe(call_register_menu_tile(core, MenuTileSpec{"t2", 2, "Used", "", "no_svg", ""})) == "error:unknown_svg");
  CHECK(call_register_menu_tile(core, MenuTileSpec{"career_mode", 1, "Career Mode", "GT3-GT6 events", "", "pause_menu"}).ok);
  CHECK(call_register_menu_tile(core, MenuTileSpec{"used_dealer", 2, "Used Car Dealership", "Daily rotating stock", "used_icon", ""}).ok);
  CHECK(describe(call_register_menu_tile(core, MenuTileSpec{"used_dealer", 2, "Dup", "", "", ""})) == "error:duplicate_tile");
  std::vector<MenuTileSpec> tiles;
  CHECK(call_menu_tiles(core, 0, &tiles).ok && tiles.size() == 2);
  CHECK(call_menu_tiles(core, 2, &tiles).ok && tiles.size() == 1 && tiles[0].id == "used_dealer");
  CHECK(describe(call_menu_tiles(core, 5, &tiles)) == "error:invalid_tile");
  CHECK(call_remove_menu_tile(core, "used_dealer").ok);
  CHECK(describe(call_remove_menu_tile(core, "used_dealer")) == "error:unknown_tile");

  // Host forwarding trace (tail) matches the changes requested.
  bool saw_menu_shown = false, saw_list_selected = false, saw_focus = false;
  bool saw_svg_reg = false, saw_tile_reg = false;
  for (const auto& entry : spy.trace) {
    if (entry == "menu_shown:pause_menu") saw_menu_shown = true;
    if (entry == "list_selected:gear_choice:1") saw_list_selected = true;
    if (entry == "focus_set:help_page:line:1") saw_focus = true;
    if (entry == "svg_registered:sunday_cup") saw_svg_reg = true;
    if (entry == "tile_registered:used_dealer:2") saw_tile_reg = true;
  }
  CHECK(saw_menu_shown && saw_list_selected && saw_focus && saw_svg_reg && saw_tile_reg);

  // Determinism: two fresh cores produce the same host trace for the same calls.
  HostSpy spy_a, spy_b;
  UiCore a(&spy_a), b(&spy_b);
  for (UiCore* c : {&a, &b}) {
    CHECK(call_set_hud_text(*c, "gear", "3").ok);
    CHECK(call_define_page(*c, page_two_lines()).ok);
    CHECK(call_show_page(*c, "help_page").ok);
    CHECK(call_set_focus(*c, "help_page", "line:0").ok);
    CHECK(call_define_menu(*c, pause_menu()).ok);
    CHECK(call_show_menu(*c, "pause_menu").ok);
  }
  CHECK(spy_a.trace == spy_b.trace);
  CHECK(spy_a.trace.size() == 6);

  if (g_failures) {
    std::fprintf(stderr, "gtts_ui_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_ui_tests: PASS (33 functions, validation/state/host/determinism)\n");
  return 0;
}
