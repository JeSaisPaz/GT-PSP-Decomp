// gtts:gameplay live core and test double.
#include "mod/api/gtts_gameplay.hpp"

#include <algorithm>
#include <iterator>

namespace gtts {
namespace {

bool parse_difficulty(std::string_view level, Difficulty* out) {
  if (level == "easy") { if (out) *out = Difficulty::Easy; return true; }
  if (level == "normal") { if (out) *out = Difficulty::Normal; return true; }
  if (level == "hard") { if (out) *out = Difficulty::Hard; return true; }
  return false;
}

constexpr std::string_view kCars[] = {"ac_427_sc_66", "s2000_99", "viper_gts_99", "_500_f_65", "_787b_91"};
// A reverse layout is a course of its own.
constexpr std::string_view kCourses[] = {"autumn_ps2", "r_autumn_ps2", "suzuka_east_ps2", "montecarlo_ps2", "grandcanyon_ps2"};
// Some cars never go on dirt.
constexpr std::string_view kRoadCars[] = {"ac_427_sc_66", "_787b_91"};
constexpr std::string_view kDirtCourses[] = {"grandcanyon_ps2"};

template <std::size_t N>
bool known(const std::string_view (&names)[N], std::string_view name) {
  return std::find(std::begin(names), std::end(names), name) != std::end(names);
}

bool can_run(std::string_view car, std::string_view course) {
  return !known(kRoadCars, car) || !known(kDirtCourses, course);
}

bool within(int value, int low, int high) { return value >= low && value <= high; }

Result check_opponents(const std::vector<OpponentSpec>& roster) {
  if (roster.size() > kMaxOpponents) return Result::fail("invalid_opponent", "opponents must be a list of at most 3");
  for (const OpponentSpec& opponent : roster) {
    if (!known(kCars, opponent.car_id))
      return Result::fail("invalid_opponent", "an opponent's carId is not a car of the game");
    if (!within(opponent.ai_skill, 0, 100))
      return Result::fail("invalid_opponent", "aiSkill must be a whole number from 0 to 100");
    if (!within(opponent.start_delay_seconds, 0, kMaxStartDelaySeconds))
      return Result::fail("invalid_opponent", "startDelaySeconds must be a whole number from 0 to 120");
  }
  return Result::success();
}

Result check_assists(const RaceAssists& assists) {
  if (assists.tcs && !within(*assists.tcs, 0, 10))
    return Result::fail("invalid_assists", "tcs must be a whole number from 0 to 10");
  if (assists.steering_assist && !within(*assists.steering_assist, 0, 2))
    return Result::fail("invalid_assists", "steeringAssist must be a whole number from 0 to 2");
  return Result::success();
}

}  // namespace

Result GameplayCore::race_phase(RacePhase* out) {
  if (out) *out = phase_;
  return Result::success();
}

Result GameplayCore::rules(RaceRules* out) {
  if (out) *out = rules_;
  return Result::success();
}

Result GameplayCore::set_lap_limit(int laps) {
  if (laps < 1 || laps > 99) return Result::fail("invalid_laps", "invalid laps: " + std::to_string(laps));
  rules_.lap_limit = laps;
  return Result::success();
}

Result GameplayCore::set_time_limit(int seconds) {
  if (seconds < 0 || seconds > 3600) {
    return Result::fail("invalid_time_limit", "invalid time limit: " + std::to_string(seconds));
  }
  rules_.time_limit_seconds = seconds;
  return Result::success();
}

Result GameplayCore::set_ai_difficulty(std::string_view level) {
  Difficulty parsed;
  if (!parse_difficulty(level, &parsed)) {
    return Result::fail("invalid_difficulty", "invalid difficulty: " + std::string(level));
  }
  rules_.ai_difficulty = parsed;
  return Result::success();
}

Result GameplayCore::telemetry(RaceTelemetry* out) {
  if (out) *out = telemetry_;
  return Result::success();
}

Result GameplayCore::assists(AssistSettings* out) {
  if (out) *out = assists_;
  return Result::success();
}

Result GameplayCore::set_assists(const RaceAssists& settings) {
  const Result checked = check_assists(settings);
  if (checked.ok) next_assists_ = settings;
  return checked;
}

Result GameplayCore::set_opponents(const std::vector<OpponentSpec>& roster) {
  if (roster.empty()) return Result::fail("invalid_opponent", "opponents must be a list of 1 to 3");
  const Result checked = check_opponents(roster);
  if (checked.ok) opponents_ = roster;
  return checked;
}

Result GameplayCore::opponents(std::vector<OpponentSpec>* out) {
  if (out) *out = opponents_;
  return Result::success();
}

Result GameplayCore::clear_opponents() {
  opponents_.clear();
  return Result::success();
}

Result GameplayCore::launch_race(const RaceSpec& spec) {
  if (place_ == RacePlace::Race) return Result::fail("race_in_progress", "a race is starting or running");
  if (place_ == RacePlace::None) return Result::fail("unavailable", "no career menu is open");
  if (place_ == RacePlace::OtherMenu)
    return Result::fail("wrong_menu", "no race starts from the challenges or an ad hoc session");
  if (!known(kCourses, spec.course_id)) return Result::fail("invalid_course", "courseId is not a course of the game");
  if (!within(spec.laps, 1, 99)) return Result::fail("invalid_laps", "laps must be a whole number from 1 to 99");
  if (!within(spec.time_limit_seconds, 0, 3600))
    return Result::fail("invalid_time_limit", "timeLimitSeconds must be a whole number from 0 to 3600");
  if (spec.start_type != "grid" && spec.start_type != "rolling")
    return Result::fail("invalid_start_type", "startType must be grid or rolling");
  if (!within(spec.player_start_delay_seconds, 0, kMaxStartDelaySeconds))
    return Result::fail("invalid_start_type", "playerStartDelaySeconds must be a whole number from 0 to 120");
  Result checked = check_assists(spec.assists);
  if (checked.ok) checked = check_opponents(spec.opponents);
  if (!checked.ok) return checked;
  for (const OpponentSpec& opponent : spec.opponents)
    if (!can_run(opponent.car_id, spec.course_id))
      return Result::fail("invalid_opponent", "an opponent's car cannot drive on this course");
  if (spec.prizes.size() > 4) return Result::fail("invalid_prize", "prizes must be a list of at most 4");
  for (const int prize : spec.prizes)
    if (!within(prize, 0, kMaxPrize))
      return Result::fail("invalid_prize", "a prize must be a whole number from 0 to 99000000");
  if (spec.player_car_id && !known(kCars, *spec.player_car_id))
    return Result::fail("invalid_car", "playerCarId is not a car of the game");
  if (spec.player_car_id && !can_run(*spec.player_car_id, spec.course_id))
    return Result::fail("invalid_car", "the lent car cannot drive on this course");
  if (!spec.player_car_id && !player_has_car_)
    return Result::fail("invalid_car", "the player has chosen no car: name one in playerCarId");
  place_ = RacePlace::Race;
  launched_ = spec;
  return Result::success();
}

int GameplayCore::effective_laps_for(int configured_laps) const {
  return configured_laps > rules_.lap_limit ? rules_.lap_limit : configured_laps;
}

// --- test double -----------------------------------------------------------

Result GameplayDouble::log(const char* op, Result r) {
  calls_.push_back(GameplayCallRecord{op, r.ok, r.code});
  return r;
}

Result GameplayDouble::race_phase(RacePhase* out) { return log("racePhase", core_.race_phase(out)); }
Result GameplayDouble::rules(RaceRules* out) { return log("rules", core_.rules(out)); }
Result GameplayDouble::set_lap_limit(int laps) { return log("setLapLimit", core_.set_lap_limit(laps)); }
Result GameplayDouble::set_time_limit(int seconds) { return log("setTimeLimit", core_.set_time_limit(seconds)); }
Result GameplayDouble::set_ai_difficulty(std::string_view level) {
  return log("setAiDifficulty", core_.set_ai_difficulty(level));
}
Result GameplayDouble::telemetry(RaceTelemetry* out) { return log("telemetry", core_.telemetry(out)); }
Result GameplayDouble::assists(AssistSettings* out) { return log("assists", core_.assists(out)); }
Result GameplayDouble::set_assists(const RaceAssists& settings) {
  return log("setAssists", core_.set_assists(settings));
}
Result GameplayDouble::set_opponents(const std::vector<OpponentSpec>& roster) {
  return log("setOpponents", core_.set_opponents(roster));
}
Result GameplayDouble::opponents(std::vector<OpponentSpec>* out) { return log("opponents", core_.opponents(out)); }
Result GameplayDouble::clear_opponents() { return log("clearOpponents", core_.clear_opponents()); }
Result GameplayDouble::launch_race(const RaceSpec& spec) { return log("launchRace", core_.launch_race(spec)); }

std::string GameplayDouble::expect_calls(const std::vector<GameplayCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + ", got " + calls_[i].op;
  }
  return {};
}

}  // namespace gtts
