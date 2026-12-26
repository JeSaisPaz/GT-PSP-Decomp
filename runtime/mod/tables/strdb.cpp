// GTST v1 (.sdb) codec and C3 patch application.
#include "mod/tables/strdb.hpp"

#include <cctype>
#include <algorithm>
#include <cstring>

namespace gt::mod::tables {
namespace {

constexpr uint32_t kGtstMagic = 0x54535447u;  // "GTST"

uint16_t rd16(const uint8_t* p) { return static_cast<uint16_t>(p[0] | (p[1] << 8)); }
uint32_t rd32(const uint8_t* p) {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}
void wr16(std::vector<uint8_t>& out, uint16_t v) {
  out.push_back(static_cast<uint8_t>(v & 0xff));
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xff));
}
void wr32(std::vector<uint8_t>& out, uint32_t v) {
  for (int i = 0; i < 4; ++i) out.push_back(static_cast<uint8_t>((v >> (8 * i)) & 0xff));
}

bool parse_index(std::string_view key, uint64_t* out) {
  if (key.empty() || key.size() > 10) return false;
  uint64_t value = 0;
  for (char c : key) {
    if (c < '0' || c > '9') return false;
    value = value * 10 + static_cast<uint64_t>(c - '0');
  }
  if (value > 0xffffffffull) return false;
  *out = value;
  return true;
}

}  // namespace

bool parse_sdb(const std::vector<uint8_t>& bytes, StrTable* out, std::vector<TableError>* errors) {
  if (bytes.size() < 16) {
    errors->push_back({"E_SDB_FORMAT", "GTST file shorter than header"});
    return false;
  }
  if (rd32(bytes.data()) != kGtstMagic) {
    errors->push_back({"E_SDB_FORMAT", "bad GTST magic"});
    return false;
  }
  uint32_t count = rd32(bytes.data() + 4);
  uint32_t version = rd32(bytes.data() + 8);
  uint32_t flags = rd32(bytes.data() + 12);
  if (version != 1 || flags != 0) {
    errors->push_back({"E_SDB_FORMAT", "GTST v1 requires version 1 and flags 0"});
    return false;
  }
  uint64_t base = 16ull + static_cast<uint64_t>(count) * 4;
  if (base > bytes.size()) {
    errors->push_back({"E_SDB_FORMAT", "string offset table past EOF"});
    return false;
  }
  StrTable table;
  table.original = bytes;
  uint64_t cursor = 0;
  for (uint32_t i = 0; i < count; ++i) {
    uint32_t off = rd32(bytes.data() + 16 + i * 4);
    if (off != cursor) {
      errors->push_back({"E_SDB_FORMAT", "string offsets not contiguous"});
      return false;
    }
    uint64_t p = base + off;
    if (p + 2 > bytes.size()) {
      errors->push_back({"E_SDB_FORMAT", "string record past EOF"});
      return false;
    }
    uint16_t len = rd16(bytes.data() + p);
    if (len < 1 || p + 2 + len > bytes.size()) {
      errors->push_back({"E_SDB_FORMAT", "string length invalid"});
      return false;
    }
    if (bytes[p + 2 + len - 1] != 0) {
      errors->push_back({"E_SDB_FORMAT", "string missing NUL"});
      return false;
    }
    table.strings.emplace_back(reinterpret_cast<const char*>(bytes.data() + p + 2), len - 1);
    cursor += (2u + len + 1u) & ~1u;
  }
  if (base + cursor != bytes.size()) {
    errors->push_back({"E_SDB_FORMAT", "string table tail size mismatch"});
    return false;
  }
  *out = std::move(table);
  return true;
}

std::vector<uint8_t> encode_sdb(const StrTable& table) {
  if (!table.dirty && !table.original.empty()) return table.original;
  std::vector<uint8_t> out;
  wr32(out, kGtstMagic);
  wr32(out, static_cast<uint32_t>(table.strings.size()));
  wr32(out, 1);
  wr32(out, 0);
  uint64_t cursor = 0;
  for (const auto& s : table.strings) {
    wr32(out, static_cast<uint32_t>(cursor));
    cursor += (2u + s.size() + 1u + 1u) & ~1u;
  }
  for (const auto& s : table.strings) {
    uint16_t len = static_cast<uint16_t>(s.size() + 1);
    wr16(out, len);
    out.insert(out.end(), s.begin(), s.end());
    out.push_back(0);
    if ((2u + len) & 1u) out.push_back(0);
  }
  return out;
}

bool parse_strdb_patch(const Json& json, StrPatch* out, std::vector<TableError>* errors) {
  if (!json.is_object()) {
    errors->push_back({"E_PATCH_FORMAT", "strdb patch must be a JSON object"});
    return false;
  }
  const Json* format = json.get("format");
  if (!format || format->as_string() != "gt.strdb.v1") {
    errors->push_back({"E_PATCH_FORMAT", "strdb patch format must be gt.strdb.v1"});
    return false;
  }
  const Json* table = json.get("table");
  if (!table || !table->is_string() || !valid_table_name(table->string)) {
    errors->push_back({"E_PATCH_TABLE", "strdb patch has invalid table name"});
    return false;
  }
  const Json* ops = json.get("ops");
  if (!ops || !ops->is_array()) {
    errors->push_back({"E_PATCH_FORMAT", "strdb patch ops must be an array"});
    return false;
  }
  StrPatch patch;
  patch.table = table->string;
  for (const auto& op_json : ops->array) {
    if (!op_json.is_object()) {
      errors->push_back({"E_PATCH_OP", "strdb op must be an object"});
      return false;
    }
    const Json* op = op_json.get("op");
    if (!op || !op->is_string() || (op->string != "upsert" && op->string != "delete")) {
      errors->push_back({"E_PATCH_OP", "strdb op must be upsert or delete"});
      return false;
    }
    const Json* key = op_json.get("key");
    StrPatchOp p;
    if (!key || !key->is_string() || key->string.empty()) {
      errors->push_back({"E_PATCH_KEY", "strdb key must be a decimal index or a symbolic key"});
      return false;
    }
    if (!parse_index(key->string, &p.index)) {
      // Symbolic keys ([A-Za-z0-9_.:-]{1,128}) address mod string tables (merge.cpp); game tables reject them.
      bool ok = key->string.size() <= 128;
      for (char c : key->string)
        ok = ok && (std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == ':' || c == '-');
      if (!ok) {
        errors->push_back({"E_PATCH_KEY", "strdb symbolic key must match [A-Za-z0-9_.:-]{1,128}"});
        return false;
      }
      p.symbolic = true;
    }
    p.op = op->string;
    p.key = key->string;
    if (p.op == "upsert") {
      const Json* value = op_json.get("value");
      if (!value || !value->is_string()) {
        errors->push_back({"E_PATCH_VALUE", "strdb upsert requires a string value"});
        return false;
      }
      p.value = value->string;
      if (p.value.find('\0') != std::string::npos || p.value.size() > 65533) {
        errors->push_back({"E_PATCH_VALUE", "strdb value contains NUL or exceeds 65533 bytes"});
        return false;
      }
    }
    patch.ops.push_back(std::move(p));
  }
  *out = std::move(patch);
  return true;
}

bool apply_strdb_patch(StrTable* table, const StrPatch& patch, std::vector<TableError>* errors) {
  for (const auto& op : patch.ops) {
    if (op.symbolic) {
      errors->push_back({"E_PATCH_KEY", "game string table " + patch.table + " takes decimal indices; key '" +
                                            op.key + "' is symbolic"});
      return false;
    }
  }
  if (!valid_table_name(patch.table)) {
    errors->push_back({"E_PATCH_TABLE", "invalid strdb table name"});
    return false;
  }
  bool changed = false;
  for (const auto& op : patch.ops) {
    uint64_t index = op.index;
    if (op.op == "delete") {
      if (index >= table->strings.size()) {
        errors->push_back({"E_PATCH_KEY", "strdb delete index out of range: " + op.key});
        return false;
      }
      table->strings.erase(table->strings.begin() + static_cast<std::ptrdiff_t>(index));
      changed = true;
      continue;
    }
    if (index > table->strings.size()) {
      errors->push_back({"E_PATCH_KEY", "strdb upsert index out of range: " + op.key});
      return false;
    }
    if (index == table->strings.size()) table->strings.push_back(op.value);
    else table->strings[static_cast<size_t>(index)] = op.value;
    changed = true;
  }
  if (changed) table->dirty = true;
  return changed;
}

std::optional<std::vector<uint8_t>> apply_strdb_patch_bytes(
    const std::vector<uint8_t>& base_bytes, std::string_view patch_json,
    std::vector<TableError>* errors) {
  size_t before = errors->size();
  Json root;
  std::string error;
  if (!parse_json(patch_json, &root, &error)) {
    errors->push_back({"E_PATCH_FORMAT", "invalid patch JSON: " + error});
    return std::nullopt;
  }
  StrPatch patch;
  if (!parse_strdb_patch(root, &patch, errors)) return std::nullopt;
  StrTable table;
  if (!parse_sdb(base_bytes, &table, errors)) return std::nullopt;
  apply_strdb_patch(&table, patch, errors);
  if (errors->size() != before) return std::nullopt;
  return encode_sdb(table);
}

}  // namespace gt::mod::tables
