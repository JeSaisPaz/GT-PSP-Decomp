// B7 raw hooks: typed function/symbol registry bindings and before/after/replace dispatcher.
#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "mod/profile.hpp"

namespace gt::mod {

enum class RawArgType { Void, Nil, Int, UInt, Long, ULong, Float, Double, GuestPtr };

struct RawSignature {
  RawArgType ret = RawArgType::Void;
  std::vector<RawArgType> args;
};

struct RawFunctionInfo {
  uint32_t addr = 0;
  uint32_t size = 0;
  std::string name;
  std::vector<std::string> aliases;
  std::string source;
  RawSignature signature;
  bool hookable = true;
};

struct RawHookError {
  std::string code;
  std::string message;
  bool ok() const { return code.empty(); }
};

// Guest-addressable memory for typed GuestPtr<T> access. Implementations must
// bounds-check every read/write and never expose host pointers.
class RawGuestMemory {
 public:
  virtual ~RawGuestMemory() = default;
  virtual bool read_bytes(uint32_t addr, void* dst, uint32_t len) const = 0;
  virtual bool write_bytes(uint32_t addr, const void* src, uint32_t len) = 0;
  virtual bool valid(uint32_t addr, uint32_t len) const = 0;
};

// Bounded 32-bit guest arena used by tests and the headless dispatcher.
class RawGuestArena : public RawGuestMemory {
 public:
  explicit RawGuestArena(uint32_t base, uint32_t size, uint8_t fill = 0);
  uint32_t base() const { return base_; }
  uint32_t size() const { return static_cast<uint32_t>(bytes_.size()); }
  bool read_bytes(uint32_t addr, void* dst, uint32_t len) const override;
  bool write_bytes(uint32_t addr, const void* src, uint32_t len) override;
  bool valid(uint32_t addr, uint32_t len) const override;
  uint8_t* raw() { return bytes_.data(); }
  const uint8_t* raw() const { return bytes_.data(); }

 private:
  bool in_bounds(uint32_t addr, uint32_t len) const;
  uint32_t base_ = 0;
  std::vector<uint8_t> bytes_;
};

template <typename T>
class GuestPtr {
 public:
  GuestPtr() = default;
  GuestPtr(RawGuestMemory* memory, uint32_t addr) : memory_(memory), addr_(addr) {}
  uint32_t address() const { return addr_; }
  RawGuestMemory* memory() const { return memory_; }
  bool valid() const { return memory_ != nullptr && memory_->valid(addr_, sizeof(T)); }
  bool read(T* out) const {
    return out != nullptr && memory_ != nullptr && memory_->read_bytes(addr_, out, sizeof(T));
  }
  bool write(const T& value) const {
    return memory_ != nullptr && memory_->write_bytes(addr_, &value, sizeof(T));
  }
  template <typename U>
  GuestPtr<U> cast() const { return GuestPtr<U>(memory_, addr_); }
  template <typename U>
  GuestPtr<U> offset(uint32_t bytes) const { return GuestPtr<U>(memory_, addr_ + bytes); }

 private:
  RawGuestMemory* memory_ = nullptr;
  uint32_t addr_ = 0;
};

struct RawValue {
  RawArgType kind = RawArgType::Void;
  int32_t i = 0;
  uint32_t u = 0;
  int64_t l = 0;
  uint64_t ul = 0;
  float f = 0.0f;
  double d = 0.0;
  uint32_t ptr = 0;

  static RawValue make_void() { return RawValue{}; }
  static RawValue make_int(int32_t v) { RawValue x; x.kind = RawArgType::Int; x.i = v; return x; }
  static RawValue make_uint(uint32_t v) { RawValue x; x.kind = RawArgType::UInt; x.u = v; return x; }
  static RawValue make_long(int64_t v) { RawValue x; x.kind = RawArgType::Long; x.l = v; return x; }
  static RawValue make_ulong(uint64_t v) { RawValue x; x.kind = RawArgType::ULong; x.ul = v; return x; }
  static RawValue make_float(float v) { RawValue x; x.kind = RawArgType::Float; x.f = v; return x; }
  static RawValue make_double(double v) { RawValue x; x.kind = RawArgType::Double; x.d = v; return x; }
  static RawValue make_ptr(uint32_t v) { RawValue x; x.kind = RawArgType::GuestPtr; x.ptr = v; return x; }
  template <typename T>
  GuestPtr<T> as_ptr(RawGuestMemory* memory) const { return GuestPtr<T>(memory, ptr); }
};

struct RawCall {
  uint32_t function = 0;
  std::vector<RawValue> args;
  RawValue ret;
  bool has_ret = false;
};

enum class RawHookMode { Before, After, Replace };

struct RawHookContext {
  RawHookMode mode = RawHookMode::Before;
  uint32_t function = 0;
  RawGuestMemory* memory = nullptr;
  std::function<bool(RawCall&, RawHookError*)> orig;
  bool orig_called = false;
  bool orig_result = false;
  bool skip_original = false;
  bool has_return = false;
  RawValue return_value;
  bool failed = false;
  RawHookError error;

  bool call_orig(RawCall& call, RawHookError* err = nullptr);
  void set_return(const RawValue& value) {
    has_return = true;
    return_value = value;
  }
  void fail(std::string code, std::string message) {
    failed = true;
    error = RawHookError{std::move(code), std::move(message)};
  }
};

using RawHookCallback = std::function<void(RawHookContext&, RawCall&)>;

struct RawHookRegistration {
  std::string mod_id;
  RawHookMode mode = RawHookMode::Before;
  RawHookCallback callback;
};

// Typed function registry (functions.json) with name/alias/address lookup.
class RawHookRegistry {
 public:
  bool load_file(const std::string& path, std::string* error = nullptr);
  bool load_text(std::string_view json, std::string* error = nullptr);
  void add(RawFunctionInfo info);

  const RawFunctionInfo* resolve(std::string_view name_or_addr) const;
  const RawFunctionInfo* find_addr(uint32_t addr) const;
  size_t size() const { return entries_.size(); }
  bool is_hookable(const RawFunctionInfo& info, std::string* reason = nullptr) const;

 private:
  void rebuild_indexes();
  std::vector<std::unique_ptr<RawFunctionInfo>> entries_;
  std::unordered_map<std::string, size_t> by_text_;
  std::unordered_map<uint32_t, size_t> by_addr_;
};

bool parse_raw_arg_type(std::string_view text, RawArgType* out);
const char* raw_arg_type_name(RawArgType type);

// Dispatcher: mod hooks are ordered deterministically per function.
class RawHookDispatcher {
 public:
  RawHookDispatcher() = default;
  explicit RawHookDispatcher(const RawHookRegistry* registry) : registry_(registry) {}

  void set_registry(const RawHookRegistry* registry) { registry_ = registry; }
  const RawHookRegistry* registry() const { return registry_; }
  void set_memory(RawGuestMemory* memory) { memory_ = memory; }
  RawGuestMemory* memory() const { return memory_; }

  // Inactive path: invoke() immediately calls original with no hook touching.
  void set_enabled(bool enabled) { enabled_ = enabled; }
  bool enabled() const { return enabled_; }
  void clear_hooks();
  void set_max_recursion_depth(uint32_t depth) { max_depth_ = depth; }

  struct RegisterResult {
    bool ok = false;
    std::string code;
    std::string message;
  };
  RegisterResult register_hook(const ProfileRawHook& hook, const std::string& mod_id,
                               bool mod_unsafe, RawHookCallback callback);
  RegisterResult register_hook_name(std::string_view function_name, RawHookMode mode,
                                    const std::string& mod_id, bool mod_unsafe,
                                    RawHookCallback callback);

  using OriginalFn = std::function<bool(RawCall&, RawHookError*)>;
  bool invoke(uint32_t addr, RawCall* call, const OriginalFn& original,
              RawHookError* error = nullptr);
  bool invoke_name(std::string_view name_or_addr, RawCall* call, const OriginalFn& original,
                   RawHookError* error = nullptr);

  bool has_hook(uint32_t addr) const;
  size_t hook_count(uint32_t addr) const;
  uint64_t invocation_count() const { return invocations_; }
  const std::vector<RawHookError>& errors() const { return errors_; }
  void clear_errors() { errors_.clear(); }

  static bool parse_mode(std::string_view mode, RawHookMode* out);
  static const char* mode_name(RawHookMode mode);

 private:
  struct HookEntry {
    std::string mod_id;
    RawHookMode mode = RawHookMode::Before;
    RawHookCallback callback;
    size_t sequence = 0;
  };
  bool dispatch_inner(uint32_t addr, RawCall* call, const OriginalFn& original, RawHookError* error);

  const RawHookRegistry* registry_ = nullptr;
  RawGuestMemory* memory_ = nullptr;
  bool enabled_ = true;
  uint32_t max_depth_ = 256;
  uint64_t invocations_ = 0;
  size_t next_sequence_ = 0;
  std::unordered_map<uint32_t, std::vector<HookEntry>> hooks_;
  std::vector<RawHookError> errors_;
};

}  // namespace gt::mod
