// gtts:ui internal runtime interface (high-level UI state, hosting adapter,
// live core and test double). MIT licensed. No game classes appear here; the
// runtime's live UI adapter implements IUiHost over game objects.
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gtts {

// gtts:ui -------------------------------------------------------------------
constexpr size_t kUiMaxIdLength = 32;
constexpr size_t kUiMaxTextLength = 256;
constexpr size_t kUiMaxPageLines = 16;
constexpr size_t kUiMaxMenuItems = 32;
constexpr size_t kUiMaxListItems = 32;
constexpr size_t kUiMaxOpenDialogs = 4;
constexpr size_t kUiMaxSvgBytes = 65536;
constexpr size_t kUiMaxSvgIcons = 256;
constexpr int kUiMaxSvgSide = 1024;
constexpr int kUiCanvasWidth = 480;
constexpr int kUiCanvasHeight = 272;
constexpr size_t kUiMaxMenuTiles = 16;
constexpr int kUiMaxMenuTilePages = 4;

bool ui_valid_id(std::string_view id);

struct PageSpec {
  std::string id;
  std::string title;
  std::vector<std::string> lines;
  bool operator==(const PageSpec&) const = default;
};

struct MenuItem {
  std::string id;
  std::string label;
  bool enabled = true;
  bool operator==(const MenuItem&) const = default;
};

struct MenuSpec {
  std::string id;
  std::string title;
  std::vector<MenuItem> items;
  bool operator==(const MenuSpec&) const = default;
};

struct MenuState {
  std::string id;
  std::string title;
  bool open = false;
  std::vector<MenuItem> items;
  int selected = 0;
  std::optional<std::string> chosen;
  bool operator==(const MenuState&) const = default;
};

struct ListItem {
  std::string id;
  std::string label;
  bool operator==(const ListItem&) const = default;
};

struct SvgIconSpec {
  std::string id;
  std::string svg;
  int width = 0;
  int height = 0;
  bool operator==(const SvgIconSpec&) const = default;
};

struct SvgPlacement {
  std::string slot_id;
  std::string icon_id;
  int x = 0;
  int y = 0;
  int width = 0;
  int height = 0;
  bool operator==(const SvgPlacement&) const = default;
};

struct MenuTileSpec {
  std::string id;
  int page = 1;
  std::string title;
  std::string subtitle;
  std::string icon_id;
  std::string target_menu_id;
  bool operator==(const MenuTileSpec&) const = default;
};

enum class DialogStatus { Pending, Confirmed, Cancelled };

struct DialogResult {
  std::string id;
  DialogStatus status = DialogStatus::Pending;
  bool operator==(const DialogResult&) const = default;
};

enum class PadButton {
  Up, Down, Left, Right, Cross, Circle, Square, Triangle, Start, Select, L, R,
};

enum class UiActionKind { Select, Change, Back };
const char* ui_action_kind_name(UiActionKind kind);

struct UiAction {
  UiActionKind kind = UiActionKind::Select;
  std::string container_id;
  std::string item_id;
  int index = 0;
  bool operator==(const UiAction&) const = default;
};

using UiActionHandler = std::function<Result(const UiAction&)>;

struct UiActionError {
  int subscription_id = 0;
  UiActionKind kind = UiActionKind::Select;
  std::string container_id;
  std::string code;
  std::string message;
  bool operator==(const UiActionError&) const = default;
};

bool parse_pad_button(std::string_view name, PadButton* out);
const char* pad_button_name(PadButton button);
const char* dialog_status_name(DialogStatus status);

// Pad source for isButtonPressed/isButtonHeld. Headless runs supply the
// deterministic scripted input plan; the live adapter reads the game pad.
class IPadInput {
 public:
  virtual ~IPadInput() = default;
  virtual bool pressed(PadButton button) const = 0;
  virtual bool held(PadButton button) const = 0;
};

// Live UI adapter seam. The runtime's game-object adapter forwards these
// changes to the game's HUD/page/widget layer; headless tests use a recorder.
class IUiHost {
 public:
  virtual ~IUiHost() = default;
  virtual void hud_text(const std::string& id, const std::string& text) = 0;
  virtual void hud_clear(const std::string& id) = 0;
  virtual void notify(const std::string& message) = 0;
  virtual void message(const std::string& title, const std::string& body) = 0;
  virtual void confirm(const std::string& id, const std::string& title, const std::string& body,
                       const std::string& confirm_label, const std::string& cancel_label) = 0;
  virtual void dialog_closed(const std::string& id) = 0;
  virtual void page_defined(const PageSpec& spec) = 0;
  virtual void page_shown(const std::string& id) = 0;
  virtual void page_hidden(const std::string& id) = 0;
  virtual void menu_defined(const MenuSpec& spec) = 0;
  virtual void menu_shown(const std::string& id) = 0;
  virtual void menu_hidden(const std::string& id) = 0;
  virtual void menu_selected(const std::string& id, int index, const std::string& item_id) = 0;
  virtual void focus_set(const std::string& container_id, const std::string& target_id) = 0;
  virtual void list_items(const std::string& list_id, const std::vector<ListItem>& items) = 0;
  virtual void list_selected(const std::string& list_id, int index) = 0;
  virtual void svg_registered(const SvgIconSpec& spec) { (void)spec; }
  virtual void svg_removed(const std::string& id) { (void)id; }
  virtual void svg_drawn(const SvgPlacement& placement) { (void)placement; }
  virtual void svg_cleared(const std::string& slot_id) { (void)slot_id; }
  virtual void menu_tile_registered(const MenuTileSpec& spec) { (void)spec; }
  virtual void menu_tile_removed(const std::string& id) { (void)id; }
};

class IUi {
 public:
  virtual ~IUi() = default;
  virtual Result set_hud_text(std::string_view id, std::string_view text) = 0;
  virtual Result clear_hud_text(std::string_view id) = 0;
  virtual Result notify(std::string_view message) = 0;
  virtual Result show_message(std::string_view title, std::string_view body) = 0;
  virtual Result confirm(std::string_view title, std::string_view body,
                         std::string_view confirm_label, std::string_view cancel_label,
                         std::string* out_dialog_id) = 0;
  virtual Result dialog_result(std::string_view dialog_id, DialogResult* out) = 0;
  virtual Result close_dialog(std::string_view dialog_id) = 0;
  virtual Result define_page(const PageSpec& spec) = 0;
  virtual Result show_page(std::string_view id) = 0;
  virtual Result hide_page(std::string_view id) = 0;
  virtual Result define_menu(const MenuSpec& spec) = 0;
  virtual Result show_menu(std::string_view id) = 0;
  virtual Result hide_menu(std::string_view id) = 0;
  virtual Result menu_state(std::string_view id, MenuState* out) = 0;
  virtual Result select_menu_item(std::string_view id, int index) = 0;
  virtual Result set_focus(std::string_view container_id, std::string_view target_id) = 0;
  virtual Result focused(std::string_view container_id, std::optional<std::string>* out) = 0;
  virtual Result is_button_pressed(PadButton button, bool* out) = 0;
  virtual Result is_button_held(PadButton button, bool* out) = 0;
  virtual Result set_list_items(std::string_view list_id, const std::vector<ListItem>& items) = 0;
  virtual Result select_list_item(std::string_view list_id, int index) = 0;
  virtual Result selected_list_item(std::string_view list_id, int* out_index) = 0;
  virtual Result on_select(std::string_view container_id, UiActionHandler handler, int* out_subscription) = 0;
  virtual Result on_change(std::string_view container_id, UiActionHandler handler, int* out_subscription) = 0;
  virtual Result on_back(std::string_view container_id, UiActionHandler handler, int* out_subscription) = 0;
  virtual Result back(std::string_view container_id) = 0;
  virtual Result register_svg(const SvgIconSpec& spec) = 0;
  virtual Result remove_svg(std::string_view id) = 0;
  virtual Result draw_svg(const SvgPlacement& placement) = 0;
  virtual Result clear_svg(std::string_view slot_id) = 0;
  virtual Result register_menu_tile(const MenuTileSpec& spec) = 0;
  virtual Result remove_menu_tile(std::string_view id) = 0;
  virtual Result menu_tiles(int page, std::vector<MenuTileSpec>* out) = 0;
};

// Typed native adapters: parse/validate raw arguments (validation is part of
// the module contract, shared by live and double), then call the IUi state
// machine. Runtime native wrappers parse ABI values into these calls.
Result call_set_hud_text(IUi& ui, std::string_view id, std::string_view text);
Result call_clear_hud_text(IUi& ui, std::string_view id);
Result call_notify(IUi& ui, std::string_view message);
Result call_show_message(IUi& ui, std::string_view title, std::string_view body);
Result call_confirm(IUi& ui, std::string_view title, std::string_view body,
                    std::string_view confirm_label, std::string_view cancel_label,
                    std::string* out_dialog_id);
Result call_dialog_result(IUi& ui, std::string_view dialog_id, DialogResult* out);
Result call_close_dialog(IUi& ui, std::string_view dialog_id);
Result call_define_page(IUi& ui, const PageSpec& spec);
Result call_show_page(IUi& ui, std::string_view id);
Result call_hide_page(IUi& ui, std::string_view id);
Result call_define_menu(IUi& ui, const MenuSpec& spec);
Result call_show_menu(IUi& ui, std::string_view id);
Result call_hide_menu(IUi& ui, std::string_view id);
Result call_menu_state(IUi& ui, std::string_view id, MenuState* out);
Result call_select_menu_item(IUi& ui, std::string_view id, int index);
Result call_set_focus(IUi& ui, std::string_view container_id, std::string_view target_id);
Result call_focused(IUi& ui, std::string_view container_id, std::optional<std::string>* out);
Result call_is_button_pressed(IUi& ui, std::string_view button, bool* out);
Result call_is_button_held(IUi& ui, std::string_view button, bool* out);
Result call_set_list_items(IUi& ui, std::string_view list_id, const std::vector<ListItem>& items);
Result call_select_list_item(IUi& ui, std::string_view list_id, int index);
Result call_selected_list_item(IUi& ui, std::string_view list_id, int* out_index);
Result call_on_select(IUi& ui, std::string_view container_id, UiActionHandler handler, int* out_subscription);
Result call_on_change(IUi& ui, std::string_view container_id, UiActionHandler handler, int* out_subscription);
Result call_on_back(IUi& ui, std::string_view container_id, UiActionHandler handler, int* out_subscription);
Result call_back(IUi& ui, std::string_view container_id);
Result call_register_svg(IUi& ui, const SvgIconSpec& spec);
Result call_remove_svg(IUi& ui, std::string_view id);
Result call_draw_svg(IUi& ui, const SvgPlacement& placement);
Result call_clear_svg(IUi& ui, std::string_view slot_id);
Result call_register_menu_tile(IUi& ui, const MenuTileSpec& spec);
Result call_remove_menu_tile(IUi& ui, std::string_view id);
Result call_menu_tiles(IUi& ui, int page, std::vector<MenuTileSpec>* out);

// Live deterministic desktop/HUD state model. The runtime attaches the live
// IUiHost adapter and IPadInput source; headless runs attach recorders.
struct UiHudSlot {
  std::string id;
  std::string text;
  bool operator==(const UiHudSlot&) const = default;
};

struct UiMessage {
  std::string title;
  std::string body;
  bool operator==(const UiMessage&) const = default;
};

class UiCore final : public IUi {
 public:
  explicit UiCore(IUiHost* host = nullptr, const IPadInput* pad = nullptr)
      : host_(host), pad_(pad) {}
  void set_host(IUiHost* host) { host_ = host; }
  void set_pad_input(const IPadInput* pad) { pad_ = pad; }

  Result set_hud_text(std::string_view id, std::string_view text) override;
  Result clear_hud_text(std::string_view id) override;
  Result notify(std::string_view message) override;
  Result show_message(std::string_view title, std::string_view body) override;
  Result confirm(std::string_view title, std::string_view body,
                 std::string_view confirm_label, std::string_view cancel_label,
                 std::string* out_dialog_id) override;
  Result dialog_result(std::string_view dialog_id, DialogResult* out) override;
  Result close_dialog(std::string_view dialog_id) override;
  Result define_page(const PageSpec& spec) override;
  Result show_page(std::string_view id) override;
  Result hide_page(std::string_view id) override;
  Result define_menu(const MenuSpec& spec) override;
  Result show_menu(std::string_view id) override;
  Result hide_menu(std::string_view id) override;
  Result menu_state(std::string_view id, MenuState* out) override;
  Result select_menu_item(std::string_view id, int index) override;
  Result set_focus(std::string_view container_id, std::string_view target_id) override;
  Result focused(std::string_view container_id, std::optional<std::string>* out) override;
  Result is_button_pressed(PadButton button, bool* out) override;
  Result is_button_held(PadButton button, bool* out) override;
  Result set_list_items(std::string_view list_id, const std::vector<ListItem>& items) override;
   Result select_list_item(std::string_view list_id, int index) override;
  Result selected_list_item(std::string_view list_id, int* out_index) override;
  Result on_select(std::string_view container_id, UiActionHandler handler, int* out_subscription) override;
  Result on_change(std::string_view container_id, UiActionHandler handler, int* out_subscription) override;
  Result on_back(std::string_view container_id, UiActionHandler handler, int* out_subscription) override;
  Result back(std::string_view container_id) override;
  Result register_svg(const SvgIconSpec& spec) override;
  Result remove_svg(std::string_view id) override;
  Result draw_svg(const SvgPlacement& placement) override;
  Result clear_svg(std::string_view slot_id) override;
  Result register_menu_tile(const MenuTileSpec& spec) override;
  Result remove_menu_tile(std::string_view id) override;
  Result menu_tiles(int page, std::vector<MenuTileSpec>* out) override;

  // Deterministic state accessors for headless assertions and state export.
  const std::vector<UiHudSlot>& hud_slots() const { return hud_; }
  std::optional<std::string> hud_text(std::string_view id) const;
  const std::vector<std::string>& notifications() const { return notifications_; }
  const std::vector<UiMessage>& messages() const { return messages_; }
  const std::vector<UiActionError>& action_errors() const { return action_errors_; }
  const std::vector<SvgIconSpec>& svgs() const { return svgs_; }
  const std::vector<SvgPlacement>& svg_slots() const { return svg_slots_; }
  const std::vector<MenuTileSpec>& tiles() const { return tiles_; }

 private:
  struct ActionEntry {
    int id = 0;
    UiActionKind kind = UiActionKind::Select;
    std::string container_id;
    UiActionHandler handler;
  };
  Result register_action(UiActionKind kind, std::string_view container_id, UiActionHandler handler, int* out_subscription);
  void invoke_actions(UiActionKind kind, std::string_view container_id, std::string_view item_id, int index);
  struct Dialog {
    std::string id;
    DialogStatus status = DialogStatus::Pending;
    std::string title;
    std::string body;
    std::string confirm_label;
    std::string cancel_label;
  };
  struct Page {
    PageSpec spec;
    bool open = false;
    std::optional<std::string> focus;
  };
  struct Menu {
    MenuSpec spec;
    bool open = false;
    int selected = 0;
    std::optional<std::string> chosen;
    std::optional<std::string> focus;
  };
  struct List {
    std::string id;
    std::vector<ListItem> items;
    int selected = 0;
  };
  Page* find_page(std::string_view id);
  const Page* find_page(std::string_view id) const;
  Menu* find_menu(std::string_view id);
  const Menu* find_menu(std::string_view id) const;
  List* find_list(std::string_view id);
  const List* find_list(std::string_view id) const;
  const SvgIconSpec* find_svg(std::string_view id) const;

  IUiHost* host_ = nullptr;
  const IPadInput* pad_ = nullptr;
  std::vector<UiHudSlot> hud_;
  std::vector<std::string> notifications_;
  std::vector<UiMessage> messages_;
  std::vector<Dialog> dialogs_;
  int next_dialog_ = 1;
  std::vector<Page> pages_;
  std::vector<Menu> menus_;
  std::vector<List> lists_;
  std::vector<ActionEntry> actions_;
  int next_action_id_ = 1;
  std::vector<UiActionError> action_errors_;
  std::vector<SvgIconSpec> svgs_;
  std::vector<SvgPlacement> svg_slots_;
  std::vector<MenuTileSpec> tiles_;
};

// Per-module test double with fixture semantics and an asserted call contract.
struct UiCallRecord {
  std::string op;
  std::string a;
  std::string b;
  int index = 0;
  bool ok = true;
  std::string code;
  bool operator==(const UiCallRecord&) const = default;
};

class UiDouble final : public IUi {
 public:
  UiDouble() = default;
  void set_button(PadButton button, bool pressed, bool held);

  Result set_hud_text(std::string_view id, std::string_view text) override;
  Result clear_hud_text(std::string_view id) override;
  Result notify(std::string_view message) override;
  Result show_message(std::string_view title, std::string_view body) override;
  Result confirm(std::string_view title, std::string_view body,
                 std::string_view confirm_label, std::string_view cancel_label,
                 std::string* out_dialog_id) override;
  Result dialog_result(std::string_view dialog_id, DialogResult* out) override;
  Result close_dialog(std::string_view dialog_id) override;
  Result define_page(const PageSpec& spec) override;
  Result show_page(std::string_view id) override;
  Result hide_page(std::string_view id) override;
  Result define_menu(const MenuSpec& spec) override;
  Result show_menu(std::string_view id) override;
  Result hide_menu(std::string_view id) override;
  Result menu_state(std::string_view id, MenuState* out) override;
  Result select_menu_item(std::string_view id, int index) override;
  Result set_focus(std::string_view container_id, std::string_view target_id) override;
  Result focused(std::string_view container_id, std::optional<std::string>* out) override;
  Result is_button_pressed(PadButton button, bool* out) override;
  Result is_button_held(PadButton button, bool* out) override;
  Result set_list_items(std::string_view list_id, const std::vector<ListItem>& items) override;
  Result select_list_item(std::string_view list_id, int index) override;
  Result selected_list_item(std::string_view list_id, int* out_index) override;
  Result on_select(std::string_view container_id, UiActionHandler handler, int* out_subscription) override;
  Result on_change(std::string_view container_id, UiActionHandler handler, int* out_subscription) override;
  Result on_back(std::string_view container_id, UiActionHandler handler, int* out_subscription) override;
  Result back(std::string_view container_id) override;
  Result register_svg(const SvgIconSpec& spec) override;
  Result remove_svg(std::string_view id) override;
  Result draw_svg(const SvgPlacement& placement) override;
  Result clear_svg(std::string_view slot_id) override;
  Result register_menu_tile(const MenuTileSpec& spec) override;
  Result remove_menu_tile(std::string_view id) override;
  Result menu_tiles(int page, std::vector<MenuTileSpec>* out) override;
  const std::vector<UiActionError>& action_errors() const { return action_errors_; }

  const std::vector<UiCallRecord>& calls() const { return calls_; }
  // Returns "" when calls == expected, otherwise a description of the first diff.
  std::string expect_calls(const std::vector<UiCallRecord>& expected) const;

 private:
  Result fail(const char* op, std::string_view a, std::string_view b, int index,
              std::string code, std::string message);
  Result succeed(const char* op, std::string_view a = {}, std::string_view b = {},
                 int index = 0);

  struct Page { PageSpec spec; bool open = false; std::optional<std::string> focus; };
  struct Menu {
    MenuSpec spec;
    bool open = false;
    int selected = 0;
    std::optional<std::string> chosen;
    std::optional<std::string> focus;
  };
  struct Dialog { std::string id; DialogStatus status = DialogStatus::Pending; };
  struct List { std::string id; std::vector<ListItem> items; int selected = 0; };
  struct ActionEntry {
    int id = 0;
    UiActionKind kind = UiActionKind::Select;
    std::string container_id;
    UiActionHandler handler;
  };
  Result register_action(UiActionKind kind, std::string_view container_id, UiActionHandler handler, int* out_subscription);
  void invoke_actions(UiActionKind kind, std::string_view container_id, std::string_view item_id, int index);

  Page* find_page(std::string_view id);
  const Page* find_page(std::string_view id) const;
  Menu* find_menu(std::string_view id);
  const Menu* find_menu(std::string_view id) const;
  List* find_list(std::string_view id);
  const List* find_list(std::string_view id) const;
  const SvgIconSpec* find_svg(std::string_view id) const;

  std::vector<std::pair<std::string, std::string>> hud_;
  std::vector<std::string> notifications_;
  std::vector<UiMessage> messages_;
  std::vector<Dialog> dialogs_;
  int next_dialog_ = 1;
  std::vector<Page> pages_;
  std::vector<Menu> menus_;
  std::vector<List> lists_;
  std::vector<ActionEntry> actions_;
  int next_action_id_ = 1;
  std::vector<UiActionError> action_errors_;
  std::vector<SvgIconSpec> svgs_;
  std::vector<SvgPlacement> svg_slots_;
  std::vector<MenuTileSpec> tiles_;
  bool pressed_[12] = {};
  bool held_[12] = {};
  std::vector<UiCallRecord> calls_;
};

}  // namespace gtts
