// gtts:ui standalone test double: fixture semantics plus an asserted call
// contract. Kept in sync with UiCore by runtime/mod/tests/gtts_ui_contract_tests.
#include "mod/api/gtts_ui.hpp"

namespace gtts {

namespace {

bool double_page_target(const std::vector<std::string>& lines, std::string_view target) {
  constexpr std::string_view kPrefix = "line:";
  if (target.size() <= kPrefix.size() || target.substr(0, kPrefix.size()) != kPrefix) return false;
  std::string_view digits = target.substr(kPrefix.size());
  int value = 0;
  for (char c : digits) {
    if (c < '0' || c > '9') return false;
    value = value * 10 + (c - '0');
    if (value > 4096) return false;
  }
  return value >= 0 && value < static_cast<int>(lines.size());
}

bool double_menu_has_item(const std::vector<MenuItem>& items, std::string_view id) {
  for (const auto& item : items) {
    if (item.id == id) return true;
  }
  return false;
}

}  // namespace

void UiDouble::set_button(PadButton button, bool pressed, bool held) {
  const size_t index = static_cast<size_t>(button);
  if (index < 12) {
    pressed_[index] = pressed;
    held_[index] = held;
  }
}

UiDouble::Page* UiDouble::find_page(std::string_view id) {
  for (auto& page : pages_) {
    if (page.spec.id == id) return &page;
  }
  return nullptr;
}

const UiDouble::Page* UiDouble::find_page(std::string_view id) const {
  for (const auto& page : pages_) {
    if (page.spec.id == id) return &page;
  }
  return nullptr;
}

UiDouble::Menu* UiDouble::find_menu(std::string_view id) {
  for (auto& menu : menus_) {
    if (menu.spec.id == id) return &menu;
  }
  return nullptr;
}

const UiDouble::Menu* UiDouble::find_menu(std::string_view id) const {
  for (const auto& menu : menus_) {
    if (menu.spec.id == id) return &menu;
  }
  return nullptr;
}

UiDouble::List* UiDouble::find_list(std::string_view id) {
  for (auto& list : lists_) {
    if (list.id == id) return &list;
  }
  return nullptr;
}

const UiDouble::List* UiDouble::find_list(std::string_view id) const {
  for (const auto& list : lists_) {
    if (list.id == id) return &list;
  }
  return nullptr;
}

Result UiDouble::succeed(const char* op, std::string_view a, std::string_view b, int index) {
  calls_.push_back(UiCallRecord{op, std::string(a), std::string(b), index, true, {}});
  return Result::success();
}

Result UiDouble::fail(const char* op, std::string_view a, std::string_view b, int index,
                      std::string code, std::string message) {
  calls_.push_back(UiCallRecord{op, std::string(a), std::string(b), index, false, code});
  return Result::fail(std::move(code), std::move(message));
}

std::string UiDouble::expect_calls(const std::vector<UiCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + "/" + expected[i].a +
             "/" + expected[i].b + " idx=" + std::to_string(expected[i].index) +
             " ok=" + (expected[i].ok ? "1" : "0") + " code=" + expected[i].code +
             ", got " + calls_[i].op + "/" + calls_[i].a + "/" + calls_[i].b +
             " idx=" + std::to_string(calls_[i].index) + " ok=" + (calls_[i].ok ? "1" : "0") +
             " code=" + calls_[i].code;
    }
  }
  return {};
}

Result UiDouble::set_hud_text(std::string_view id, std::string_view text) {
  for (auto& slot : hud_) {
    if (slot.first == id) {
      slot.second = std::string(text);
      return succeed("setHudText", id, text);
    }
  }
  hud_.push_back({std::string(id), std::string(text)});
  return succeed("setHudText", id, text);
}

Result UiDouble::clear_hud_text(std::string_view id) {
  for (auto it = hud_.begin(); it != hud_.end(); ++it) {
    if (it->first == id) {
      hud_.erase(it);
      return succeed("clearHudText", id);
    }
  }
  return fail("clearHudText", id, {}, 0, "unknown_hud", "unknown HUD slot: " + std::string(id));
}

Result UiDouble::notify(std::string_view message) {
  notifications_.push_back(std::string(message));
  return succeed("notify", message);
}

Result UiDouble::show_message(std::string_view title, std::string_view body) {
  messages_.push_back(UiMessage{std::string(title), std::string(body)});
  return succeed("showMessage", title, body);
}

Result UiDouble::confirm(std::string_view title, std::string_view body,
                         std::string_view confirm_label, std::string_view cancel_label,
                         std::string* out_dialog_id) {
  int pending = 0;
  for (const auto& dialog : dialogs_) {
    if (dialog.status == DialogStatus::Pending) ++pending;
  }
  if (pending >= static_cast<int>(kUiMaxOpenDialogs)) {
    return fail("confirm", title, body, 0, "dialog_limit", "at most 4 dialogs may be pending");
  }
  Dialog dialog;
  dialog.id = "dialog-" + std::to_string(next_dialog_++);
  dialog.status = DialogStatus::Pending;
  dialogs_.push_back(dialog);
  if (out_dialog_id) *out_dialog_id = dialog.id;
  return succeed("confirm", title, body, 0);
}

Result UiDouble::dialog_result(std::string_view dialog_id, DialogResult* out) {
  for (const auto& dialog : dialogs_) {
    if (dialog.id == dialog_id) {
      if (out) *out = DialogResult{dialog.id, dialog.status};
      return succeed("dialogResult", dialog_id, dialog_status_name(dialog.status));
    }
  }
  return fail("dialogResult", dialog_id, {}, 0, "unknown_dialog", "unknown dialog: " + std::string(dialog_id));
}

Result UiDouble::close_dialog(std::string_view dialog_id) {
  for (auto& dialog : dialogs_) {
    if (dialog.id == dialog_id) {
      if (dialog.status == DialogStatus::Pending) dialog.status = DialogStatus::Cancelled;
      return succeed("closeDialog", dialog_id, dialog_status_name(dialog.status));
    }
  }
  return fail("closeDialog", dialog_id, {}, 0, "unknown_dialog", "unknown dialog: " + std::string(dialog_id));
}

Result UiDouble::define_page(const PageSpec& spec) {
  if (find_page(spec.id) || find_menu(spec.id)) {
    return fail("definePage", spec.id, spec.title, 0, "duplicate_page", "id already defined: " + spec.id);
  }
  pages_.push_back(Page{spec, false, std::nullopt});
  return succeed("definePage", spec.id, spec.title, static_cast<int>(spec.lines.size()));
}

Result UiDouble::show_page(std::string_view id) {
  Page* page = find_page(id);
  if (!page) return fail("showPage", id, {}, 0, "unknown_page", "unknown page: " + std::string(id));
  if (!page->open) {
    page->open = true;
    page->focus.reset();
  }
  return succeed("showPage", id);
}

Result UiDouble::hide_page(std::string_view id) {
  Page* page = find_page(id);
  if (!page) return fail("hidePage", id, {}, 0, "unknown_page", "unknown page: " + std::string(id));
  if (!page->open) {
    return fail("hidePage", id, {}, 0, "page_not_open", "page is not open: " + std::string(id));
  }
  page->open = false;
  page->focus.reset();
  return succeed("hidePage", id);
}

Result UiDouble::define_menu(const MenuSpec& spec) {
  if (find_page(spec.id) || find_menu(spec.id)) {
    return fail("defineMenu", spec.id, spec.title, 0, "duplicate_menu", "id already defined: " + spec.id);
  }
  Menu menu;
  menu.spec = spec;
  menus_.push_back(menu);
  return succeed("defineMenu", spec.id, spec.title, static_cast<int>(spec.items.size()));
}

Result UiDouble::show_menu(std::string_view id) {
  Menu* menu = find_menu(id);
  if (!menu) return fail("showMenu", id, {}, 0, "unknown_menu", "unknown menu: " + std::string(id));
  if (!menu->open) {
    menu->open = true;
    menu->selected = 0;
    menu->chosen.reset();
    menu->focus.reset();
  }
  return succeed("showMenu", id);
}

Result UiDouble::hide_menu(std::string_view id) {
  Menu* menu = find_menu(id);
  if (!menu) return fail("hideMenu", id, {}, 0, "unknown_menu", "unknown menu: " + std::string(id));
  if (!menu->open) {
    return fail("hideMenu", id, {}, 0, "menu_not_open", "menu is not open: " + std::string(id));
  }
  menu->open = false;
  menu->focus.reset();
  return succeed("hideMenu", id);
}

Result UiDouble::menu_state(std::string_view id, MenuState* out) {
  const Menu* menu = find_menu(id);
  if (!menu) return fail("menuState", id, {}, 0, "unknown_menu", "unknown menu: " + std::string(id));
  const std::string chosen = menu->chosen.value_or("");
  if (out) {
    out->id = menu->spec.id;
    out->title = menu->spec.title;
    out->open = menu->open;
    out->items = menu->spec.items;
    out->selected = menu->selected;
    out->chosen = menu->chosen;
  }
  return succeed("menuState", id, chosen, menu->selected);
}

Result UiDouble::select_menu_item(std::string_view id, int index) {
  Menu* menu = find_menu(id);
  if (!menu) return fail("selectMenuItem", id, {}, index, "unknown_menu", "unknown menu: " + std::string(id));
  if (!menu->open) {
    return fail("selectMenuItem", id, {}, index, "menu_not_open", "menu is not open: " + std::string(id));
  }
  if (index < 0 || index >= static_cast<int>(menu->spec.items.size())) {
    return fail("selectMenuItem", id, {}, index, "index_out_of_range",
                "menu index out of range: " + std::to_string(index));
  }
  if (!menu->spec.items[static_cast<size_t>(index)].enabled) {
    return fail("selectMenuItem", id, {}, index, "item_disabled",
                "menu item is disabled: " + menu->spec.items[static_cast<size_t>(index)].id);
  }
  const int previous = menu->selected;
  menu->selected = index;
  menu->chosen = menu->spec.items[static_cast<size_t>(index)].id;
  if (previous != index) invoke_actions(UiActionKind::Change, menu->spec.id, *menu->chosen, index);
  invoke_actions(UiActionKind::Select, menu->spec.id, *menu->chosen, index);
  return succeed("selectMenuItem", id, *menu->chosen, index);
}

Result UiDouble::set_focus(std::string_view container_id, std::string_view target_id) {
  Page* page = find_page(container_id);
  if (page) {
    if (!page->open) {
      return fail("setFocus", container_id, target_id, 0, "page_not_open",
                  "page is not open: " + std::string(container_id));
    }
    if (!double_page_target(page->spec.lines, target_id)) {
      return fail("setFocus", container_id, target_id, 0, "unknown_target",
                  "unknown page target: " + std::string(target_id));
    }
    page->focus = std::string(target_id);
    return succeed("setFocus", container_id, target_id);
  }
  Menu* menu = find_menu(container_id);
  if (menu) {
    if (!menu->open) {
      return fail("setFocus", container_id, target_id, 0, "menu_not_open",
                  "menu is not open: " + std::string(container_id));
    }
    if (!double_menu_has_item(menu->spec.items, target_id)) {
      return fail("setFocus", container_id, target_id, 0, "unknown_target",
                  "unknown menu target: " + std::string(target_id));
    }
    menu->focus = std::string(target_id);
    return succeed("setFocus", container_id, target_id);
  }
  return fail("setFocus", container_id, target_id, 0, "unknown_container",
              "unknown container: " + std::string(container_id));
}

Result UiDouble::focused(std::string_view container_id, std::optional<std::string>* out) {
  const Page* page = find_page(container_id);
  if (page) {
    if (out) *out = page->focus;
    return succeed("focused", container_id, page->focus.value_or(""));
  }
  const Menu* menu = find_menu(container_id);
  if (menu) {
    if (out) *out = menu->focus;
    return succeed("focused", container_id, menu->focus.value_or(""));
  }
  return fail("focused", container_id, {}, 0, "unknown_container",
              "unknown container: " + std::string(container_id));
}

Result UiDouble::is_button_pressed(PadButton button, bool* out) {
  const size_t index = static_cast<size_t>(button);
  const bool value = index < 12 ? pressed_[index] : false;
  if (out) *out = value;
  return succeed("isButtonPressed", pad_button_name(button), value ? "true" : "false");
}

Result UiDouble::is_button_held(PadButton button, bool* out) {
  const size_t index = static_cast<size_t>(button);
  const bool value = index < 12 ? held_[index] : false;
  if (out) *out = value;
  return succeed("isButtonHeld", pad_button_name(button), value ? "true" : "false");
}

Result UiDouble::set_list_items(std::string_view list_id, const std::vector<ListItem>& items) {
  List* list = find_list(list_id);
  if (list) {
    list->items = items;
    if (list->selected >= static_cast<int>(list->items.size())) list->selected = 0;
  } else {
    lists_.push_back(List{std::string(list_id), items, 0});
    list = &lists_.back();
  }
  return succeed("setListItems", list_id, {}, static_cast<int>(list->items.size()));
}

Result UiDouble::select_list_item(std::string_view list_id, int index) {
  List* list = find_list(list_id);
  if (!list) {
    return fail("selectListItem", list_id, {}, index, "unknown_list", "unknown list: " + std::string(list_id));
  }
  if (index < 0 || index >= static_cast<int>(list->items.size())) {
    return fail("selectListItem", list_id, {}, index, "index_out_of_range",
                "list index out of range: " + std::to_string(index));
  }
  const int previous = list->selected;
  list->selected = index;
  const std::string item_id = list->items[static_cast<size_t>(index)].id;
  if (previous != index) invoke_actions(UiActionKind::Change, list->id, item_id, index);
  invoke_actions(UiActionKind::Select, list->id, item_id, index);
  return succeed("selectListItem", list_id, {}, index);
}

Result UiDouble::selected_list_item(std::string_view list_id, int* out_index) {
  const List* list = find_list(list_id);
  if (!list) {
    return fail("selectedListItem", list_id, {}, 0, "unknown_list", "unknown list: " + std::string(list_id));
  }
  if (out_index) *out_index = list->selected;
  return succeed("selectedListItem", list_id, {}, list->selected);
}

Result UiDouble::register_action(UiActionKind kind, std::string_view container_id,
                                 UiActionHandler handler, int* out_subscription) {
  if (!ui_valid_id(container_id)) {
    return fail("onSelect", container_id, {}, 0, "invalid_id",
                "containerId must match [a-z0-9][a-z0-9_.-]{0,31}");
  }
  if (!handler) {
    return fail("onSelect", container_id, {}, 0, "invalid_handler", "handler must be callable");
  }
  ActionEntry entry;
  entry.id = next_action_id_++;
  entry.kind = kind;
  entry.container_id = std::string(container_id);
  entry.handler = std::move(handler);
  actions_.push_back(entry);
  if (out_subscription) *out_subscription = entry.id;
  const char* op = kind == UiActionKind::Select ? "onSelect" : (kind == UiActionKind::Change ? "onChange" : "onBack");
  return succeed(op, container_id, {}, entry.id);
}

void UiDouble::invoke_actions(UiActionKind kind, std::string_view container_id,
                              std::string_view item_id, int index) {
  const std::vector<ActionEntry> snapshot = actions_;
  for (const auto& entry : snapshot) {
    if (entry.kind != kind || entry.container_id != container_id) continue;
    const UiAction action{kind, std::string(container_id), std::string(item_id), index};
    const Result result = entry.handler ? entry.handler(action)
                                         : Result::fail("invalid_handler", "handler was cleared");
    if (!result.ok) {
      action_errors_.push_back(UiActionError{
          entry.id, kind, entry.container_id,
          result.code.empty() ? "handler_error" : result.code,
          result.message.empty() ? "handler returned an error result" : result.message,
      });
    }
  }
}

Result UiDouble::on_select(std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  return register_action(UiActionKind::Select, container_id, std::move(handler), out_subscription);
}

Result UiDouble::on_change(std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  return register_action(UiActionKind::Change, container_id, std::move(handler), out_subscription);
}

Result UiDouble::on_back(std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  return register_action(UiActionKind::Back, container_id, std::move(handler), out_subscription);
}

Result UiDouble::back(std::string_view container_id) {
  if (const Page* page = find_page(container_id)) {
    if (!page->open) return fail("back", container_id, {}, 0, "page_not_open", "page is not open: " + std::string(container_id));
    invoke_actions(UiActionKind::Back, page->spec.id, {}, 0);
    return succeed("back", container_id);
  }
  if (const Menu* menu = find_menu(container_id)) {
    if (!menu->open) return fail("back", container_id, {}, 0, "menu_not_open", "menu is not open: " + std::string(container_id));
    invoke_actions(UiActionKind::Back, menu->spec.id, {}, 0);
    return succeed("back", container_id);
  }
  return fail("back", container_id, {}, 0, "unknown_container", "unknown container: " + std::string(container_id));
}

const SvgIconSpec* UiDouble::find_svg(std::string_view id) const {
  for (const auto& icon : svgs_) {
    if (icon.id == id) return &icon;
  }
  return nullptr;
}

Result UiDouble::register_svg(const SvgIconSpec& spec) {
  if (find_svg(spec.id)) {
    return fail("registerSvg", spec.id, {}, 0, "duplicate_svg", "svg already registered: " + spec.id);
  }
  if (svgs_.size() >= kUiMaxSvgIcons) {
    return fail("registerSvg", spec.id, {}, 0, "svg_limit", "at most 256 svg assets may be registered");
  }
  svgs_.push_back(spec);
  return succeed("registerSvg", spec.id);
}

Result UiDouble::remove_svg(std::string_view id) {
  for (auto it = svgs_.begin(); it != svgs_.end(); ++it) {
    if (it->id == id) {
      const std::string removed = it->id;
      svgs_.erase(it);
      for (auto slot = svg_slots_.begin(); slot != svg_slots_.end();) {
        if (slot->icon_id == removed) slot = svg_slots_.erase(slot);
        else ++slot;
      }
      return succeed("removeSvg", removed);
    }
  }
  return fail("removeSvg", id, {}, 0, "unknown_svg", "unknown svg: " + std::string(id));
}

Result UiDouble::draw_svg(const SvgPlacement& placement) {
  if (!find_svg(placement.icon_id)) {
    return fail("drawSvg", placement.slot_id, placement.icon_id, 0, "unknown_svg", "unknown svg: " + placement.icon_id);
  }
  for (auto& slot : svg_slots_) {
    if (slot.slot_id == placement.slot_id) {
      slot = placement;
      return succeed("drawSvg", placement.slot_id, placement.icon_id);
    }
  }
  svg_slots_.push_back(placement);
  return succeed("drawSvg", placement.slot_id, placement.icon_id);
}

Result UiDouble::clear_svg(std::string_view slot_id) {
  for (auto it = svg_slots_.begin(); it != svg_slots_.end(); ++it) {
    if (it->slot_id == slot_id) {
      svg_slots_.erase(it);
      return succeed("clearSvg", slot_id);
    }
  }
  return fail("clearSvg", slot_id, {}, 0, "unknown_svg_slot", "unknown svg slot: " + std::string(slot_id));
}

Result UiDouble::register_menu_tile(const MenuTileSpec& spec) {
  for (const auto& existing : tiles_) {
    if (existing.id == spec.id) {
      return fail("registerMenuTile", spec.id, {}, spec.page, "duplicate_tile", "tile already registered: " + spec.id);
    }
  }
  if (!spec.icon_id.empty() && !find_svg(spec.icon_id)) {
    return fail("registerMenuTile", spec.id, spec.icon_id, spec.page, "unknown_svg", "unknown svg: " + spec.icon_id);
  }
  if (tiles_.size() >= kUiMaxMenuTiles) {
    return fail("registerMenuTile", spec.id, {}, spec.page, "tile_limit", "at most 16 custom menu tiles may be registered");
  }
  tiles_.push_back(spec);
  return succeed("registerMenuTile", spec.id, spec.title, spec.page);
}

Result UiDouble::remove_menu_tile(std::string_view id) {
  for (auto it = tiles_.begin(); it != tiles_.end(); ++it) {
    if (it->id == id) {
      tiles_.erase(it);
      return succeed("removeMenuTile", id);
    }
  }
  return fail("removeMenuTile", id, {}, 0, "unknown_tile", "unknown tile: " + std::string(id));
}

Result UiDouble::menu_tiles(int page, std::vector<MenuTileSpec>* out) {
  if (page < 0 || page > kUiMaxMenuTilePages) {
    return fail("menuTiles", {}, {}, page, "invalid_tile", "page filter must be within 0..4");
  }
  if (out) {
    out->clear();
    for (const auto& tile : tiles_) {
      if (page == 0 || tile.page == page) out->push_back(tile);
    }
  }
  return succeed("menuTiles", {}, {}, page);
}

}  // namespace gtts
