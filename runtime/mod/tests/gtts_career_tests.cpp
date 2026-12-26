// gtts:career profile-scoped state tests: profile isolation, restore/disable,
// validation, and CareerCore vs CareerDouble contract.
#include <cstdio>
#include <string>
#include <vector>

#include "mod/api/gtts_career.hpp"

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
  int credits = 0;
  LicenceRank rank = LicenceRank::None;
  CalendarStatus status = CalendarStatus::Locked;
  bool operator==(const Observation&) const = default;
};

static Observation run_scenario(ICareer& c) {
  Observation o;
  o.results.push_back(describe(c.credits(&o.credits)));
  o.results.push_back(describe(c.add_credits(100, &o.credits)));
  o.results.push_back(describe(c.add_credits(-999999, nullptr)));
  o.results.push_back(describe(c.set_credits(-1)));
  o.results.push_back(describe(c.set_credits(2500)));
  o.results.push_back(describe(c.licence_rank("b", &o.rank)));
  o.results.push_back(describe(c.licence_rank("", nullptr)));
  o.results.push_back(describe(c.licence_rank("z", nullptr)));
  o.results.push_back(describe(c.calendar_status("event_1", &o.status)));
  o.results.push_back(describe(c.calendar_status("", nullptr)));
  o.results.push_back(describe(c.calendar_status("event_x", nullptr)));
  c.credits(&o.credits);
  return o;
}

int main() {
  // Profile isolation: A's changes do not affect B; restoring A's state undoes them.
  CareerCore profile_a;
  CareerCore profile_b;
  const CareerState snapshot = profile_a.state();
  int value = 0;
  CHECK(profile_a.add_credits(500, &value).ok && value == 5500);
  CHECK(profile_b.credits(&value).ok && value == 5000);
  CHECK(profile_a.state() != profile_b.state());
  profile_a.restore(snapshot);
  CHECK(profile_a.state() == snapshot);
  CHECK(profile_a.state() == profile_b.state());

  // Validation.
  CareerCore core;
  CHECK(core.set_credits(0).ok && core.set_credits(999999999).ok);
  CHECK(core.set_credits(1000000000).code == "invalid_credits");
  CHECK(core.add_credits(1, nullptr).code == "invalid_credits");
  CHECK(core.add_credits(-1000000000, nullptr).code == "invalid_credits");
  LicenceRank rank;
  CHECK(core.licence_rank("a", &rank).ok && rank == LicenceRank::Bronze);
  CHECK(core.licence_rank("Bad ID", nullptr).code == "invalid_licence");
  CHECK(core.licence_rank("nope", nullptr).code == "unknown_licence");
  CalendarStatus status;
  CHECK(core.calendar_status("event_2", &status).ok && status == CalendarStatus::Completed);
  CHECK(core.calendar_status("bad event", nullptr).code == "invalid_event");
  CHECK(core.calendar_status("event_nope", nullptr).code == "unknown_event");

  CareerCore real;
  CareerDouble dbl;
  const Observation rs = run_scenario(real);
  const Observation ds = run_scenario(dbl);
  CHECK(rs == ds);
  CHECK((rs.results == std::vector<std::string>{"ok", "ok", "error:invalid_credits", "error:invalid_credits",
                                                "ok", "ok", "error:invalid_licence", "error:unknown_licence",
                                                "ok", "error:invalid_event", "error:unknown_event"}));
  CHECK(rs.credits == 2500 && rs.rank == LicenceRank::Silver && rs.status == CalendarStatus::Available);

  std::vector<CareerCallRecord> expected = {
      {"credits", true, {}}, {"addCredits", true, {}}, {"addCredits", false, "invalid_credits"},
      {"setCredits", false, "invalid_credits"}, {"setCredits", true, {}},
      {"licenceRank", true, {}}, {"licenceRank", false, "invalid_licence"},
      {"licenceRank", false, "unknown_licence"}, {"calendarStatus", true, {}},
      {"calendarStatus", false, "invalid_event"}, {"calendarStatus", false, "unknown_event"},
      {"credits", true, {}},
  };
  const std::string diff = dbl.expect_calls(expected);
  CHECK(diff.empty());
  if (!diff.empty()) std::fprintf(stderr, "career call contract diff: %s\n", diff.c_str());

  // Championships, standings, prizes and unlocks (core vs double).
  ChampionshipSpec spec;
  spec.id = "club_cup";
  spec.title = "Club Cup";
  spec.rounds = {
      {"round_1", "Autumn Cup", "deep_forest", 3, 500, 3000, LicenceRank::Bronze},
      {"round_2", "Finale", "grand_valley", 5, 750, 4500, LicenceRank::Silver},
  };
  spec.points = {10, 6, 4};
  spec.unlock_id = "bonus_car";
  CareerCore cc;
  CareerDouble cd;
  CHECK(cc.define_championship(spec).ok && cd.define_championship(spec).ok);
  CHECK(cc.define_championship(spec).code == "duplicate_championship");
  CHECK(cd.define_championship(spec).code == "duplicate_championship");
  std::vector<ChampionshipRound> rounds;
  CHECK(cc.championship_rounds("club_cup", &rounds).ok && rounds.size() == 2 && rounds[0].id == "round_1");
  CHECK(cd.championship_rounds("club_cup", &rounds).ok && rounds.size() == 2 && rounds[0].id == "round_1");
  CHECK(cc.championship_rounds("missing", &rounds).code == "unknown_championship");
  CHECK(cd.championship_rounds("missing", &rounds).code == "unknown_championship");
  int points = 0;
  CHECK(cc.record_round_result("club_cup", "round_1", "alice", 1, &points).ok && points == 10);
  CHECK(cd.record_round_result("club_cup", "round_1", "alice", 1, &points).ok && points == 10);
  CHECK(cc.record_round_result("club_cup", "round_1", "bob", 2, &points).ok && points == 6);
  CHECK(cd.record_round_result("club_cup", "round_1", "bob", 2, &points).ok && points == 6);
  CHECK(cc.record_round_result("club_cup", "round_1", "carol", 9, &points).ok && points == 0);
  CHECK(cd.record_round_result("club_cup", "round_1", "carol", 9, &points).ok && points == 0);
  CHECK(cc.record_round_result("club_cup", "round_1", "alice", 0, &points).code == "invalid_position");
  CHECK(cd.record_round_result("club_cup", "round_1", "alice", 0, &points).code == "invalid_position");
  std::vector<StandingEntry> standings;
  CHECK(cc.championship_standings("club_cup", &standings).ok && standings.size() == 3 &&
        standings[0].entrant_id == "alice" && standings[0].points == 10 && standings[0].wins == 1);
  std::vector<StandingEntry> dbl_standings;
  CHECK(cd.championship_standings("club_cup", &dbl_standings).ok && dbl_standings == standings);
  int prize = 0;
  CHECK(cc.claim_prize("club_cup", "round_2", &prize).code == "prize_not_available");
  CHECK(cd.claim_prize("club_cup", "round_2", &prize).code == "prize_not_available");
  CHECK(cc.claim_prize("club_cup", "round_1", &prize).ok && prize == 3000);
  CHECK(cd.claim_prize("club_cup", "round_1", &prize).ok && prize == 3000);
  CHECK(cc.claim_prize("club_cup", "round_1", &prize).code == "prize_already_claimed");
  CHECK(cd.claim_prize("club_cup", "round_1", &prize).code == "prize_already_claimed");
  std::vector<std::string> unlocks;
  CHECK(cc.championship_unlocks("club_cup", &unlocks).ok && unlocks.empty());
  CHECK(cd.championship_unlocks("club_cup", &unlocks).ok && unlocks.empty());
  CHECK(cc.record_round_result("club_cup", "round_2", "alice", 1, &points).ok);
  CHECK(cd.record_round_result("club_cup", "round_2", "alice", 1, &points).ok);
  CHECK(cc.championship_unlocks("club_cup", &unlocks).ok && unlocks.size() == 1 && unlocks[0] == "bonus_car");
  CHECK(cd.championship_unlocks("club_cup", &unlocks).ok && unlocks.size() == 1 && unlocks[0] == "bonus_car");

  int bindings = 0;
  for (const auto& b : native_bindings()) if (std::string(b.module) == "gtts:career") bindings++;
  CHECK(bindings == 11);

  if (g_failures) {
    std::fprintf(stderr, "gtts_career_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_career_tests: ok\n");
  return 0;
}
