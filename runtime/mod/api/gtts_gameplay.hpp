// gtts:gameplay live race rule core and test double.
#pragma once

#include <optional>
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

// The limits runtime/mod/gtts/gameplay.ts holds in the game.
constexpr int kMaxOpponents = 3;  // the grid holds four cars
constexpr int kMaxStartDelaySeconds = 120;
constexpr int kMaxPrize = 99000000;

// Assists for one race; one without a value stays as the player set it.
struct RaceAssists {
  std::optional<int> tcs = std::nullopt;  // 0 (off) to 10
  std::optional<bool> asm_enabled = std::nullopt;
  std::optional<int> steering_assist = std::nullopt;  // 0 off, 1 weak, 2 strong
  bool operator==(const RaceAssists&) const = default;
};

struct OpponentSpec {
  std::string car_id;
  int ai_skill = 0;
  int start_delay_seconds = 0;
  bool operator==(const OpponentSpec&) const = default;
};

struct RaceSpec {
  std::string course_id;
  int laps = 1;
  std::vector<OpponentSpec> opponents = {};
  std::vector<int> prizes = {};
  std::optional<std::string> player_car_id = std::nullopt;
  std::string start_type = "grid";
  int player_start_delay_seconds = 0;
  int time_limit_seconds = 0;
  RaceAssists assists = {};
  bool operator==(const RaceSpec&) const = default;
};

// Where the player is, as far as starting a race goes.
enum class RacePlace { None, CareerMenu, OtherMenu, Race };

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
  virtual Result set_assists(const RaceAssists& settings) = 0;
  virtual Result set_opponents(const std::vector<OpponentSpec>& roster) = 0;
  virtual Result opponents(std::vector<OpponentSpec>* out) = 0;
  virtual Result clear_opponents() = 0;
  virtual Result launch_race(const RaceSpec& spec) = 0;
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
  Result set_assists(const RaceAssists& settings) override;
  Result set_opponents(const std::vector<OpponentSpec>& roster) override;
  Result opponents(std::vector<OpponentSpec>* out) override;
  Result clear_opponents() override;
  Result launch_race(const RaceSpec& spec) override;
  // Deterministic race outcome fixture: the lap limit can finish a session early.
  int effective_laps_for(int configured_laps) const;
  void set_telemetry_fixture(const RaceTelemetry& telemetry) { telemetry_ = telemetry; }
  // The few cars and courses of the game this core knows, and where the player is.
  void set_place(RacePlace place) { place_ = place; }
  void set_player_has_car(bool has) { player_has_car_ = has; }
  // The race that was launched, and the assists waiting for the next one.
  const std::optional<RaceSpec>& launched() const { return launched_; }
  const RaceAssists& next_assists() const { return next_assists_; }

 private:
  RacePhase phase_ = RacePhase::Racing;
  RaceRules rules_;
  RaceTelemetry telemetry_;
  AssistSettings assists_;
  RaceAssists next_assists_;
  std::vector<OpponentSpec> opponents_;
  std::optional<RaceSpec> launched_;
  RacePlace place_ = RacePlace::CareerMenu;
  bool player_has_car_ = true;
};

// Records each call to a core of its own.
class GameplayDouble final : public IGameplay {
 public:
  Result race_phase(RacePhase* out) override;
  Result rules(RaceRules* out) override;
  Result set_lap_limit(int laps) override;
  Result set_time_limit(int seconds) override;
  Result set_ai_difficulty(std::string_view level) override;
  Result telemetry(RaceTelemetry* out) override;
  Result assists(AssistSettings* out) override;
  Result set_assists(const RaceAssists& settings) override;
  Result set_opponents(const std::vector<OpponentSpec>& roster) override;
  Result opponents(std::vector<OpponentSpec>* out) override;
  Result clear_opponents() override;
  Result launch_race(const RaceSpec& spec) override;
  GameplayCore& core() { return core_; }
  const std::vector<GameplayCallRecord>& calls() const { return calls_; }
  std::string expect_calls(const std::vector<GameplayCallRecord>& expected) const;

 private:
  Result log(const char* op, Result r);
  GameplayCore core_;
  std::vector<GameplayCallRecord> calls_;
};

}  // namespace gtts
