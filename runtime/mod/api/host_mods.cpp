// The Mods page of the main menu (runtime/mod/parts/mods): the mods the launcher wrote down for it, what became of them in
// this run, and what the player switches. The launcher reads that when the game has ended (rust/launcher state.rs).
#include "core/core.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/pictures.hpp"
#include "mod/script_mods.hpp"
#include "vfs/whole_file.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <map>

namespace gt::mod {
namespace {

std::filesystem::path g_file;
Value g_list;
std::map<std::string, bool> g_wanted;  // the mods that are to be on or off from the next start on

const Value::List& listed() {
  static const Value::List none;
  const Value::List* mods = g_list["mods"].list();
  return mods != nullptr ? *mods : none;
}

std::string text_of(const Value& v) { return v.text() != nullptr ? *v.text() : std::string(); }
bool is(const Value& v) { return v.boolean() != nullptr && *v.boolean(); }

bool wanted_on(const Value& mod) {
  const auto wanted = g_wanted.find(text_of(mod["id"]));
  return wanted != g_wanted.end() ? wanted->second : is(mod["on"]);
}

// The name of another mod that is to be on and adds a car of an id `mod` adds too, or "": the two cannot both be on.
std::string same_car(const Value& mod) {
  const Value::List* cars = mod["cars"].list();
  if (cars == nullptr) return {};
  for (const Value& other : listed()) {
    const Value::List* theirs = other["cars"].list();
    if (theirs == nullptr || text_of(other["id"]) == text_of(mod["id"]) || !wanted_on(other)) continue;
    for (const Value& car : *cars)
      for (const Value& one : *theirs)
        if (text_of(car) == text_of(one)) return text_of(other["name"]);
  }
  return {};
}

// Only a part of the game may.
bool ours(const HostContext& c) {
  return c.mod >= 0 && static_cast<std::size_t>(c.mod) < host_mods().size() && host_mods()[static_cast<std::size_t>(c.mod)].part;
}

// []: {preset, plain, mods}, each mod as in the launcher's list, with `number` of its script, -1 for none, `fault`, what
// stopped it, `wanted`, whether it is to be on, `same`, the mod that has a car of its id on, and `icon`, its picture's
// name or "".
Value page(HostContext& c, std::span<const Value>) {
  if (!ours(c)) return {};
  Value::List mods;
  const std::vector<std::string>& pictures = host_mods()[static_cast<std::size_t>(c.mod)].pictures;
  for (std::size_t i = 0; i < listed().size(); ++i) {
    const Value& mod = listed()[i];
    const std::string id = text_of(mod["id"]), icon = mod_icon(i);
    std::int32_t number = -1;
    for (std::size_t n = 0; n < host_mods().size(); ++n)
      if (host_mods()[n].id == id && !host_mods()[n].part) number = static_cast<std::int32_t>(n);
    mods.push_back(Value::Map{{"id", id},
                              {"name", text_of(mod["name"])},
                              {"version", text_of(mod["version"])},
                              {"author", text_of(mod["author"])},
                              {"on", is(mod["on"])},
                              {"allowed", is(mod["allowed"])},
                              {"areas", mod["areas"].list() != nullptr ? Value(*mod["areas"].list()) : Value(Value::List{})},
                              {"number", number},
                              {"fault", mod_fault(number)},
                              {"wanted", wanted_on(mod)},
                              {"same", same_car(mod)},
                              {"icon", std::find(pictures.begin(), pictures.end(), icon) != pictures.end() ? icon : std::string()}});
  }
  return Value::Map{{"preset", text_of(g_list["preset"])}, {"plain", is(g_list["plain"])}, {"known", !g_file.empty()},
                    {"changed", !g_wanted.empty()}, {"mods", std::move(mods)}};
}

// [id, on]: from the next start on. False when it cannot be written down.
Value set(HostContext& c, std::span<const Value> args) {
  const std::string id = text_of(arg(args, 0));
  const auto mod = std::find_if(listed().begin(), listed().end(), [&](const Value& m) { return text_of(m["id"]) == id; });
  if (!ours(c) || mod == listed().end() || arg(args, 1).boolean() == nullptr) return false;
  auto next = g_wanted;
  if (const bool on = *arg(args, 1).boolean(); on == is((*mod)["on"])) next.erase(id);
  else next[id] = on;
  const std::filesystem::path file = std::filesystem::path(g_file).replace_filename("mods.wanted.json");
  if (next.empty()) {
    std::error_code gone;
    std::filesystem::remove(file, gone);
    if (gone) return false;
  } else {
    Value::Map wanted;
    for (const auto& [name, on] : next) wanted.emplace_back(name, on);
    std::string error;
    const auto text = json_write(Value(std::move(wanted)), error);
    if (!text || !gt::vfs::write_whole(file, *text)) return false;
  }
  g_wanted = std::move(next);
  return true;
}

// []: the game ends, and the launcher starts it again.
Value again(HostContext& c, std::span<const Value>) {
  if (ours(c) && !g_file.empty()) gt::core::g_stop_request = kStartAgain;
  return {};
}

}  // namespace

std::string mod_icon(std::size_t i) { return "mod" + std::to_string(i); }

void read_mods_list(const std::filesystem::path& file) {
  std::ifstream in(file, std::ios::binary);
  const std::string text{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
  std::string error;
  auto list = json_parse(text, error);
  if (!in || !list) return;  // without the launcher there is none
  g_list = std::move(*list);
  g_file = file;
}

std::vector<std::filesystem::path> mods_list_folders() {
  std::vector<std::filesystem::path> folders;
  for (const Value& mod : listed()) {
    const std::string path = text_of(mod["path"]);
    folders.emplace_back(std::u8string(path.begin(), path.end()));
  }
  return folders;
}

void register_mods_host() {
  host_register("mods.page", &page);
  host_register("mods.set", &set);
  host_register("mods.again", &again);
}

}  // namespace gt::mod
