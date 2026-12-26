// gtts:events live implementation (deterministic subscriptions and dispatch).
#include "mod/api/gtts.hpp"

#include <utility>

namespace gtts {

Result EventBus::subscribe(bool once, EventKind event, HandlerFn handler, int* out_subscription) {
  if (!handler) return Result::fail("invalid_handler", "handler must be callable");
  const int id = next_id_++;
  entries_.push_back(Entry{id, event, std::move(handler), once});
  if (out_subscription) *out_subscription = id;
  return Result::success();
}

Result EventBus::on(EventKind event, HandlerFn handler, int* out_subscription) {
  return subscribe(false, event, std::move(handler), out_subscription);
}

Result EventBus::once(EventKind event, HandlerFn handler, int* out_subscription) {
  return subscribe(true, event, std::move(handler), out_subscription);
}

Result EventBus::off(int subscription) {
  for (auto it = entries_.begin(); it != entries_.end(); ++it) {
    if (it->id == subscription) {
      entries_.erase(it);
      return Result::success();
    }
  }
  return Result::fail("invalid_subscription", "unknown subscription: " + std::to_string(subscription));
}

bool EventBus::has_subscription(int id) const {
  for (const auto& entry : entries_) {
    if (entry.id == id) return true;
  }
  return false;
}

void EventBus::emit(const EventPayload& payload) {
  // Snapshot: subscriptions added or removed by a handler affect the next
  // dispatch, never the current one.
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

Result call_on(IEvents& events, std::string_view event, HandlerFn handler, int* out_subscription) {
  EventKind kind;
  if (!parse_event_name(event, &kind)) {
    return Result::fail("invalid_event", "unknown event: " + std::string(event));
  }
  if (!handler) return Result::fail("invalid_handler", "handler must be callable");
  return events.on(kind, std::move(handler), out_subscription);
}

Result call_once(IEvents& events, std::string_view event, HandlerFn handler, int* out_subscription) {
  EventKind kind;
  if (!parse_event_name(event, &kind)) {
    return Result::fail("invalid_event", "unknown event: " + std::string(event));
  }
  if (!handler) return Result::fail("invalid_handler", "handler must be callable");
  return events.once(kind, std::move(handler), out_subscription);
}

Result call_off(IEvents& events, int subscription) {
  if (subscription <= 0) {
    return Result::fail("invalid_subscription", "unknown subscription: " + std::to_string(subscription));
  }
  return events.off(subscription);
}

}  // namespace gtts
