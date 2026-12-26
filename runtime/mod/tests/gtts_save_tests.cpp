// gtts:save safe per-mod profile-scoped value/record tests.
#include <cstdio>
#include <string>
#include <vector>

#include "mod/api/gtts_save.hpp"

static int g_failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); ++g_failures; } } while (0)

using namespace gtts;

static std::string describe(const Result& r) { return r.ok ? "ok" : "error:" + r.code; }

int main() {
  SaveCore save("sample_mod", "profile_a");
  CHECK(save.mod_id() == "sample_mod" && save.profile_id() == "profile_a");
  CHECK(save.namespace_id() == "gtts:sample_mod");

  std::string text;
  int number = 0;
  SaveRecord record;
  std::vector<std::string> keys;

  CHECK(describe(save.get_string("", &text)) == "error:invalid_key");
  CHECK(describe(save.get_string("Bad Key", &text)) == "error:invalid_key");
  CHECK(describe(save.get_string("missing", &text)) == "error:key_not_found");
  CHECK(describe(save.set_string("a", std::string(4097, 'x'))) == "error:invalid_value");
  CHECK(save.set_string("a", "alpha").ok);
  CHECK(save.get_string("a", &text).ok && text == "alpha");
  CHECK(describe(save.get_int("a", &number)) == "error:type_mismatch");
  CHECK(describe(save.get_record("a", &record)) == "error:type_mismatch");
  CHECK(save.set_int("b", 42).ok);
  CHECK(save.get_int("b", &number).ok && number == 42);
  CHECK(describe(save.get_int("b2", &number)) == "error:key_not_found");
  CHECK(describe(save.set_int("Bad Key", 1)) == "error:invalid_key");

  SaveRecord rec;
  rec.fields["round"] = SaveValue::make_int(2);
  rec.fields["active"] = SaveValue::make_bool(true);
  rec.fields["name"] = SaveValue::make_string("cup");
  CHECK(save.set_record("rec", rec).ok);
  CHECK(save.get_record("rec", &record).ok && record == rec);
  SaveRecord empty;
  CHECK(describe(save.set_record("empty", empty)) == "error:invalid_value");
  SaveRecord bad;
  bad.fields["Bad Field"] = SaveValue::make_int(1);
  CHECK(describe(save.set_record("bad", bad)) == "error:invalid_value");
  SaveRecord many;
  for (int i = 0; i < 17; ++i) many.fields["f" + std::to_string(i)] = SaveValue::make_int(i);
  CHECK(describe(save.set_record("many", many)) == "error:invalid_value");

  CHECK(save.keys(&keys).ok && keys == std::vector<std::string>({"a", "b", "rec"}));
  CHECK(save.remove("a").ok);
  CHECK(describe(save.remove("a")) == "error:key_not_found");
  CHECK(save.keys(&keys).ok && keys == std::vector<std::string>({"b", "rec"}));

  // Per-mod limits: 128 keys maximum and 64 KiB total.
  SaveCore limited;
  for (int i = 0; i < 128; ++i) {
    CHECK(limited.set_int("k" + std::to_string(i), i).ok);
  }
  CHECK(describe(limited.set_int("overflow", 1)) == "error:save_limit");
  CHECK(limited.remove("k0").ok);
  CHECK(limited.set_int("overflow", 1).ok);
  SaveCore bytes_limited;
  CHECK(bytes_limited.set_string("big", std::string(4096, 'y')).ok);
  for (int i = 1; i < 15; ++i) CHECK(bytes_limited.set_string("s" + std::to_string(i), std::string(4096, 'z')).ok);
  CHECK(bytes_limited.stored_bytes() > 60000 && bytes_limited.stored_bytes() <= kSaveMaxTotalBytes);
  CHECK(describe(bytes_limited.set_string("extra", std::string(4096, 'x'))) == "error:save_limit");

  // Double call contract and same results.
  SaveCore core("mod_x", "p1");
  SaveDouble dbl("mod_x", "p1");
  std::vector<std::string> results;
  auto both = [&](const Result& a, const Result& b) {
    results.push_back(describe(a));
    CHECK(describe(a) == describe(b));
  };
  both(core.set_string("k", "v"), dbl.set_string("k", "v"));
  both(core.get_string("k", &text), dbl.get_string("k", &text));
  both(core.set_int("n", 7), dbl.set_int("n", 7));
  both(core.get_int("n", &number), dbl.get_int("n", &number));
  SaveRecord one;
  one.fields["x"] = SaveValue::make_bool(true);
  both(core.set_record("r", one), dbl.set_record("r", one));
  both(core.get_record("r", &record), dbl.get_record("r", &record));
  both(core.keys(&keys), dbl.keys(&keys));
  both(core.remove("k"), dbl.remove("k"));
  both(core.remove("k"), dbl.remove("k"));
  CHECK((results == std::vector<std::string>{"ok", "ok", "ok", "ok", "ok", "ok", "ok", "ok", "error:key_not_found"}));
  std::vector<SaveCallRecord> expected = {
      {"setString", "k", true, {}}, {"getString", "k", true, {}}, {"setInt", "n", true, {}},
      {"getInt", "n", true, {}}, {"setRecord", "r", true, {}}, {"getRecord", "r", true, {}},
      {"keys", "", true, {}}, {"remove", "k", true, {}}, {"remove", "k", false, "key_not_found"},
  };
  CHECK(dbl.expect_calls(expected).empty());
  expected[0].op = "stale";
  CHECK(!dbl.expect_calls(expected).empty());

  int bindings = 0;
  for (const auto& b : native_bindings()) if (std::string(b.module) == "gtts:save") bindings++;
  CHECK(bindings == 8);

  if (g_failures) {
    std::fprintf(stderr, "gtts_save_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_save_tests: ok\n");
  return 0;
}
