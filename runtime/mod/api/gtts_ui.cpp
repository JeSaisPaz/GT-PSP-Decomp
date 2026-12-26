// gtts:ui live implementation: typed validation adapters, deterministic UI
// state model, host hook forwarding and native binding table. MIT licensed.
#include "mod/api/gtts_ui.hpp"

#include <utility>

namespace gtts {

namespace {

constexpr PadButton kPadButtons[] = {
    PadButton::Up,     PadButton::Down,   PadButton::Left,  PadButton::Right,
    PadButton::Cross,  PadButton::Circle, PadButton::Square, PadButton::Triangle,
    PadButton::Start,  PadButton::Select, PadButton::L,     PadButton::R,
};
constexpr const char* kPadButtonNames[] = {
    "up", "down", "left", "right", "cross", "circle",
    "square", "triangle", "start", "select", "l", "r",
};

bool is_lower_alnum(char c) {
  return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

bool is_blank(std::string_view text) {
  for (char c : text) {
    if (c != ' ' && c != '\t' && c != '\n' && c != '\r') return false;
  }
  return true;
}

Result validate_id(const char* field, std::string_view id) {
  if (!ui_valid_id(id)) {
    return Result::fail("invalid_id", std::string(field) + " must match [a-z0-9][a-z0-9_.-]{0,31}");
  }
  return Result::success();
}

Result validate_text(const char* field, std::string_view text) {
  if (text.empty() || is_blank(text)) {
    return Result::fail("invalid_message", std::string(field) + " must not be empty");
  }
  if (text.size() > kUiMaxTextLength) {
    return Result::fail("text_too_long", std::string(field) + " must be at most 256 characters");
  }
  return Result::success();
}

Result validate_page_spec(const PageSpec& spec) {
  Result r = validate_id("page id", spec.id);
  if (!r.ok) return r;
  r = validate_text("page title", spec.title);
  if (!r.ok) return r;
  if (spec.lines.empty() || spec.lines.size() > kUiMaxPageLines) {
    return Result::fail("invalid_page", "page must have 1 to 16 lines");
  }
  for (const auto& line : spec.lines) {
    r = validate_text("page line", line);
    if (!r.ok) return r;
  }
  return Result::success();
}

Result validate_menu_spec(const MenuSpec& spec) {
  Result r = validate_id("menu id", spec.id);
  if (!r.ok) return r;
  r = validate_text("menu title", spec.title);
  if (!r.ok) return r;
  if (spec.items.empty() || spec.items.size() > kUiMaxMenuItems) {
    return Result::fail("invalid_menu", "menu must have 1 to 32 items");
  }
  std::vector<std::string_view> ids;
  for (const auto& item : spec.items) {
    r = validate_id("menu item id", item.id);
    if (!r.ok) return r;
    r = validate_text("menu item label", item.label);
    if (!r.ok) return r;
    for (std::string_view seen : ids) {
      if (seen == item.id) {
        return Result::fail("invalid_menu", "duplicate menu item id: " + item.id);
      }
    }
    ids.push_back(item.id);
  }
  return Result::success();
}

Result validate_list_items(const std::vector<ListItem>& items) {
  if (items.empty() || items.size() > kUiMaxListItems) {
    return Result::fail("invalid_list", "list must have 1 to 32 items");
  }
  std::vector<std::string_view> ids;
  for (const auto& item : items) {
    Result r = validate_id("list item id", item.id);
    if (!r.ok) return r;
    r = validate_text("list item label", item.label);
    if (!r.ok) return r;
    for (std::string_view seen : ids) {
      if (seen == item.id) {
        return Result::fail("invalid_list", "duplicate list item id: " + item.id);
      }
    }
    ids.push_back(item.id);
  }
  return Result::success();
}

std::string_view trim_leading_ws(std::string_view s) {
  size_t i = 0;
  while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) ++i;
  return s.substr(i);
}

Result validate_svg_spec(const SvgIconSpec& spec) {
  Result r = validate_id("svg id", spec.id);
  if (!r.ok) return r;
  if (spec.svg.empty() || spec.svg.size() > kUiMaxSvgBytes) {
    return Result::fail("invalid_svg", "svg markup must be 1 to 65536 bytes");
  }
  const std::string_view trimmed = trim_leading_ws(spec.svg);
  if (!trimmed.starts_with("<svg")) {
    return Result::fail("invalid_svg", "svg markup must start with <svg");
  }
  if (spec.width < 1 || spec.width > kUiMaxSvgSide || spec.height < 1 || spec.height > kUiMaxSvgSide) {
    return Result::fail("invalid_svg", "svg dimensions must be within 1..1024");
  }
  return Result::success();
}

Result validate_svg_placement(const SvgPlacement& placement) {
  Result r = validate_id("slotId", placement.slot_id);
  if (!r.ok) return r;
  r = validate_id("iconId", placement.icon_id);
  if (!r.ok) return r;
  if (placement.x < 0 || placement.y < 0 || placement.width < 1 || placement.height < 1 ||
      placement.x + placement.width > kUiCanvasWidth || placement.y + placement.height > kUiCanvasHeight) {
    return Result::fail("invalid_placement", "svg placement must fit inside 480x272 virtual canvas");
  }
  return Result::success();
}

Result validate_menu_tile_spec(const MenuTileSpec& spec) {
  Result r = validate_id("tile id", spec.id);
  if (!r.ok) return r;
  if (spec.page < 1 || spec.page > kUiMaxMenuTilePages) {
    return Result::fail("invalid_tile", "tile page must be within 1..4");
  }
  r = validate_text("tile title", spec.title);
  if (!r.ok) return r;
  if (spec.subtitle.size() > kUiMaxTextLength) {
    return Result::fail("text_too_long", "tile subtitle must be at most 256 characters");
  }
  if (!spec.icon_id.empty()) {
    r = validate_id("iconId", spec.icon_id);
    if (!r.ok) return r;
  }
  if (!spec.target_menu_id.empty()) {
    if (!ui_valid_id(spec.target_menu_id)) {
      return Result::fail("invalid_tile", "targetMenuId must match [a-z0-9][a-z0-9_.-]{0,31}");
    }
  }
  return Result::success();
}

bool valid_page_target(const PageSpec& page, std::string_view target, int* out_index) {
  constexpr std::string_view kPrefix = "line:";
  if (target.size() <= kPrefix.size() || target.substr(0, kPrefix.size()) != kPrefix) return false;
  std::string_view digits = target.substr(kPrefix.size());
  int value = 0;
  for (char c : digits) {
    if (c < '0' || c > '9') return false;
    value = value * 10 + (c - '0');
    if (value > 4096) return false;
  }
  if (value < 0 || value >= static_cast<int>(page.lines.size())) return false;
  if (out_index) *out_index = value;
  return true;
}

bool menu_has_item(const MenuSpec& menu, std::string_view target) {
  for (const auto& item : menu.items) {
    if (item.id == target) return true;
  }
  return false;
}

}  // namespace

bool ui_valid_id(std::string_view id) {
  if (id.empty() || id.size() > kUiMaxIdLength) return false;
  if (!is_lower_alnum(id[0])) return false;
  for (size_t i = 1; i < id.size(); ++i) {
    char c = id[i];
    if (!is_lower_alnum(c) && c != '_' && c != '.' && c != '-') return false;
  }
  return true;
}

bool parse_pad_button(std::string_view name, PadButton* out) {
  for (size_t i = 0; i < sizeof(kPadButtonNames) / sizeof(kPadButtonNames[0]); ++i) {
    if (name == kPadButtonNames[i]) {
      if (out) *out = kPadButtons[i];
      return true;
    }
  }
  return false;
}

const char* pad_button_name(PadButton button) {
  for (size_t i = 0; i < sizeof(kPadButtons) / sizeof(kPadButtons[0]); ++i) {
    if (kPadButtons[i] == button) return kPadButtonNames[i];
  }
  return "unknown";
}

const char* dialog_status_name(DialogStatus status) {
  switch (status) {
    case DialogStatus::Pending: return "pending";
    case DialogStatus::Confirmed: return "confirmed";
    case DialogStatus::Cancelled: return "cancelled";
  }
  return "pending";
}

const char* ui_action_kind_name(UiActionKind kind) {
  switch (kind) {
    case UiActionKind::Select: return "select";
    case UiActionKind::Change: return "change";
    case UiActionKind::Back: return "back";
  }
  return "select";
}

// ---------------------------------------------------------------------------
// UiCore

UiCore::Page* UiCore::find_page(std::string_view id) {
  for (auto& page : pages_) {
    if (page.spec.id == id) return &page;
  }
  return nullptr;
}

const UiCore::Page* UiCore::find_page(std::string_view id) const {
  for (const auto& page : pages_) {
    if (page.spec.id == id) return &page;
  }
  return nullptr;
}

UiCore::Menu* UiCore::find_menu(std::string_view id) {
  for (auto& menu : menus_) {
    if (menu.spec.id == id) return &menu;
  }
  return nullptr;
}

const UiCore::Menu* UiCore::find_menu(std::string_view id) const {
  for (const auto& menu : menus_) {
    if (menu.spec.id == id) return &menu;
  }
  return nullptr;
}

UiCore::List* UiCore::find_list(std::string_view id) {
  for (auto& list : lists_) {
    if (list.id == id) return &list;
  }
  return nullptr;
}

const UiCore::List* UiCore::find_list(std::string_view id) const {
  for (const auto& list : lists_) {
    if (list.id == id) return &list;
  }
  return nullptr;
}

std::optional<std::string> UiCore::hud_text(std::string_view id) const {
  for (const auto& slot : hud_) {
    if (slot.id == id) return slot.text;
  }
  return std::nullopt;
}

Result UiCore::set_hud_text(std::string_view id, std::string_view text) {
  for (auto& slot : hud_) {
    if (slot.id == id) {
      slot.text = std::string(text);
      if (host_) host_->hud_text(slot.id, slot.text);
      return Result::success();
    }
  }
  hud_.push_back(UiHudSlot{std::string(id), std::string(text)});
  if (host_) host_->hud_text(hud_.back().id, hud_.back().text);
  return Result::success();
}

Result UiCore::clear_hud_text(std::string_view id) {
  for (auto it = hud_.begin(); it != hud_.end(); ++it) {
    if (it->id == id) {
      std::string removed = it->id;
      hud_.erase(it);
      if (host_) host_->hud_clear(removed);
      return Result::success();
    }
  }
  return Result::fail("unknown_hud", "unknown HUD slot: " + std::string(id));
}

Result UiCore::notify(std::string_view message) {
  notifications_.push_back(std::string(message));
  if (host_) host_->notify(notifications_.back());
  return Result::success();
}

Result UiCore::show_message(std::string_view title, std::string_view body) {
  messages_.push_back(UiMessage{std::string(title), std::string(body)});
  if (host_) host_->message(messages_.back().title, messages_.back().body);
  return Result::success();
}

Result UiCore::confirm(std::string_view title, std::string_view body,
                       std::string_view confirm_label, std::string_view cancel_label,
                       std::string* out_dialog_id) {
  int pending = 0;
  for (const auto& dialog : dialogs_) {
    if (dialog.status == DialogStatus::Pending) ++pending;
  }
  if (pending >= static_cast<int>(kUiMaxOpenDialogs)) {
    return Result::fail("dialog_limit", "at most 4 dialogs may be pending");
  }
  Dialog dialog;
  dialog.id = "dialog-" + std::to_string(next_dialog_++);
  dialog.status = DialogStatus::Pending;
  dialog.title = std::string(title);
  dialog.body = std::string(body);
  dialog.confirm_label = std::string(confirm_label);
  dialog.cancel_label = std::string(cancel_label);
  dialogs_.push_back(dialog);
  if (out_dialog_id) *out_dialog_id = dialog.id;
  if (host_) host_->confirm(dialog.id, dialog.title, dialog.body, dialog.confirm_label, dialog.cancel_label);
  return Result::success();
}

Result UiCore::dialog_result(std::string_view dialog_id, DialogResult* out) {
  for (const auto& dialog : dialogs_) {
    if (dialog.id == dialog_id) {
      if (out) *out = DialogResult{dialog.id, dialog.status};
      return Result::success();
    }
  }
  return Result::fail("unknown_dialog", "unknown dialog: " + std::string(dialog_id));
}

Result UiCore::close_dialog(std::string_view dialog_id) {
  for (auto& dialog : dialogs_) {
    if (dialog.id == dialog_id) {
      if (dialog.status == DialogStatus::Pending) dialog.status = DialogStatus::Cancelled;
      if (host_) host_->dialog_closed(dialog.id);
      return Result::success();
    }
  }
  return Result::fail("unknown_dialog", "unknown dialog: " + std::string(dialog_id));
}

Result UiCore::define_page(const PageSpec& spec) {
  if (find_page(spec.id) || find_menu(spec.id)) {
    return Result::fail("duplicate_page", "id already defined: " + spec.id);
  }
  pages_.push_back(Page{spec, false, std::nullopt});
  if (host_) host_->page_defined(spec);
  return Result::success();
}

Result UiCore::show_page(std::string_view id) {
  Page* page = find_page(id);
  if (!page) return Result::fail("unknown_page", "unknown page: " + std::string(id));
  if (!page->open) {
    page->open = true;
    page->focus.reset();
    if (host_) host_->page_shown(page->spec.id);
  }
  return Result::success();
}

Result UiCore::hide_page(std::string_view id) {
  Page* page = find_page(id);
  if (!page) return Result::fail("unknown_page", "unknown page: " + std::string(id));
  if (!page->open) return Result::fail("page_not_open", "page is not open: " + std::string(id));
  page->open = false;
  page->focus.reset();
  if (host_) host_->page_hidden(page->spec.id);
  return Result::success();
}

Result UiCore::define_menu(const MenuSpec& spec) {
  if (find_page(spec.id) || find_menu(spec.id)) {
    return Result::fail("duplicate_menu", "id already defined: " + spec.id);
  }
  Menu menu;
  menu.spec = spec;
  menus_.push_back(menu);
  if (host_) host_->menu_defined(spec);
  return Result::success();
}

Result UiCore::show_menu(std::string_view id) {
  Menu* menu = find_menu(id);
  if (!menu) return Result::fail("unknown_menu", "unknown menu: " + std::string(id));
  if (!menu->open) {
    menu->open = true;
    menu->selected = 0;
    menu->chosen.reset();
    menu->focus.reset();
    if (host_) host_->menu_shown(menu->spec.id);
  }
  return Result::success();
}

Result UiCore::hide_menu(std::string_view id) {
  Menu* menu = find_menu(id);
  if (!menu) return Result::fail("unknown_menu", "unknown menu: " + std::string(id));
  if (!menu->open) return Result::fail("menu_not_open", "menu is not open: " + std::string(id));
  menu->open = false;
  menu->focus.reset();
  if (host_) host_->menu_hidden(menu->spec.id);
  return Result::success();
}

Result UiCore::menu_state(std::string_view id, MenuState* out) {
  const Menu* menu = find_menu(id);
  if (!menu) return Result::fail("unknown_menu", "unknown menu: " + std::string(id));
  if (out) {
    out->id = menu->spec.id;
    out->title = menu->spec.title;
    out->open = menu->open;
    out->items = menu->spec.items;
    out->selected = menu->selected;
    out->chosen = menu->chosen;
  }
  return Result::success();
}

Result UiCore::select_menu_item(std::string_view id, int index) {
  Menu* menu = find_menu(id);
  if (!menu) return Result::fail("unknown_menu", "unknown menu: " + std::string(id));
  if (!menu->open) return Result::fail("menu_not_open", "menu is not open: " + std::string(id));
  if (index < 0 || index >= static_cast<int>(menu->spec.items.size())) {
    return Result::fail("index_out_of_range", "menu index out of range: " + std::to_string(index));
  }
  if (!menu->spec.items[static_cast<size_t>(index)].enabled) {
    return Result::fail("item_disabled", "menu item is disabled: " +
        menu->spec.items[static_cast<size_t>(index)].id);
  }
  const int previous = menu->selected;
  menu->selected = index;
  menu->chosen = menu->spec.items[static_cast<size_t>(index)].id;
  if (host_) host_->menu_selected(menu->spec.id, index, *menu->chosen);
  if (previous != index) invoke_actions(UiActionKind::Change, menu->spec.id, *menu->chosen, index);
  invoke_actions(UiActionKind::Select, menu->spec.id, *menu->chosen, index);
  return Result::success();
}

Result UiCore::set_focus(std::string_view container_id, std::string_view target_id) {
  Page* page = find_page(container_id);
  if (page) {
    if (!page->open) return Result::fail("page_not_open", "page is not open: " + std::string(container_id));
    if (!valid_page_target(page->spec, target_id, nullptr)) {
      return Result::fail("unknown_target", "unknown page target: " + std::string(target_id));
    }
    page->focus = std::string(target_id);
    if (host_) host_->focus_set(page->spec.id, *page->focus);
    return Result::success();
  }
  Menu* menu = find_menu(container_id);
  if (menu) {
    if (!menu->open) return Result::fail("menu_not_open", "menu is not open: " + std::string(container_id));
    if (!menu_has_item(menu->spec, target_id)) {
      return Result::fail("unknown_target", "unknown menu target: " + std::string(target_id));
    }
    menu->focus = std::string(target_id);
    if (host_) host_->focus_set(menu->spec.id, *menu->focus);
    return Result::success();
  }
  return Result::fail("unknown_container", "unknown container: " + std::string(container_id));
}

Result UiCore::focused(std::string_view container_id, std::optional<std::string>* out) {
  const Page* page = find_page(container_id);
  if (page) {
    if (out) *out = page->focus;
    return Result::success();
  }
  const Menu* menu = find_menu(container_id);
  if (menu) {
    if (out) *out = menu->focus;
    return Result::success();
  }
  return Result::fail("unknown_container", "unknown container: " + std::string(container_id));
}

Result UiCore::is_button_pressed(PadButton button, bool* out) {
  if (out) *out = pad_ ? pad_->pressed(button) : false;
  return Result::success();
}

Result UiCore::is_button_held(PadButton button, bool* out) {
  if (out) *out = pad_ ? pad_->held(button) : false;
  return Result::success();
}

Result UiCore::set_list_items(std::string_view list_id, const std::vector<ListItem>& items) {
  List* list = find_list(list_id);
  if (list) {
    list->items = items;
    if (list->selected >= static_cast<int>(list->items.size())) list->selected = 0;
  } else {
    lists_.push_back(List{std::string(list_id), items, 0});
    list = &lists_.back();
  }
  if (host_) host_->list_items(list->id, list->items);
  return Result::success();
}

Result UiCore::select_list_item(std::string_view list_id, int index) {
  List* list = find_list(list_id);
  if (!list) return Result::fail("unknown_list", "unknown list: " + std::string(list_id));
  if (index < 0 || index >= static_cast<int>(list->items.size())) {
    return Result::fail("index_out_of_range", "list index out of range: " + std::to_string(index));
  }
  const int previous = list->selected;
  list->selected = index;
  if (host_) host_->list_selected(list->id, index);
  const std::string item_id = list->items[static_cast<size_t>(index)].id;
  if (previous != index) invoke_actions(UiActionKind::Change, list->id, item_id, index);
  invoke_actions(UiActionKind::Select, list->id, item_id, index);
  return Result::success();
}

Result UiCore::selected_list_item(std::string_view list_id, int* out_index) {
  const List* list = find_list(list_id);
  if (!list) return Result::fail("unknown_list", "unknown list: " + std::string(list_id));
  if (out_index) *out_index = list->selected;
  return Result::success();
}

Result UiCore::register_action(UiActionKind kind, std::string_view container_id,
                               UiActionHandler handler, int* out_subscription) {
  if (!ui_valid_id(container_id)) {
    return Result::fail("invalid_id", "containerId must match [a-z0-9][a-z0-9_.-]{0,31}");
  }
  if (!handler) return Result::fail("invalid_handler", "handler must be callable");
  ActionEntry entry;
  entry.id = next_action_id_++;
  entry.kind = kind;
  entry.container_id = std::string(container_id);
  entry.handler = std::move(handler);
  actions_.push_back(entry);
  if (out_subscription) *out_subscription = entry.id;
  return Result::success();
}

void UiCore::invoke_actions(UiActionKind kind, std::string_view container_id,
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

Result UiCore::on_select(std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  return register_action(UiActionKind::Select, container_id, std::move(handler), out_subscription);
}

Result UiCore::on_change(std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  return register_action(UiActionKind::Change, container_id, std::move(handler), out_subscription);
}

Result UiCore::on_back(std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  return register_action(UiActionKind::Back, container_id, std::move(handler), out_subscription);
}

Result UiCore::back(std::string_view container_id) {
  if (const Page* page = find_page(container_id)) {
    if (!page->open) return Result::fail("page_not_open", "page is not open: " + std::string(container_id));
    invoke_actions(UiActionKind::Back, page->spec.id, {}, 0);
    return Result::success();
  }
  if (const Menu* menu = find_menu(container_id)) {
    if (!menu->open) return Result::fail("menu_not_open", "menu is not open: " + std::string(container_id));
    invoke_actions(UiActionKind::Back, menu->spec.id, {}, 0);
    return Result::success();
  }
  return Result::fail("unknown_container", "unknown container: " + std::string(container_id));
}

const SvgIconSpec* UiCore::find_svg(std::string_view id) const {
  for (const auto& icon : svgs_) {
    if (icon.id == id) return &icon;
  }
  return nullptr;
}

Result UiCore::register_svg(const SvgIconSpec& spec) {
  if (find_svg(spec.id)) {
    return Result::fail("duplicate_svg", "svg already registered: " + spec.id);
  }
  if (svgs_.size() >= kUiMaxSvgIcons) {
    return Result::fail("svg_limit", "at most 256 svg assets may be registered");
  }
  svgs_.push_back(spec);
  if (host_) host_->svg_registered(spec);
  return Result::success();
}

Result UiCore::remove_svg(std::string_view id) {
  for (auto it = svgs_.begin(); it != svgs_.end(); ++it) {
    if (it->id == id) {
      const std::string removed = it->id;
      svgs_.erase(it);
      for (auto slot = svg_slots_.begin(); slot != svg_slots_.end();) {
        if (slot->icon_id == removed) {
          const std::string slot_id = slot->slot_id;
          slot = svg_slots_.erase(slot);
          if (host_) host_->svg_cleared(slot_id);
        } else {
          ++slot;
        }
      }
      if (host_) host_->svg_removed(removed);
      return Result::success();
    }
  }
  return Result::fail("unknown_svg", "unknown svg: " + std::string(id));
}

Result UiCore::draw_svg(const SvgPlacement& placement) {
  if (!find_svg(placement.icon_id)) {
    return Result::fail("unknown_svg", "unknown svg: " + placement.icon_id);
  }
  for (auto& slot : svg_slots_) {
    if (slot.slot_id == placement.slot_id) {
      slot = placement;
      if (host_) host_->svg_drawn(placement);
      return Result::success();
    }
  }
  svg_slots_.push_back(placement);
  if (host_) host_->svg_drawn(placement);
  return Result::success();
}

Result UiCore::clear_svg(std::string_view slot_id) {
  for (auto it = svg_slots_.begin(); it != svg_slots_.end(); ++it) {
    if (it->slot_id == slot_id) {
      const std::string removed = it->slot_id;
      svg_slots_.erase(it);
      if (host_) host_->svg_cleared(removed);
      return Result::success();
    }
  }
  return Result::fail("unknown_svg_slot", "unknown svg slot: " + std::string(slot_id));
}

Result UiCore::register_menu_tile(const MenuTileSpec& spec) {
  for (const auto& existing : tiles_) {
    if (existing.id == spec.id) {
      return Result::fail("duplicate_tile", "tile already registered: " + spec.id);
    }
  }
  if (!spec.icon_id.empty() && !find_svg(spec.icon_id)) {
    return Result::fail("unknown_svg", "unknown svg: " + spec.icon_id);
  }
  if (tiles_.size() >= kUiMaxMenuTiles) {
    return Result::fail("tile_limit", "at most 16 custom menu tiles may be registered");
  }
  tiles_.push_back(spec);
  if (host_) host_->menu_tile_registered(spec);
  return Result::success();
}

Result UiCore::remove_menu_tile(std::string_view id) {
  for (auto it = tiles_.begin(); it != tiles_.end(); ++it) {
    if (it->id == id) {
      const std::string removed = it->id;
      tiles_.erase(it);
      if (host_) host_->menu_tile_removed(removed);
      return Result::success();
    }
  }
  return Result::fail("unknown_tile", "unknown tile: " + std::string(id));
}

Result UiCore::menu_tiles(int page, std::vector<MenuTileSpec>* out) {
  if (page < 0 || page > kUiMaxMenuTilePages) {
    return Result::fail("invalid_tile", "page filter must be within 0..4");
  }
  if (out) {
    out->clear();
    for (const auto& tile : tiles_) {
      if (page == 0 || tile.page == page) out->push_back(tile);
    }
  }
  return Result::success();
}

// ---------------------------------------------------------------------------
// Typed native adapters (stateless validation + dispatch)

Result call_set_hud_text(IUi& ui, std::string_view id, std::string_view text) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  r = validate_text("text", text);
  if (!r.ok) return r;
  return ui.set_hud_text(id, text);
}

Result call_clear_hud_text(IUi& ui, std::string_view id) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.clear_hud_text(id);
}

Result call_notify(IUi& ui, std::string_view message) {
  Result r = validate_text("message", message);
  if (!r.ok) return r;
  return ui.notify(message);
}

Result call_show_message(IUi& ui, std::string_view title, std::string_view body) {
  Result r = validate_text("title", title);
  if (!r.ok) return r;
  r = validate_text("message", body);
  if (!r.ok) return r;
  return ui.show_message(title, body);
}

Result call_confirm(IUi& ui, std::string_view title, std::string_view body,
                    std::string_view confirm_label, std::string_view cancel_label,
                    std::string* out_dialog_id) {
  Result r = validate_text("title", title);
  if (!r.ok) return r;
  r = validate_text("message", body);
  if (!r.ok) return r;
  r = validate_text("confirmLabel", confirm_label);
  if (!r.ok) return r;
  r = validate_text("cancelLabel", cancel_label);
  if (!r.ok) return r;
  return ui.confirm(title, body, confirm_label, cancel_label, out_dialog_id);
}

Result call_dialog_result(IUi& ui, std::string_view dialog_id, DialogResult* out) {
  Result r = validate_id("dialogId", dialog_id);
  if (!r.ok) return r;
  return ui.dialog_result(dialog_id, out);
}

Result call_close_dialog(IUi& ui, std::string_view dialog_id) {
  Result r = validate_id("dialogId", dialog_id);
  if (!r.ok) return r;
  return ui.close_dialog(dialog_id);
}

Result call_define_page(IUi& ui, const PageSpec& spec) {
  Result r = validate_page_spec(spec);
  if (!r.ok) return r;
  return ui.define_page(spec);
}

Result call_show_page(IUi& ui, std::string_view id) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.show_page(id);
}

Result call_hide_page(IUi& ui, std::string_view id) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.hide_page(id);
}

Result call_define_menu(IUi& ui, const MenuSpec& spec) {
  Result r = validate_menu_spec(spec);
  if (!r.ok) return r;
  return ui.define_menu(spec);
}

Result call_show_menu(IUi& ui, std::string_view id) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.show_menu(id);
}

Result call_hide_menu(IUi& ui, std::string_view id) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.hide_menu(id);
}

Result call_menu_state(IUi& ui, std::string_view id, MenuState* out) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.menu_state(id, out);
}

Result call_select_menu_item(IUi& ui, std::string_view id, int index) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.select_menu_item(id, index);
}

Result call_set_focus(IUi& ui, std::string_view container_id, std::string_view target_id) {
  Result r = validate_id("containerId", container_id);
  if (!r.ok) return r;
  return ui.set_focus(container_id, target_id);
}

Result call_focused(IUi& ui, std::string_view container_id, std::optional<std::string>* out) {
  Result r = validate_id("containerId", container_id);
  if (!r.ok) return r;
  return ui.focused(container_id, out);
}

Result call_is_button_pressed(IUi& ui, std::string_view button, bool* out) {
  PadButton parsed;
  if (!parse_pad_button(button, &parsed)) {
    return Result::fail("unknown_button", "unknown button: " + std::string(button));
  }
  return ui.is_button_pressed(parsed, out);
}

Result call_is_button_held(IUi& ui, std::string_view button, bool* out) {
  PadButton parsed;
  if (!parse_pad_button(button, &parsed)) {
    return Result::fail("unknown_button", "unknown button: " + std::string(button));
  }
  return ui.is_button_held(parsed, out);
}

Result call_set_list_items(IUi& ui, std::string_view list_id, const std::vector<ListItem>& items) {
  Result r = validate_id("listId", list_id);
  if (!r.ok) return r;
  r = validate_list_items(items);
  if (!r.ok) return r;
  return ui.set_list_items(list_id, items);
}

Result call_select_list_item(IUi& ui, std::string_view list_id, int index) {
  Result r = validate_id("listId", list_id);
  if (!r.ok) return r;
  return ui.select_list_item(list_id, index);
}

Result call_selected_list_item(IUi& ui, std::string_view list_id, int* out_index) {
  Result r = validate_id("listId", list_id);
  if (!r.ok) return r;
  return ui.selected_list_item(list_id, out_index);
}

Result call_on_select(IUi& ui, std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  Result r = validate_id("containerId", container_id);
  if (!r.ok) return r;
  if (!handler) return Result::fail("invalid_handler", "handler must be callable");
  return ui.on_select(container_id, std::move(handler), out_subscription);
}

Result call_on_change(IUi& ui, std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  Result r = validate_id("containerId", container_id);
  if (!r.ok) return r;
  if (!handler) return Result::fail("invalid_handler", "handler must be callable");
  return ui.on_change(container_id, std::move(handler), out_subscription);
}

Result call_on_back(IUi& ui, std::string_view container_id, UiActionHandler handler, int* out_subscription) {
  Result r = validate_id("containerId", container_id);
  if (!r.ok) return r;
  if (!handler) return Result::fail("invalid_handler", "handler must be callable");
  return ui.on_back(container_id, std::move(handler), out_subscription);
}

Result call_back(IUi& ui, std::string_view container_id) {
  Result r = validate_id("containerId", container_id);
  if (!r.ok) return r;
  return ui.back(container_id);
}

Result call_register_svg(IUi& ui, const SvgIconSpec& spec) {
  Result r = validate_svg_spec(spec);
  if (!r.ok) return r;
  return ui.register_svg(spec);
}

Result call_remove_svg(IUi& ui, std::string_view id) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.remove_svg(id);
}

Result call_draw_svg(IUi& ui, const SvgPlacement& placement) {
  Result r = validate_svg_placement(placement);
  if (!r.ok) return r;
  return ui.draw_svg(placement);
}

Result call_clear_svg(IUi& ui, std::string_view slot_id) {
  Result r = validate_id("slotId", slot_id);
  if (!r.ok) return r;
  return ui.clear_svg(slot_id);
}

Result call_register_menu_tile(IUi& ui, const MenuTileSpec& spec) {
  Result r = validate_menu_tile_spec(spec);
  if (!r.ok) return r;
  return ui.register_menu_tile(spec);
}

Result call_remove_menu_tile(IUi& ui, std::string_view id) {
  Result r = validate_id("id", id);
  if (!r.ok) return r;
  return ui.remove_menu_tile(id);
}

Result call_menu_tiles(IUi& ui, int page, std::vector<MenuTileSpec>* out) {
  if (page < 0 || page > kUiMaxMenuTilePages) {
    return Result::fail("invalid_tile", "page filter must be within 0..4");
  }
  return ui.menu_tiles(page, out);
}

}  // namespace gtts
