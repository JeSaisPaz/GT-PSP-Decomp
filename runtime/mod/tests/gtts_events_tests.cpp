// gtts:events runtime tests: subscriptions, deterministic order, once/off,
// payloads, error-result reporting and native registry consistency.
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "mod/api/gtts.hpp"

static int g_failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gtts;

static HandlerResult ok_handler() { return HandlerResult{}; }

int main() {
  // Event name parsing and native bindings.
  const char* names[] = {"game_start", "menu_open", "race_start", "race_end", "tile_press", "frame"};
  EventKind kinds[] = {EventKind::GameStart, EventKind::MenuOpen, EventKind::RaceStart,
                       EventKind::RaceEnd, EventKind::TilePress, EventKind::Frame};
  for (int i = 0; i < 6; ++i) {
    EventKind parsed;
    CHECK(parse_event_name(names[i], &parsed));
    CHECK(parsed == kinds[i]);
    CHECK(std::string(event_name(kinds[i])) == names[i]);
  }
  CHECK(!parse_event_name("bogus", nullptr));
  const auto& bindings = native_bindings();
  std::vector<NativeBinding> event_bindings;
  for (const auto& b : bindings) if (std::string(b.module) == "gtts:events") event_bindings.push_back(b);
  CHECK(event_bindings.size() == 3);
  CHECK(std::string(event_bindings[0].module) == "gtts:events" && std::string(event_bindings[0].name) == "on" &&
        std::string(event_bindings[0].native_id) == "gtts_events_on");
  CHECK(std::string(event_bindings[1].native_id) == "gtts_events_once");
  CHECK(std::string(event_bindings[2].native_id) == "gtts_events_off");
  int registered = 0;
  register_gtts_natives([&](const NativeBinding& b) {
    registered++;
    CHECK(b.native_id != nullptr);
  });
  CHECK(registered == static_cast<int>(bindings.size()));
  {
    // Every registered native id appears in the generated registry.
    std::ifstream in(std::string(GT_REPO_ROOT) + "/api/gtts-registry.json");
    std::stringstream buffer;
    buffer << in.rdbuf();
    const std::string registry = buffer.str();
    for (const auto& b : bindings) CHECK(registry.find(b.native_id) != std::string::npos);
  }

  // Registration, ids, off, errors.
  EventBus bus;
  int id1 = 0, id2 = 0, id3 = 0;
  CHECK(bus.on(EventKind::Frame, [](const EventPayload&) { return ok_handler(); }, &id1).ok);
  CHECK(bus.once(EventKind::Frame, [](const EventPayload&) { return ok_handler(); }, &id2).ok);
  CHECK(bus.on(EventKind::Frame, [](const EventPayload&) { return ok_handler(); }, &id3).ok);
  CHECK(id1 == 1 && id2 == 2 && id3 == 3);
  CHECK(bus.live_subscriptions() == 3);
  CHECK(!call_on(bus, "bogus", [](const EventPayload&) { return ok_handler(); }, nullptr).ok);
  CHECK(call_on(bus, "bogus", [](const EventPayload&) { return ok_handler(); }, nullptr).code == "invalid_event");
  CHECK(call_on(bus, "frame", HandlerFn{}, nullptr).code == "invalid_handler");
  CHECK(call_off(bus, 0).code == "invalid_subscription");
  CHECK(call_off(bus, 99).code == "invalid_subscription");
  CHECK(call_off(bus, id2).ok);
  CHECK(bus.live_subscriptions() == 2);
  CHECK(!bus.off(id2).ok);
  CHECK(bus.off(id2).code == "invalid_subscription");

  // Deterministic dispatch order, once unregister, error report isolation.
  EventBus ordered;
  std::vector<int> calls;
  int err_id = 0;
  ordered.on(EventKind::Frame, [&](const EventPayload& p) { calls.push_back(1); return HandlerResult{}; }, nullptr);
  ordered.on(EventKind::Frame, [&](const EventPayload& p) {
    calls.push_back(2);
    return HandlerResult{false, "handler_failed", "handler 2 failed"};
  }, &err_id);
  ordered.once(EventKind::Frame, [&](const EventPayload& p) { calls.push_back(3); return HandlerResult{}; }, nullptr);
  ordered.on(EventKind::Frame, [&](const EventPayload& p) { calls.push_back(4); return HandlerResult{}; }, nullptr);
  EventPayload frame;
  frame.kind = EventKind::Frame;
  frame.frame = 7;
  ordered.emit(frame);
  CHECK((calls == std::vector<int>{1, 2, 3, 4}));
  CHECK(ordered.reported_errors().size() == 1);
  CHECK(ordered.reported_errors()[0].code == "handler_failed");
  CHECK(ordered.reported_errors()[0].message == "handler 2 failed");
  CHECK(ordered.reported_errors()[0].subscription_id == err_id);
  CHECK(ordered.reported_errors()[0].event == EventKind::Frame);
  calls.clear();
  ordered.emit(frame);
  CHECK((calls == std::vector<int>{1, 2, 4}));  // once handler gone; others continue
  CHECK(ordered.reported_errors().size() == 2);

  // Payload fields reach handlers.
  EventBus payload_bus;
  std::string seen_menu, seen_course;
  int seen_frame = -1;
  payload_bus.on(EventKind::MenuOpen, [&](const EventPayload& p) {
    seen_menu = p.menu_id;
    return HandlerResult{};
  }, nullptr);
  payload_bus.on(EventKind::RaceStart, [&](const EventPayload& p) {
    seen_course = p.course_id;
    return HandlerResult{};
  }, nullptr);
  payload_bus.on(EventKind::Frame, [&](const EventPayload& p) {
    seen_frame = p.frame;
    return HandlerResult{};
  }, nullptr);
  EventPayload menu;
  menu.kind = EventKind::MenuOpen;
  menu.menu_id = "main_menu";
  payload_bus.emit(menu);
  EventPayload race;
  race.kind = EventKind::RaceStart;
  race.course_id = "course_a";
  payload_bus.emit(race);
  EventPayload f2;
  f2.kind = EventKind::Frame;
  f2.frame = 42;
  payload_bus.emit(f2);
  CHECK(seen_menu == "main_menu");
  CHECK(seen_course == "course_a");
  CHECK(seen_frame == 42);

  // Removing or adding subscriptions during a dispatch affects the next dispatch.
  EventBus dynamic;
  std::vector<int> d;
  int a = 0, b = 0, c = 0;
  dynamic.on(EventKind::Frame, [&](const EventPayload&) {
    d.push_back(1);
    dynamic.off(b);
    dynamic.on(EventKind::Frame, [&](const EventPayload&) { d.push_back(4); return HandlerResult{}; }, nullptr);
    return HandlerResult{};
  }, &a);
  dynamic.on(EventKind::Frame, [&](const EventPayload&) { d.push_back(2); return HandlerResult{}; }, &b);
  dynamic.on(EventKind::Frame, [&](const EventPayload&) { d.push_back(3); return HandlerResult{}; }, &c);
  dynamic.emit(frame);
  CHECK((d == std::vector<int>{1, 2, 3}));
  d.clear();
  dynamic.emit(frame);
  CHECK((d == std::vector<int>{1, 3, 4}));  // b was removed, new handler runs next dispatch

  // Once handler that errors is still removed after one run.
  EventBus once_err;
  int once_calls = 0;
  once_err.once(EventKind::RaceEnd, [&](const EventPayload&) {
    once_calls++;
    return HandlerResult{false, "bad_end", "nope"};
  }, nullptr);
  EventPayload end;
  end.kind = EventKind::RaceEnd;
  once_err.emit(end);
  once_err.emit(end);
  CHECK(once_calls == 1);
  CHECK(once_err.reported_errors().size() == 1);

  // Native adapters.
  EventBus adapted;
  int adapted_id = 0;
  CHECK(call_on(adapted, "menu_open", [](const EventPayload&) { return ok_handler(); }, &adapted_id).ok);
  CHECK(adapted_id == 1);
  CHECK(call_once(adapted, "race_start", [](const EventPayload&) { return ok_handler(); }, nullptr).ok);
  CHECK(call_off(adapted, adapted_id).ok);
  CHECK(adapted.live_subscriptions() == 1);

  if (g_failures) {
    std::fprintf(stderr, "gtts_events_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_events_tests: ok\n");
  return 0;
}
