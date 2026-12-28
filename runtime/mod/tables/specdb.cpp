// GTDB/GTID codec and record patch application (C1).
#include "mod/tables/specdb.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <sstream>

namespace gt::mod::tables {
namespace {

constexpr uint32_t kGtdbMagic = 0x42445447u;  // "GTDB"
constexpr uint32_t kGtidMagic = 0x44495447u;  // "GTID"
// Past these a table is damaged: the game's longest row is 480 bytes, and all rows together get no more memory
// than the largest file a mod may bring.
constexpr uint32_t kMaxRowSize = 0x10000;
constexpr uint64_t kMaxRowBytes = 64u << 20;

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
std::string hex_decode(std::string_view text) {
  if (text.size() % 2 != 0) return {};
  auto nibble = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
  };
  std::string out;
  out.reserve(text.size() / 2);
  for (size_t i = 0; i < text.size(); i += 2) {
    int hi = nibble(text[i]);
    int lo = nibble(text[i + 1]);
    if (hi < 0 || lo < 0) return {};
    out.push_back(static_cast<char>((hi << 4) | lo));
  }
  return out;
}

struct CodebookEntry {
  uint8_t width = 0;
  uint8_t symbol = 0;
  uint32_t value = 0;
};

bool decode_row(const std::vector<uint8_t>& bytes, uint32_t row_base, uint32_t row_size,
                uint32_t start, uint32_t end, const std::vector<std::pair<uint8_t, uint8_t>>& direct,
                const std::vector<CodebookEntry>& codebook, const std::vector<uint8_t>& templates,
                uint32_t template_count, std::vector<uint8_t>* out, TableError* err) {
  // `start` and `end` count from `row_base`, which is inside the file.
  if (start >= end || end > bytes.size() - row_base) {
    *err = {"E_DBT_ROW", "row range out of bounds"};
    return false;
  }
  const uint8_t* row = bytes.data() + row_base + start;
  uint32_t available = end - start;
  uint8_t count = row[0];
  if (count == 0) {
    *err = {"E_DBT_ROW", "descriptor byte count is zero"};
    return false;
  }
  // Mirror the game decoder (rewrite/specdb/gtdb_decode_descriptor.c):
  // peek a 32-bit little-endian window at the current bit position, index the
  // direct table with its low byte, or match a codebook entry for widths 9..32.
  std::vector<uint8_t> desc;
  desc.reserve(count);
  uint64_t bitpos = 0;
  const uint8_t* bits = row + 1;
  uint64_t avail_bits = static_cast<uint64_t>(available - 1) * 8;
  auto peek_window = [&]() -> uint32_t {
    uint64_t byte_pos = bitpos >> 3;
    unsigned shift = static_cast<unsigned>(bitpos & 7);
    uint32_t raw = 0;
    for (int i = 0; i < 4; ++i) {
      if (byte_pos + i < available - 1) raw |= static_cast<uint32_t>(bits[byte_pos + i]) << (8 * i);
    }
    return raw >> shift;
  };
  for (uint8_t i = 0; i < count; ++i) {
    uint32_t window = peek_window();
    uint8_t byte = static_cast<uint8_t>(window & 0xffu);
    uint8_t symbol = direct[byte].first;
    uint8_t width = direct[byte].second;
    if (width == 0) {
      bool found = false;
      for (uint32_t w = 9; w <= 32 && !found; ++w) {
        uint32_t mask = w == 32 ? 0xffffffffu : ((1u << w) - 1u);
        uint32_t target = window & mask;
        for (const auto& entry : codebook) {
          if (entry.width == w && entry.value == target) {
            symbol = entry.symbol;
            width = static_cast<uint8_t>(w);
            found = true;
            break;
          }
        }
      }
      if (!found) { *err = {"E_DBT_ROW", "no Huffman symbol for descriptor byte"}; return false; }
    }
    if (width == 0 || width > 32 || bitpos + width > avail_bits) {
      *err = {"E_DBT_ROW", "truncated descriptor bitstream"};
      return false;
    }
    bitpos += width;
    desc.push_back(symbol);
  }
  uint8_t mode = desc[0] >> 6;
  uint8_t tindex = desc[0] & 0x3f;
  *out = std::vector<uint8_t>(row_size, 0);
  auto copy_template = [&]() -> bool {
    if (tindex >= template_count) return false;
    const uint8_t* tpl = templates.data() + static_cast<size_t>(tindex) * row_size;
    std::memcpy(out->data(), tpl, row_size);
    return true;
  };
  if (mode == 0) {
    if (!copy_template()) { *err = {"E_DBT_ROW", "template index out of range"}; return false; }
  } else if (mode == 1) {
    if (desc.size() < 1 + row_size) { *err = {"E_DBT_ROW", "literal row payload short"}; return false; }
    std::memcpy(out->data(), desc.data() + 1, row_size);
  } else if (mode == 2) {
    if (!copy_template()) { *err = {"E_DBT_ROW", "template index out of range"}; return false; }
    size_t mask_bytes = (row_size + 7) / 8;
    if (desc.size() < 1 + mask_bytes) { *err = {"E_DBT_ROW", "mask payload short"}; return false; }
    size_t repl = 1 + mask_bytes;
    for (uint32_t i = 0; i < row_size; ++i) {
      if ((desc[1 + i / 8] >> (i % 8)) & 1) {
        if (repl >= desc.size()) { *err = {"E_DBT_ROW", "replacement payload short"}; return false; }
        (*out)[i] = desc[repl++];
      }
    }
  } else {
    *err = {"E_DBT_ROW", "unknown descriptor mode"};
    return false;
  }
  return true;
}

bool parse_field_type(std::string_view type, uint32_t* size) {
  if (type == "u8" || type == "i8") { *size = 1; return true; }
  if (type == "u16" || type == "i16") { *size = 2; return true; }
  if (type == "u32" || type == "i32" || type == "f32") { *size = 4; return true; }
  if (type == "u64" || type == "i64" || type == "f64") { *size = 8; return true; }
  if (type == "bytes") { *size = 0; return true; }
  return false;
}

bool write_field(uint8_t* row, uint32_t row_size, const FieldSpec& spec, const Json& value,
                 std::vector<TableError>* errors) {
  uint32_t size = 0;
  if (!parse_field_type(spec.type, &size)) {
    errors->push_back({"E_PATCH_FIELDS", "unknown field type '" + spec.type + "' for field " + spec.name});
    return false;
  }
  if (spec.type == "bytes") {
    if (!value.is_string()) {
      errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " must be a hex string"});
      return false;
    }
    std::string bytes = hex_decode(value.string);
    if (bytes.empty() && !value.string.empty()) {
      errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " is not valid hex"});
      return false;
    }
    if (spec.size != 0 && bytes.size() != spec.size) {
      errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " must encode exactly " +
                                                      std::to_string(spec.size) + " bytes"});
      return false;
    }
    if (spec.offset + bytes.size() > row_size) {
      errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " exceeds row size"});
      return false;
    }
    std::memcpy(row + spec.offset, bytes.data(), bytes.size());
    return true;
  }
  if (spec.offset + size > row_size) {
    errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " exceeds row size"});
    return false;
  }
  if (spec.type == "i8" || spec.type == "i16") {
    if (!value.is_number() || std::floor(value.number) != value.number) {
      errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " must be an integer"});
      return false;
    }
    int64_t s = static_cast<int64_t>(value.number);
    if (spec.type == "i8") {
      if (s < INT8_MIN || s > INT8_MAX) {
        errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " out of i8 range"});
        return false;
      }
      row[spec.offset] = static_cast<uint8_t>(static_cast<int8_t>(s));
    } else {
      if (s < INT16_MIN || s > INT16_MAX) {
        errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " out of i16 range"});
        return false;
      }
      int16_t v = static_cast<int16_t>(s);
      row[spec.offset] = static_cast<uint8_t>(v & 0xff);
      row[spec.offset + 1] = static_cast<uint8_t>((static_cast<uint16_t>(v) >> 8) & 0xff);
    }
    return true;
  }
  if (spec.type == "f32" || spec.type == "f64") {
    if (!value.is_number()) {
      errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " must be a number"});
      return false;
    }
    if (spec.type == "f32") {
      float f = static_cast<float>(value.number);
      std::memcpy(row + spec.offset, &f, 4);
    } else {
      double d = value.number;
      std::memcpy(row + spec.offset, &d, 8);
    }
    return true;
  }
  bool ok = true;
  uint64_t u = json_uint(value, &ok);
  if (spec.type == "i32" || spec.type == "i64") {
    if (!value.is_number() || std::floor(value.number) != value.number) {
      errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " must be an integer"});
      return false;
    }
    int64_t s = static_cast<int64_t>(value.number);
    if (spec.type == "i32") {
      if (s < INT32_MIN || s > INT32_MAX) {
        errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " out of i32 range"});
        return false;
      }
      int32_t v = static_cast<int32_t>(s);
      std::memcpy(row + spec.offset, &v, 4);
    } else {
      std::memcpy(row + spec.offset, &s, 8);
    }
    return true;
  }
  if (!ok) {
    errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " must be an unsigned integer"});
    return false;
  }
  if (size == 1) {
    if (u > 0xff) { errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " out of u8 range"}); return false; }
    row[spec.offset] = static_cast<uint8_t>(u);
  } else if (size == 2) {
    if (u > 0xffff) { errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " out of u16 range"}); return false; }
    row[spec.offset] = static_cast<uint8_t>(u & 0xff);
    row[spec.offset + 1] = static_cast<uint8_t>((u >> 8) & 0xff);
  } else {
    if (u > 0xffffffffull) { errors->push_back({"E_PATCH_FIELDS", "field " + spec.name + " out of u32 range"}); return false; }
    uint32_t v = static_cast<uint32_t>(u);
    for (int i = 0; i < 4; ++i) row[spec.offset + i] = static_cast<uint8_t>((v >> (8 * i)) & 0xff);
  }
  return true;
}

}  // namespace

bool valid_table_name(std::string_view name) {
  if (name.empty() || name.size() > 64) return false;
  for (char c : name) {
    if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '/'))
      return false;
  }
  return true;
}

bool parse_dbt(const std::vector<uint8_t>& bytes, DbtTable* out, std::vector<TableError>* errors) {
  DbtTable table;
  table.original = bytes;
  if (bytes.size() < 16) {
    errors->push_back({"E_DBT_FORMAT", "GTDB file shorter than header"});
    return false;
  }
  if (rd32(bytes.data()) != kGtdbMagic) {
    errors->push_back({"E_DBT_FORMAT", "bad GTDB magic"});
    return false;
  }
  table.flags = rd16(bytes.data() + 4);
  table.header_units = rd16(bytes.data() + 6);
  uint32_t row_count = rd32(bytes.data() + 8);
  table.row_size = rd32(bytes.data() + 12);
  if (table.header_units != 8) {
    errors->push_back({"E_DBT_FORMAT", "header_units must be 8"});
    return false;
  }
  if (table.row_size > kMaxRowSize || uint64_t{row_count} * table.row_size > kMaxRowBytes) {
    errors->push_back({"E_DBT_FORMAT", "rows too long or too many"});
    return false;
  }
  if (row_count == 0) {
    *out = table;
    return true;
  }
  uint64_t index_end = 16ull + static_cast<uint64_t>(row_count) * 8;
  if (index_end > bytes.size()) {
    errors->push_back({"E_DBT_FORMAT", "row index past end of file"});
    return false;
  }
  std::vector<uint32_t> keys(row_count), offsets(row_count);
  for (uint32_t i = 0; i < row_count; ++i) {
    keys[i] = rd32(bytes.data() + 16 + i * 8);
    offsets[i] = rd32(bytes.data() + 16 + i * 8 + 4);
    if (i > 0 && keys[i] < keys[i - 1]) {
      errors->push_back({"E_DBT_FORMAT", "row keys not sorted"});
      return false;
    }
    if (i > 0 && offsets[i] < offsets[i - 1]) {
      errors->push_back({"E_DBT_FORMAT", "row offsets not sorted"});
      return false;
    }
  }
  uint64_t row_base = index_end;
  std::vector<std::pair<uint8_t, uint8_t>> direct(256, {0, 0});
  std::vector<CodebookEntry> codebook;
  std::vector<uint8_t> templates;
  uint32_t template_count = 0;
  if (table.flags & 1) {
    uint64_t tail = index_end;
    if (tail + 8 > bytes.size()) {
      errors->push_back({"E_DBT_FORMAT", "compressed symbol block short"});
      return false;
    }
    uint32_t a1 = rd32(bytes.data() + tail);
    uint32_t code_count = rd32(bytes.data() + tail + 4);
    // A symbol is a byte: there are no more codes than that.
    if (code_count > 256 || a1 != 0x208u + code_count * 8u) {
      errors->push_back({"E_DBT_FORMAT", "symbol block size mismatch"});
      return false;
    }
    if (tail + a1 + 8 > bytes.size()) {
      errors->push_back({"E_DBT_FORMAT", "symbol/template block past EOF"});
      return false;
    }
    for (int i = 0; i < 256; ++i) {
      direct[i] = {bytes[tail + 8 + i * 2], bytes[tail + 8 + i * 2 + 1]};
    }
    for (uint32_t i = 0; i < code_count; ++i) {
      const uint8_t* p = bytes.data() + tail + 0x208 + i * 8;
      codebook.push_back(CodebookEntry{p[0], p[1], rd32(p + 4)});
    }
    uint64_t t2 = tail + a1;
    uint32_t a2 = rd32(bytes.data() + t2);
    template_count = rd32(bytes.data() + t2 + 4);
    if (template_count > 64 || a2 != 8u + template_count * table.row_size) {
      errors->push_back({"E_DBT_FORMAT", "template block size mismatch"});
      return false;
    }
    uint64_t tbytes = static_cast<uint64_t>(template_count) * table.row_size;
    if (t2 + 8 + tbytes > bytes.size()) {
      errors->push_back({"E_DBT_FORMAT", "templates past EOF"});
      return false;
    }
    templates.assign(bytes.begin() + static_cast<std::ptrdiff_t>(t2 + 8),
                     bytes.begin() + static_cast<std::ptrdiff_t>(t2 + 8 + tbytes));
    row_base = t2 + a2;
  }
  if (row_base > bytes.size()) {
    errors->push_back({"E_DBT_FORMAT", "row base past EOF"});
    return false;
  }
  table.rows.reserve(row_count);
  for (uint32_t i = 0; i < row_count; ++i) {
    uint32_t start = offsets[i];
    uint32_t end = (i + 1 < row_count) ? offsets[i + 1] : static_cast<uint32_t>(bytes.size() - row_base);
    if (row_base + start >= bytes.size()) {
      errors->push_back({"E_DBT_ROW", "row starts past EOF"});
      return false;
    }
    std::vector<uint8_t> data;
    if (table.flags & 1) {
      TableError err;
      if (!decode_row(bytes, static_cast<uint32_t>(row_base), table.row_size, start, end, direct,
                      codebook, templates, template_count, &data, &err)) {
        errors->push_back(err);
        return false;
      }
    } else {
      if (static_cast<uint64_t>(start) + table.row_size > bytes.size() - row_base) {
        errors->push_back({"E_DBT_ROW", "raw row past EOF"});
        return false;
      }
      data.assign(bytes.begin() + static_cast<std::ptrdiff_t>(row_base + start),
                  bytes.begin() + static_cast<std::ptrdiff_t>(row_base + start + table.row_size));
    }
    table.rows.push_back(DbtRow{keys[i], std::move(data)});
  }
  *out = std::move(table);
  return true;
}

std::vector<uint8_t> encode_dbt(const DbtTable& table) {
  if (!table.dirty && !table.original.empty()) return table.original;
  std::vector<uint8_t> out;
  wr32(out, kGtdbMagic);
  wr16(out, 0);  // raw rows (flags bit0 clear) are readable by the loader
  wr16(out, 8);
  wr32(out, static_cast<uint32_t>(table.rows.size()));
  wr32(out, table.row_size);
  if (table.rows.empty()) {
    if (!table.original.empty() && static_cast<uint32_t>(table.original.size()) == 32 &&
        table.row_size == 0) {
      return table.original;
    }
    // 32-byte empty skeleton: header + A1=0x208, codebook_count=0 + 8 padding bytes.
    wr32(out, 0x208);
    wr32(out, 0);
    wr32(out, 0);
    wr32(out, 0);
    return out;
  }
  uint32_t offset = 0;
  for (const auto& row : table.rows) {
    wr32(out, row.key);
    wr32(out, offset);
    offset += table.row_size;
  }
  for (const auto& row : table.rows) {
    if (row.data.size() != table.row_size) {
      // Pad/truncate defensively to row_size (validated by apply before encoding).
      std::vector<uint8_t> fixed(table.row_size, 0);
      std::memcpy(fixed.data(), row.data.data(), std::min(row.data.size(), static_cast<size_t>(table.row_size)));
      out.insert(out.end(), fixed.begin(), fixed.end());
    } else {
      out.insert(out.end(), row.data.begin(), row.data.end());
    }
  }
  return out;
}

bool read_dbt_row(const DbtTable& table, uint32_t key, std::vector<uint8_t>* out) {
  for (const auto& row : table.rows) {
    if (row.key == key) {
      if (out) *out = row.data;
      return true;
    }
  }
  return false;
}

bool parse_idi(const std::vector<uint8_t>& bytes, IdiTable* out, std::vector<TableError>* errors) {
  if (bytes.size() < 16) {
    errors->push_back({"E_IDI_FORMAT", "GTID file shorter than header"});
    return false;
  }
  if (rd32(bytes.data()) != kGtidMagic) {
    errors->push_back({"E_IDI_FORMAT", "bad GTID magic"});
    return false;
  }
  uint32_t count = rd32(bytes.data() + 4);
  uint32_t reserved = rd32(bytes.data() + 8);
  uint32_t table_id = rd32(bytes.data() + 12);
  if (reserved != 0) {
    errors->push_back({"E_IDI_FORMAT", "GTID reserved field must be 0"});
    return false;
  }
  uint64_t base = 16ull + static_cast<uint64_t>(count) * 8;
  if (base > bytes.size()) {
    errors->push_back({"E_IDI_FORMAT", "GTID entry table past EOF"});
    return false;
  }
  IdiTable table;
  table.table_id = table_id;
  uint64_t cursor = 0;
  for (uint32_t i = 0; i < count; ++i) {
    uint32_t off = rd32(bytes.data() + 16 + i * 8);
    uint32_t key = rd32(bytes.data() + 16 + i * 8 + 4);
    if (off != cursor) {
      errors->push_back({"E_IDI_FORMAT", "GTID string offsets not contiguous"});
      return false;
    }
    uint64_t p = base + off;
    if (p + 2 > bytes.size()) {
      errors->push_back({"E_IDI_FORMAT", "GTID string past EOF"});
      return false;
    }
    uint16_t len = rd16(bytes.data() + p);
    if (len < 1 || p + 2 + len > bytes.size()) {
      errors->push_back({"E_IDI_FORMAT", "GTID string length invalid"});
      return false;
    }
    if (bytes[p + 2 + len - 1] != 0) {
      errors->push_back({"E_IDI_FORMAT", "GTID string missing NUL"});
      return false;
    }
    std::string name(reinterpret_cast<const char*>(bytes.data() + p + 2), len - 1);
    table.entries.push_back(IdiEntry{std::move(name), key});
    cursor += (2u + len + 1u) & ~1u;
  }
  if (base + cursor != bytes.size()) {
    errors->push_back({"E_IDI_FORMAT", "GTID tail size mismatch"});
    return false;
  }
  *out = std::move(table);
  return true;
}

std::vector<uint8_t> encode_idi(const IdiTable& table) {
  std::vector<uint8_t> out;
  uint32_t count = static_cast<uint32_t>(table.entries.size());
  wr32(out, kGtidMagic);
  wr32(out, count);
  wr32(out, 0);
  wr32(out, table.table_id);
  uint64_t cursor = 0;
  for (const auto& entry : table.entries) {
    wr32(out, static_cast<uint32_t>(cursor));
    wr32(out, entry.row_key);
    cursor += (2u + entry.name.size() + 1u + 1u) & ~1u;
  }
  for (const auto& entry : table.entries) {
    uint16_t len = static_cast<uint16_t>(entry.name.size() + 1);
    wr16(out, len);
    out.insert(out.end(), entry.name.begin(), entry.name.end());
    out.push_back(0);
    if ((2u + len) & 1u) out.push_back(0);
  }
  return out;
}

std::optional<uint32_t> idi_lookup_name(const IdiTable& table, std::string_view name) {
  for (const auto& entry : table.entries) {
    if (entry.name == name) return entry.row_key;
  }
  return std::nullopt;
}

std::optional<std::string> idi_lookup_key(const IdiTable& table, uint32_t row_key) {
  for (const auto& entry : table.entries) {
    if (entry.row_key == row_key) return entry.name;
  }
  return std::nullopt;
}

bool parse_specdb_schema(std::string_view json_text, SpecdbSchema* out, std::vector<TableError>* errors) {
  Json root;
  std::string error;
  if (!parse_json(json_text, &root, &error) || !root.is_object()) {
    errors->push_back({"E_SCHEMA_FORMAT", "invalid specdb schema JSON: " + error});
    return false;
  }
  SpecdbSchema schema;
  if (const Json* raw = root.get("raw_field")) schema.raw_field = raw->as_string("$raw");
  if (const Json* tables = root.get("tables"); tables && tables->is_object()) {
    for (const auto& [name, table_json] : tables->object) {
      if (!valid_table_name(name)) {
        errors->push_back({"E_SCHEMA_FORMAT", "invalid table name in schema: " + name});
        return false;
      }
      TableSchema ts;
      if (const Json* rs = table_json.get("row_size"); rs && rs->is_number()) {
        ts.row_size = static_cast<uint32_t>(rs->number);
      }
      if (const Json* fields = table_json.get("fields"); fields && fields->is_array()) {
        for (const auto& f : fields->array) {
          if (!f.is_object()) continue;
          FieldSpec spec;
          if (const Json* n = f.get("name")) spec.name = n->as_string();
          if (const Json* o = f.get("offset")) {
            bool ok = true;
            spec.offset = static_cast<uint32_t>(json_uint(*o, &ok));
            if (!ok) {
              errors->push_back({"E_SCHEMA_FORMAT", "invalid field offset in table " + name});
              return false;
            }
          }
          if (const Json* t = f.get("type")) spec.type = t->as_string();
          if (const Json* d = f.get("doc")) spec.doc = d->as_string();
          if (const Json* sz = f.get("size")) {
            bool sok = true;
            spec.size = static_cast<uint32_t>(json_uint(*sz, &sok));
            if (!sok) {
              errors->push_back({"E_SCHEMA_FORMAT", "invalid field size in table " + name});
              return false;
            }
          }
          uint32_t fsize = 0;
          if (spec.name.empty() || !parse_field_type(spec.type, &fsize)) {
            errors->push_back({"E_SCHEMA_FORMAT", "invalid field in table " + name});
            return false;
          }
          if (spec.size != 0 && spec.type != "bytes" && spec.size != fsize) {
            errors->push_back({"E_SCHEMA_FORMAT", "field size/type mismatch in table " + name});
            return false;
          }
          ts.fields.push_back(std::move(spec));
        }
      }
      schema.tables[name] = std::move(ts);
    }
  }
  *out = std::move(schema);
  return true;
}

std::vector<TableError> load_specdb_schema_file(const std::string& path, SpecdbSchema* out) {
  std::vector<TableError> errors;
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    errors.push_back({"E_SCHEMA_IO", "cannot read schema file: " + path});
    return errors;
  }
  std::stringstream buffer;
  buffer << in.rdbuf();
  if (!parse_specdb_schema(buffer.str(), out, &errors)) return errors;
  return errors;
}

bool parse_specdb_patch(const Json& json, SpecdbPatch* out, std::vector<TableError>* errors) {
  if (!json.is_object()) {
    errors->push_back({"E_PATCH_FORMAT", "specdb patch must be a JSON object"});
    return false;
  }
  const Json* format = json.get("format");
  if (!format || format->as_string() != "gt.specdb.row.v1") {
    errors->push_back({"E_PATCH_FORMAT", "specdb patch format must be gt.specdb.row.v1"});
    return false;
  }
  const Json* table = json.get("table");
  if (!table || !table->is_string() || !valid_table_name(table->string)) {
    errors->push_back({"E_PATCH_TABLE", "specdb patch has invalid table name"});
    return false;
  }
  const Json* ops = json.get("ops");
  if (!ops || !ops->is_array()) {
    errors->push_back({"E_PATCH_FORMAT", "specdb patch ops must be an array"});
    return false;
  }
  SpecdbPatch patch;
  patch.table = table->string;
  for (const auto& op_json : ops->array) {
    if (!op_json.is_object()) {
      errors->push_back({"E_PATCH_OP", "specdb op must be an object"});
      return false;
    }
    const Json* op = op_json.get("op");
    if (!op || !op->is_string() || (op->string != "upsert" && op->string != "delete")) {
      errors->push_back({"E_PATCH_OP", "specdb op must be upsert or delete"});
      return false;
    }
    const Json* row = op_json.get("row");
    if (!row) {
      errors->push_back({"E_PATCH_KEY", "specdb op missing row"});
      return false;
    }
    SpecdbPatchOp out_op;
    out_op.op = op->string;
    if (row->is_number()) {
      bool ok = true;
      uint64_t key = json_uint(*row, &ok);
      if (!ok || key > 0xffffffffull) {
        errors->push_back({"E_PATCH_KEY", "specdb row key out of u32 range"});
        return false;
      }
      out_op.row_is_name = false;
      out_op.row_key = static_cast<uint32_t>(key);
    } else if (row->is_string() && !row->string.empty()) {
      out_op.row_is_name = true;
      out_op.row_name = row->string;
    } else {
      errors->push_back({"E_PATCH_KEY", "specdb row must be a u32 key or non-empty string id"});
      return false;
    }
    if (out_op.op == "upsert") {
      const Json* fields = op_json.get("fields");
      if (!fields || !fields->is_object() || fields->object.empty()) {
        errors->push_back({"E_PATCH_FIELDS", "specdb upsert requires non-empty fields object"});
        return false;
      }
      out_op.fields = fields->object;
    }
    patch.ops.push_back(std::move(out_op));
  }
  *out = std::move(patch);
  return true;
}

bool apply_specdb_patch(DbtTable* table, const SpecdbPatch& patch, const SpecdbSchema& schema,
                        const IdiTable* idi, const std::vector<uint8_t>& original_bytes,
                        std::vector<TableError>* errors) {
  if (!valid_table_name(patch.table)) {
    errors->push_back({"E_PATCH_TABLE", "invalid table name"});
    return false;
  }
  const TableSchema* ts = nullptr;
  auto it = schema.tables.find(patch.table);
  if (it != schema.tables.end()) ts = &it->second;
  bool changed = false;
  for (const auto& op : patch.ops) {
    uint32_t key = op.row_key;
    if (op.row_is_name) {
      if (!idi) {
        errors->push_back({"E_UNKNOWN_ROW", "row id '" + op.row_name + "' requires a .idi table"});
        return false;
      }
      auto found = idi_lookup_name(*idi, op.row_name);
      if (!found) {
        errors->push_back({"E_UNKNOWN_ROW", "unknown row id '" + op.row_name + "' in table " + patch.table});
        return false;
      }
      key = *found;
    }
    if (op.op == "delete") {
      auto before = table->rows.size();
      table->rows.erase(std::remove_if(table->rows.begin(), table->rows.end(),
                                       [&](const DbtRow& r) { return r.key == key; }),
                        table->rows.end());
      if (table->rows.size() != before) {
        changed = true;
      }
      continue;
    }
    // upsert
    if (ts && ts->row_size != 0 && table->row_size != 0 && ts->row_size != table->row_size) {
      errors->push_back({"E_PATCH_FIELDS", "table " + patch.table + " schema row_size mismatch"});
      return false;
    }
    uint32_t row_size = table->row_size != 0 ? table->row_size : (ts ? ts->row_size : 0);
    if (row_size == 0) {
      errors->push_back({"E_PATCH_FIELDS", "table " + patch.table + " has unknown row size"});
      return false;
    }
    DbtRow* target = nullptr;
    for (auto& row : table->rows) {
      if (row.key == key) { target = &row; break; }
    }
    std::vector<uint8_t> data = target ? target->data : std::vector<uint8_t>(row_size, 0);
    if (data.size() != row_size) data.resize(row_size, 0);
    for (const auto& [name, value] : op.fields) {
      if (name == schema.raw_field) {
        if (!value.is_string()) {
          errors->push_back({"E_PATCH_FIELDS", "raw field must be a hex string"});
          return false;
        }
        std::string raw = hex_decode(value.string);
        if (raw.size() != row_size) {
          errors->push_back({"E_PATCH_FIELDS", "raw field must encode exactly " + std::to_string(row_size) + " bytes"});
          return false;
        }
        data.assign(raw.begin(), raw.end());
        continue;
      }
      if (!ts) {
        errors->push_back({"E_UNKNOWN_SCHEMA", "no schema for table " + patch.table + " field " + name});
        return false;
      }
      const FieldSpec* spec = nullptr;
      for (const auto& f : ts->fields) {
        if (f.name == name) { spec = &f; break; }
      }
      if (!spec) {
        errors->push_back({"E_PATCH_FIELD_UNKNOWN", "unknown field '" + name + "' for table " + patch.table});
        return false;
      }
      if (!write_field(data.data(), row_size, *spec, value, errors)) return false;
    }
    if (target) {
      target->data = std::move(data);
    } else {
      DbtRow row{key, std::move(data)};
      auto pos = std::lower_bound(table->rows.begin(), table->rows.end(), key,
                                  [](const DbtRow& r, uint32_t k) { return r.key < k; });
      table->rows.insert(pos, std::move(row));
    }
    changed = true;
  }
  if (changed) {
    table->dirty = true;
    table->original = original_bytes;
  }
  return changed;
}

std::optional<std::vector<uint8_t>> apply_specdb_patch_bytes(
    const std::vector<uint8_t>& base_bytes, std::string_view patch_json,
    const SpecdbSchema& schema, const IdiTable* idi, std::vector<TableError>* errors) {
  size_t before = errors->size();
  Json root;
  std::string error;
  if (!parse_json(patch_json, &root, &error)) {
    errors->push_back({"E_PATCH_FORMAT", "invalid patch JSON: " + error});
    return std::nullopt;
  }
  SpecdbPatch patch;
  if (!parse_specdb_patch(root, &patch, errors)) return std::nullopt;
  DbtTable table;
  if (!parse_dbt(base_bytes, &table, errors)) return std::nullopt;
  apply_specdb_patch(&table, patch, schema, idi, base_bytes, errors);
  if (errors->size() != before) return std::nullopt;
  return encode_dbt(table);
}

}  // namespace gt::mod::tables
