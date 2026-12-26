// GTST v1 string table (.sdb) codec and C3 text-key patches.
// MIT licensed.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "mod/tables/json.hpp"
#include "mod/tables/specdb.hpp"

namespace gt::mod::tables {

struct StrTable {
  std::vector<std::string> strings;
  bool dirty = false;
  std::vector<uint8_t> original;
  bool operator==(const StrTable&) const = default;
};

bool parse_sdb(const std::vector<uint8_t>& bytes, StrTable* out, std::vector<TableError>* errors);
std::vector<uint8_t> encode_sdb(const StrTable& table);

struct StrPatchOp {
  std::string op;  // upsert | delete
  std::string key; // decimal string index (game GTST tables) or symbolic key (mod string tables)
  std::string value;
  uint64_t index = 0;
  bool symbolic = false;  // key is not a decimal index: valid only for a mod string table
};

struct StrPatch {
  std::string table;
  std::vector<StrPatchOp> ops;
};

bool parse_strdb_patch(const Json& json, StrPatch* out, std::vector<TableError>* errors);
bool apply_strdb_patch(StrTable* table, const StrPatch& patch, std::vector<TableError>* errors);
std::optional<std::vector<uint8_t>> apply_strdb_patch_bytes(
    const std::vector<uint8_t>& base_bytes, std::string_view patch_json,
    std::vector<TableError>* errors);

}  // namespace gt::mod::tables
