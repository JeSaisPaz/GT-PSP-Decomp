// C1 tests: GTDB/GTID codec, zero-patch passthrough, record patches,
// corrupt-patch diagnostics, loader reads of patched rows.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "mod/tables/specdb.hpp"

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

static std::vector<uint8_t> make_dbt(
    uint32_t row_size, const std::vector<std::pair<uint32_t, std::vector<uint8_t>>>& rows) {
  std::vector<uint8_t> out;
  put32(out, 0x42445447u);
  put16(out, 0);
  put16(out, 8);
  put32(out, static_cast<uint32_t>(rows.size()));
  put32(out, row_size);
  for (size_t i = 0; i < rows.size(); ++i) {
    put32(out, rows[i].first);
    put32(out, static_cast<uint32_t>(i * row_size));
  }
  for (const auto& [key, data] : rows) {
    (void)key;
    out.insert(out.end(), data.begin(), data.end());
  }
  return out;
}

static std::vector<uint8_t> make_idi(uint32_t table_id,
                                     const std::vector<std::pair<std::string, uint32_t>>& entries) {
  std::vector<uint8_t> out;
  put32(out, 0x44495447u);
  put32(out, static_cast<uint32_t>(entries.size()));
  put32(out, 0);
  put32(out, table_id);
  uint32_t cursor = 0;
  for (const auto& [name, key] : entries) {
    put32(out, cursor);
    put32(out, key);
    cursor += (2u + name.size() + 1u + 1u) & ~1u;
  }
  for (const auto& [name, key] : entries) {
    (void)key;
    put16(out, static_cast<uint16_t>(name.size() + 1));
    out.insert(out.end(), name.begin(), name.end());
    out.push_back(0);
    if ((2u + name.size() + 1u) & 1u) out.push_back(0);
  }
  return out;
}

static uint16_t field16(const std::vector<uint8_t>& row, size_t off) {
  return static_cast<uint16_t>(row[off] | (row[off + 1] << 8));
}

int main() {
  // Default schema file parses.
  SpecdbSchema default_schema;
  {
    std::vector<TableError> errs =
        load_specdb_schema_file(std::string(GT_REPO_ROOT) + "/schemas/patches/specdb.json",
                                &default_schema);
    CHECK(errs.empty());
    CHECK(default_schema.raw_field == "$raw");
  }
  const std::string schema_json = R"({
    "raw_field": "$raw",
    "tables": {
      "TEST": { "row_size": 8, "fields": [
        {"name": "power", "offset": 0, "type": "u16"},
        {"name": "torque", "offset": 2, "type": "u16"},
        {"name": "tag", "offset": 4, "type": "bytes"}
      ]}
    }
  })";
  SpecdbSchema schema;
  {
    std::vector<TableError> errs;
    CHECK(parse_specdb_schema(schema_json, &schema, &errs));
    CHECK(errs.empty());
    CHECK(schema.tables.count("TEST") == 1);
  }

  std::vector<uint8_t> row1(8, 0), row2(8, 0);
  row1[0] = 0x34; row1[1] = 0x12;  // power 0x1234
  row1[2] = 0x78; row1[3] = 0x56;  // torque 0x5678
  row2[0] = 9;
  const auto base = make_dbt(8, {{1, row1}, {2, row2}});

  // Decode + zero-patch byte-identical passthrough.
  DbtTable table;
  std::vector<TableError> errs;
  CHECK(parse_dbt(base, &table, &errs));
  CHECK(errs.empty());
  CHECK(table.rows.size() == 2);
  CHECK(table.row_size == 8);
  CHECK(encode_dbt(table) == base);
  std::vector<uint8_t> loader_row;
  CHECK(read_dbt_row(table, 1, &loader_row));
  CHECK(loader_row == row1);
  CHECK(!read_dbt_row(table, 99, &loader_row));

  // Zero-op patch returns original bytes.
  {
    std::vector<TableError> e;
    auto out = apply_specdb_patch_bytes(
        base, R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[]})", schema, nullptr, &e);
    CHECK(out.has_value());
    CHECK(e.empty());
    CHECK(out && *out == base);
  }

  // Patch existing row: loader sees new fields; untouched field preserved.
  {
    const std::string patch = R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[
      {"op":"upsert","row":1,"fields":{"power":4660,"tag":"41424344"}}
    ]})";
    std::vector<TableError> e;
    auto out = apply_specdb_patch_bytes(base, patch, schema, nullptr, &e);
    CHECK(out.has_value());
    CHECK(e.empty());
    DbtTable patched;
    std::vector<TableError> pe;
    CHECK(parse_dbt(*out, &patched, &pe));
    CHECK(pe.empty());
    std::vector<uint8_t> r;
    CHECK(read_dbt_row(patched, 1, &r));
    CHECK(field16(r, 0) == 4660);
    CHECK(field16(r, 2) == 0x5678);  // torque untouched
    CHECK(std::string(reinterpret_cast<const char*>(r.data() + 4), 4) == "ABCD");
    CHECK(*out != base);
  }

  // Add new row (sorted insertion), patch multiple rows, delete row.
  {
    const std::string patch = R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[
      {"op":"upsert","row":3,"fields":{"power":7,"torque":8}},
      {"op":"delete","row":2}
    ]})";
    std::vector<TableError> e;
    auto out = apply_specdb_patch_bytes(base, patch, schema, nullptr, &e);
    CHECK(out.has_value() && e.empty());
    DbtTable patched;
    CHECK(parse_dbt(*out, &patched, &e));
    CHECK(e.empty());
    CHECK(patched.rows.size() == 2);
    CHECK(patched.rows[0].key == 1 && patched.rows[1].key == 3);
    std::vector<uint8_t> r;
    CHECK(read_dbt_row(patched, 3, &r));
    CHECK(field16(r, 0) == 7 && field16(r, 2) == 8);
  }

  // $raw field works without a table column schema.
  {
    const std::string patch = R"({"format":"gt.specdb.row.v1","table":"RAWONLY","ops":[
      {"op":"upsert","row":5,"fields":{"$raw":"0102030405060708"}}
    ]})";
    std::vector<TableError> e;
    auto out = apply_specdb_patch_bytes(base, patch, schema, nullptr, &e);
    CHECK(out.has_value() && e.empty());
    DbtTable patched;
    CHECK(parse_dbt(*out, &patched, &e));
    std::vector<uint8_t> r;
    CHECK(read_dbt_row(patched, 5, &r));
    CHECK((r == std::vector<uint8_t>{1, 2, 3, 4, 5, 6, 7, 8}));
  }

  // Idiom name lookup for row id string.
  {
    auto idi_bytes = make_idi(0x11111111u, {{"ROW_A", 1}, {"ROW_B", 2}});
    IdiTable idi;
    std::vector<TableError> e;
    CHECK(parse_idi(idi_bytes, &idi, &e));
    CHECK(e.empty());
    CHECK(encode_idi(idi) == idi_bytes);
    CHECK(idi_lookup_name(idi, "ROW_B") == 2);
    CHECK(idi_lookup_key(idi, 1) == std::string("ROW_A"));
    const std::string patch = R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[
      {"op":"upsert","row":"ROW_B","fields":{"power":22}}
    ]})";
    std::vector<TableError> pe;
    auto out = apply_specdb_patch_bytes(base, patch, schema, &idi, &pe);
    CHECK(out.has_value() && pe.empty());
    DbtTable patched;
    CHECK(parse_dbt(*out, &patched, &pe));
    std::vector<uint8_t> r;
    CHECK(read_dbt_row(patched, 2, &r));
    CHECK(field16(r, 0) == 22);
    // Unknown row name rejected.
    std::vector<TableError> bad;
    auto no = apply_specdb_patch_bytes(
        base,
        R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"delete","row":"NOPE"}]})",
        schema, &idi, &bad);
    CHECK(!no.has_value() && !bad.empty() && bad[0].code == "E_UNKNOWN_ROW");
  }

  // Corrupt patches rejected with diagnostics.
  {
    std::vector<TableError> e;
    auto bad_json = apply_specdb_patch_bytes(base, "{not json", schema, nullptr, &e);
    CHECK(!bad_json.has_value() && !e.empty());
    e.clear();
    auto bad_format = apply_specdb_patch_bytes(
        base, R"({"format":"gt.strdb.v1","table":"TEST","ops":[]})", schema, nullptr, &e);
    CHECK(!bad_format.has_value() && !e.empty());
    e.clear();
    auto bad_row = apply_specdb_patch_bytes(
        base, R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":"x","fields":{"power":1}}]})",
        schema, nullptr, &e);
    CHECK(!bad_row.has_value() && !e.empty());
    e.clear();
    auto bad_field = apply_specdb_patch_bytes(
        base, R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":1,"fields":{"nope":1}}]})",
        schema, nullptr, &e);
    CHECK(!bad_field.has_value() && !e.empty());
    e.clear();
    auto bad_range = apply_specdb_patch_bytes(
        base, R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":1,"fields":{"power":70000}}]})",
        schema, nullptr, &e);
    CHECK(!bad_range.has_value() && !e.empty());
    e.clear();
    auto bad_raw = apply_specdb_patch_bytes(
        base, R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"upsert","row":1,"fields":{"$raw":"00"}}]})",
        schema, nullptr, &e);
    CHECK(!bad_raw.has_value() && !e.empty());
    e.clear();
    auto bad_op = apply_specdb_patch_bytes(
        base, R"({"format":"gt.specdb.row.v1","table":"TEST","ops":[{"op":"frob","row":1}]})",
        schema, nullptr, &e);
    CHECK(!bad_op.has_value() && !e.empty());
  }

  // Corrupt base table rejected.
  {
    DbtTable bad;
    std::vector<TableError> e;
    std::vector<uint8_t> junk(20, 0);
    CHECK(!parse_dbt(junk, &bad, &e));
    CHECK(!e.empty());
  }

  // Damaged files: every size in them is checked before it is read or gets memory.
  {
    const auto rejected = [](const std::vector<uint8_t>& file) {
      DbtTable t;
      std::vector<TableError> e;
      return !parse_dbt(file, &t, &e) && !e.empty();
    };
    const auto header = [](uint16_t flags, uint32_t rows, uint32_t row_size) {
      std::vector<uint8_t> f;
      put32(f, 0x42445447u);
      put16(f, flags);
      put16(f, 8);
      put32(f, rows);
      put32(f, row_size);
      return f;
    };
    // A compressed table: the index, the symbol block (every byte a symbol of 8 bits), no templates, `rows`.
    const auto packed = [&](uint32_t row_size, const std::vector<uint32_t>& offsets, const std::vector<uint8_t>& rows) {
      std::vector<uint8_t> f = header(1, static_cast<uint32_t>(offsets.size()), row_size);
      for (size_t i = 0; i < offsets.size(); ++i) put32(f, static_cast<uint32_t>(i + 1)), put32(f, offsets[i]);
      put32(f, 0x208);
      put32(f, 0);
      for (int i = 0; i < 256; ++i) f.push_back(static_cast<uint8_t>(i)), f.push_back(8);
      put32(f, 8);
      put32(f, 0);
      f.insert(f.end(), rows.begin(), rows.end());
      return f;
    };
    // The count of codes times 8 wraps to nothing in 32 bits.
    std::vector<uint8_t> codes = packed(8, {0}, {1, 0});
    for (int i = 0; i < 4; ++i) codes[16 + 8 + 4 + i] = static_cast<uint8_t>(0x20000000u >> (8 * i));
    CHECK(rejected(codes));
    // A row size no table has: with no rows, the next new row would take that much memory.
    CHECK(rejected(header(0, 0, 0xffffffffu)));
    CHECK(rejected(packed(0xffffffffu, {0}, {1, 0x40})));
    // A row that the index ends past the file.
    DbtTable t;
    std::vector<TableError> e;
    CHECK(parse_dbt(packed(1, {0}, {2, 0x40, 0x07}), &t, &e) && t.rows.size() == 1 && t.rows[0].data[0] == 7);
    std::vector<uint8_t> past = packed(1, {0, 0}, {200, 0x40, 0x07});
    for (int i = 0; i < 4; ++i) past[16 + 8 + 4 + i] = static_cast<uint8_t>(past.size() >> (8 * i));
    CHECK(rejected(past));
    // Many rows on the same bytes would take far more memory than the file is long.
    std::vector<uint8_t> same = header(0, 2000, 0x10000);
    for (uint32_t i = 0; i < 2000; ++i) put32(same, i), put32(same, 0);
    same.resize(same.size() + 0x10000);
    CHECK(rejected(same));
  }

  // A deeply nested patch file is refused, not read with the stack.
  {
    const auto nested = [](size_t depth, const char* open, const char* close) {
      std::string text;
      for (size_t i = 0; i < depth; ++i) text += open;
      text += "0";
      for (size_t i = 0; i < depth; ++i) text += close;
      return text;
    };
    Json j;
    std::string why;
    CHECK(parse_json(nested(64, "[", "]"), &j, &why));
    CHECK(!parse_json(nested(65, "[", "]"), &j, &why) && why.find("deep") != std::string::npos);
    CHECK(!parse_json(nested(1000000, "{\"a\":", "}"), &j, &why));
  }

  if (g_failures) {
    std::fprintf(stderr, "%d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("specdb_codec_tests: PASS\n");
  return 0;
}
