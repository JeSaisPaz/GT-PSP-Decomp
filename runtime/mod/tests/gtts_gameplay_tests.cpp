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

static RaceSpec described_race() {
  return RaceSpec{.course_id = "r_autumn_ps2",
                  .laps = 2,
                  .opponents = {{"s2000_99", 40, 0}, {"viper_gts_99", 100, 5}, {"_500_f_65", 0, 120}},
                  .prizes = {30000, 10000},
                  .player_car_id = "ac_427_sc_66",
                  .start_type = "rolling",
                  .time_limit_seconds = 300,
                  .assists = {.tcs = 3}};
}

// What launch_race answers when `change` has been at the race above.
template <class Change>
static std::string refused(Change change) {
  GameplayCore core;
  RaceSpec spec = described_race();
  change(core, spec);
  const Result r = core.launch_race(spec);
  CHECK(r.ok == core.launched().has_value());
  return r.code;
}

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
  o.results.push_back(describe(g.set_assists(RaceAssists{.tcs = 0, .asm_enabled = true, .steering_assist = 2})));
  o.results.push_back(describe(g.assists(&assists)));
  g.rules(&o.rules);
  o.results.push_back(describe(g.launch_race(described_race())));
  o.results.push_back(describe(g.launch_race(described_race())));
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
  // The next race's assists leave the player's own alone.
  CHECK(core.set_assists(RaceAssists{.tcs = 10}).ok && core.next_assists().tcs == 10);
  CHECK(core.assists(&assists).ok && assists == AssistSettings{});
  CHECK(core.set_assists(RaceAssists{.tcs = 11}).code == "invalid_assists");
  CHECK(core.set_assists(RaceAssists{.steering_assist = 3}).code == "invalid_assists");
  CHECK(core.next_assists().tcs == 10);

  std::vector<OpponentSpec> grid;
  const OpponentSpec s2000{"s2000_99", 100, 120};
  CHECK(core.set_opponents({}).code == "invalid_opponent");
  CHECK(core.set_opponents({s2000, s2000, s2000, s2000}).code == "invalid_opponent");
  CHECK(core.set_opponents({{"civic_type_r_ek_97", 50, 0}}).code == "invalid_opponent");
  CHECK(core.set_opponents({{"s2000_99", 101, 0}}).code == "invalid_opponent");
  CHECK(core.set_opponents({{"s2000_99", 50, 121}}).code == "invalid_opponent");
  CHECK(core.opponents(&grid).ok && grid.empty());
  CHECK(core.set_opponents({s2000, s2000, s2000}).ok && core.opponents(&grid).ok && grid.size() == 3);
  CHECK(core.clear_opponents().ok && core.opponents(&grid).ok && grid.empty());

  using Core = GameplayCore;
  CHECK(refused([](Core&, RaceSpec&) {}) == "");
  CHECK(refused([](Core&, RaceSpec& s) { s.opponents.clear(); s.prizes.clear(); }) == "");
  CHECK(refused([](Core&, RaceSpec& s) { s.course_id = "nurburgring"; }) == "invalid_course");
  CHECK(refused([](Core&, RaceSpec& s) { s.course_id = "r_montecarlo_ps2"; }) == "invalid_course");
  CHECK(refused([](Core&, RaceSpec& s) { s.laps = 0; }) == "invalid_laps");
  CHECK(refused([](Core&, RaceSpec& s) { s.laps = 100; }) == "invalid_laps");
  CHECK(refused([](Core&, RaceSpec& s) { s.time_limit_seconds = 3601; }) == "invalid_time_limit");
  CHECK(refused([](Core&, RaceSpec& s) { s.start_type = "staggered"; }) == "invalid_start_type");
  CHECK(refused([](Core&, RaceSpec& s) { s.player_start_delay_seconds = 121; }) == "invalid_start_type");
  CHECK(refused([](Core&, RaceSpec& s) { s.assists.tcs = -1; }) == "invalid_assists");
  CHECK(refused([](Core&, RaceSpec& s) { s.opponents.push_back(s.opponents[0]); }) == "invalid_opponent");
  CHECK(refused([](Core&, RaceSpec& s) { s.prizes = {1, 2, 3, 4, 5}; }) == "invalid_prize");
  CHECK(refused([](Core&, RaceSpec& s) { s.prizes = {-1}; }) == "invalid_prize");
  CHECK(refused([](Core&, RaceSpec& s) { s.player_car_id = "nope"; }) == "invalid_car");
  CHECK(refused([](Core&, RaceSpec& s) { s.course_id = "grandcanyon_ps2"; }) == "invalid_car");
  CHECK(refused([](Core&, RaceSpec& s) { s.course_id = "grandcanyon_ps2"; s.player_car_id = "s2000_99"; }) == "");
  CHECK(refused([](Core&, RaceSpec& s) { s.course_id = "grandcanyon_ps2"; s.opponents[1].car_id = "_787b_91"; }) ==
        "invalid_opponent");
  CHECK(refused([](Core& c, RaceSpec& s) { s.player_car_id.reset(); c.set_player_has_car(false); }) == "invalid_car");
  CHECK(refused([](Core& c, RaceSpec&) { c.set_place(RacePlace::None); }) == "unavailable");
  CHECK(refused([](Core& c, RaceSpec&) { c.set_place(RacePlace::OtherMenu); }) == "wrong_menu");
  CHECK(refused([](Core& c, RaceSpec&) { c.set_place(RacePlace::Race); }) == "race_in_progress");

  GameplayCore real;
  GameplayDouble dbl;
  const Observation rs = run_scenario(real);
  const Observation ds = run_scenario(dbl);
  CHECK(rs == ds);
  CHECK((rs.results == std::vector<std::string>{"ok", "ok", "error:invalid_laps", "error:invalid_laps",
                                                "ok", "error:invalid_time_limit", "error:invalid_time_limit",
                                                "ok", "error:invalid_difficulty", "ok", "ok", "ok", "ok",
                                                "ok", "error:race_in_progress"}));
  CHECK(rs.rules.lap_limit == 5 && rs.rules.time_limit_seconds == 120);
  CHECK(rs.rules.ai_difficulty == Difficulty::Hard);
  CHECK(rs.phase == RacePhase::Racing);

  std::vector<GameplayCallRecord> expected = {
      {"racePhase", true, {}}, {"setLapLimit", true, {}}, {"setLapLimit", false, "invalid_laps"},
      {"setLapLimit", false, "invalid_laps"}, {"setTimeLimit", true, {}},
      {"setTimeLimit", false, "invalid_time_limit"}, {"setTimeLimit", false, "invalid_time_limit"},
      {"setAiDifficulty", true, {}}, {"setAiDifficulty", false, "invalid_difficulty"},
      {"telemetry", true, {}}, {"assists", true, {}}, {"setAssists", true, {}}, {"assists", true, {}},
      {"rules", true, {}}, {"launchRace", true, {}}, {"launchRace", false, "race_in_progress"},
  };
  const std::string diff = dbl.expect_calls(expected);
  CHECK(diff.empty());
  if (!diff.empty()) std::fprintf(stderr, "gameplay call contract diff: %s\n", diff.c_str());

  int bindings = 0;
  for (const auto& b : native_bindings()) if (std::string(b.module) == "gtts:gameplay") bindings++;
  CHECK(bindings == 12);

  if (g_failures) {
    std::fprintf(stderr, "gtts_gameplay_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_gameplay_tests: ok\n");
  return 0;
}
