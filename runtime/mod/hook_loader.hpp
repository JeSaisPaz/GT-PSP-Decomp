// B5: script hook loader, patch routing, frame-boundary hot reload, event dispatch.
#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "mod/events.hpp"
#include "mod/profile.hpp"
#include "mod/script_patches.hpp"

namespace gtts_adhoc {
class GttsBridge;
struct HValue;
struct HObject;
}

namespace gt::mod {

struct DispatchResult {
  std::string mod_id;
  std::string module_key;
  std::string handler;
  bool ok = true;
  bool has_int = false;
  int64_t int_value = 0;
  bool has_string = false;
  std::string string_value;
  std::string error;
};

class HookLoader {
 public:
  HookLoader();
  ~HookLoader();
  HookLoader(const HookLoader&) = delete;
  HookLoader& operator=(const HookLoader&) = delete;

  // Load compiled scripts from the resolved profile in load order. Returns
  // false and sets *error (plus diagnostics()) on any malformed patch, missing
  // module/export, root/main failure or native policy denial.
  bool load_profile(const Profile& profile, std::string* error = nullptr);

  // Deterministic event dispatch in mod load order, script order and handler
  // order. Handler failures are reported in DispatchResult and do not stop
  // other handlers.
  std::vector<DispatchResult> emit_event(const gtts::EventPayload& payload);
  std::vector<DispatchResult> emit_event(std::string_view name, int frame = 0,
                                         std::string_view menu_id = {},
                                         std::string_view course_id = {});

  // Frame-boundary hot reload: swaps module + re-registers handlers at the
  // next begin_frame(); mid-frame execution keeps old code. Mod state in
  // state() is kept across reloads.
  bool reload(std::string_view mod_id);
  void begin_frame();
  void end_frame();
  bool in_frame() const { return in_frame_; }
  int frame() const { return frame_; }
  bool has_pending_reload() const { return !pending_reloads_.empty(); }

  // Game state preserved across reloads.
  void set_state(const std::string& key, const std::string& value) { state_[key] = value; }
  std::string get_state(const std::string& key) const;
  const std::map<std::string, std::string>& state() const { return state_; }

  const std::vector<std::string>& diagnostics() const { return diagnostics_; }
  size_t module_count() const;
  size_t subscription_count() const { return subscriptions_.size(); }
  size_t patch_count() const;
  uint64_t instruction_count() const;

  // Internal integration points for tests and runtime event sites.
  void on_core_event(const CoreEvent& event) { (void)emit_event(to_event_payload(event)); }
  std::vector<DispatchResult> dispatch_named(std::string_view event_name);

 private:
  friend struct HookLoaderAccess;
  struct ModuleRuntime;
  struct ModRuntime;
  struct PatchRuntime;
  struct RuntimeData;
  struct Subscription;

  bool build_runtime(const Profile& profile, RuntimeData* out, std::string* error);
  bool apply_pending_reloads();
  void handle_native(gtts_adhoc::GttsBridge& bridge, gtts_adhoc::HValue* out, int argc,
                     gtts_adhoc::HObject** argv, int32_t native_id);

  Profile profile_;
  std::unique_ptr<RuntimeData> data_;
  std::vector<std::string> diagnostics_;
  std::map<std::string, std::string> state_;
  std::map<int, Subscription> subscriptions_;
  int next_subscription_ = 1;
  std::vector<std::string> pending_reloads_;
  bool in_frame_ = false;
  int frame_ = 0;
};

}  // namespace gt::mod
