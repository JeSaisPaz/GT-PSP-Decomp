// gtts:career profile-scoped core and test double.
#include "mod/api/gtts_career.hpp"

#include <algorithm>

namespace gtts {
namespace {

bool valid_licence_id(std::string_view id) {
  if (id.empty() || id.size() > 32) return false;
  for (char c : id) {
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-')) return false;
  }
  return true;
}

bool valid_event_id(std::string_view id) {
  if (id.empty() || id.size() > 64) return false;
  for (char c : id) {
    const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                    c == '_' || c == '.' || c == ':' || c == '-';
    if (!ok) return false;
  }
  return true;
}

bool valid_championship_id(std::string_view id) {
  if (id.empty() || id.size() > 64) return false;
  for (char c : id) {
    const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                    c == '_' || c == '.' || c == ':' || c == '-';
    if (!ok) return false;
  }
  return true;
}

bool valid_text(std::string_view text, size_t max_len) {
  if (text.empty() || text.size() > max_len) return false;
  for (char c : text) {
    if (c != ' ' && c != '\t' && c != '\n' && c != '\r') return true;
  }
  return false;
}

bool valid_credits(int amount) { return amount >= 0 && amount <= 999999999; }

bool parse_rank(std::string_view name, LicenceRank* out) {
  if (name == "none") { if (out) *out = LicenceRank::None; return true; }
  if (name == "bronze") { if (out) *out = LicenceRank::Bronze; return true; }
  if (name == "silver") { if (out) *out = LicenceRank::Silver; return true; }
  if (name == "gold") { if (out) *out = LicenceRank::Gold; return true; }
  return false;
}

Result validate_championship(const ChampionshipSpec& spec) {
  if (!valid_championship_id(spec.id) || !valid_text(spec.title, 128)) {
    return Result::fail("invalid_championship", "invalid championship id or title");
  }
  if (spec.rounds.empty() || spec.rounds.size() > 16) {
    return Result::fail("invalid_championship", "championship must have 1 to 16 rounds");
  }
  if (spec.points.empty() || spec.points.size() > 32) {
    return Result::fail("invalid_championship", "points table must have 1 to 32 positions");
  }
  for (int points : spec.points) {
    if (points < 0 || points > 100000) return Result::fail("invalid_championship", "points must be 0..100000");
  }
  if (!spec.unlock_id.empty() && !valid_championship_id(spec.unlock_id)) {
    return Result::fail("invalid_championship", "invalid unlock id: " + spec.unlock_id);
  }
  std::set<std::string> ids;
  for (const auto& round : spec.rounds) {
    if (!valid_championship_id(round.id) || !ids.insert(round.id).second) {
      return Result::fail("invalid_round", "invalid or duplicate round id: " + round.id);
    }
    if (!valid_text(round.name, 128)) return Result::fail("invalid_round", "invalid round name: " + round.id);
    if (!valid_event_id(round.course_id)) return Result::fail("invalid_round", "invalid round course: " + round.id);
    if (round.laps < 1 || round.laps > 99) return Result::fail("invalid_round", "round laps out of range: " + round.id);
    if (!valid_credits(round.entry_fee) || !valid_credits(round.prize)) {
      return Result::fail("invalid_round", "round fees/prizes out of range: " + round.id);
    }
    if (round.min_licence != LicenceRank::None && round.min_licence != LicenceRank::Bronze &&
        round.min_licence != LicenceRank::Silver && round.min_licence != LicenceRank::Gold) {
      return Result::fail("invalid_round", "invalid round licence: " + round.id);
    }
  }
  return Result::success();
}

const ChampionshipRound* find_round(const ChampionshipSpec& spec, std::string_view round_id) {
  for (const auto& round : spec.rounds) {
    if (round.id == round_id) return &round;
  }
  return nullptr;
}

Result validate_championship_id_param(std::string_view id) {
  if (!valid_championship_id(id)) {
    return Result::fail("invalid_championship", "invalid championshipId: " + std::string(id));
  }
  return Result::success();
}

}  // namespace

Result CareerCore::credits(int* out) {
  if (out) *out = state_.credits;
  return Result::success();
}

Result CareerCore::add_credits(int delta, int* out) {
  const long long next = static_cast<long long>(state_.credits) + delta;
  if (next < 0 || next > 999999999) {
    return Result::fail("invalid_credits", "credit delta out of range: " + std::to_string(delta));
  }
  state_.credits = static_cast<int>(next);
  if (out) *out = state_.credits;
  return Result::success();
}

Result CareerCore::set_credits(int amount) {
  if (!valid_credits(amount)) return Result::fail("invalid_credits", "invalid credits: " + std::to_string(amount));
  state_.credits = amount;
  return Result::success();
}

Result CareerCore::licence_rank(std::string_view licence_id, LicenceRank* out) {
  if (!valid_licence_id(licence_id)) return Result::fail("invalid_licence", "invalid licenceId: " + std::string(licence_id));
  auto it = state_.licences.find(std::string(licence_id));
  if (it == state_.licences.end()) return Result::fail("unknown_licence", "unknown licence: " + std::string(licence_id));
  if (out) *out = it->second;
  return Result::success();
}

Result CareerCore::calendar_status(std::string_view event_id, CalendarStatus* out) {
  if (!valid_event_id(event_id)) return Result::fail("invalid_event", "invalid eventId: " + std::string(event_id));
  auto it = state_.calendar.find(std::string(event_id));
  if (it == state_.calendar.end()) return Result::fail("unknown_event", "unknown event: " + std::string(event_id));
  if (out) *out = it->second;
  return Result::success();
}

Result CareerCore::define_championship(const ChampionshipSpec& spec) {
  Result r = validate_championship(spec);
  if (!r.ok) return r;
  if (state_.championships.find(spec.id) != state_.championships.end()) {
    return Result::fail("duplicate_championship", "championship already defined: " + spec.id);
  }
  ChampionshipState entry;
  entry.spec = spec;
  state_.championships.emplace(spec.id, std::move(entry));
  return Result::success();
}

Result CareerCore::championship_rounds(std::string_view championship_id, std::vector<ChampionshipRound>* out) {
  Result r = validate_championship_id_param(championship_id);
  if (!r.ok) return r;
  auto it = state_.championships.find(std::string(championship_id));
  if (it == state_.championships.end()) {
    return Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
  }
  if (out) *out = it->second.spec.rounds;
  return Result::success();
}

Result CareerCore::record_round_result(std::string_view championship_id, std::string_view round_id,
                                       std::string_view entrant_id, int position, int* out_points) {
  Result r = validate_championship_id_param(championship_id);
  if (!r.ok) return r;
  auto it = state_.championships.find(std::string(championship_id));
  if (it == state_.championships.end()) {
    return Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
  }
  ChampionshipState& state = it->second;
  const ChampionshipRound* round = find_round(state.spec, round_id);
  if (!round) return Result::fail("unknown_round", "unknown round: " + std::string(round_id));
  if (!valid_championship_id(entrant_id)) {
    return Result::fail("invalid_entrant", "invalid entrantId: " + std::string(entrant_id));
  }
  if (position < 1 || position > 64) {
    return Result::fail("invalid_position", "position must be 1..64");
  }
  int awarded = 0;
  if (static_cast<size_t>(position - 1) < state.spec.points.size()) {
    awarded = state.spec.points[static_cast<size_t>(position - 1)];
  }
  StandingEntry& entry = state.standings[std::string(entrant_id)];
  if (entry.entrant_id.empty()) entry.entrant_id = std::string(entrant_id);
  entry.points += awarded;
  entry.rounds_completed += 1;
  if (position == 1) entry.wins += 1;
  state.recorded_rounds.insert(std::string(round_id));
  if (out_points) *out_points = awarded;
  return Result::success();
}

Result CareerCore::championship_standings(std::string_view championship_id, std::vector<StandingEntry>* out) {
  Result r = validate_championship_id_param(championship_id);
  if (!r.ok) return r;
  auto it = state_.championships.find(std::string(championship_id));
  if (it == state_.championships.end()) {
    return Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
  }
  if (out) {
    out->clear();
    for (const auto& [entrant, entry] : it->second.standings) out->push_back(entry);
    std::sort(out->begin(), out->end(), [](const StandingEntry& a, const StandingEntry& b) {
      if (a.points != b.points) return a.points > b.points;
      return a.entrant_id < b.entrant_id;
    });
  }
  return Result::success();
}

Result CareerCore::claim_prize(std::string_view championship_id, std::string_view round_id, int* out_credits) {
  Result r = validate_championship_id_param(championship_id);
  if (!r.ok) return r;
  auto it = state_.championships.find(std::string(championship_id));
  if (it == state_.championships.end()) {
    return Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
  }
  ChampionshipState& state = it->second;
  const ChampionshipRound* round = find_round(state.spec, round_id);
  if (!round) return Result::fail("unknown_round", "unknown round: " + std::string(round_id));
  if (state.recorded_rounds.find(std::string(round_id)) == state.recorded_rounds.end()) {
    return Result::fail("prize_not_available", "round has no recorded result: " + std::string(round_id));
  }
  if (state.claimed_rounds.find(std::string(round_id)) != state.claimed_rounds.end()) {
    return Result::fail("prize_already_claimed", "prize already claimed for round: " + std::string(round_id));
  }
  r = add_credits(round->prize, nullptr);
  if (!r.ok) return r;
  state.claimed_rounds.insert(std::string(round_id));
  if (out_credits) *out_credits = round->prize;
  return Result::success();
}

Result CareerCore::championship_unlocks(std::string_view championship_id, std::vector<std::string>* out) {
  Result r = validate_championship_id_param(championship_id);
  if (!r.ok) return r;
  auto it = state_.championships.find(std::string(championship_id));
  if (it == state_.championships.end()) {
    return Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
  }
  if (out) {
    out->clear();
    const ChampionshipState& state = it->second;
    bool all_recorded = !state.spec.unlock_id.empty() && !state.spec.rounds.empty();
    for (const auto& round : state.spec.rounds) {
      if (state.recorded_rounds.find(round.id) == state.recorded_rounds.end()) {
        all_recorded = false;
        break;
      }
    }
    if (all_recorded) out->push_back(state.spec.unlock_id);
  }
  return Result::success();
}

// --- test double -----------------------------------------------------------

CareerDouble::CareerDouble() = default;

void CareerDouble::log(const char* op, const Result& r) {
  calls_.push_back(CareerCallRecord{op, r.ok, r.code});
}

Result CareerDouble::credits(int* out) {
  if (out) *out = state_.credits;
  const Result r = Result::success();
  log("credits", r);
  return r;
}

Result CareerDouble::add_credits(int delta, int* out) {
  Result r;
  const long long next = static_cast<long long>(state_.credits) + delta;
  if (next < 0 || next > 999999999) r = Result::fail("invalid_credits", "credit delta out of range: " + std::to_string(delta));
  else { state_.credits = static_cast<int>(next); if (out) *out = state_.credits; r = Result::success(); }
  log("addCredits", r);
  return r;
}

Result CareerDouble::set_credits(int amount) {
  Result r;
  if (!valid_credits(amount)) r = Result::fail("invalid_credits", "invalid credits: " + std::to_string(amount));
  else { state_.credits = amount; r = Result::success(); }
  log("setCredits", r);
  return r;
}

Result CareerDouble::licence_rank(std::string_view licence_id, LicenceRank* out) {
  Result r;
  if (!valid_licence_id(licence_id)) r = Result::fail("invalid_licence", "invalid licenceId: " + std::string(licence_id));
  else {
    auto it = state_.licences.find(std::string(licence_id));
    if (it == state_.licences.end()) r = Result::fail("unknown_licence", "unknown licence: " + std::string(licence_id));
    else { if (out) *out = it->second; r = Result::success(); }
  }
  log("licenceRank", r);
  return r;
}

Result CareerDouble::calendar_status(std::string_view event_id, CalendarStatus* out) {
  Result r;
  if (!valid_event_id(event_id)) r = Result::fail("invalid_event", "invalid eventId: " + std::string(event_id));
  else {
    auto it = state_.calendar.find(std::string(event_id));
    if (it == state_.calendar.end()) r = Result::fail("unknown_event", "unknown event: " + std::string(event_id));
    else { if (out) *out = it->second; r = Result::success(); }
  }
  log("calendarStatus", r);
  return r;
}

Result CareerDouble::define_championship(const ChampionshipSpec& spec) {
  Result r = validate_championship(spec);
  if (r.ok && state_.championships.find(spec.id) != state_.championships.end()) {
    r = Result::fail("duplicate_championship", "championship already defined: " + spec.id);
  }
  if (r.ok) {
    ChampionshipState entry;
    entry.spec = spec;
    state_.championships.emplace(spec.id, std::move(entry));
  }
  log("defineChampionship", r);
  return r;
}

Result CareerDouble::championship_rounds(std::string_view championship_id, std::vector<ChampionshipRound>* out) {
  Result r = validate_championship_id_param(championship_id);
  if (r.ok) {
    auto it = state_.championships.find(std::string(championship_id));
    if (it == state_.championships.end()) r = Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
    else if (out) *out = it->second.spec.rounds;
  }
  log("championshipRounds", r);
  return r;
}

Result CareerDouble::record_round_result(std::string_view championship_id, std::string_view round_id,
                                         std::string_view entrant_id, int position, int* out_points) {
  Result r = validate_championship_id_param(championship_id);
  if (r.ok) {
    auto it = state_.championships.find(std::string(championship_id));
    if (it == state_.championships.end()) r = Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
    else {
      ChampionshipState& state = it->second;
      const ChampionshipRound* round = find_round(state.spec, round_id);
      if (!round) r = Result::fail("unknown_round", "unknown round: " + std::string(round_id));
      else if (!valid_championship_id(entrant_id)) r = Result::fail("invalid_entrant", "invalid entrantId: " + std::string(entrant_id));
      else if (position < 1 || position > 64) r = Result::fail("invalid_position", "position must be 1..64");
      else {
        int awarded = 0;
        if (static_cast<size_t>(position - 1) < state.spec.points.size()) awarded = state.spec.points[static_cast<size_t>(position - 1)];
        StandingEntry& entry = state.standings[std::string(entrant_id)];
        if (entry.entrant_id.empty()) entry.entrant_id = std::string(entrant_id);
        entry.points += awarded;
        entry.rounds_completed += 1;
        if (position == 1) entry.wins += 1;
        state.recorded_rounds.insert(std::string(round_id));
        if (out_points) *out_points = awarded;
      }
    }
  }
  log("recordRoundResult", r);
  return r;
}

Result CareerDouble::championship_standings(std::string_view championship_id, std::vector<StandingEntry>* out) {
  Result r = validate_championship_id_param(championship_id);
  if (r.ok) {
    auto it = state_.championships.find(std::string(championship_id));
    if (it == state_.championships.end()) r = Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
    else if (out) {
      out->clear();
      for (const auto& [entrant, entry] : it->second.standings) out->push_back(entry);
      std::sort(out->begin(), out->end(), [](const StandingEntry& a, const StandingEntry& b) {
        if (a.points != b.points) return a.points > b.points;
        return a.entrant_id < b.entrant_id;
      });
    }
  }
  log("championshipStandings", r);
  return r;
}

Result CareerDouble::claim_prize(std::string_view championship_id, std::string_view round_id, int* out_credits) {
  Result r = validate_championship_id_param(championship_id);
  if (r.ok) {
    auto it = state_.championships.find(std::string(championship_id));
    if (it == state_.championships.end()) r = Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
    else {
      ChampionshipState& state = it->second;
      const ChampionshipRound* round = find_round(state.spec, round_id);
      if (!round) r = Result::fail("unknown_round", "unknown round: " + std::string(round_id));
      else if (state.recorded_rounds.find(std::string(round_id)) == state.recorded_rounds.end())
        r = Result::fail("prize_not_available", "round has no recorded result: " + std::string(round_id));
      else if (state.claimed_rounds.find(std::string(round_id)) != state.claimed_rounds.end())
        r = Result::fail("prize_already_claimed", "prize already claimed for round: " + std::string(round_id));
      else {
        r = add_credits(round->prize, nullptr);
        if (r.ok) {
          state.claimed_rounds.insert(std::string(round_id));
          if (out_credits) *out_credits = round->prize;
        }
      }
    }
  }
  log("claimPrize", r);
  return r;
}

Result CareerDouble::championship_unlocks(std::string_view championship_id, std::vector<std::string>* out) {
  Result r = validate_championship_id_param(championship_id);
  if (r.ok) {
    auto it = state_.championships.find(std::string(championship_id));
    if (it == state_.championships.end()) r = Result::fail("unknown_championship", "unknown championship: " + std::string(championship_id));
    else if (out) {
      out->clear();
      const ChampionshipState& state = it->second;
      bool all = !state.spec.unlock_id.empty() && !state.spec.rounds.empty();
      for (const auto& round : state.spec.rounds) {
        if (state.recorded_rounds.find(round.id) == state.recorded_rounds.end()) { all = false; break; }
      }
      if (all) out->push_back(state.spec.unlock_id);
    }
  }
  log("championshipUnlocks", r);
  return r;
}

std::string CareerDouble::expect_calls(const std::vector<CareerCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + ", got " + calls_[i].op;
  }
  return {};
}

}  // namespace gtts
