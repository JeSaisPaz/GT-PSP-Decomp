// gtts:gameplay live race rule core and test double.
#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gtts {

enum class RacePhase { None, Countdown, Racing, Results };
enum class Difficulty { Easy, Normal, Hard };

struct RaceRules {
  int lap_limit = 3;
  int time_limit_seconds = 0;
  Difficulty ai_difficulty = Difficulty::Normal;
  bool operator==(const RaceRules&) const = default;
};

struct RaceTelemetry {
  RacePhase phase = RacePhase::Racing;
  double speed_kph = 0.0;
  int lap = 1;
  int total_laps = 3;
  int position = 1;
  int field_size = 8;
  double gap_ahead_seconds = 0.0;
  double gap_behind_seconds = 0.0;
  bool operator==(const RaceTelemetry&) const = default;
};

struct AssistSettings {
  bool abs = true;
  bool tcs = true;
  bool asm_enabled = false;
  bool steering_assist = false;
  bool operator==(const AssistSettings&) const = default;
};

struct GameplayCallRecord {
  std::string op;
  bool ok = true;
  std::string code;
  bool operator==(const GameplayCallRecord&) const = default;
};

class IGameplay {
 public:
  virtual ~IGameplay() = default;
  virtual Result race_phase(RacePhase* out) = 0;
  virtual Result rules(RaceRules* out) = 0;
  virtual Result set_lap_limit(int laps) = 0;
  virtual Result set_time_limit(int seconds) = 0;
  virtual Result set_ai_difficulty(std::string_view level) = 0;
  virtual Result telemetry(RaceTelemetry* out) = 0;
  virtual Result assists(AssistSettings* out) = 0;
  virtual Result set_assists(const AssistSettings& settings) = 0;
};

class GameplayCore final : public IGameplay {
 public:
  Result race_phase(RacePhase* out) override;
  Result rules(RaceRules* out) override;
  Result set_lap_limit(int laps) override;
  Result set_time_limit(int seconds) override;
  Result set_ai_difficulty(std::string_view level) override;
  Result telemetry(RaceTelemetry* out) override;
  Result assists(AssistSettings* out) override;
  Result set_assists(const AssistSettings& settings) override;
  // Deterministic race outcome fixture: the lap limit can finish a session early.
  int effective_laps_for(int configured_laps) const;
  void set_telemetry_fixture(const RaceTelemetry& telemetry) { telemetry_ = telemetry; }

 private:
  RacePhase phase_ = RacePhase::Racing;
  RaceRules rules_;
  RaceTelemetry telemetry_;
  AssistSettings assists_;
};

class GameplayDouble final : public IGameplay {
 public:
  GameplayDouble();
  Result race_phase(RacePhase* out) override;
  Result rules(RaceRules* out) override;
  Result set_lap_limit(int laps) override;
  Result set_time_limit(int seconds) override;
  Result set_ai_difficulty(std::string_view level) override;
  Result telemetry(RaceTelemetry* out) override;
  Result assists(AssistSettings* out) override;
  Result set_assists(const AssistSettings& settings) override;
  void set_telemetry_fixture(const RaceTelemetry& telemetry) { telemetry_ = telemetry; }
  const std::vector<GameplayCallRecord>& calls() const { return calls_; }
  std::string expect_calls(const std::vector<GameplayCallRecord>& expected) const;

 private:
  void log(const char* op, const Result& r);
  RacePhase phase_ = RacePhase::Racing;
  RaceRules rules_;
  RaceTelemetry telemetry_;
  AssistSettings assists_;
  std::vector<GameplayCallRecord> calls_;
};

}  // namespace gtts
