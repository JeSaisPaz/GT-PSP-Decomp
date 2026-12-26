// gtts:events test double for the standalone runner: fixture semantics with an
// asserted call contract. Kept in sync with EventBus by gtts_events_contract_tests.
#include "mod/api/gtts.hpp"

#include <utility>

namespace gtts {

Result EventsDouble::subscribe(const char* op, bool once, EventKind event, HandlerFn handler, int* out_subscription) {
  if (!handler) {
    calls_.push_back(CallRecord{op, event_name(event), 0, false, "invalid_handler"});
    return Result::fail("invalid_handler", "handler must be callable");
  }
  const int id = next_id_++;
  entries_.push_back(Entry{id, event, std::move(handler), once});
  if (out_subscription) *out_subscription = id;
  calls_.push_back(CallRecord{op, event_name(event), id, true, {}});
  return Result::success();
}

Result EventsDouble::on(EventKind event, HandlerFn handler, int* out_subscription) {
  return subscribe("on", false, event, std::move(handler), out_subscription);
}

Result EventsDouble::once(EventKind event, HandlerFn handler, int* out_subscription) {
  return subscribe("once", true, event, std::move(handler), out_subscription);
}

Result EventsDouble::off(int subscription) {
  for (auto it = entries_.begin(); it != entries_.end(); ++it) {
    if (it->id == subscription) {
      entries_.erase(it);
      calls_.push_back(CallRecord{"off", "", subscription, true, {}});
      return Result::success();
    }
  }
  calls_.push_back(CallRecord{"off", "", subscription, false, "invalid_subscription"});
  return Result::fail("invalid_subscription", "unknown subscription: " + std::to_string(subscription));
}

void EventsDouble::emit(const EventPayload& payload) {
  calls_.push_back(CallRecord{"emit", event_name(payload.kind), 0, true, {}});
  const std::vector<Entry> snapshot = entries_;
  for (const auto& entry : snapshot) {
    if (entry.event != payload.kind) continue;
    const HandlerResult result = entry.handler ? entry.handler(payload) : HandlerResult{false, "invalid_handler", "handler was cleared"};
    if (entry.once) off(entry.id);
    if (!result.ok) {
      reported_.push_back(ReportedError{
          entry.id,
          payload.kind,
          result.code.empty() ? "handler_error" : result.code,
          result.message.empty() ? "handler returned an error result" : result.message,
      });
    }
  }
}

std::string EventsDouble::expect_calls(const std::vector<CallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + "/" + expected[i].event +
             " id=" + std::to_string(expected[i].id) + " ok=" + (expected[i].ok ? "1" : "0") +
             ", got " + calls_[i].op + "/" + calls_[i].event + " id=" + std::to_string(calls_[i].id) +
             " ok=" + (calls_[i].ok ? "1" : "0");
    }
  }
  return {};
}

}  // namespace gtts
