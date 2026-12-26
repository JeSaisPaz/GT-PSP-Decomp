// gtts:career profile-scoped career state core and test double.
#pragma once

#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gtts {

enum class LicenceRank { None, Bronze, Silver, Gold };
enum class CalendarStatus { Locked, Available, Completed };

struct ChampionshipRound {
  std::string id;
  std::string name;
  std::string course_id;
  int laps = 1;
  int entry_fee = 0;
  int prize = 0;
  LicenceRank min_licence = LicenceRank::None;
  bool operator==(const ChampionshipRound&) const = default;
};

struct ChampionshipSpec {
  std::string id;
  std::string title;
  std::vector<ChampionshipRound> rounds;
  std::vector<int> points;
  std::string unlock_id;
  bool operator==(const ChampionshipSpec&) const = default;
};

struct StandingEntry {
  std::string entrant_id;
  int points = 0;
  int rounds_completed = 0;
  int wins = 0;
  bool operator==(const StandingEntry&) const = default;
};

struct ChampionshipState {
  ChampionshipSpec spec;
  std::set<std::string> recorded_rounds;
  std::set<std::string> claimed_rounds;
  std::map<std::string, StandingEntry> standings;
  bool operator==(const ChampionshipState&) const = default;
};

struct CareerState {
  int credits = 5000;
  std::map<std::string, LicenceRank> licences{{"a", LicenceRank::Bronze}, {"b", LicenceRank::Silver}};
  std::map<std::string, CalendarStatus> calendar{{"event_1", CalendarStatus::Available}, {"event_2", CalendarStatus::Completed}};
  std::map<std::string, ChampionshipState> championships;
  bool operator==(const CareerState&) const = default;
};

struct CareerCallRecord {
  std::string op;
  bool ok = true;
  std::string code;
  bool operator==(const CareerCallRecord&) const = default;
};

class ICareer {
 public:
  virtual ~ICareer() = default;
  virtual Result credits(int* out) = 0;
  virtual Result add_credits(int delta, int* out) = 0;
  virtual Result set_credits(int amount) = 0;
  virtual Result licence_rank(std::string_view licence_id, LicenceRank* out) = 0;
  virtual Result calendar_status(std::string_view event_id, CalendarStatus* out) = 0;
  virtual Result define_championship(const ChampionshipSpec& spec) = 0;
  virtual Result championship_rounds(std::string_view championship_id, std::vector<ChampionshipRound>* out) = 0;
  virtual Result record_round_result(std::string_view championship_id, std::string_view round_id,
                                     std::string_view entrant_id, int position, int* out_points) = 0;
  virtual Result championship_standings(std::string_view championship_id, std::vector<StandingEntry>* out) = 0;
  virtual Result claim_prize(std::string_view championship_id, std::string_view round_id, int* out_credits) = 0;
  virtual Result championship_unlocks(std::string_view championship_id, std::vector<std::string>* out) = 0;
};

class CareerCore final : public ICareer {
 public:
  CareerCore() = default;
  explicit CareerCore(CareerState state) : state_(std::move(state)) {}
  Result credits(int* out) override;
  Result add_credits(int delta, int* out) override;
  Result set_credits(int amount) override;
  Result licence_rank(std::string_view licence_id, LicenceRank* out) override;
  Result calendar_status(std::string_view event_id, CalendarStatus* out) override;
  Result define_championship(const ChampionshipSpec& spec) override;
  Result championship_rounds(std::string_view championship_id, std::vector<ChampionshipRound>* out) override;
  Result record_round_result(std::string_view championship_id, std::string_view round_id,
                             std::string_view entrant_id, int position, int* out_points) override;
  Result championship_standings(std::string_view championship_id, std::vector<StandingEntry>* out) override;
  Result claim_prize(std::string_view championship_id, std::string_view round_id, int* out_credits) override;
  Result championship_unlocks(std::string_view championship_id, std::vector<std::string>* out) override;
  const CareerState& state() const { return state_; }
  void restore(const CareerState& state) { state_ = state; }

 private:
  CareerState state_;
};

class CareerDouble final : public ICareer {
 public:
  CareerDouble();
  Result credits(int* out) override;
  Result add_credits(int delta, int* out) override;
  Result set_credits(int amount) override;
  Result licence_rank(std::string_view licence_id, LicenceRank* out) override;
  Result calendar_status(std::string_view event_id, CalendarStatus* out) override;
  Result define_championship(const ChampionshipSpec& spec) override;
  Result championship_rounds(std::string_view championship_id, std::vector<ChampionshipRound>* out) override;
  Result record_round_result(std::string_view championship_id, std::string_view round_id,
                             std::string_view entrant_id, int position, int* out_points) override;
  Result championship_standings(std::string_view championship_id, std::vector<StandingEntry>* out) override;
  Result claim_prize(std::string_view championship_id, std::string_view round_id, int* out_credits) override;
  Result championship_unlocks(std::string_view championship_id, std::vector<std::string>* out) override;
  const std::vector<CareerCallRecord>& calls() const { return calls_; }
  std::string expect_calls(const std::vector<CareerCallRecord>& expected) const;

 private:
  void log(const char* op, const Result& r);
  CareerState state_;
  std::vector<CareerCallRecord> calls_;
};

}  // namespace gtts
