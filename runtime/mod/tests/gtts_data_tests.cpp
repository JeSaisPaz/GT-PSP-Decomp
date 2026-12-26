// gtts:data build-time patch builder tests: formats, validation, no live natives.
#include <cmath>
#include <cstdio>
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

int main() {
  DataBuilder builder;
  std::vector<DataField> fields = {
      {"name", DataValue::make_text("Compact")},
      {"power", DataValue::make_int(120)},
      {"weight", DataValue::make_float(980.5)},
      {"turbo", DataValue::make_bool(false)},
  };
  CHECK(builder.specdb_upsert("car_data", "car_compact", fields).ok);
  CHECK(builder.patches().size() == 1);
  CHECK(builder.patches()[0].format == "gt.specdb.row.v1");
  CHECK(builder.patches()[0].table == "car_data");
  CHECK(builder.patches()[0].op == "upsert");
  CHECK(builder.patches()[0].record_key == "car_compact");
  CHECK(builder.patches()[0].fields.size() == 4);

  CHECK(builder.specdb_delete("car_data", "car_old").ok);
  CHECK(builder.patches().back().op == "delete" && builder.patches().back().record_key == "car_old");

  CHECK(builder.xml_list_upsert("carlist", "car_compact", fields).ok);
  CHECK(builder.patches().back().format == "gt.xmllist.v1");
  CHECK(builder.patches().back().op == "upsert");
  CHECK(builder.patches().back().record_key == "car_compact");

  CHECK(builder.xml_list_delete("carlist", "car_old").ok);
  CHECK(builder.patches().back().op == "delete");

  CHECK(builder.text_key_set("ui_strings", "menu.title", "Gran Turismo").ok);
  CHECK(builder.patches().back().format == "gt.strdb.v1");
  CHECK(builder.patches().back().value == "Gran Turismo");

  CHECK(builder.specdb_upsert("GENERIC_CAR", "ka_01", {{"price", DataValue::make_int(38900)}}).ok);

  // Validation errors and no patch emitted for failures.
  const size_t before = builder.patches().size();
  CHECK(builder.specdb_upsert("Bad Table", "car_x", fields).code == "invalid_table");
  CHECK(builder.specdb_upsert("Bad-Table", "car_x", fields).code == "invalid_table");
  CHECK(builder.specdb_upsert("car_data", "bad row", fields).code == "invalid_row");
  CHECK(builder.specdb_upsert("car_data", "car_x", {}).code == "empty_fields");
  std::vector<DataField> bad_field = {{"bad-name", DataValue::make_int(1)}};
  CHECK(builder.specdb_upsert("car_data", "car_x", bad_field).code == "invalid_fields");
  std::vector<DataField> nan_field = {{"weight", DataValue::make_float(NAN)}};
  CHECK(builder.specdb_upsert("car_data", "car_x", nan_field).code == "invalid_fields");
  CHECK(builder.specdb_delete("car_data", "").code == "invalid_row");
  CHECK(builder.xml_list_upsert("carlist", "", fields).code == "invalid_key");
  CHECK(builder.xml_list_delete("carlist", "").code == "invalid_key");
  CHECK(builder.text_key_set("ui_strings", "menu.title", std::string(2049, 'x')).code == "invalid_text");
  CHECK(builder.patches().size() == before);

  // Runtime native table must not contain any gtts:data live native.
  for (const auto& binding : native_bindings()) {
    CHECK(std::string(binding.module) != "gtts:data");
  }
  bool saw_data_native = false;
  for (const auto& b : native_bindings()) {
    if (std::string(b.native_id).rfind("gtts_data_", 0) == 0) saw_data_native = true;
  }
  CHECK(!saw_data_native);

  if (g_failures) {
    std::fprintf(stderr, "gtts_data_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_data_tests: ok\n");
  return 0;
}
