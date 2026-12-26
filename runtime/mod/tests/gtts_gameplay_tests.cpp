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
  std::vector<OpponentSpec> opponents;
  std::optional<RaceLaunchSpec> last_launch;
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
  o.results.push_back(describe(g.last_launch(&o.last_launch)));
  o.results.push_back(describe(g.set_opponents({})));
  o.results.push_back(describe(g.set_opponents({
      OpponentSpec{"civic_type_r_ek_97", 70, 0, 100},
      OpponentSpec{"s2000_99", 80, 5000, 105},
  })));
  o.results.push_back(describe(g.opponents(&o.opponents)));
  RaceLaunchSpec bad_course;
  bad_course.course_id = "bad course!";
  o.results.push_back(describe(g.launch_race(bad_course)));
  RaceLaunchSpec launch;
  launch.course_id = "tsukuba";
  launch.reverse = false;
  launch.laps = 5;
  launch.time_limit_seconds = 0;
  launch.ai_difficulty = "hard";
  launch.start_type = "staggered";
  launch.player_start_delay_ms = 12000;
  launch.assists = AssistSettings{true, false, false, false};
  launch.opponents = {OpponentSpec{"nsx_r_02", 90, 0, 100}};
  o.results.push_back(describe(g.launch_race(launch)));
  o.results.push_back(describe(g.launch_race(launch)));
  o.results.push_back(describe(g.last_launch(&o.last_launch)));
  o.results.push_back(describe(g.opponents(&o.opponents)));
  o.results.push_back(describe(g.clear_opponents()));
  o.results.push_back(describe(g.opponents(&o.opponents)));
  g.race_phase(&o.phase);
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

  // Custom AI roster validation
  std::vector<OpponentSpec> grid;
  CHECK(core.opponents(&grid).ok && grid.empty());
  CHECK(core.set_opponents({}).code == "invalid_opponent");
  CHECK(core.set_opponents({OpponentSpec{"", 50, 0, 100}}).code == "invalid_opponent");
  CHECK(core.set_opponents({OpponentSpec{"bad car", 50, 0, 100}}).code == "invalid_opponent");
  CHECK(core.set_opponents({OpponentSpec{"nsx_r_02", 101, 0, 100}}).code == "invalid_opponent");
  CHECK(core.set_opponents({OpponentSpec{"nsx_r_02", 50, -1, 100}}).code == "invalid_opponent");
  CHECK(core.set_opponents({OpponentSpec{"nsx_r_02", 50, 180001, 100}}).code == "invalid_opponent");
  CHECK(core.set_opponents({OpponentSpec{"nsx_r_02", 50, 0, 49}}).code == "invalid_opponent");
  CHECK(core.set_opponents({OpponentSpec{"nsx_r_02", 50, 0, 151}}).code == "invalid_opponent");
  std::vector<OpponentSpec> too_many(16, OpponentSpec{"nsx_r_02", 50, 0, 100});
  CHECK(core.set_opponents(too_many).code == "invalid_opponent");
  CHECK(core.set_opponents({OpponentSpec{"civic_type_r_ek_97", 65, 0, 100},
                            OpponentSpec{"integra_type_r_dc2_98", 72, 1500, 102}})
            .ok);
  CHECK(core.opponents(&grid).ok && grid.size() == 2 && grid[1].car_id == "integra_type_r_dc2_98");

  // Direct race launcher validation
  std::optional<RaceLaunchSpec> last;
  CHECK(core.last_launch(&last).ok && !last.has_value());
  RaceLaunchSpec spec;
  spec.course_id = "nurburgring";
  spec.reverse = false;
  spec.laps = 1;
  spec.time_limit_seconds = 0;
  spec.ai_difficulty = "hard";
  spec.start_type = "staggered";
  spec.player_start_delay_ms = 45000;
  spec.assists = AssistSettings{true, false, false, false};

  RaceLaunchSpec invalid = spec;
  invalid.course_id = "";
  CHECK(core.launch_race(invalid).code == "invalid_course");
  invalid = spec;
  invalid.laps = 0;
  CHECK(core.launch_race(invalid).code == "invalid_laps");
  invalid = spec;
  invalid.time_limit_seconds = 3601;
  CHECK(core.launch_race(invalid).code == "invalid_time_limit");
  invalid = spec;
  invalid.ai_difficulty = "pro";
  CHECK(core.launch_race(invalid).code == "invalid_difficulty");
  invalid = spec;
  invalid.start_type = "flying";
  CHECK(core.launch_race(invalid).code == "invalid_start_type");
  invalid = spec;
  invalid.player_start_delay_ms = 180001;
  CHECK(core.launch_race(invalid).code == "invalid_start_type");
  invalid = spec;
  invalid.opponents = {OpponentSpec{"nsx_r_02", -5, 0, 100}};
  CHECK(core.launch_race(invalid).code == "invalid_opponent");

  // Empty spec.opponents keeps existing setOpponents() roster
  CHECK(core.launch_race(spec).ok);
  CHECK(core.race_phase(&phase).ok && phase == RacePhase::Countdown);
  CHECK(core.telemetry(&telemetry).ok && telemetry.phase == RacePhase::Countdown &&
        telemetry.total_laps == 1 && telemetry.field_size == 3);
  CHECK(core.opponents(&grid).ok && grid.size() == 2);
  CHECK(core.last_launch(&last).ok && last.has_value() && last->course_id == "nurburgring" &&
        last->player_start_delay_ms == 45000);
  CHECK(core.launch_race(spec).code == "race_in_progress");

  // After race completes, another launch succeeds
  core.set_race_phase(RacePhase::Results);
  spec.opponents = {OpponentSpec{"mercedes_300sl_54", 85, 0, 100}};
  CHECK(core.launch_race(spec).ok);
  CHECK(core.opponents(&grid).ok && grid.size() == 1 && grid[0].car_id == "mercedes_300sl_54");
  CHECK(core.clear_opponents().ok);
  CHECK(core.opponents(&grid).ok && grid.empty());

  GameplayCore real;
  GameplayDouble dbl;
  const Observation rs = run_scenario(real);
  const Observation ds = run_scenario(dbl);
  CHECK(rs == ds);
  CHECK((rs.results == std::vector<std::string>{
            "ok", "ok", "error:invalid_laps", "error:invalid_laps", "ok", "error:invalid_time_limit",
            "error:invalid_time_limit", "ok", "error:invalid_difficulty", "ok", "ok", "ok", "ok", "ok",
            "error:invalid_opponent", "ok", "ok", "error:invalid_course", "ok", "error:race_in_progress",
            "ok", "ok", "ok", "ok"}));
  CHECK(rs.rules.lap_limit == 5 && rs.rules.time_limit_seconds == 0);
  CHECK(rs.rules.ai_difficulty == Difficulty::Hard);
  CHECK(rs.phase == RacePhase::Countdown);
  CHECK(rs.last_launch.has_value() && rs.last_launch->course_id == "tsukuba");
  CHECK(rs.opponents.empty());

  std::vector<GameplayCallRecord> expected = {
      {"racePhase", true, {}}, {"setLapLimit", true, {}}, {"setLapLimit", false, "invalid_laps"},
      {"setLapLimit", false, "invalid_laps"}, {"setTimeLimit", true, {}},
      {"setTimeLimit", false, "invalid_time_limit"}, {"setTimeLimit", false, "invalid_time_limit"},
      {"setAiDifficulty", true, {}}, {"setAiDifficulty", false, "invalid_difficulty"},
      {"telemetry", true, {}}, {"assists", true, {}}, {"setAssists", true, {}}, {"assists", true, {}},
      {"lastLaunch", true, {}}, {"setOpponents", false, "invalid_opponent"}, {"setOpponents", true, {}},
      {"opponents", true, {}}, {"launchRace", false, "invalid_course"}, {"launchRace", true, {}},
      {"launchRace", false, "race_in_progress"}, {"lastLaunch", true, {}}, {"opponents", true, {}},
      {"clearOpponents", true, {}}, {"opponents", true, {}}, {"racePhase", true, {}}, {"rules", true, {}},
  };
  const std::string diff = dbl.expect_calls(expected);
  CHECK(diff.empty());
  if (!diff.empty()) std::fprintf(stderr, "gameplay call contract diff: %s\n", diff.c_str());

  int bindings = 0;
  for (const auto& b : native_bindings()) if (std::string(b.module) == "gtts:gameplay") bindings++;
  CHECK(bindings == 13);

  if (g_failures) {
    std::fprintf(stderr, "gtts_gameplay_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_gameplay_tests: ok\n");
  return 0;
}
