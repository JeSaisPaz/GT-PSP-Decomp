// Shared gameplay contract: GameplayCore and GameplayDouble agree on results,
// rules snapshots and call logs; the double's call contract is asserted.
#include <cstdio>
#include <string>
#include <vector>

#include "mod/api/gtts_gameplay.hpp"

static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

using namespace gtts;

struct Obs {
  std::vector<std::string> results;
  RaceRules rules;
  std::vector<OpponentSpec> opponents;
  std::optional<RaceLaunchSpec> last_launch;
  bool operator==(const Obs&) const = default;
};
static std::string d(const Result& r) { return r.ok ? "ok" : "error:" + r.code; }
static Obs run(IGameplay& g) {
  Obs o;
  o.results.push_back(d(g.set_lap_limit(7)));
  o.results.push_back(d(g.set_lap_limit(-3)));
  o.results.push_back(d(g.set_time_limit(300)));
  o.results.push_back(d(g.set_time_limit(99999)));
  o.results.push_back(d(g.set_ai_difficulty("easy")));
  o.results.push_back(d(g.set_ai_difficulty("bogus")));
  RaceTelemetry telemetry;
  o.results.push_back(d(g.telemetry(&telemetry)));
  AssistSettings settings;
  o.results.push_back(d(g.assists(&settings)));
  o.results.push_back(d(g.set_assists(AssistSettings{false, true, true, false})));
  o.results.push_back(d(g.assists(&settings)));
  o.results.push_back(d(g.set_opponents({OpponentSpec{"rx7_spirit_r_02", 75, 0, 100}})));
  o.results.push_back(d(g.set_opponents({OpponentSpec{"rx7_spirit_r_02", 75, 0, 200}})));
  o.results.push_back(d(g.opponents(&o.opponents)));
  RaceLaunchSpec launch;
  launch.course_id = "laguna_seca";
  launch.reverse = false;
  launch.laps = 5;
  launch.time_limit_seconds = 0;
  launch.ai_difficulty = "normal";
  launch.start_type = "rolling";
  launch.player_start_delay_ms = 0;
  launch.assists = AssistSettings{true, false, false, false};
  launch.opponents = {OpponentSpec{"viper_gts_99", 80, 0, 100}};
  o.results.push_back(d(g.launch_race(launch)));
  o.results.push_back(d(g.launch_race(launch)));
  o.results.push_back(d(g.last_launch(&o.last_launch)));
  o.results.push_back(d(g.clear_opponents()));
  o.results.push_back(d(g.opponents(&o.opponents)));
  g.rules(&o.rules);
  return o;
}

int main() {
  GameplayCore live;
  GameplayDouble dbl;
  const Obs live_obs = run(live);
  const Obs dbl_obs = run(dbl);
  CHECK(live_obs == dbl_obs);
  CHECK((live_obs.results == std::vector<std::string>{
            "ok", "error:invalid_laps", "ok", "error:invalid_time_limit", "ok", "error:invalid_difficulty",
            "ok", "ok", "ok", "ok", "ok", "error:invalid_opponent", "ok", "ok", "error:race_in_progress",
            "ok", "ok", "ok"}));
  CHECK(live_obs.rules.lap_limit == 5 && live_obs.rules.time_limit_seconds == 0 &&
        live_obs.rules.ai_difficulty == Difficulty::Normal);
  CHECK(live_obs.last_launch.has_value() && live_obs.last_launch->course_id == "laguna_seca");
  CHECK(live_obs.opponents.empty());
  std::vector<GameplayCallRecord> expected = {
      {"setLapLimit", true, {}}, {"setLapLimit", false, "invalid_laps"},
      {"setTimeLimit", true, {}}, {"setTimeLimit", false, "invalid_time_limit"},
      {"setAiDifficulty", true, {}}, {"setAiDifficulty", false, "invalid_difficulty"},
      {"telemetry", true, {}}, {"assists", true, {}}, {"setAssists", true, {}}, {"assists", true, {}},
      {"setOpponents", true, {}}, {"setOpponents", false, "invalid_opponent"}, {"opponents", true, {}},
      {"launchRace", true, {}}, {"launchRace", false, "race_in_progress"}, {"lastLaunch", true, {}},
      {"clearOpponents", true, {}}, {"opponents", true, {}}, {"rules", true, {}},
  };
  CHECK(dbl.expect_calls(expected).empty());
  expected[0].op = "stale";
  CHECK(!dbl.expect_calls(expected).empty());
  if (g_failures) return 1;
  std::printf("gtts_gameplay_contract_tests: ok\n");
  return 0;
}
