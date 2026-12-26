#include "mod/hook_loader.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include "adhoc/gtts_bridge.hpp"
#include "adhoc/gtts_native_policy.hpp"
#include "mod/api/gtts.hpp"

namespace gt::mod {

using gtts_adhoc::GttsBridge;
using gtts_adhoc::HObject;
using gtts_adhoc::HValue;
using gtts_adhoc::NativeContext;
using gtts_adhoc::NativeFn;

struct HookLoader::Subscription {
  std::string mod_id;
  std::string event;
  bool once = false;
};

struct HookLoader::ModRuntime {
  ProfileMod profile;
  std::unique_ptr<GttsBridge> bridge;
};

struct HookLoader::ModuleRuntime {
  std::string mod_id;
  std::size_t mod_index = 0;
  std::string key;
  GttsModuleId module = 0;
};

struct HookLoader::PatchRuntime {
  ProfileScriptPatch patch;
  std::size_t owner_mod_index = 0;
  GttsModuleId module = 0;
};

struct HookLoader::RuntimeData {
  std::vector<ModRuntime> mods;
  std::vector<ModuleRuntime> modules;
  std::vector<PatchRuntime> patches;
};


struct HookLoaderAccess {
  static void call(HookLoader& loader, GttsBridge& bridge, HValue* out, int argc, HObject** argv,
                   int32_t native_id) {
    loader.handle_native(bridge, out, argc, argv, native_id);
  }
};

namespace {

std::unordered_map<GttsBridge*, HookLoader*> g_loader_by_bridge;

std::string normalize_script_key(std::string script) {
  std::replace(script.begin(), script.end(), '\\', '/');
  while (script.rfind("./", 0) == 0) script.erase(0, 2);
  if (script.size() > 3 && script.substr(script.size() - 3) == ".ts") {
    script.erase(script.size() - 3);
  } else if (script.size() > 4 && script.substr(script.size() - 4) == ".adc") {
    script.erase(script.size() - 4);
  }
  return script;
}

std::string camel_event(const std::string& event) {
  std::string out = "on";
  bool upper = true;
  for (char c : event) {
    if (c == '_' || c == '-') {
      upper = true;
      continue;
    }
    out.push_back(upper ? static_cast<char>(std::toupper(static_cast<unsigned char>(c))) : c);
    upper = false;
  }
  return out;
}

std::vector<std::string> handler_candidates(const std::string& event) {
  std::vector<std::string> names;
  auto add = [&](const std::string& n) {
    if (!n.empty() && std::find(names.begin(), names.end(), n) == names.end()) names.push_back(n);
  };
  add("on_" + event);
  add(camel_event(event));
  add("event_" + event);
  add("handle_" + event);
  return names;
}

bool read_file_bytes(const std::filesystem::path& path, std::vector<uint8_t>* out) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return false;
  out->assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
  return true;
}

bool bytes_contain(const std::vector<uint8_t>& bytes, const std::string& needle) {
  if (needle.empty()) return true;
  return std::search(bytes.begin(), bytes.end(), needle.begin(), needle.end()) != bytes.end();
}

std::filesystem::path compiled_script_path(const ProfileMod& mod, const std::string& script) {
  const std::string key = normalize_script_key(script);
  std::filesystem::path base = std::filesystem::path(mod.path) / "build" / "adc";
  std::filesystem::path p = base / (key + ".adc");
  if (std::filesystem::is_regular_file(p)) return p;
  std::filesystem::path direct = std::filesystem::path(mod.path) / (key + ".adc");
  if (std::filesystem::is_regular_file(direct)) return direct;
  return p;
}

std::string hvalue_string(const HValue& value) {
  if (value.string_ptr != nullptr && value.string_len > 0) {
    return std::string(value.string_ptr, value.string_len);
  }
  return {};
}

HValue make_ok_result(GttsBridge& bridge, const HValue& value) {
  HValue obj = bridge.new_object();
  bridge.set_attr(obj.object, "ok", bridge.make_bool(true));
  bridge.set_attr(obj.object, "value", value);
  return obj;
}

HValue make_error_result(GttsBridge& bridge, const std::string& code, const std::string& message) {
  HValue obj = bridge.new_object();
  bridge.set_attr(obj.object, "ok", bridge.make_bool(false));
  bridge.set_attr(obj.object, "code", bridge.make_string(code));
  bridge.set_attr(obj.object, "message", bridge.make_string(message));
  return obj;
}

struct CallOutcome {
  bool ok = false;
  HValue result;
  std::string error;
};

CallOutcome run_thread_until_done(GttsBridge& bridge, uint32_t thread) {
  CallOutcome outcome;
  int32_t state = -1;
  int32_t rc = 0;
  for (int guard = 0; guard < 4096; ++guard) {
    rc = bridge.run_thread(thread, &outcome.result, &state);
    if (rc != 0 || state != GTTS_THREAD_YIELDED) break;
    bridge.notify_boundary(thread);
    bridge.resume_thread(thread);
  }
  if (rc != 0) {
    outcome.ok = false;
    outcome.error = bridge.last_error_code() + ": " + std::string(bridge.last_error().message);
    return outcome;
  }
  if (state != GTTS_THREAD_RETURNED && state != GTTS_THREAD_DONE) {
    outcome.ok = false;
    outcome.error = "thread did not return (state=" + std::to_string(state) + ")";
    return outcome;
  }
  outcome.ok = true;
  return outcome;
}

CallOutcome call_entry(GttsBridge& bridge, GttsModuleId module, const char* name, int argc, const HValue* argv) {
  CallOutcome outcome;
  uint32_t thread = 0;
  int32_t rc = bridge.create_entry_thread(module, name, static_cast<uint32_t>(argc), argv, &thread);
  if (rc != 0) {
    outcome.error = bridge.last_error_code() + ": " + std::string(bridge.last_error().message);
    return outcome;
  }
  return run_thread_until_done(bridge, thread);
}

CallOutcome run_root(GttsBridge& bridge, GttsModuleId module) {
  uint32_t thread = 0;
  int32_t rc = bridge.create_root_thread(module, 0, nullptr, &thread);
  if (rc != 0) {
    CallOutcome outcome;
    outcome.error = bridge.last_error_code() + ": " + std::string(bridge.last_error().message);
    return outcome;
  }
  return run_thread_until_done(bridge, thread);
}

void hook_native(HValue* out, NativeContext* ctx, int argc, HObject** argv) {
  if (out != nullptr) *out = HValue{};
  if (ctx == nullptr || ctx->bridge == nullptr) return;
  auto it = g_loader_by_bridge.find(ctx->bridge);
  if (it == g_loader_by_bridge.end() || it->second == nullptr) {
    ctx->set_error("native_unavailable", "hook loader is not bound to this bridge");
    return;
  }
  HookLoaderAccess::call(*it->second, *ctx->bridge, out, argc, argv, static_cast<int32_t>(ctx->native_id));
}

}  // namespace

HookLoader::HookLoader() = default;

HookLoader::~HookLoader() {
  if (data_) {
    for (auto& mod : data_->mods) {
      if (mod.bridge) g_loader_by_bridge.erase(mod.bridge.get());
    }
  }
}

std::string HookLoader::get_state(const std::string& key) const {
  auto it = state_.find(key);
  return it == state_.end() ? std::string{} : it->second;
}

bool HookLoader::build_runtime(const Profile& profile, RuntimeData* out, std::string* error) {
  std::vector<std::string> diags;
  auto fail = [&](const std::string& msg) {
    diags.push_back(msg);
    if (error != nullptr) *error = msg;
    return false;
  };
  out->mods.clear();
  out->modules.clear();
  out->patches.clear();
  out->mods.reserve(profile.mods.size());

  for (std::size_t mi = 0; mi < profile.mods.size(); ++mi) {
    const ProfileMod& mod = profile.mods[mi];
    ModRuntime mr;
    mr.profile = mod;
    mr.bridge = std::make_unique<GttsBridge>();
    if (!mr.bridge->valid()) return fail("failed to create GttsBridge for mod " + mod.id);
    mr.bridge->set_module_root(mod.path);

    gtts::ModGrant grant;
    grant.mod_id = mod.id;
    grant.permissions = mod.permissions;
    grant.unsafe = mod.is_unsafe;
    grant.player_granted = mod.is_unsafe;

    // Determine the module's IMPORT set by scanning its compiled scripts.
    std::vector<uint8_t> all_bytes;
    auto append_script_bytes = [&](const std::string& script) {
      std::vector<uint8_t> bytes;
      if (read_file_bytes(compiled_script_path(mod, script), &bytes)) {
        all_bytes.insert(all_bytes.end(), bytes.begin(), bytes.end());
      }
    };
    for (const auto& s : mod.scripts) append_script_bytes(s);
    for (const auto& p : mod.script_patches) append_script_bytes(p.script);

    gtts_adhoc::ModNativePolicy policy;
    policy.grant = grant;
    for (const auto& binding : gtts::native_bindings()) {
      if (!bytes_contain(all_bytes, binding.module)) continue;
      policy.imports.push_back(gtts_adhoc::ModNativeImport{binding.module, binding.name, binding.native_id});
    }
    auto registered = gtts_adhoc::install_mod_native_policy(*mr.bridge, policy, &hook_native, {});
    (void)registered;
    g_loader_by_bridge[mr.bridge.get()] = this;

    // Load normal scripts and run their root frame.
    for (const auto& script : mod.scripts) {
      std::vector<uint8_t> bytes;
      const auto path = compiled_script_path(mod, script);
      if (!read_file_bytes(path, &bytes) || bytes.empty()) {
        return fail("missing compiled script for mod " + mod.id + ": " + script + " (" + path.string() + ")");
      }
      const GttsModuleId module = mr.bridge->load_module_bytes(bytes.data(), static_cast<uint32_t>(bytes.size()));
      if (module < 0) {
        return fail("failed to load script " + script + " for mod " + mod.id + ": " +
                    mr.bridge->last_error_code() + ": " + std::string(mr.bridge->last_error().message));
      }
      CallOutcome root = run_root(*mr.bridge, module);
      if (!root.ok) return fail("root thread failed for " + script + " in mod " + mod.id + ": " + root.error);
      ModuleRuntime entry;
      entry.mod_id = mod.id;
      entry.mod_index = mi;
      entry.key = normalize_script_key(script);
      entry.module = module;
      out->modules.push_back(std::move(entry));
      if (mr.bridge->module_find_entry(module, "main")) {
        CallOutcome main = call_entry(*mr.bridge, module, "main", 0, nullptr);
        if (!main.ok) return fail("main() failed for " + script + " in mod " + mod.id + ": " + main.error);
        if (main.result.is_object()) {
          HValue ok_attr;
          if (mr.bridge->get_attr(main.result.object, "ok", &ok_attr) && ok_attr.tag == gtts_adhoc::HV_BOOL &&
              ok_attr.bits == 0) {
            HValue code_attr;
            HValue msg_attr;
            std::string code = "error";
            std::string msg = "main() returned an error result";
            if (mr.bridge->get_attr(main.result.object, "code", &code_attr)) code = hvalue_string(code_attr);
            if (mr.bridge->get_attr(main.result.object, "message", &msg_attr)) msg = hvalue_string(msg_attr);
            return fail("main() returned an error result for " + script + " in mod " + mod.id + ": " + code +
                        ": " + msg);
          }
        }
      }
    }
    out->mods.push_back(std::move(mr));
  }

  // Build patch table and load patch modules.
  ScriptPatchTable table;
  std::vector<PatchRuntime> patches;
  for (std::size_t mi = 0; mi < profile.mods.size(); ++mi) {
    const ProfileMod& mod = profile.mods[mi];
    ModRuntime& mr = out->mods[mi];
    for (const auto& patch : mod.script_patches) {
      std::string diag;
      if (!table.add(patch, &diag)) return fail(diag);
      std::vector<uint8_t> bytes;
      const auto path = compiled_script_path(mod, patch.script);
      if (!read_file_bytes(path, &bytes) || bytes.empty()) {
        return fail("missing patch script for mod " + mod.id + ": " + patch.script + " (" + path.string() + ")");
      }
      const GttsModuleId module = mr.bridge->load_module_bytes(bytes.data(), static_cast<uint32_t>(bytes.size()));
      if (module < 0) {
        return fail("failed to load patch script " + patch.script + " for mod " + mod.id + ": " +
                    mr.bridge->last_error_code() + ": " + std::string(mr.bridge->last_error().message));
      }
      CallOutcome root = run_root(*mr.bridge, module);
      if (!root.ok) return fail("patch root thread failed for " + patch.script + " in mod " + mod.id + ": " + root.error);
      if (!mr.bridge->module_find_entry(module, patch.export_name.c_str())) {
        return fail("patch export not found: " + patch.export_name + " in " + patch.script + " (mod " + mod.id + ")");
      }
      PatchRuntime pr;
      pr.patch = patch;
      pr.owner_mod_index = mi;
      pr.module = module;
      patches.push_back(std::move(pr));
    }
  }

  // Apply module-level patches by replacing the target module entry; malformed
  // targets were already rejected by table.add.
  for (auto& entry : out->modules) {
    for (const auto& pr : patches) {
      if (pr.patch.level == "module" && pr.patch.target == entry.key) {
        entry.mod_index = pr.owner_mod_index;
        entry.mod_id = profile.mods[pr.owner_mod_index].id;
        entry.module = pr.module;
      }
    }
  }
  out->patches = std::move(patches);
  return true;
}

bool HookLoader::load_profile(const Profile& profile, std::string* error) {
  auto next = std::make_unique<RuntimeData>();
  std::string local_error;
  diagnostics_.clear();
  pending_reloads_.clear();
  subscriptions_.clear();
  next_subscription_ = 1;
  if (!build_runtime(profile, next.get(), &local_error)) {
    if (!local_error.empty()) diagnostics_.push_back(local_error);
    if (error != nullptr) *error = local_error;
    return false;
  }
  if (data_) {
    for (auto& mod : data_->mods) {
      if (mod.bridge) g_loader_by_bridge.erase(mod.bridge.get());
    }
  }
  profile_ = profile;
  data_ = std::move(next);
  return true;
}

void HookLoader::handle_native(GttsBridge& bridge, HValue* out, int argc, HObject** argv, int32_t native_id) {
  if (out == nullptr) return;
  const int32_t on_id = static_cast<int32_t>(gtts_adhoc::gtts_binding_native_id("gtts_events_on"));
  const int32_t once_id = static_cast<int32_t>(gtts_adhoc::gtts_binding_native_id("gtts_events_once"));
  const int32_t off_id = static_cast<int32_t>(gtts_adhoc::gtts_binding_native_id("gtts_events_off"));
  std::string mod_id;
  if (data_) {
    for (const auto& mr : data_->mods) {
      if (mr.bridge.get() == &bridge) mod_id = mr.profile.id;
    }
  }
  if (native_id == on_id || native_id == once_id) {
    if (argc < 2 || argv == nullptr || argv[0] == nullptr || argv[1] == nullptr ||
        argv[1]->value.tag == gtts_adhoc::HV_NIL) {
      *out = make_error_result(bridge, "invalid_handler", "handler must be callable");
      return;
    }
    std::string event = hvalue_string(argv[0]->value);
    gtts::EventKind kind;
    if (!gtts::parse_event_name(event, &kind)) {
      *out = make_error_result(bridge, "invalid_event", "unknown event: " + event);
      return;
    }
    int id = next_subscription_++;
    subscriptions_[id] = Subscription{mod_id, event, native_id == once_id};
    *out = make_ok_result(bridge, bridge.make_int(id));
    return;
  }
  if (native_id == off_id) {
    if (argc < 1 || argv == nullptr || argv[0] == nullptr) {
      *out = make_error_result(bridge, "invalid_subscription", "missing subscription id");
      return;
    }
    const int id = argv[0]->value.as_int();
    auto it = subscriptions_.find(id);
    if (it == subscriptions_.end()) {
      *out = make_error_result(bridge, "invalid_subscription", "unknown subscription: " + std::to_string(id));
      return;
    }
    subscriptions_.erase(it);
    *out = make_ok_result(bridge, bridge.make_nil());
    return;
  }
  *out = make_error_result(bridge, "unavailable", "native binding is not implemented by the hook loader");
}

std::vector<DispatchResult> HookLoader::emit_event(const gtts::EventPayload& payload) {
  std::vector<DispatchResult> results;
  if (!data_) return results;
  const std::string event = gtts::event_name(payload.kind);
  const auto candidates = handler_candidates(event);
  struct Target {
    std::size_t mod_index = 0;
    GttsModuleId module = 0;
    std::string export_name;
    std::string mod_id;
  };
  for (const auto& entry : data_->modules) {
    for (const auto& handler : candidates) {
      std::size_t target_mod = entry.mod_index;
      GttsModuleId target_module = entry.module;
      bool found = data_->mods[target_mod].bridge->module_find_entry(target_module, handler.c_str());
      if (!found) continue;
      std::string export_name = handler;
      // Function/method patches replace the target symbol on this module.
      for (const auto& pr : data_->patches) {
        if (pr.patch.level == "module" || pr.patch.target != entry.key) continue;
        if (pr.patch.symbol != handler) continue;
        if (pr.patch.level == "method" && pr.patch.class_name.empty()) continue;
        target_mod = pr.owner_mod_index;
        target_module = pr.module;
        export_name = pr.patch.export_name;
        if (!data_->mods[target_mod].bridge->module_find_entry(target_module, export_name.c_str())) {
          DispatchResult r;
          r.mod_id = profile_.mods[target_mod].id;
          r.module_key = entry.key;
          r.handler = handler;
          r.ok = false;
          r.error = "patch export not found: " + export_name;
          results.push_back(std::move(r));
          found = false;
          break;
        }
        break;
      }
      if (!found) continue;
      GttsBridge& bridge = *data_->mods[target_mod].bridge;
      HValue obj = bridge.new_object();
      bridge.set_attr(obj.object, "kind", bridge.make_string(event));
      bridge.set_attr(obj.object, "frame", bridge.make_int(payload.frame));
      bridge.set_attr(obj.object, "menuId", bridge.make_string(payload.menu_id));
      bridge.set_attr(obj.object, "courseId", bridge.make_string(payload.course_id));
      CallOutcome call = call_entry(bridge, target_module, export_name.c_str(), 1, &obj);
      DispatchResult r;
      r.mod_id = profile_.mods[target_mod].id;
      r.module_key = entry.key;
      r.handler = handler;
      if (!call.ok) {
        r.ok = false;
        r.error = call.error;
        results.push_back(std::move(r));
        continue;
      }
      const HValue& result = call.result;
      HValue value = result;
      if (result.is_object()) {
        HValue ok_attr;
        if (bridge.get_attr(result.object, "ok", &ok_attr) && ok_attr.tag == gtts_adhoc::HV_BOOL) {
          if (ok_attr.bits == 0) {
            HValue code_attr;
            HValue msg_attr;
            std::string code = "handler_error";
            std::string msg = "handler returned an error result";
            if (bridge.get_attr(result.object, "code", &code_attr)) code = hvalue_string(code_attr);
            if (bridge.get_attr(result.object, "message", &msg_attr)) msg = hvalue_string(msg_attr);
            r.ok = false;
            r.error = code + ": " + msg;
            results.push_back(std::move(r));
            continue;
          }
          HValue value_attr;
          if (bridge.get_attr(result.object, "value", &value_attr)) value = value_attr;
        }
      }
      if (value.tag == gtts_adhoc::HV_INT || value.tag == gtts_adhoc::HV_UINT) {
        r.has_int = true;
        r.int_value = value.as_int();
      } else if (value.tag == gtts_adhoc::HV_LONG || value.tag == gtts_adhoc::HV_ULONG) {
        r.has_int = true;
        r.int_value = value.as_long();
      } else if (value.tag == gtts_adhoc::HV_BOOL) {
        r.has_int = true;
        r.int_value = value.bits != 0 ? 1 : 0;
      } else if (value.tag == gtts_adhoc::HV_STRING) {
        r.has_string = true;
        r.string_value = hvalue_string(value);
      } else if (value.tag == gtts_adhoc::HV_DOUBLE || value.tag == gtts_adhoc::HV_FLOAT) {
        r.has_int = true;
        r.int_value = static_cast<int64_t>(value.as_double());
      }
      results.push_back(std::move(r));
    }
  }
  return results;
}

std::vector<DispatchResult> HookLoader::emit_event(std::string_view name, int frame, std::string_view menu_id,
                                                   std::string_view course_id) {
  gtts::EventKind kind;
  if (!gtts::parse_event_name(name, &kind)) return {};
  gtts::EventPayload payload;
  payload.kind = kind;
  payload.frame = frame;
  payload.menu_id = std::string(menu_id);
  payload.course_id = std::string(course_id);
  return emit_event(payload);
}

std::vector<DispatchResult> HookLoader::dispatch_named(std::string_view event_name) {
  return emit_event(event_name);
}

bool HookLoader::reload(std::string_view mod_id) {
  const ProfileMod* mod = profile_.find_mod(mod_id);
  if (mod == nullptr) return false;
  if (std::find(pending_reloads_.begin(), pending_reloads_.end(), mod_id) == pending_reloads_.end()) {
    pending_reloads_.push_back(std::string(mod_id));
  }
  if (!in_frame_) return apply_pending_reloads();
  return true;
}

bool HookLoader::apply_pending_reloads() {
  if (pending_reloads_.empty()) return true;
  auto next = std::make_unique<RuntimeData>();
  std::string error;
  diagnostics_.clear();
  subscriptions_.clear();
  next_subscription_ = 1;
  if (!build_runtime(profile_, next.get(), &error)) {
    if (!error.empty()) diagnostics_.push_back(error);
    pending_reloads_.clear();
    return false;
  }
  if (data_) {
    for (auto& mod : data_->mods) {
      if (mod.bridge) g_loader_by_bridge.erase(mod.bridge.get());
    }
  }
  data_ = std::move(next);
  pending_reloads_.clear();
  return true;
}

void HookLoader::begin_frame() {
  in_frame_ = true;
  apply_pending_reloads();
  ++frame_;
}

void HookLoader::end_frame() {
  in_frame_ = false;
}

size_t HookLoader::module_count() const {
  return data_ ? data_->modules.size() : 0;
}

size_t HookLoader::patch_count() const {
  return data_ ? data_->patches.size() : 0;
}

uint64_t HookLoader::instruction_count() const {
  if (!data_) return 0;
  uint64_t total = 0;
  for (const auto& mr : data_->mods) {
    if (mr.bridge) total += mr.bridge->instruction_count();
  }
  return total;
}

}  // namespace gt::mod
