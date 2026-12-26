// gtts:data test double for the standalone runner: fixture build patch sink
// with an asserted call contract. Kept in sync with DataBuilder by
// gtts_data_contract_tests; never wraps a live game native.
#include "mod/api/gtts_data.hpp"

#include <cmath>

namespace gtts {
namespace {

bool d_chars(std::string_view value, size_t max_len, const char* allowed) {
  if (value.empty() || value.size() > max_len) return false;
  for (char c : value) {
    bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
    for (const char* p = allowed; *p; ++p) if (c == *p) ok = true;
    if (!ok) return false;
  }
  return true;
}
bool d_table(std::string_view v) {
  if (v.empty() || v.size() > 32) return false;
  for (char c : v) if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) return false;
  return true;
}
bool d_row(std::string_view v) { return d_chars(v, 64, "_.:-"); }
bool d_key(std::string_view v) { return d_chars(v, 64, "_.-"); }
bool d_field_name(std::string_view name) {
  if (name.empty() || name.size() > 64) return false;
  for (size_t i = 0; i < name.size(); ++i) {
    char c = name[i];
    bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    if (i == 0 ? !letter : !(letter || (c >= '0' && c <= '9'))) return false;
  }
  return true;
}
Result d_fields(const std::vector<DataField>& fields) {
  if (fields.empty()) return Result::fail("empty_fields", "fields must not be empty");
  for (const auto& f : fields) {
    if (!d_field_name(f.name)) return Result::fail("invalid_fields", "invalid field name: " + f.name);
    if (f.value.kind == DataValueKind::Float && !std::isfinite(f.value.number)) {
      return Result::fail("invalid_fields", "non-finite value for field " + f.name);
    }
  }
  return Result::success();
}
}  // namespace

Result DataBuildDouble::specdb_upsert(std::string_view table, std::string_view row_id, const std::vector<DataField>& fields) {
  Result r = !d_table(table) ? Result::fail("invalid_table", "invalid table: " + std::string(table))
            : !d_row(row_id) ? Result::fail("invalid_row", "invalid rowId: " + std::string(row_id))
            : d_fields(fields);
  if (r.ok) patches_.push_back(DataPatch{"gt.specdb.row.v1", std::string(table), "upsert", std::string(row_id), fields, {}});
  log("specdbUpsert", r);
  return r;
}

Result DataBuildDouble::specdb_delete(std::string_view table, std::string_view row_id) {
  Result r = !d_table(table) ? Result::fail("invalid_table", "invalid table: " + std::string(table))
            : !d_row(row_id) ? Result::fail("invalid_row", "invalid rowId: " + std::string(row_id))
            : Result::success();
  if (r.ok) patches_.push_back(DataPatch{"gt.specdb.row.v1", std::string(table), "delete", std::string(row_id), {}, {}});
  log("specdbDelete", r);
  return r;
}

Result DataBuildDouble::xml_list_upsert(std::string_view table, std::string_view key, const std::vector<DataField>& fields) {
  Result r = !d_table(table) ? Result::fail("invalid_table", "invalid table: " + std::string(table))
            : !d_key(key) ? Result::fail("invalid_key", "invalid key: " + std::string(key))
            : d_fields(fields);
  if (r.ok) patches_.push_back(DataPatch{"gt.xmllist.v1", std::string(table), "upsert", std::string(key), fields, {}});
  log("xmlListUpsert", r);
  return r;
}

Result DataBuildDouble::xml_list_delete(std::string_view table, std::string_view key) {
  Result r = !d_table(table) ? Result::fail("invalid_table", "invalid table: " + std::string(table))
            : !d_key(key) ? Result::fail("invalid_key", "invalid key: " + std::string(key))
            : Result::success();
  if (r.ok) patches_.push_back(DataPatch{"gt.xmllist.v1", std::string(table), "delete", std::string(key), {}, {}});
  log("xmlListDelete", r);
  return r;
}

Result DataBuildDouble::text_key_set(std::string_view table, std::string_view key, std::string_view value) {
  Result r = !d_table(table) ? Result::fail("invalid_table", "invalid table: " + std::string(table))
            : !d_key(key) ? Result::fail("invalid_key", "invalid key: " + std::string(key))
            : value.size() > 2048 ? Result::fail("invalid_text", "text exceeds 2048 characters")
            : Result::success();
  if (r.ok) patches_.push_back(DataPatch{"gt.strdb.v1", std::string(table), "upsert", std::string(key), {}, std::string(value)});
  log("textKeySet", r);
  return r;
}

std::string DataBuildDouble::expect_calls(const std::vector<DataCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + ", got " + calls_[i].op;
  }
  return {};
}

}  // namespace gtts
