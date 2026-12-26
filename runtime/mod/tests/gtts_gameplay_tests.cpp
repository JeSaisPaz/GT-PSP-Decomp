// gtts:gameplay rule tests and GameplayCore vs GameplayDouble contract.
#include <cstdio>
#include <string>
#include <vector>

#include "mod/api/gtts_gameplay.hpp"

static int g_failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gtts;

static std::string describe(const Result& r) { return r.ok ? "ok" : "error:" + r.code; }

struct Observation {
  std::vector<std::string> results;
  RacePhase phase = RacePhase::None;
  RaceRules rules;
  bool operator==(const Observation&) const = default;
};

static Observation run_scenario(IGameplay& g) {
  Observation o;
  o.results.push_back(describe(g.race_phase(&o.phase)));
  o.results.push_back(describe(g.set_lap_limit(5)));
  o.results.push_back(describe(g.set_lap_limit(0)));
  o.results.push_back(describe(g.set_lap_limit(100)));
  o.results.push_back(describe(g.set_time_limit(120)));
  o.results.push_back(describe(g.set_time_limit(-1)));
  o.results.push_back(describe(g.set_time_limit(3601)));
  o.results.push_back(describe(g.set_ai_difficulty("hard")));
  o.results.push_back(describe(g.set_ai_difficulty("insane")));
  RaceTelemetry telemetry;
  AssistSettings assists;
  o.results.push_back(describe(g.telemetry(&telemetry)));
  o.results.push_back(describe(g.assists(&assists)));
  AssistSettings changed{false, false, true, true};
  o.results.push_back(describe(g.set_assists(changed)));
  o.results.push_back(describe(g.assists(&assists)));
  g.rules(&o.rules);
  return o;
}

int main() {
  GameplayCore core;
  RacePhase phase;
  RaceRules rules;
  CHECK(core.race_phase(&phase).ok && phase == RacePhase::Racing);
  CHECK(core.rules(&rules).ok && rules.lap_limit == 3 && rules.time_limit_seconds == 0 &&
        rules.ai_difficulty == Difficulty::Normal);
  CHECK(core.set_lap_limit(2).ok);
  CHECK(core.effective_laps_for(5) == 2);  // rule changes the race outcome deterministically
  CHECK(core.effective_laps_for(1) == 1);
  CHECK(core.rules(&rules).ok && rules.lap_limit == 2);
  CHECK(core.set_time_limit(0).ok && core.set_time_limit(3600).ok);
  CHECK(core.set_ai_difficulty("easy").ok);
  CHECK(core.set_ai_difficulty("").code == "invalid_difficulty");
  RaceTelemetry telemetry;
  CHECK(core.telemetry(&telemetry).ok && telemetry.phase == RacePhase::Racing && telemetry.lap == 1 &&
        telemetry.total_laps == 3 && telemetry.position == 1 && telemetry.field_size == 8);
  AssistSettings assists;
  CHECK(core.assists(&assists).ok && assists.abs && assists.tcs && !assists.asm_enabled && !assists.steering_assist);
  CHECK(core.set_assists(AssistSettings{false, false, true, true}).ok);
  CHECK(core.assists(&assists).ok && !assists.abs && !assists.tcs && assists.asm_enabled && assists.steering_assist);

  GameplayCore real;
  GameplayDouble dbl;
  const Observation rs = run_scenario(real);
  const Observation ds = run_scenario(dbl);
  CHECK(rs == ds);
  CHECK((rs.results == std::vector<std::string>{"ok", "ok", "error:invalid_laps", "error:invalid_laps",
                                                "ok", "error:invalid_time_limit", "error:invalid_time_limit",
                                                "ok", "error:invalid_difficulty", "ok", "ok", "ok", "ok"}));
  CHECK(rs.rules.lap_limit == 5 && rs.rules.time_limit_seconds == 120);
  CHECK(rs.rules.ai_difficulty == Difficulty::Hard);
  CHECK(rs.phase == RacePhase::Racing);

  std::vector<GameplayCallRecord> expected = {
      {"racePhase", true, {}}, {"setLapLimit", true, {}}, {"setLapLimit", false, "invalid_laps"},
      {"setLapLimit", false, "invalid_laps"}, {"setTimeLimit", true, {}},
      {"setTimeLimit", false, "invalid_time_limit"}, {"setTimeLimit", false, "invalid_time_limit"},
      {"setAiDifficulty", true, {}}, {"setAiDifficulty", false, "invalid_difficulty"},
      {"telemetry", true, {}}, {"assists", true, {}}, {"setAssists", true, {}}, {"assists", true, {}},
      {"rules", true, {}},
  };
  const std::string diff = dbl.expect_calls(expected);
  CHECK(diff.empty());
  if (!diff.empty()) std::fprintf(stderr, "gameplay call contract diff: %s\n", diff.c_str());

  int bindings = 0;
  for (const auto& b : native_bindings()) if (std::string(b.module) == "gtts:gameplay") bindings++;
  CHECK(bindings == 8);

  if (g_failures) {
    std::fprintf(stderr, "gtts_gameplay_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_gameplay_tests: ok\n");
  return 0;
}
