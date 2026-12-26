// C3 tests: GTST v1 .sdb codec, zero-patch passthrough, replace/append/
// delete key, invalid key/diagnostic rejection, independent tables.
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "mod/tables/strdb.hpp"

static int g_failures = 0;
#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gt::mod::tables;

static void put16(std::vector<uint8_t>& v, uint16_t x) {
  v.push_back(static_cast<uint8_t>(x));
  v.push_back(static_cast<uint8_t>(x >> 8));
}
static void put32(std::vector<uint8_t>& v, uint32_t x) {
  for (int i = 0; i < 4; ++i) v.push_back(static_cast<uint8_t>(x >> (8 * i)));
}

static std::vector<uint8_t> make_sdb(const std::vector<std::string>& strings) {
  std::vector<uint8_t> out;
  put32(out, 0x54535447u);
  put32(out, static_cast<uint32_t>(strings.size()));
  put32(out, 1);
  put32(out, 0);
  uint32_t cursor = 0;
  for (const auto& s : strings) {
    put32(out, cursor);
    cursor += (2u + s.size() + 1u + 1u) & ~1u;
  }
  for (const auto& s : strings) {
    put16(out, static_cast<uint16_t>(s.size() + 1));
    out.insert(out.end(), s.begin(), s.end());
    out.push_back(0);
    if ((2u + s.size() + 1u) & 1u) out.push_back(0);
  }
  return out;
}

int main() {
  auto base = make_sdb({"Hello", "World", "Third"});
  StrTable table;
  std::vector<TableError> errs;
  CHECK(parse_sdb(base, &table, &errs));
  CHECK(errs.empty());
  CHECK(table.strings.size() == 3);
  CHECK(table.strings[0] == "Hello" && table.strings[1] == "World");
  CHECK(encode_sdb(table) == base);

  // Zero-op patch passthrough.
  {
    std::vector<TableError> e;
    auto out = apply_strdb_patch_bytes(
        base, R"({"format":"gt.strdb.v1","table":"StrDB","ops":[]})", &e);
    CHECK(out.has_value() && e.empty());
    CHECK(out && *out == base);
  }

  // Replace existing key; loader lookup sees new text.
  {
    const std::string patch = R"({"format":"gt.strdb.v1","table":"StrDB","ops":[
      {"op":"upsert","key":"1","value":"Patched"}
    ]})";
    std::vector<TableError> e;
    auto out = apply_strdb_patch_bytes(base, patch, &e);
    CHECK(out.has_value() && e.empty());
    StrTable t;
    CHECK(parse_sdb(*out, &t, &e));
    CHECK(t.strings[1] == "Patched");
    CHECK(t.strings[0] == "Hello" && t.strings[2] == "Third");
  }

  // Append new key at count; then delete key 0.
  {
    const std::string patch = R"({"format":"gt.strdb.v1","table":"StrDB","ops":[
      {"op":"upsert","key":"3","value":"Added"},
      {"op":"delete","key":"0"}
    ]})";
    std::vector<TableError> e;
    auto out = apply_strdb_patch_bytes(base, patch, &e);
    CHECK(out.has_value() && e.empty());
    StrTable t;
    CHECK(parse_sdb(*out, &t, &e));
    CHECK(t.strings.size() == 3);
    CHECK(t.strings[0] == "World");
    CHECK(t.strings[1] == "Third");
    CHECK(t.strings[2] == "Added");
    CHECK(encode_sdb(t) == *out);
  }

  // Empty string value supported; localized tables independent.
  {
    const std::string patch = R"({"format":"gt.strdb.v1","table":"StrDB_JP","ops":[
      {"op":"upsert","key":"0","value":""}
    ]})";
    std::vector<TableError> e;
    auto out = apply_strdb_patch_bytes(base, patch, &e);
    CHECK(out.has_value() && e.empty());
    StrTable t;
    CHECK(parse_sdb(*out, &t, &e));
    CHECK(t.strings[0].empty());
  }

  // Invalid key/value rejected.
  {
    std::vector<TableError> e;
    auto bad_key = apply_strdb_patch_bytes(
        base, R"({"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"delete","key":"x"}]})", &e);
    CHECK(!bad_key.has_value() && !e.empty() && e[0].code == "E_PATCH_KEY");
    e.clear();
    auto out_of_range = apply_strdb_patch_bytes(
        base, R"({"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"upsert","key":"9","value":"X"}]})",
        &e);
    CHECK(!out_of_range.has_value() && !e.empty());
    e.clear();
    auto missing_value = apply_strdb_patch_bytes(
        base, R"({"format":"gt.strdb.v1","table":"StrDB","ops":[{"op":"upsert","key":"0"}]})", &e);
    CHECK(!missing_value.has_value() && !e.empty());
    e.clear();
    auto bad_format = apply_strdb_patch_bytes(
        base, R"({"format":"gt.specdb.row.v1","table":"StrDB","ops":[]})", &e);
    CHECK(!bad_format.has_value() && !e.empty());
  }

  // Corrupt base rejected.
  {
    StrTable t;
    std::vector<TableError> e;
    std::vector<uint8_t> junk(16, 0);
    CHECK(!parse_sdb(junk, &t, &e));
    CHECK(!e.empty());
  }

  if (g_failures) {
    std::fprintf(stderr, "%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("strdb_codec_tests: PASS\n");
  return 0;
}
