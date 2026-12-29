// The pages of gtts:ui (page_model.hpp), their questions, the texts of the mods and the PC's keyboard in a field.
#include "mod/api/gtts_host.hpp"
#include "mod/menu_mouse.hpp"
#include "mod/menu_pages.hpp"
#include "mod/mod_texts.hpp"
#include "mod/page_files.hpp"
#include "mod/page_model.hpp"
#include "mod/text_entry.hpp"

#include "core/core.hpp"

#include <algorithm>

namespace gt::mod {
namespace {

PageModel g_pages([](int mod, std::string_view picture) {
  if (mod < 0 || static_cast<std::size_t>(mod) >= host_mods().size()) return false;
  const std::vector<std::string>& all = host_mods()[static_cast<std::size_t>(mod)].pictures;
  return std::find(all.begin(), all.end(), picture) != all.end();
});
int g_field = -1;  // the line of the field being written in

std::string text_of(const Value& v) { return v.text() != nullptr ? *v.text() : std::string(); }
int int_of(const Value& v, int none = -1) { return v.integer() != nullptr ? *v.integer() : none; }

// The first of `names` in the object that is there and not a function: the game would end on calling it.
std::string not_a_function(const Value& object, std::string_view where) {
  for (const char* name : {"onPress", "onChange", "onChoose", "onBack", "onClose", "onFrame", "onAnswer"}) {
    const Value& v = object[name];
    if (!v.nil() && !callable(v))
      return std::string(where) + ": " + name + " must be a function";
  }
  return {};
}

std::string bad_handlers(const Value& page) {
  std::string error = not_a_function(page, "page");
  if (const Value::List* items = page["items"].list())
    for (std::size_t i = 0; i < items->size() && error.empty(); ++i) error = not_a_function((*items)[i], "item " + std::to_string(i + 1));
  return error;
}

Value answer(const std::optional<PageError>& error, Value value = {}) {
  return error ? failure(error->code, error->message) : success(std::move(value));
}

// The main menu's pages (gtts/tiles.ts). [page, how many, whether they move]: what is shown, for the mouse and the keys.
Value pages(HostContext&, std::span<const Value> args) {
  menu_pages().show(int_of(arg(args, 0)), int_of(arg(args, 1)), arg(args, 2).boolean() != nullptr && *arg(args, 2).boolean());
  return {};
}

// []: how far to turn, for clicks, the wheel and what was pressed while the pages moved.
Value turns(HostContext&, std::span<const Value>) { return menu_pages().take(); }

// [begins]: how far the pages have moved since it began, 0 to 1.
Value moved(HostContext&, std::span<const Value> args) {
  static std::uint64_t since = 0;
  if (arg(args, 0).boolean() != nullptr) since = gt::core::virtual_time_us();
  return MenuPages::moved(gt::core::virtual_time_us() - since);
}

// Whether pages can be drawn.
Value ready(HostContext&, std::span<const Value>) { return pages_ready(); }

// [page or changes]: the texts in its lists of cars, for the script to look up: only the game knows its cars.
Value cars(HostContext&, std::span<const Value> args) {
  Value::List out;
  if (const Value& car = arg(args, 0)["car"]["carId"]; car.text() != nullptr && !car.text()->empty()) out.push_back(car);
  if (const Value::List* items = arg(args, 0)["items"].list())
    for (const Value& item : *items)
      if (const Value::List* list = item["cars"].list(); list != nullptr && list->size() <= PageLimits::kCars)
        for (const Value& car : *list)
          if (const Value& id = car.map() != nullptr ? car["carId"] : car; id.text() != nullptr) out.push_back(id);
  return out;
}

// [page]: opens it as the page of the mod that runs; its id.
Value open(HostContext& c, std::span<const Value> args) {
  if (const std::string error = bad_handlers(arg(args, 0)); !error.empty()) return failure("invalid_page", error);
  std::string id;
  const auto error = g_pages.open(c.mod, arg(args, 0), id);
  return answer(error, id);
}

// [id, changes]
Value update(HostContext& c, std::span<const Value> args) {
  if (const std::string error = bad_handlers(arg(args, 1)); !error.empty()) return failure("invalid_page", error);
  return answer(g_pages.update(c.mod, text_of(arg(args, 0)), arg(args, 1)));
}

// [id or nil, mod]: the id of the closed page. The mod counts only where the library works by itself.
Value close(HostContext& c, std::span<const Value> args) {
  if (!arg(args, 0).nil() && text_of(arg(args, 0)).empty()) return failure("unknown_page", "id must be the text openPage() returned");
  std::string id;
  const auto error = g_pages.close(acting(c, arg(args, 1)), text_of(arg(args, 0)), id);
  return answer(error, id);
}

Value view(HostContext&, std::span<const Value>) { return g_pages.view(); }
Value key(HostContext&, std::span<const Value> args) { return g_pages.key(text_of(arg(args, 0))); }
Value nudge(HostContext&, std::span<const Value> args) { return g_pages.nudge(text_of(arg(args, 0))); }
Value focus(HostContext&, std::span<const Value> args) {
  g_pages.focus(int_of(arg(args, 0)));
  return {};
}
Value chosen(HostContext&, std::span<const Value>) { return g_pages.chosen(); }
Value press(HostContext&, std::span<const Value> args) { return g_pages.press(int_of(arg(args, 0))); }
Value set(HostContext&, std::span<const Value> args) { return g_pages.set(int_of(arg(args, 0)), int_of(arg(args, 1))); }
Value slider(HostContext&, std::span<const Value> args) { return g_pages.slider_text(int_of(arg(args, 0)), int_of(arg(args, 1), 0)); }

// [line]: the keyboard writes in this field from now on. False when it is none.
Value write(HostContext&, std::span<const Value> args) {
  int most = 0;
  const std::string* text = g_pages.input(int_of(arg(args, 0)), &most);
  if (text == nullptr) return false;
  g_field = int_of(arg(args, 0));
  gt::pc::g_text_entry.begin(*text, most);
  return true;
}

// What stands in the field: {text, refused, done, told}; `told` is what press() answers, once it is done.
Value written(HostContext&, std::span<const Value>) {
  gt::pc::TextEntry& entry = gt::pc::g_text_entry;
  Value::Map out{{"text", entry.text()}, {"refused", entry.refused()}, {"done", !entry.active()}};
  if (entry.end() == gt::pc::TextEntry::End::Kept) out.emplace_back("told", g_pages.typed(g_field, entry.text()));
  return out;
}

// [keep]
Value stop_writing(HostContext&, std::span<const Value> args) {
  const bool* keep = arg(args, 0).boolean();
  gt::pc::g_text_entry.finish(keep != nullptr && *keep);
  return {};
}

// [question]: checked, {title, lines, buttons}. Without buttons there is one, OK.
Value question(HostContext& c, std::span<const Value> args) {
  const Value& q = arg(args, 0);
  if (q.map() == nullptr || q["text"].text() == nullptr || q["text"].text()->empty() || q["text"].text()->size() > PageLimits::kText)
    return failure("invalid_question", "text must be a text of 1 to " + std::to_string(PageLimits::kText));
  if (!q["title"].nil() && (q["title"].text() == nullptr || q["title"].text()->size() > PageLimits::kTitle))
    return failure("invalid_question", "title must be a text of at most " + std::to_string(PageLimits::kTitle));
  Value::List buttons;
  if (!q["buttons"].nil()) {
    const Value::List* list = q["buttons"].list();
    bool good = list != nullptr && !list->empty() && list->size() <= 4;
    for (std::size_t i = 0; good && i < list->size(); ++i) good = (*list)[i].text() != nullptr && !(*list)[i].text()->empty() && (*list)[i].text()->size() <= PageLimits::kTitle;
    if (!good) return failure("invalid_question", "buttons must be a list of 1 to 4 texts");
    buttons = *list;
  } else {
    buttons.emplace_back("OK");
  }
  if (const std::string error = not_a_function(q, "question"); !error.empty()) return failure("invalid_question", error);
  return success(Value::Map{{"title", text_of(q["title"])}, {"lines", texts(wrapped(*q["text"].text(), 300))}, {"buttons", std::move(buttons)}});
}

// [key, values, the game's code for its language]
Value text(HostContext& c, std::span<const Value> args) {
  std::vector<std::string> values;
  if (const Value::List* list = arg(args, 1).list())
    for (const Value& v : *list) values.push_back(text_of(v));
  return mod_text(c.mod, language_code(text_of(arg(args, 2))), text_of(arg(args, 0)), values);
}

Value language(HostContext&, std::span<const Value> args) { return language_code(text_of(arg(args, 0))); }

}  // namespace

void register_ui_host() {
  gt::pc::g_card_row = [] { return g_pages.card_row(); };
  host_register("ui.pages", &pages);
  host_register("ui.turns", &turns);
  host_register("ui.moved", &moved);
  host_register("ui.ready", &ready);
  host_register("ui.cars", &cars);
  host_register("ui.open", &open);
  host_register("ui.update", &update);
  host_register("ui.close", &close);
  host_register("ui.view", &view);
  host_register("ui.key", &key);
  host_register("ui.nudge", &nudge);
  host_register("ui.focus", &focus);
  host_register("ui.chosen", &chosen);
  host_register("ui.press", &press);
  host_register("ui.set", &set);
  host_register("ui.slider", &slider);
  host_register("ui.write", &write);
  host_register("ui.written", &written);
  host_register("ui.stop_writing", &stop_writing);
  host_register("ui.question", &question);
  host_register("ui.text", &text);
  host_register("ui.language", &language);
  host_on_stop([](int mod) { g_pages.close_mod(mod); });
}

}  // namespace gt::mod
