// B2 resolved profile loader. Uses the existing minimal strict JSON parser.
#include "mod/profile.hpp"

#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>

#include "mod/tables/json.hpp"
#include "mod/tables/safe_path.hpp"

namespace gt::mod {
using gt::mod::tables::Json;

namespace {

bool get_string(const Json& obj, const char* key, std::string* out, std::string* err) {
  const Json* v = obj.get(key);
  if (!v || !v->is_string()) {
    if (err) *err = std::string("profile field '") + key + "' must be a string";
    return false;
  }
  *out = v->string;
  return true;
}

bool get_opt_string(const Json& obj, const char* key, std::string* out, std::string* err) {
  const Json* v = obj.get(key);
  if (!v || v->type == Json::Type::Null) return true;
  if (!v->is_string()) {
    if (err) *err = std::string("profile field '") + key + "' must be a string";
    return false;
  }
  *out = v->string;
  return true;
}

bool get_bool(const Json& obj, const char* key, bool* out, std::string* err) {
  const Json* v = obj.get(key);
  if (!v) return true;
  if (!v->is_bool()) {
    if (err) *err = std::string("profile field '") + key + "' must be a boolean";
    return false;
  }
  *out = v->boolean;
  return true;
}

bool get_string_array(const Json& obj, const char* key, std::vector<std::string>* out, std::string* err) {
  out->clear();
  const Json* v = obj.get(key);
  if (!v || v->type == Json::Type::Null) return true;
  if (!v->is_array()) {
    if (err) *err = std::string("profile field '") + key + "' must be an array";
    return false;
  }
  for (const auto& item : v->array) {
    if (!item.is_string()) {
      if (err) *err = std::string("profile field '") + key + "' entries must be strings";
      return false;
    }
    out->push_back(item.string);
  }
  return true;
}

// The optional object `key` of ids and their numbers, each in [low, end).
bool get_numbers(const Json& root, const char* key, uint64_t low, uint64_t end,
                 std::map<std::string, uint32_t>* out, std::string* err) {
  const Json* numbers = root.get(key);
  if (!numbers) return true;
  if (!numbers->is_object()) {
    if (err) *err = std::string("profile '") + key + "' must be an object";
    return false;
  }
  for (const auto& [id, value] : numbers->object) {
    bool whole = false;
    const uint64_t number = gt::mod::tables::json_uint(value, &whole);
    if (!whole || number < low || number >= end) {
      if (err) *err = std::string("profile ") + key + ": '" + id + "' has no number of a mod";
      return false;
    }
    (*out)[id] = static_cast<uint32_t>(number);
  }
  return true;
}

bool parse_mod(const Json& jm, ProfileMod* m, std::string* err) {
  if (!jm.is_object()) {
    if (err) *err = "profile mods entries must be objects";
    return false;
  }
  if (!get_string(jm, "id", &m->id, err)) return false;
  if (!get_string(jm, "name", &m->name, err)) return false;
  if (!get_string(jm, "version", &m->version, err)) return false;
  if (!get_string(jm, "path", &m->path, err)) return false;
  const Json* order = jm.get("order");
  bool ok = false;
  uint64_t ord = order ? gt::mod::tables::json_uint(*order, &ok) : 0;
  if (!order || !ok || ord > 0xffffffffu) {
    if (err) *err = "profile mod 'order' must be an unsigned integer";
    return false;
  }
  m->order = static_cast<uint32_t>(ord);
  if (!get_opt_string(jm, "converted", &m->converted, err)) return false;
  if (!get_bool(jm, "unsafe", &m->is_unsafe, err)) return false;
  if (!get_bool(jm, "enhancement", &m->enhancement, err)) return false;
  if (!get_string_array(jm, "permissions", &m->permissions, err)) return false;
  for (const auto& perm : m->permissions) {
    if (perm != "fs" && perm != "json" && perm != "net" && perm != "mem") {
      if (err) *err = "profile mod '" + m->id + "' has unknown permission '" + perm + "'";
      return false;
    }
  }
  if (!get_string_array(jm, "scripts", &m->scripts, err)) return false;
  if (!get_string_array(jm, "patches", &m->patches, err)) return false;
  if (!get_string_array(jm, "recipes", &m->recipes, err)) return false;
  if (!get_string(jm, "data_dir", &m->data_dir, err)) return false;
  if (m->data_dir.empty()) {
    if (err) *err = "profile mod '" + m->id + "' has empty data_dir";
    return false;
  }
  for (const auto& s : m->scripts) {
    if (!safe_relative_path(s)) {
      if (err) *err = "profile mod '" + m->id + "' has unsafe script path '" + s + "'";
      return false;
    }
  }
  // script_patches
  if (const Json* sp = jm.get("script_patches")) {
    if (!sp->is_array()) {
      if (err) *err = "profile mod '" + m->id + "' script_patches must be an array";
      return false;
    }
    for (const auto& it : sp->array) {
      if (!it.is_object()) {
        if (err) *err = "profile script_patches entries must be objects";
        return false;
      }
      ProfileScriptPatch patch;
      if (!get_string(it, "target", &patch.target, err)) return false;
      if (!get_string(it, "level", &patch.level, err)) return false;
      if (patch.level != "module" && patch.level != "function" && patch.level != "method") {
        if (err) *err = "profile script patch has invalid level '" + patch.level + "'";
        return false;
      }
      if (!get_opt_string(it, "class", &patch.class_name, err)) return false;
      if (!get_opt_string(it, "symbol", &patch.symbol, err)) return false;
      if (!get_string(it, "script", &patch.script, err)) return false;
      if (!get_string(it, "export", &patch.export_name, err)) return false;
      if (patch.target.empty() || patch.script.empty() || patch.export_name.empty()) {
        if (err) *err = "profile script patch has empty target/script/export";
        return false;
      }
      if ((patch.level == "function" || patch.level == "method") && patch.symbol.empty()) {
        if (err) *err = "profile script patch level requires symbol";
        return false;
      }
      if (patch.level == "method" && patch.class_name.empty()) {
        if (err) *err = "profile script patch method requires class";
        return false;
      }
      m->script_patches.push_back(std::move(patch));
    }
  }
  // raw_hooks
  if (const Json* rh = jm.get("raw_hooks")) {
    if (!rh->is_array()) {
      if (err) *err = "profile mod '" + m->id + "' raw_hooks must be an array";
      return false;
    }
    for (const auto& it : rh->array) {
      if (!it.is_object()) {
        if (err) *err = "profile raw_hooks entries must be objects";
        return false;
      }
      ProfileRawHook hook;
      if (!get_string(it, "function", &hook.function, err)) return false;
      if (!get_string(it, "mode", &hook.mode, err)) return false;
      if (hook.mode != "before" && hook.mode != "after" && hook.mode != "replace") {
        if (err) *err = "profile raw hook has invalid mode '" + hook.mode + "'";
        return false;
      }
      if (!get_string(it, "script", &hook.script, err)) return false;
      if (!get_string(it, "export", &hook.export_name, err)) return false;
      if (hook.function.empty() || hook.script.empty() || hook.export_name.empty()) {
        if (err) *err = "profile raw hook has empty function/script/export";
        return false;
      }
      m->raw_hooks.push_back(std::move(hook));
    }
  }
  return true;
}

}  // namespace

bool Profile::load_file(const std::filesystem::path& path, Profile* out, std::string* error) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    if (error) *error = "cannot open profile " + path.string();
    return false;
  }
  std::ostringstream ss;
  ss << in.rdbuf();
  return load_json(ss.str(), out, error);
}

bool Profile::load_json(std::string_view json, Profile* out, std::string* error) {
  if (!out) {
    if (error) *error = "null Profile output";
    return false;
  }
  Json root;
  std::string perr;
  if (!gt::mod::tables::parse_json(json, &root, &perr)) {
    if (error) *error = "invalid profile JSON: " + perr;
    return false;
  }
  if (!root.is_object()) {
    if (error) *error = "profile root must be an object";
    return false;
  }
  Profile p;
  const Json* ver = root.get("version");
  bool vok = false;
  uint64_t version = ver ? gt::mod::tables::json_uint(*ver, &vok) : 0;
  if (!ver || !vok) {
    if (error) *error = "profile version must be an unsigned integer";
    return false;
  }
  if (version != kProfileVersion) {
    if (error) *error = "unsupported profile version " + std::to_string(version);
    return false;
  }
  p.version = static_cast<uint32_t>(version);
  if (!get_string(root, "game", &p.game, error)) return false;
  if (p.game != kGameId) {
    if (error) *error = "profile game '" + p.game + "' does not match '" + kGameId + "'";
    return false;
  }
  if (!get_string(root, "api_version", &p.api_version, error)) return false;
  if (p.api_version != kApiVersion) {
    if (error) *error = "profile api_version '" + p.api_version + "' is incompatible with '" + kApiVersion + "'";
    return false;
  }
  const Json* mods = root.get("mods");
  if (!mods || !mods->is_array()) {
    if (error) *error = "profile 'mods' must be an array";
    return false;
  }
  std::set<std::string> ids;
  for (const auto& jm : mods->array) {
    ProfileMod m;
    if (!parse_mod(jm, &m, error)) return false;
    if (m.id.empty() || !ids.insert(m.id).second) {
      if (error) *error = "profile has empty or duplicate mod id '" + m.id + "'";
      return false;
    }
    p.mods.push_back(std::move(m));
  }
  if (!get_numbers(root, "car_numbers", 0x4000, 0x4000 + 0xBF00, &p.car_numbers, error) ||
      !get_numbers(root, "brand_numbers", 128, 256, &p.brand_numbers, error))
    return false;
  std::stable_sort(p.mods.begin(), p.mods.end(), [](const ProfileMod& a, const ProfileMod& b) {
    if (a.order != b.order) return a.order < b.order;
    return a.id < b.id;
  });
  *out = std::move(p);
  return true;
}

const ProfileMod* Profile::find_mod(std::string_view id) const {
  for (const auto& m : mods) if (m.id == id) return &m;
  return nullptr;
}

ProfileMod* Profile::find_mod(std::string_view id) {
  for (auto& m : mods) if (m.id == id) return &m;
  return nullptr;
}

}  // namespace gt::mod
