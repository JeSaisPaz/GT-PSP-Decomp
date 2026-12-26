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
