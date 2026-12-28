// gtts:save's host functions over the preset's store (mod/save_store.hpp), and the copy of the save that
// gtts:career asks for before a mod first changes the career.
#include "mod/api/gtts_host.hpp"
#include "mod/save_store.hpp"

#include <cstdio>

namespace gt::mod {
namespace {

using gt::save::SaveStore;

// The calling mod's records, or what to answer instead. `key` is nullptr for the whole list.
struct Records {
  SaveStore& store = gt::save::mod_store();
  std::string mod;
  Value refused;

  Records(const HostContext& c, const std::string* key, bool wants_key) {
    if (c.mod < 0 || static_cast<std::size_t>(c.mod) >= host_mods().size()) refused = failure("unavailable", "only for a mod");
    else if (!store.usable()) refused = failure("unavailable", "the mods' data of this preset cannot be used; see the log");
    else if (wants_key && (key == nullptr || !SaveStore::valid_key(*key)))
      refused = failure("invalid_value", "key: a text of 1 to 128 bytes without control characters is needed");
    else mod = host_mods()[static_cast<std::size_t>(c.mod)].id;
  }
};

// Which of the three kinds `value` is: what setString, setInt and setObject store and their readers give back.
bool is_kind(const Value& value, const std::string& kind) {
  if (kind == "string") return value.text() != nullptr;
  if (kind == "int") return value.integer() != nullptr;
  return value.list() != nullptr || value.map() != nullptr;
}

Value get(HostContext& c, std::span<const Value> args) {
  const std::string *key = arg(args, 0).text(), *kind = arg(args, 1).text();
  Records r(c, key, true);
  if (!r.refused.nil()) return r.refused;
  const std::string* json = r.store.get(r.mod, *key);
  if (json == nullptr) return failure("not_found", "nothing is stored under this key");
  std::string error;
  auto value = json_parse(*json, error);
  if (!value || kind == nullptr || !is_kind(*value, *kind))
    return failure("wrong_type", "what is stored under this key is of another type");
  return success(std::move(*value));
}

Value set(HostContext& c, std::span<const Value> args) {
  const std::string *key = arg(args, 0).text(), *kind = arg(args, 2).text();
  Records r(c, key, true);
  if (!r.refused.nil()) return r.refused;
  const Value& value = arg(args, 1);
  if (kind == nullptr || !is_kind(value, *kind))
    return failure("invalid_value", kind != nullptr && *kind == "object" ? "value: a map or a list is needed"
                                    : kind != nullptr && *kind == "int" ? "value: a whole number is needed"
                                                                        : "value: a text is needed");
  std::string error;
  auto json = json_write(value, error);
  if (!json) return failure("invalid_value", "value: " + error);
  if (!r.store.set(r.mod, *key, std::move(*json)))
    return failure("full", "the preset's mods may store 4 MiB in all");
  return success();
}

Value remove(HostContext& c, std::span<const Value> args) {
  const std::string* key = arg(args, 0).text();
  Records r(c, key, true);
  if (!r.refused.nil()) return r.refused;
  if (!r.store.erase(r.mod, *key)) return failure("not_found", "nothing is stored under this key");
  return success();
}

Value keys(HostContext& c, std::span<const Value>) {
  Records r(c, nullptr, false);
  if (!r.refused.nil()) return r.refused;
  Value::List out;
  for (std::string& key : r.store.keys(r.mod)) out.emplace_back(std::move(key));
  return success(std::move(out));
}

// Never in a change's way: what fails is told in the log.
Value backup(HostContext&, std::span<const Value>) {
  SaveStore& store = gt::save::mod_store();
  const bool copied = store.backup_career();
  if (!copied) std::fprintf(stderr, "[mods] %s\n", store.note.c_str());
  return copied;
}

// How far the player is in a championship: [mod, id] and [mod, id, state] of gtts:championship; the mod counts only where
// the library works by itself. These records belong to
// the career (save_store.hpp): the library changes them in the same call as the credits and the garage.
std::string cup_key(const HostContext& c, std::span<const Value> args) {
  const int mod = acting(c, arg(args, 0));
  const std::string* id = arg(args, 1).text();
  if (id == nullptr || mod < 0 || static_cast<std::size_t>(mod) >= host_mods().size()) return "";
  return host_mods()[static_cast<std::size_t>(mod)].id + "/" + *id;
}

Value cup_ready(HostContext&, std::span<const Value>) { return gt::save::mod_store().usable(); }

Value cup_load(HostContext& c, std::span<const Value> args) {
  const std::string* json = gt::save::mod_store().get(std::string(gt::save::kCareer), cup_key(c, args));
  std::string error;
  if (json == nullptr) return {};
  auto value = json_parse(*json, error);
  return value ? std::move(*value) : Value{};
}

Value cup_store(HostContext& c, std::span<const Value> args) {
  const std::string key = cup_key(c, args);
  std::string error;
  auto json = json_write(arg(args, 2), error);
  return json && SaveStore::valid_key(key) && gt::save::mod_store().usable() &&
         gt::save::mod_store().set(std::string(gt::save::kCareer), key, std::move(*json));
}

}  // namespace

void register_save_host() {
  host_register("cup.ready", &cup_ready);
  host_register("cup.load", &cup_load);
  host_register("cup.store", &cup_store);
  host_register("save.get", &get);
  host_register("save.set", &set);
  host_register("save.remove", &remove);
  host_register("save.keys", &keys);
  host_register("career.backup", &backup);
}

}  // namespace gt::mod
