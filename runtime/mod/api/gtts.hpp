// GTTS standard library runtime surface (internal to the runtime; gtts:* is
// the only public API). MIT licensed.
#pragma once

#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace gtts {

// Typed ok | error result; matches the generated <Module>Result<T> envelope.
struct Result {
  bool ok = false;
  std::string code;
  std::string message;

  static Result success() { return Result{true, {}, {}}; }
  static Result fail(std::string error_code, std::string error_message) {
    return Result{false, std::move(error_code), std::move(error_message)};
  }
};

// Permission grant derived from the resolved mod manifest (plus the owner's
// installation grant). Native resolution and unsafe-module cores consume this;
// nothing is inferred from the native being called.
struct ModGrant {
  std::string mod_id;
  std::vector<std::string> permissions;
  bool unsafe = false;
  bool player_granted = false;

  bool has_permission(std::string_view permission) const;
  // Safe high-level bindings (empty permission, not unsafe) are always allowed.
  // Permissioned/unsafe bindings require unsafe = true, player_granted = true
  // and the named permission from the manifest.
  bool allows(std::string_view permission, bool binding_unsafe) const;
};

// One export of a gtts:* module in the single runtime native table.
struct NativeBinding {
  const char* module;
  const char* name;
  const char* native_id;
  const char* permission = nullptr;  // manifest permission required; null = none
  bool unsafe = false;               // true for gtts:unsafe/* modules
};

const std::vector<NativeBinding>& native_bindings();

// True when the binding's module permission/unsafe requirements are satisfied.
bool binding_allowed(const NativeBinding& binding, const ModGrant& grant);

// Per-mod native resolution: only kernel-mediated imports (module, export) or
// an explicitly granted native id resolve; a grant without the matching
// permission/unsafe flag yields nullptr. There is deliberately no global bare
// name table: hosts must look up imports or granted ids.
const NativeBinding* resolve_gtts_native(const ModGrant& grant, std::string_view module,
                                         std::string_view name);
const NativeBinding* resolve_gtts_native_id(const ModGrant& grant, std::string_view native_id);

template <typename Add>
void register_gtts_natives(Add&& add) {
  for (const auto& binding : native_bindings()) add(binding);
}

// gtts:events ---------------------------------------------------------------
enum class EventKind { GameStart, MenuOpen, RaceStart, RaceEnd, TilePress, Frame };

bool parse_event_name(std::string_view name, EventKind* out);
const char* event_name(EventKind kind);

struct EventPayload {
  EventKind kind = EventKind::GameStart;
  int frame = 0;
  std::string menu_id;
  std::string course_id;
};

struct HandlerResult {
  bool ok = true;
  std::string code;
  std::string message;
};

using HandlerFn = std::function<HandlerResult(const EventPayload&)>;

struct ReportedError {
  int subscription_id = 0;
  EventKind event = EventKind::GameStart;
  std::string code;
  std::string message;
  bool operator==(const ReportedError&) const = default;
};

class IEvents {
 public:
  virtual ~IEvents() = default;
  virtual Result on(EventKind event, HandlerFn handler, int* out_subscription) = 0;
  virtual Result once(EventKind event, HandlerFn handler, int* out_subscription) = 0;
  virtual Result off(int subscription) = 0;
  virtual void emit(const EventPayload& payload) = 0;
  virtual const std::vector<ReportedError>& reported_errors() const = 0;
};

// Live implementation used behind the runtime native table.
class EventBus final : public IEvents {
 public:
  Result on(EventKind event, HandlerFn handler, int* out_subscription) override;
  Result once(EventKind event, HandlerFn handler, int* out_subscription) override;
  Result off(int subscription) override;
  void emit(const EventPayload& payload) override;
  const std::vector<ReportedError>& reported_errors() const override { return reported_; }
  int live_subscriptions() const { return static_cast<int>(entries_.size()); }
  bool has_subscription(int id) const;

 private:
  Result subscribe(bool once, EventKind event, HandlerFn handler, int* out_subscription);
  struct Entry {
    int id = 0;
    EventKind event = EventKind::GameStart;
    HandlerFn handler;
    bool once = false;
  };
  std::vector<Entry> entries_;  // registration order
  int next_id_ = 1;             // monotonic; ids are never reused
  std::vector<ReportedError> reported_;
};

// Typed native adapters: runtime native wrappers (B6/G3) parse ABI values into
// these calls; the standalone runner uses the double through the same calls.
Result call_on(IEvents& events, std::string_view event, HandlerFn handler, int* out_subscription);
Result call_once(IEvents& events, std::string_view event, HandlerFn handler, int* out_subscription);
Result call_off(IEvents& events, int subscription);

// Per-module test double with fixture data and an asserted call contract.
struct CallRecord {
  std::string op;       // "on", "once", "off", "emit"
  std::string event;
  int id = 0;
  bool ok = true;
  std::string code;
  bool operator==(const CallRecord&) const = default;
};

class EventsDouble final : public IEvents {
 public:
  EventsDouble() = default;
  Result on(EventKind event, HandlerFn handler, int* out_subscription) override;
  Result once(EventKind event, HandlerFn handler, int* out_subscription) override;
  Result off(int subscription) override;
  void emit(const EventPayload& payload) override;
  const std::vector<ReportedError>& reported_errors() const override { return reported_; }
  const std::vector<CallRecord>& calls() const { return calls_; }
  // Returns "" when calls == expected, otherwise a description of the first diff.
  std::string expect_calls(const std::vector<CallRecord>& expected) const;

 private:
  Result subscribe(const char* op, bool once, EventKind event, HandlerFn handler, int* out_subscription);
  struct Entry {
    int id = 0;
    EventKind event = EventKind::GameStart;
    HandlerFn handler;
    bool once = false;
  };
  std::vector<Entry> entries_;
  int next_id_ = 1;
  std::vector<CallRecord> calls_;
  std::vector<ReportedError> reported_;
};

}  // namespace gtts
