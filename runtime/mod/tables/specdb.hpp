// SpecDB (GTDB .dbt rows + GTID .idi names) record codec and C1 patches.
// MIT licensed.
#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "mod/tables/json.hpp"

namespace gt::mod::tables {

struct TableError {
  std::string code;
  std::string message;
  bool operator==(const TableError&) const = default;
};

struct DbtRow {
  uint32_t key = 0;
  std::vector<uint8_t> data;
  bool operator==(const DbtRow&) const = default;
};

struct DbtTable {
  uint16_t flags = 0;
  uint16_t header_units = 8;
  uint32_t row_size = 0;
  std::vector<DbtRow> rows;  // sorted non-decreasing by key
  bool dirty = false;
  std::vector<uint8_t> original;  // exact source bytes for zero-patch passthrough
  bool operator==(const DbtTable&) const = default;
};

// Decode GTDB (.dbt) including Huffman descriptor rows and template expansion.
bool parse_dbt(const std::vector<uint8_t>& bytes, DbtTable* out, std::vector<TableError>* errors);
std::vector<uint8_t> encode_dbt(const DbtTable& table);
// Loader semantics: read first row by key into out (returns false if absent).
bool read_dbt_row(const DbtTable& table, uint32_t key, std::vector<uint8_t>* out);

struct IdiEntry {
  std::string name;
  uint32_t row_key = 0;
  bool operator==(const IdiEntry&) const = default;
};

struct IdiTable {
  uint32_t table_id = 0xffffffffu;
  std::vector<IdiEntry> entries;  // stored order (sorted by name_length, memcmp)
  bool operator==(const IdiTable&) const = default;
};

bool parse_idi(const std::vector<uint8_t>& bytes, IdiTable* out, std::vector<TableError>* errors);
std::vector<uint8_t> encode_idi(const IdiTable& table);
std::optional<uint32_t> idi_lookup_name(const IdiTable& table, std::string_view name);
std::optional<std::string> idi_lookup_key(const IdiTable& table, uint32_t row_key);

struct FieldSpec {
  std::string name;
  uint32_t offset = 0;
  std::string type;
  std::string doc;
  uint32_t size = 0;  // explicit byte span for unknown (bytes) fields; 0 = type/hex size
};

struct TableSchema {
  uint32_t row_size = 0;  // 0 = use base table row size
  std::vector<FieldSpec> fields;
};

struct SpecdbSchema {
  std::string raw_field = "$raw";
  std::map<std::string, TableSchema> tables;
};

bool parse_specdb_schema(std::string_view json_text, SpecdbSchema* out, std::vector<TableError>* errors);
std::vector<TableError> load_specdb_schema_file(const std::string& path, SpecdbSchema* out);

struct SpecdbPatchOp {
  std::string op;  // upsert | delete
  bool row_is_name = false;
  uint32_t row_key = 0;
  std::string row_name;
  std::vector<std::pair<std::string, Json>> fields;
};

struct SpecdbPatch {
  std::string table;
  std::vector<SpecdbPatchOp> ops;
};

// Parse a single `gt.specdb.row.v1` patch object (already parsed JSON).
bool parse_specdb_patch(const Json& json, SpecdbPatch* out, std::vector<TableError>* errors);
// Apply one patch group to a decoded table. Returns true if any row changed.
bool apply_specdb_patch(DbtTable* table, const SpecdbPatch& patch, const SpecdbSchema& schema,
                        const IdiTable* idi, const std::vector<uint8_t>& original_bytes,
                        std::vector<TableError>* errors);
// Read base .dbt bytes, apply patch JSON text, return new bytes; on error returns nullopt
// and fills errors (corrupt patch diagnostics).
std::optional<std::vector<uint8_t>> apply_specdb_patch_bytes(
    const std::vector<uint8_t>& base_bytes, std::string_view patch_json,
    const SpecdbSchema& schema, const IdiTable* idi, std::vector<TableError>* errors);

bool valid_table_name(std::string_view name);

}  // namespace gt::mod::tables
