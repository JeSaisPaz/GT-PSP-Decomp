// Shared career contract: CareerCore and CareerDouble agree on results, state
// snapshots and call logs; profile isolation and restore are verified.
#include <cstdio>
#include <string>
#include <vector>

#include "mod/api/gtts_career.hpp"

static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

using namespace gtts;

struct Obs {
  std::vector<std::string> results;
  int credits = 0;
  LicenceRank rank = LicenceRank::None;
  CalendarStatus status = CalendarStatus::Locked;
  bool operator==(const Obs&) const = default;
};
static std::string d(const Result& r) { return r.ok ? "ok" : "error:" + r.code; }
static Obs run(ICareer& c) {
  Obs o;
  o.results.push_back(d(c.add_credits(250, &o.credits)));
  o.results.push_back(d(c.add_credits(-10000, nullptr)));
  o.results.push_back(d(c.licence_rank("a", &o.rank)));
  o.results.push_back(d(c.licence_rank("missing", nullptr)));
  o.results.push_back(d(c.calendar_status("event_2", &o.status)));
  o.results.push_back(d(c.calendar_status("event_9", nullptr)));
  c.credits(&o.credits);
  return o;
}

int main() {
  CareerCore live;
  CareerDouble dbl;
  const Obs live_obs = run(live);
  const Obs dbl_obs = run(dbl);
  CHECK(live_obs == dbl_obs);
  CHECK((live_obs.results == std::vector<std::string>{"ok", "error:invalid_credits", "ok", "error:unknown_licence", "ok", "error:unknown_event"}));
  CHECK(live_obs.credits == 5250 && live_obs.rank == LicenceRank::Bronze && live_obs.status == CalendarStatus::Completed);
  std::vector<CareerCallRecord> expected = {
      {"addCredits", true, {}}, {"addCredits", false, "invalid_credits"},
      {"licenceRank", true, {}}, {"licenceRank", false, "unknown_licence"},
      {"calendarStatus", true, {}}, {"calendarStatus", false, "unknown_event"},
      {"credits", true, {}},
  };
  CHECK(dbl.expect_calls(expected).empty());
  expected[0].op = "stale";
  CHECK(!dbl.expect_calls(expected).empty());

  // Championship core/double contract.
  ChampionshipSpec spec;
  spec.id = "contract_cup";
  spec.title = "Contract Cup";
  spec.rounds = {{"r1", "Round 1", "deep_forest", 3, 500, 3000, LicenceRank::Bronze}};
  spec.points = {10, 6};
  spec.unlock_id = "cup_unlock";
  CareerCore live_champ;
  CareerDouble dbl_champ;
  CHECK(d(live_champ.define_championship(spec)) == d(dbl_champ.define_championship(spec)));
  CHECK(d(live_champ.define_championship(spec)) == "error:duplicate_championship");
  CHECK(d(dbl_champ.define_championship(spec)) == "error:duplicate_championship");
  std::vector<ChampionshipRound> lr, dr;
  CHECK(live_champ.championship_rounds("contract_cup", &lr).ok && dbl_champ.championship_rounds("contract_cup", &dr).ok && lr == dr);
  int lp = 0, dp = 0;
  CHECK(d(live_champ.record_round_result("contract_cup", "r1", "player", 1, &lp)) == d(dbl_champ.record_round_result("contract_cup", "r1", "player", 1, &dp)));
  CHECK(lp == 10 && dp == 10);
  CHECK(d(live_champ.record_round_result("contract_cup", "r1", "player", 0, &lp)) == d(dbl_champ.record_round_result("contract_cup", "r1", "player", 0, &dp)));
  std::vector<StandingEntry> ls, ds;
  CHECK(live_champ.championship_standings("contract_cup", &ls).ok && dbl_champ.championship_standings("contract_cup", &ds).ok && ls == ds);
  int lc = 0, dc = 0;
  CHECK(d(live_champ.claim_prize("contract_cup", "r1", &lc)) == d(dbl_champ.claim_prize("contract_cup", "r1", &dc)));
  CHECK(lc == 3000 && dc == 3000);
  std::vector<std::string> lu, du;
  CHECK(live_champ.championship_unlocks("contract_cup", &lu).ok && dbl_champ.championship_unlocks("contract_cup", &du).ok && lu == du && lu.size() == 1);

  // Profile isolation and disable/restore.
  CareerCore a;
  CareerCore b;
  const CareerState saved = a.state();
  int tmp = 0;
  CHECK(a.add_credits(-1000, &tmp).ok);
  CHECK(b.credits(&tmp).ok && tmp == 5000);
  CHECK(b.state() == saved);
  a.restore(saved);
  CHECK(a.state() == b.state());

  if (g_failures) return 1;
  std::printf("gtts_career_contract_tests: ok\n");
  return 0;
}
