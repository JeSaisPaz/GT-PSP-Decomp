// gtts:data contract: DataBuilder (real build implementation) and
// DataBuildDouble must produce identical results, patches and call logs.
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "mod/api/gtts_data.hpp"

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

static std::vector<std::string> run_scenario(IDataBuilder& b) {
  std::vector<std::string> out;
  std::vector<DataField> fields = {
      {"name", DataValue::make_text("Compact")},
      {"power", DataValue::make_int(120)},
  };
  out.push_back(describe(b.specdb_upsert("car_data", "car_compact", fields)));
  out.push_back(describe(b.specdb_delete("car_data", "car_old")));
  out.push_back(describe(b.xml_list_upsert("carlist", "car_compact", fields)));
  out.push_back(describe(b.xml_list_delete("carlist", "car_old")));
  out.push_back(describe(b.text_key_set("ui_strings", "menu.title", "GT")));
  out.push_back(describe(b.specdb_upsert("Bad-Table", "row", fields)));
  out.push_back(describe(b.specdb_upsert("car_data", "row", {})));
  out.push_back(describe(b.xml_list_upsert("carlist", "", fields)));
  out.push_back(describe(b.text_key_set("ui_strings", "k", std::string(2049, 'x'))));
  return out;
}

int main() {
  DataBuilder live;
  DataBuildDouble dbl;
  const auto live_results = run_scenario(live);
  const auto dbl_results = run_scenario(dbl);
  CHECK(live_results == dbl_results);
  CHECK((live_results == std::vector<std::string>{"ok", "ok", "ok", "ok", "ok",
                                                  "error:invalid_table", "error:empty_fields",
                                                  "error:invalid_key", "error:invalid_text"}));
  CHECK(live.patches() == dbl.patches());
  CHECK(live.patches().size() == 5);
  CHECK(live.calls() == dbl.calls());

  std::vector<DataCallRecord> expected = {
      {"specdbUpsert", true, {}}, {"specdbDelete", true, {}}, {"xmlListUpsert", true, {}},
      {"xmlListDelete", true, {}}, {"textKeySet", true, {}},
      {"specdbUpsert", false, "invalid_table"}, {"specdbUpsert", false, "empty_fields"},
      {"xmlListUpsert", false, "invalid_key"}, {"textKeySet", false, "invalid_text"},
  };
  const std::string diff = dbl.expect_calls(expected);
  CHECK(diff.empty());
  if (!diff.empty()) std::fprintf(stderr, "call contract diff: %s\n", diff.c_str());
  expected[0].op = "wrong";
  CHECK(!dbl.expect_calls(expected).empty());

  // Build-path native ids are declared in the generated registry but never in
  // the runtime native table (no live-table mutation path).
  std::ifstream in(std::string(GT_REPO_ROOT) + "/api/gtts-registry.json");
  std::stringstream buffer;
  buffer << in.rdbuf();
  const std::string registry = buffer.str();
  CHECK(registry.find("gtts_data_specdbUpsert") != std::string::npos);
  CHECK(registry.find("\"path\": \"build\"") != std::string::npos);
  for (const auto& binding : native_bindings()) CHECK(std::string(binding.module) != "gtts:data");

  if (g_failures) {
    std::fprintf(stderr, "gtts_data_contract_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_data_contract_tests: ok\n");
  return 0;
}
