// gtts:data build-time patch builder implementation.
#include "mod/api/gtts_data.hpp"

#include <cmath>

namespace gtts {
namespace {

bool match_chars(std::string_view value, size_t max_len, const char* allowed) {
  if (value.empty() || value.size() > max_len) return false;
  for (char c : value) {
    bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
    for (const char* p = allowed; *p; ++p) if (c == *p) ok = true;
    if (!ok) return false;
  }
  return true;
}

bool valid_table(std::string_view value) {
  if (value.empty() || value.size() > 32) return false;
  for (char c : value) {
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) return false;
  }
  return true;
}

bool valid_row(std::string_view value) { return match_chars(value, 64, "_.:-"); }
bool valid_key(std::string_view value) { return match_chars(value, 64, "_.-"); }

bool valid_field_name(std::string_view name) {
  if (name.empty() || name.size() > 64) return false;
  for (size_t i = 0; i < name.size(); ++i) {
    char c = name[i];
    bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    bool digit = c >= '0' && c <= '9';
    if (i == 0 ? !letter : !(letter || digit)) return false;
  }
  return true;
}

Result validate_fields(const std::vector<DataField>& fields) {
  if (fields.empty()) return Result::fail("empty_fields", "fields must not be empty");
  for (const auto& field : fields) {
    if (!valid_field_name(field.name)) {
      return Result::fail("invalid_fields", "invalid field name: " + field.name);
    }
    if (field.value.kind == DataValueKind::Float && !std::isfinite(field.value.number)) {
      return Result::fail("invalid_fields", "non-finite value for field " + field.name);
    }
  }
  return Result::success();
}

}  // namespace

Result DataBuilder::specdb_upsert(std::string_view table, std::string_view row_id, const std::vector<DataField>& fields) {
  Result r;
  if (!valid_table(table)) r = Result::fail("invalid_table", "invalid table: " + std::string(table));
  else if (!valid_row(row_id)) r = Result::fail("invalid_row", "invalid rowId: " + std::string(row_id));
  else r = validate_fields(fields);
  if (r.ok) patches_.push_back(DataPatch{"gt.specdb.row.v1", std::string(table), "upsert", std::string(row_id), fields, {}});
  log("specdbUpsert", r);
  return r;
}

Result DataBuilder::specdb_delete(std::string_view table, std::string_view row_id) {
  Result r;
  if (!valid_table(table)) r = Result::fail("invalid_table", "invalid table: " + std::string(table));
  else if (!valid_row(row_id)) r = Result::fail("invalid_row", "invalid rowId: " + std::string(row_id));
  else r = Result::success();
  if (r.ok) patches_.push_back(DataPatch{"gt.specdb.row.v1", std::string(table), "delete", std::string(row_id), {}, {}});
  log("specdbDelete", r);
  return r;
}

Result DataBuilder::xml_list_upsert(std::string_view table, std::string_view key, const std::vector<DataField>& fields) {
  Result r;
  if (!valid_table(table)) r = Result::fail("invalid_table", "invalid table: " + std::string(table));
  else if (!valid_key(key)) r = Result::fail("invalid_key", "invalid key: " + std::string(key));
  else r = validate_fields(fields);
  if (r.ok) patches_.push_back(DataPatch{"gt.xmllist.v1", std::string(table), "upsert", std::string(key), fields, {}});
  log("xmlListUpsert", r);
  return r;
}

Result DataBuilder::xml_list_delete(std::string_view table, std::string_view key) {
  Result r;
  if (!valid_table(table)) r = Result::fail("invalid_table", "invalid table: " + std::string(table));
  else if (!valid_key(key)) r = Result::fail("invalid_key", "invalid key: " + std::string(key));
  else r = Result::success();
  if (r.ok) patches_.push_back(DataPatch{"gt.xmllist.v1", std::string(table), "delete", std::string(key), {}, {}});
  log("xmlListDelete", r);
  return r;
}

Result DataBuilder::text_key_set(std::string_view table, std::string_view key, std::string_view value) {
  Result r;
  if (!valid_table(table)) r = Result::fail("invalid_table", "invalid table: " + std::string(table));
  else if (!valid_key(key)) r = Result::fail("invalid_key", "invalid key: " + std::string(key));
  else if (value.size() > 2048) r = Result::fail("invalid_text", "text exceeds 2048 characters");
  else r = Result::success();
  if (r.ok) patches_.push_back(DataPatch{"gt.strdb.v1", std::string(table), "upsert", std::string(key), {}, std::string(value)});
  log("textKeySet", r);
  return r;
}

}  // namespace gtts
