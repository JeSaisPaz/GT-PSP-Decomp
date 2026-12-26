// XML list record codec (C2): car/track/dealer/... list XML files.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "mod/tables/json.hpp"
#include "mod/tables/specdb.hpp"

namespace gt::mod::tables {

struct XmlTableSchema {
  std::string table;    // exact name or glob with '*'
  std::string path;     // volume path template ('{table}' replaced by the table name)
  std::string root;     // root element name
  std::string element;  // record element name (list mode)
  std::string key_attr; // key attribute name (list mode)
  std::string mode = "list";  // list | document; document validation is root-only passthrough
};

struct XmlSchema {
  std::vector<XmlTableSchema> tables;
};

bool parse_xml_schema(std::string_view json_text, XmlSchema* out, std::vector<TableError>* errors);
std::vector<TableError> load_xml_schema_file(const std::string& path, XmlSchema* out);
const XmlTableSchema* resolve_xml_table(const XmlSchema& schema, std::string_view table);
std::string expand_xml_path(const XmlTableSchema& entry, std::string_view table);

struct XmlRecord {
  std::string key;
  std::vector<std::pair<std::string, std::string>> attrs;  // decoded values, source order
  bool operator==(const XmlRecord&) const = default;
};

// Parse every record element (for validation, lookups and tests).
bool parse_xml_records(const std::vector<uint8_t>& bytes, const XmlTableSchema& schema,
                       std::vector<XmlRecord>* out, std::vector<TableError>* errors);

struct XmlPatchOp {
  std::string op;  // upsert | delete
  std::string key;
  std::vector<std::pair<std::string, std::string>> element;  // attribute name -> plain value
};

struct XmlPatch {
  std::string table;
  std::vector<XmlPatchOp> ops;
};

bool parse_xml_patch(const Json& json, XmlPatch* out, std::vector<TableError>* errors);
bool apply_xml_patch(const XmlTableSchema& schema, const std::vector<uint8_t>& base,
                     const XmlPatch& patch, std::vector<uint8_t>* out,
                     std::vector<TableError>* errors);
std::optional<std::vector<uint8_t>> apply_xml_patch_bytes(
    const std::vector<uint8_t>& base_bytes, std::string_view patch_json,
    const XmlSchema& schema, std::vector<TableError>* errors);

}  // namespace gt::mod::tables
