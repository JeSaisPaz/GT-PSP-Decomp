// SaveCore vs SaveDouble contract: same results, values, key ordering and calls.
#include <cstdio>
#include <string>
#include <vector>

#include "mod/api/gtts_save.hpp"

static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

using namespace gtts;

struct Obs {
  std::vector<std::string> results;
  std::string text;
  int number = 0;
  SaveRecord record;
  std::vector<std::string> keys;
  bool operator==(const Obs&) const = default;
};

static std::string d(const Result& r) { return r.ok ? "ok" : "error:" + r.code; }

static Obs run_scenario(ISave& save) {
  Obs o;
  SaveRecord rec;
  rec.fields["round"] = SaveValue::make_int(3);
  rec.fields["active"] = SaveValue::make_bool(true);
  o.results.push_back(d(save.get_string("missing", &o.text)));
  o.results.push_back(d(save.set_string("player", "Alice")));
  o.results.push_back(d(save.get_string("player", &o.text)));
  o.results.push_back(d(save.get_int("player", &o.number)));
  o.results.push_back(d(save.set_int("round", 3)));
  o.results.push_back(d(save.get_int("round", &o.number)));
  o.results.push_back(d(save.set_record("season", rec)));
  o.results.push_back(d(save.get_record("season", &o.record)));
  o.results.push_back(d(save.set_record("", rec)));
  o.results.push_back(d(save.get_record("season", &o.record)));
  o.results.push_back(d(save.keys(&o.keys)));
  o.results.push_back(d(save.remove("player")));
  o.results.push_back(d(save.keys(&o.keys)));
  return o;
}

int main() {
  SaveCore live("contract_mod", "profile_a");
  SaveDouble dbl("contract_mod", "profile_a");
  const Obs lo = run_scenario(live);
  const Obs dp = run_scenario(dbl);
  CHECK(lo == dp);
  CHECK((lo.results == std::vector<std::string>{"error:key_not_found", "ok", "ok", "error:type_mismatch", "ok", "ok", "ok", "ok", "error:invalid_key", "ok", "ok", "ok", "ok"}));
  CHECK(lo.text == "Alice" && lo.number == 3);
  CHECK(lo.keys == std::vector<std::string>({"round", "season"}));
  CHECK(lo.record.fields.at("round").integer == 3 && lo.record.fields.at("active").boolean);

  std::vector<SaveCallRecord> expected = {
      {"getString", "missing", false, "key_not_found"}, {"setString", "player", true, {}},
      {"getString", "player", true, {}}, {"getInt", "player", false, "type_mismatch"},
      {"setInt", "round", true, {}}, {"getInt", "round", true, {}},
      {"setRecord", "season", true, {}}, {"getRecord", "season", true, {}},
      {"setRecord", "", false, "invalid_key"}, {"getRecord", "season", true, {}},
      {"keys", "", true, {}}, {"remove", "player", true, {}}, {"keys", "", true, {}},
  };
  CHECK(dbl.expect_calls(expected).empty());
  expected[0].key = "wrong";
  CHECK(!dbl.expect_calls(expected).empty());

  // Mod/profile scopes are independent and never share entries.
  SaveCore mod_a("mod_a", "profile_a");
  SaveCore mod_b("mod_b", "profile_a");
  SaveCore mod_a_other_profile("mod_a", "profile_b");
  CHECK(mod_a.set_string("k", "a").ok);
  std::string value;
  CHECK(mod_b.get_string("k", &value).code == "key_not_found");
  CHECK(mod_a_other_profile.get_string("k", &value).code == "key_not_found");
  CHECK(mod_a.get_string("k", &value).ok && value == "a");

  if (g_failures) return 1;
  std::printf("gtts_save_contract_tests: ok\n");
  return 0;
}
