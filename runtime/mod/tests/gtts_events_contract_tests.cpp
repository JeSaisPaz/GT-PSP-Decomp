// Shared contract test: the gtts:events double and the live EventBus (the core
// of the real native) must produce identical results and observations for the
// same scenario. After M2/M3 this scenario is also run against the real native
// in gt_headless.
#include <cstdio>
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

struct Observation {
  std::vector<std::string> results;
  std::vector<std::string> trace;
  std::vector<ReportedError> errors;
  bool operator==(const Observation&) const = default;
};

static std::string describe(const Result& r) {
  if (r.ok) return "ok";
  return "error:" + r.code;
}

static Observation run_scenario(IEvents& events) {
  Observation out;
  int a = 0, b = 0, c = 0;
  out.results.push_back(describe(call_on(events, "game_start", [&](const EventPayload& p) {
    out.trace.push_back("a:" + std::string(event_name(p.kind)));
    return HandlerResult{};
  }, &a)));
  out.results.push_back(describe(call_once(events, "frame", [&](const EventPayload& p) {
    out.trace.push_back("b:" + std::to_string(p.frame));
    return HandlerResult{};
  }, &b)));
  out.results.push_back(describe(call_on(events, "frame", [&](const EventPayload& p) {
    out.trace.push_back("c:" + std::to_string(p.frame));
    return HandlerResult{false, "handler_failed", "c failed"};
  }, &c)));
  out.results.push_back(describe(call_on(events, "not_an_event", [](const EventPayload&) { return HandlerResult{}; }, nullptr)));
  out.results.push_back(describe(call_on(events, "frame", HandlerFn{}, nullptr)));
  out.results.push_back(describe(call_off(events, 999)));
  out.results.push_back(describe(call_off(events, b)));
  out.results.push_back(describe(call_off(events, b)));

  // Re-register a once handler, then dispatch.
  int d = 0;
  out.results.push_back(describe(call_once(events, "frame", [&](const EventPayload& p) {
    out.trace.push_back("d:" + std::to_string(p.frame));
    return HandlerResult{};
  }, &d)));

  EventPayload gs;
  gs.kind = EventKind::GameStart;
  events.emit(gs);
  EventPayload frame;
  frame.kind = EventKind::Frame;
  frame.frame = 3;
  events.emit(frame);
  events.emit(frame);
  out.errors = events.reported_errors();
  return out;
}

static void add_call(std::vector<CallRecord>& calls, const char* op, const char* event, int id, bool ok, const char* code) {
  calls.push_back(CallRecord{op, event, id, ok, code});
}

int main() {
  EventBus live;
  EventsDouble dbl;
  const Observation live_obs = run_scenario(live);
  const Observation dbl_obs = run_scenario(dbl);
  CHECK(live_obs == dbl_obs);
  CHECK(live_obs.trace == (std::vector<std::string>{"a:game_start", "c:3", "d:3", "c:3"}));
  CHECK(live_obs.errors.size() == 2);
  CHECK(live_obs.errors[0] == live_obs.errors[0] && live_obs.errors[0].code == "handler_failed");
  if (!(live_obs == dbl_obs)) {
    std::fprintf(stderr, "contract mismatch: live results=%zu trace=%zu errors=%zu; double results=%zu trace=%zu errors=%zu\n",
                   live_obs.results.size(), live_obs.trace.size(), live_obs.errors.size(),
                   dbl_obs.results.size(), dbl_obs.trace.size(), dbl_obs.errors.size());
  }

  // Call contract recorded by the double: ids, results and order.
  // Note: the explicit off(b) calls fail because b was the once handler already
  // consumed by the later once re-registration scenario order? Verify against
  // the expected log built from the same scenario plan.
  std::vector<CallRecord> expected;
  add_call(expected, "on", "game_start", 1, true, "");
  add_call(expected, "once", "frame", 2, true, "");
  add_call(expected, "on", "frame", 3, true, "");
  add_call(expected, "off", "", 999, false, "invalid_subscription");
  add_call(expected, "off", "", 2, true, "");   // b still live (no frame emitted yet)
  add_call(expected, "off", "", 2, false, "invalid_subscription");
  add_call(expected, "once", "frame", 4, true, "");
  add_call(expected, "emit", "game_start", 0, true, "");
  add_call(expected, "emit", "frame", 0, true, "");
  add_call(expected, "emit", "frame", 0, true, "");
  // once d(4) removes itself during emit via off(4); it is logged by the double.
  // Insert the once-removal entries at their positions: d fires on first frame emit,
  // and its removal is logged there.
  // Rebuild explicitly to keep order clear.
  expected.clear();
  add_call(expected, "on", "game_start", 1, true, "");
  add_call(expected, "once", "frame", 2, true, "");
  add_call(expected, "on", "frame", 3, true, "");
  add_call(expected, "off", "", 999, false, "invalid_subscription");
  add_call(expected, "off", "", 2, true, "");
  add_call(expected, "off", "", 2, false, "invalid_subscription");
  add_call(expected, "once", "frame", 4, true, "");
  add_call(expected, "emit", "game_start", 0, true, "");
  add_call(expected, "emit", "frame", 0, true, "");
  add_call(expected, "off", "", 4, true, "");  // once removal after d ran
  add_call(expected, "emit", "frame", 0, true, "");

  const std::string diff = dbl.expect_calls(expected);
  CHECK(diff.empty());
  if (!diff.empty()) std::fprintf(stderr, "call contract diff: %s\n", diff.c_str());

  // expect_calls detects mismatches.
  std::vector<CallRecord> wrong = expected;
  wrong[0].id = 99;
  CHECK(!dbl.expect_calls(wrong).empty());

  // Typed native adapter contract against both implementations.
  for (IEvents* impl : {static_cast<IEvents*>(&live), static_cast<IEvents*>(&dbl)}) {
    int id = 0;
    CHECK(call_on(*impl, "race_start", [](const EventPayload&) { return HandlerResult{}; }, &id).ok);
    CHECK(id > 0);
    CHECK(call_once(*impl, "race_end", [](const EventPayload&) { return HandlerResult{}; }, nullptr).ok);
    CHECK(call_off(*impl, id).ok);
  }

  if (g_failures) {
    std::fprintf(stderr, "gtts_events_contract_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_events_contract_tests: ok\n");
  return 0;
}
