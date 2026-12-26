// gtts:gameplay live core and test double.
#include "mod/api/gtts_gameplay.hpp"

namespace gtts {
namespace {

bool parse_difficulty(std::string_view level, Difficulty* out) {
  if (level == "easy") { if (out) *out = Difficulty::Easy; return true; }
  if (level == "normal") { if (out) *out = Difficulty::Normal; return true; }
  if (level == "hard") { if (out) *out = Difficulty::Hard; return true; }
  return false;
}

bool parse_start_type(std::string_view value, StartType* out) {
  if (value == "standing") { if (out) *out = StartType::Standing; return true; }
  if (value == "rolling") { if (out) *out = StartType::Rolling; return true; }
  if (value == "staggered") { if (out) *out = StartType::Staggered; return true; }
  return false;
}

bool is_valid_id(std::string_view id) {
  if (id.empty() || id.size() > 64) return false;
  for (unsigned char ch : id) {
    const bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '.' || ch == '-';
    if (!ok) return false;
  }
  return true;
}

Result validate_opponents(const std::vector<OpponentSpec>& roster, bool allow_empty) {
  if (!allow_empty && roster.empty()) {
    return Result::fail("invalid_opponent", "opponent roster must contain 1 to 15 entries");
  }
  if (static_cast<int>(roster.size()) > kMaxOpponents) {
    return Result::fail("invalid_opponent", "opponent roster exceeds 15 entries");
  }
  for (size_t i = 0; i < roster.size(); ++i) {
    const OpponentSpec& opp = roster[i];
    if (!is_valid_id(opp.car_id)) {
      return Result::fail("invalid_opponent", "invalid opponent carId: " + opp.car_id);
    }
    if (opp.ai_skill < 0 || opp.ai_skill > 100) {
      return Result::fail("invalid_opponent", "opponent aiSkill out of range: " + std::to_string(opp.ai_skill));
    }
    if (opp.start_delay_ms < 0 || opp.start_delay_ms > kMaxStartDelayMs) {
      return Result::fail("invalid_opponent", "opponent startDelayMs out of range: " + std::to_string(opp.start_delay_ms));
    }
    if (opp.power_percent < kMinPowerPercent || opp.power_percent > kMaxPowerPercent) {
      return Result::fail("invalid_opponent", "opponent powerPercent out of range: " + std::to_string(opp.power_percent));
    }
  }
  return Result::success();
}

Result apply_launch_race(const RaceLaunchSpec& spec,
                         RacePhase& phase,
                         RaceRules& rules,
                         RaceTelemetry& telemetry,
                         AssistSettings& assists,
                         std::vector<OpponentSpec>& opponents,
                         std::optional<RaceLaunchSpec>& last_launch) {
  if (phase == RacePhase::Countdown) {
    return Result::fail("race_in_progress", "race launch already in countdown");
  }
  if (!is_valid_id(spec.course_id)) {
    return Result::fail("invalid_course", "invalid courseId: " + spec.course_id);
  }
  if (spec.laps < 1 || spec.laps > 99) {
    return Result::fail("invalid_laps", "invalid laps: " + std::to_string(spec.laps));
  }
  if (spec.time_limit_seconds < 0 || spec.time_limit_seconds > 3600) {
    return Result::fail("invalid_time_limit", "invalid time limit: " + std::to_string(spec.time_limit_seconds));
  }
  Difficulty parsed_difficulty;
  if (!parse_difficulty(spec.ai_difficulty, &parsed_difficulty)) {
    return Result::fail("invalid_difficulty", "invalid difficulty: " + spec.ai_difficulty);
  }
  StartType parsed_start_type;
  if (!parse_start_type(spec.start_type, &parsed_start_type)) {
    return Result::fail("invalid_start_type", "invalid startType: " + spec.start_type);
  }
  if (spec.player_start_delay_ms < 0 || spec.player_start_delay_ms > kMaxStartDelayMs) {
    return Result::fail("invalid_start_type",
                        "playerStartDelayMs out of range: " + std::to_string(spec.player_start_delay_ms));
  }
  const Result opp_check = validate_opponents(spec.opponents, true);
  if (!opp_check.ok) return opp_check;

  rules.lap_limit = spec.laps;
  rules.time_limit_seconds = spec.time_limit_seconds;
  rules.ai_difficulty = parsed_difficulty;
  assists = spec.assists;
  if (!spec.opponents.empty()) {
    opponents = spec.opponents;
  }
  phase = RacePhase::Countdown;
  telemetry.phase = RacePhase::Countdown;
  telemetry.total_laps = spec.laps;
  if (!opponents.empty()) {
    telemetry.field_size = static_cast<int>(opponents.size()) + 1;
  }
  last_launch = spec;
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

Result GameplayCore::set_assists(const AssistSettings& settings) {
  assists_ = settings;
  return Result::success();
}

Result GameplayCore::set_opponents(const std::vector<OpponentSpec>& roster) {
  const Result valid = validate_opponents(roster, false);
  if (!valid.ok) return valid;
  opponents_ = roster;
  return Result::success();
}

Result GameplayCore::opponents(std::vector<OpponentSpec>* out) {
  if (out) *out = opponents_;
  return Result::success();
}

Result GameplayCore::clear_opponents() {
  opponents_.clear();
  return Result::success();
}

Result GameplayCore::launch_race(const RaceLaunchSpec& spec) {
  return apply_launch_race(spec, phase_, rules_, telemetry_, assists_, opponents_, last_launch_);
}

Result GameplayCore::last_launch(std::optional<RaceLaunchSpec>* out) {
  if (out) *out = last_launch_;
  return Result::success();
}

int GameplayCore::effective_laps_for(int configured_laps) const {
  return configured_laps > rules_.lap_limit ? rules_.lap_limit : configured_laps;
}

// --- test double -----------------------------------------------------------

GameplayDouble::GameplayDouble() = default;

void GameplayDouble::log(const char* op, const Result& r) {
  calls_.push_back(GameplayCallRecord{op, r.ok, r.code});
}

Result GameplayDouble::race_phase(RacePhase* out) {
  if (out) *out = phase_;
  const Result r = Result::success();
  log("racePhase", r);
  return r;
}

Result GameplayDouble::rules(RaceRules* out) {
  if (out) *out = rules_;
  const Result r = Result::success();
  log("rules", r);
  return r;
}

Result GameplayDouble::set_lap_limit(int laps) {
  Result r;
  if (laps < 1 || laps > 99) r = Result::fail("invalid_laps", "invalid laps: " + std::to_string(laps));
  else { rules_.lap_limit = laps; r = Result::success(); }
  log("setLapLimit", r);
  return r;
}

Result GameplayDouble::set_time_limit(int seconds) {
  Result r;
  if (seconds < 0 || seconds > 3600) r = Result::fail("invalid_time_limit", "invalid time limit: " + std::to_string(seconds));
  else { rules_.time_limit_seconds = seconds; r = Result::success(); }
  log("setTimeLimit", r);
  return r;
}

Result GameplayDouble::set_ai_difficulty(std::string_view level) {
  Difficulty parsed;
  Result r;
  if (!parse_difficulty(level, &parsed)) r = Result::fail("invalid_difficulty", "invalid difficulty: " + std::string(level));
  else { rules_.ai_difficulty = parsed; r = Result::success(); }
  log("setAiDifficulty", r);
  return r;
}

Result GameplayDouble::telemetry(RaceTelemetry* out) {
  if (out) *out = telemetry_;
  const Result r = Result::success();
  log("telemetry", r);
  return r;
}

Result GameplayDouble::assists(AssistSettings* out) {
  if (out) *out = assists_;
  const Result r = Result::success();
  log("assists", r);
  return r;
}

Result GameplayDouble::set_assists(const AssistSettings& settings) {
  assists_ = settings;
  const Result r = Result::success();
  log("setAssists", r);
  return r;
}

Result GameplayDouble::set_opponents(const std::vector<OpponentSpec>& roster) {
  const Result r = validate_opponents(roster, false);
  if (r.ok) opponents_ = roster;
  log("setOpponents", r);
  return r;
}

Result GameplayDouble::opponents(std::vector<OpponentSpec>* out) {
  if (out) *out = opponents_;
  const Result r = Result::success();
  log("opponents", r);
  return r;
}

Result GameplayDouble::clear_opponents() {
  opponents_.clear();
  const Result r = Result::success();
  log("clearOpponents", r);
  return r;
}

Result GameplayDouble::launch_race(const RaceLaunchSpec& spec) {
  const Result r = apply_launch_race(spec, phase_, rules_, telemetry_, assists_, opponents_, last_launch_);
  log("launchRace", r);
  return r;
}

Result GameplayDouble::last_launch(std::optional<RaceLaunchSpec>* out) {
  if (out) *out = last_launch_;
  const Result r = Result::success();
  log("lastLaunch", r);
  return r;
}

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
