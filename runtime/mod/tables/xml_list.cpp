// XML list record patch codec (C2): preserves untouched bytes/formatting.
#include "mod/tables/xml_list.hpp"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <sstream>

namespace gt::mod::tables {
namespace {

std::string escape_attr(std::string_view value) {
  std::string out;
  for (char c : value) {
    switch (c) {
      case '&': out += "&amp;"; break;
      case '<': out += "&lt;"; break;
      case '>': out += "&gt;"; break;
      case '"': out += "&quot;"; break;
      default: out.push_back(c);
    }
  }
  return out;
}

std::string unescape_attr(std::string_view value) {
  std::string out;
  for (size_t i = 0; i < value.size(); ++i) {
    if (value[i] != '&') { out.push_back(value[i]); continue; }
    size_t semi = value.find(';', i + 1);
    if (semi == std::string_view::npos || semi - i > 8) { out.push_back('&'); continue; }
    std::string_view ent = value.substr(i + 1, semi - i - 1);
    if (ent == "amp") out.push_back('&');
    else if (ent == "lt") out.push_back('<');
    else if (ent == "gt") out.push_back('>');
    else if (ent == "quot") out.push_back('"');
    else if (ent == "apos") out.push_back('\'');
    else { out.append(value.substr(i, semi - i + 1)); }
    i = semi;
  }
  return out;
}

bool valid_key(std::string_view key) {
  if (key.empty() || key.size() > 128) return false;
  for (unsigned char c : key) {
    if (c < 0x20 || c == '<' || c == '>' || c == '"' || c == '&') return false;
  }
  return true;
}

struct Attr {
  std::string name;
  std::string raw_value;
  std::string value;
};

struct ElementSpan {
  size_t start = 0;  // '<' of element
  size_t end = 0;    // one past element end (after '/>' or '>')
  bool self_closing = true;
  std::vector<Attr> attrs;
};

bool parse_attrs(std::string_view text, size_t pos, size_t end_limit, std::vector<Attr>* attrs,
                 size_t* out_end, bool* self_closing) {
  size_t i = pos;
  while (i < end_limit) {
    while (i < end_limit && (text[i] == ' ' || text[i] == '\t' || text[i] == '\r' || text[i] == '\n')) ++i;
    if (i >= end_limit) return false;
    if (text[i] == '/' && i + 1 < end_limit && text[i + 1] == '>') {
      *out_end = i + 2;
      *self_closing = true;
      return true;
    }
    if (text[i] == '>') {
      *out_end = i + 1;
      *self_closing = false;
      return true;
    }
    size_t name_start = i;
    while (i < end_limit && text[i] != '=' && text[i] != ' ' && text[i] != '\t' && text[i] != '\r' &&
           text[i] != '\n' && text[i] != '>' && text[i] != '/') ++i;
    if (i == name_start) return false;
    std::string name(text.substr(name_start, i - name_start));
    while (i < end_limit && (text[i] == ' ' || text[i] == '\t')) ++i;
    if (i >= end_limit || text[i] != '=') return false;
    ++i;
    while (i < end_limit && (text[i] == ' ' || text[i] == '\t')) ++i;
    if (i >= end_limit || (text[i] != '"' && text[i] != '\'')) return false;
    char quote = text[i++];
    size_t vstart = i;
    while (i < end_limit && text[i] != quote) ++i;
    if (i >= end_limit) return false;
    std::string raw(text.substr(vstart, i - vstart));
    ++i;
    attrs->push_back(Attr{std::move(name), raw, unescape_attr(raw)});
  }
  return false;
}

bool find_root_bounds(const std::string& text, const XmlTableSchema& schema, size_t* root_open_end,
                      size_t* root_close_start, std::vector<TableError>* errors) {
  std::string open_needle = "<" + schema.root;
  size_t pos = text.find(open_needle);
  while (pos != std::string::npos) {
    char after = pos + open_needle.size() < text.size() ? text[pos + open_needle.size()] : '\0';
    if (after == '>' || after == ' ' || after == '\t' || after == '\r' || after == '\n' || after == '/') break;
    pos = text.find(open_needle, pos + 1);
  }
  if (pos == std::string::npos) {
    errors->push_back({"E_XML_FORMAT", "missing root element <" + schema.root + ">"});
    return false;
  }
  std::vector<Attr> attrs;
  size_t open_end = 0;
  bool self_closing = false;
  if (!parse_attrs(text, pos + open_needle.size(), text.size(), &attrs, &open_end, &self_closing)) {
    errors->push_back({"E_XML_FORMAT", "malformed root element"});
    return false;
  }
  std::string close_needle = "</" + schema.root + ">";
  size_t close = text.rfind(close_needle);
  if (close == std::string::npos || close < open_end) {
    errors->push_back({"E_XML_FORMAT", "missing closing root element </" + schema.root + ">"});
    return false;
  }
  *root_open_end = open_end;
  *root_close_start = close;
  return true;
}

// Finds record elements whose opening tag equals schema.element.
bool scan_elements(const std::string& text, size_t begin, size_t end, std::string_view tag,
                   std::vector<ElementSpan>* spans) {
  const std::string needle = "<" + std::string(tag);
  size_t pos = text.find(needle, begin);
  while (pos != std::string::npos && pos < end) {
    size_t after = pos + needle.size();
    char c = after < end ? text[after] : '\0';
    if (!(c == '>' || c == '/' || c == ' ' || c == '\t' || c == '\r' || c == '\n')) {
      pos = text.find(needle, pos + 1);
      continue;
    }
    ElementSpan span;
    span.start = pos;
    size_t open_end = 0;
    bool self_closing = false;
    if (!parse_attrs(text, after, end, &span.attrs, &open_end, &self_closing)) return false;
    span.self_closing = self_closing;
    if (self_closing) {
      span.end = open_end;
    } else {
      std::string close_needle = "</" + std::string(tag) + ">";
      size_t close = text.find(close_needle, open_end);
      if (close == std::string::npos || close + close_needle.size() > end) return false;
      span.end = close + close_needle.size();
    }
    spans->push_back(std::move(span));
    pos = text.find(needle, spans->back().end);
  }
  return true;
}

const std::string* attr_value(const std::vector<Attr>& attrs, std::string_view name) {
  for (const auto& a : attrs) if (a.name == name) return &a.value;
  return nullptr;
}

std::string format_element(const XmlTableSchema& schema, const std::vector<Attr>& existing,
                           const XmlPatchOp& op, const std::vector<TableError>* /*unused*/) {
  std::string out = "<" + schema.element;
  std::vector<std::pair<std::string, std::string>> used;
  auto found_patch = [&](std::string_view name) -> const std::string* {
    for (const auto& [k, v] : op.element) if (k == name) return &v;
    return nullptr;
  };
  std::vector<Attr> attrs = existing;
  bool has_key = false;
  for (const auto& a : attrs) if (a.name == schema.key_attr) has_key = true;
  if (!has_key) attrs.push_back(Attr{schema.key_attr, "", op.key});
  for (const auto& a : attrs) {
    const std::string* replacement = found_patch(a.name);
    std::string value = replacement ? *replacement : a.value;
    if (a.name == schema.key_attr) value = op.key;
    out += " " + a.name + "=\"" + escape_attr(value) + "\"";
    used.emplace_back(a.name, value);
  }
  for (const auto& [name, value] : op.element) {
    if (name == schema.key_attr) continue;
    bool already = false;
    for (const auto& a : attrs) if (a.name == name) already = true;
    if (!already) out += " " + name + "=\"" + escape_attr(value) + "\"";
  }
  out += "/>";
  return out;
}

std::string value_to_string(const Json& value, bool* ok) {
  *ok = true;
  if (value.is_string()) return value.string;
  if (value.is_bool()) return value.boolean ? "true" : "false";
  if (value.is_number()) {
    if (value.number_is_uint && value.number <= 9007199254740991.0) {
      return std::to_string(value.uint_value);
    }
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%.17g", value.number);
    return std::string(buf);
  }
  *ok = false;
  return {};
}

}  // namespace

bool parse_xml_schema(std::string_view json_text, XmlSchema* out, std::vector<TableError>* errors) {
  Json root;
  std::string error;
  if (!parse_json(json_text, &root, &error) || !root.is_object()) {
    errors->push_back({"E_SCHEMA_FORMAT", "invalid XML schema JSON: " + error});
    return false;
  }
  const Json* tables = root.get("tables");
  // Allow referencing tables_file relative to the schema path in load_xml_schema_file.
  if (!tables || !tables->is_array()) {
    errors->push_back({"E_SCHEMA_FORMAT", "XML schema must contain a tables array"});
    return false;
  }
  XmlSchema schema;
  for (const auto& t : tables->array) {
    if (!t.is_object()) continue;
    XmlTableSchema entry;
    if (const Json* v = t.get("table")) entry.table = v->as_string();
    if (const Json* v = t.get("path")) entry.path = v->as_string();
    if (const Json* v = t.get("root")) entry.root = v->as_string();
    if (const Json* v = t.get("element")) entry.element = v->as_string();
    if (const Json* v = t.get("key")) entry.key_attr = v->as_string();
    if (const Json* v = t.get("mode")) entry.mode = v->as_string("list");
    if (entry.mode != "list" && entry.mode != "document") {
      errors->push_back({"E_SCHEMA_FORMAT", "unknown XML table mode: " + entry.mode});
      return false;
    }
    bool incomplete = entry.table.empty() || entry.path.empty() || entry.root.empty();
    if (entry.mode == "list") incomplete = incomplete || entry.element.empty() || entry.key_attr.empty();
    if (incomplete) {
      errors->push_back({"E_SCHEMA_FORMAT", "incomplete XML table schema entry"});
      return false;
    }
    schema.tables.push_back(std::move(entry));
  }
  *out = std::move(schema);
  return true;
}

std::vector<TableError> load_xml_schema_file(const std::string& path, XmlSchema* out) {
  std::vector<TableError> errors;
  auto read_file = [](const std::string& p, std::string* text) {
    std::ifstream in(p, std::ios::binary);
    if (!in) return false;
    std::stringstream buffer;
    buffer << in.rdbuf();
    *text = buffer.str();
    return true;
  };
  std::string text;
  if (!read_file(path, &text)) {
    errors.push_back({"E_SCHEMA_IO", "cannot read XML schema file: " + path});
    return errors;
  }
  Json root;
  std::string error;
  if (!parse_json(text, &root, &error) || !root.is_object()) {
    errors.push_back({"E_SCHEMA_FORMAT", "invalid XML schema JSON: " + error});
    return errors;
  }
  const Json* tables = root.get("tables");
  if (!tables) {
    const Json* tables_file = root.get("tables_file");
    if (!tables_file || !tables_file->is_string()) {
      errors.push_back({"E_SCHEMA_FORMAT", "XML schema must contain tables or tables_file"});
      return errors;
    }
    std::string rel = tables_file->string;
    std::vector<std::string> candidates;
    candidates.push_back(rel);
    size_t slash = path.find_last_of('/');
    if (slash != std::string::npos) {
      std::string dir = path.substr(0, slash + 1);
      for (int i = 0; i < 5; ++i) {
        candidates.push_back(dir + rel);
        size_t up = dir.find_last_of('/', dir.size() >= 2 ? dir.size() - 2 : 0);
        if (up == std::string::npos) break;
        dir = dir.substr(0, up + 1);
      }
    }
    bool found = false;
    for (const auto& candidate : candidates) {
      if (read_file(candidate, &text)) { found = true; break; }
    }
    if (!found) {
      errors.push_back({"E_SCHEMA_IO", "cannot read tables_file: " + rel});
      return errors;
    }
  }
  if (!parse_xml_schema(text, out, &errors)) return errors;
  return errors;
}

static bool glob_match(std::string_view pattern, std::string_view value) {
  size_t star = pattern.find('*');
  if (star == std::string_view::npos) return pattern == value;
  std::string_view prefix = pattern.substr(0, star);
  std::string_view suffix = pattern.substr(star + 1);
  return value.size() >= prefix.size() + suffix.size() &&
         value.substr(0, prefix.size()) == prefix &&
         value.substr(value.size() - suffix.size()) == suffix;
}

const XmlTableSchema* resolve_xml_table(const XmlSchema& schema, std::string_view table) {
  for (const auto& entry : schema.tables) {
    if (entry.table == table) return &entry;
  }
  for (const auto& entry : schema.tables) {
    if (entry.table.find('*') != std::string::npos && glob_match(entry.table, table)) return &entry;
  }
  return nullptr;
}

std::string expand_xml_path(const XmlTableSchema& entry, std::string_view table) {
  std::string path = entry.path;
  size_t pos = path.find("{table}");
  if (pos != std::string::npos) path.replace(pos, 7, table);
  return path;
}

bool parse_xml_records(const std::vector<uint8_t>& bytes, const XmlTableSchema& schema,
                       std::vector<XmlRecord>* out, std::vector<TableError>* errors) {
  std::string text(bytes.begin(), bytes.end());
  size_t root_open = 0, root_close = 0;
  if (!find_root_bounds(text, schema, &root_open, &root_close, errors)) return false;
  if (schema.mode == "document") {
    out->clear();
    return true;
  }
  std::vector<ElementSpan> spans;
  if (!scan_elements(text, root_open, root_close, schema.element, &spans)) {
    errors->push_back({"E_XML_FORMAT", "malformed <" + schema.element + "> element"});
    return false;
  }
  std::vector<XmlRecord> records;
  for (const auto& span : spans) {
    const std::string* key = attr_value(span.attrs, schema.key_attr);
    if (!key) {
      errors->push_back({"E_XML_FORMAT", "element <" + schema.element + "> missing key attribute " + schema.key_attr});
      return false;
    }
    XmlRecord rec;
    rec.key = *key;
    for (const auto& a : span.attrs) rec.attrs.emplace_back(a.name, a.value);
    records.push_back(std::move(rec));
  }
  *out = std::move(records);
  return true;
}

bool parse_xml_patch(const Json& json, XmlPatch* out, std::vector<TableError>* errors) {
  if (!json.is_object()) {
    errors->push_back({"E_PATCH_FORMAT", "xmllist patch must be a JSON object"});
    return false;
  }
  const Json* format = json.get("format");
  if (!format || format->as_string() != "gt.xmllist.v1") {
    errors->push_back({"E_PATCH_FORMAT", "xmllist patch format must be gt.xmllist.v1"});
    return false;
  }
  const Json* table = json.get("table");
  if (!table || !table->is_string() || table->string.empty() || table->string.size() > 128) {
    errors->push_back({"E_PATCH_TABLE", "xmllist patch has invalid table name"});
    return false;
  }
  const Json* ops = json.get("ops");
  if (!ops || !ops->is_array()) {
    errors->push_back({"E_PATCH_FORMAT", "xmllist patch ops must be an array"});
    return false;
  }
  XmlPatch patch;
  patch.table = table->string;
  for (const auto& op_json : ops->array) {
    if (!op_json.is_object()) {
      errors->push_back({"E_PATCH_OP", "xmllist op must be an object"});
      return false;
    }
    const Json* op = op_json.get("op");
    if (!op || !op->is_string() || (op->string != "upsert" && op->string != "delete")) {
      errors->push_back({"E_PATCH_OP", "xmllist op must be upsert or delete"});
      return false;
    }
    const Json* key = op_json.get("key");
    if (!key || !key->is_string() || !valid_key(key->string)) {
      errors->push_back({"E_PATCH_KEY", "xmllist op has invalid key"});
      return false;
    }
    XmlPatchOp p;
    p.op = op->string;
    p.key = key->string;
    if (p.op == "upsert") {
      const Json* element = op_json.get("element");
      if (!element || !element->is_object() || element->object.empty()) {
        errors->push_back({"E_PATCH_FIELDS", "xmllist upsert requires a non-empty element object"});
        return false;
      }
      for (const auto& [name, value] : element->object) {
        if (name.empty() || name.size() > 64) {
          errors->push_back({"E_PATCH_FIELDS", "invalid XML attribute name: " + name});
          return false;
        }
        bool ok = true;
        std::string s = value_to_string(value, &ok);
        if (!ok) {
          errors->push_back({"E_PATCH_FIELDS", "unsupported XML attribute value for " + name});
          return false;
        }
        p.element.emplace_back(name, s);
      }
    }
    patch.ops.push_back(std::move(p));
  }
  *out = std::move(patch);
  return true;
}

bool apply_xml_patch(const XmlTableSchema& schema, const std::vector<uint8_t>& base,
                     const XmlPatch& patch, std::vector<uint8_t>* out,
                     std::vector<TableError>* errors) {
  std::string text(base.begin(), base.end());
  size_t root_open = 0, root_close = 0;
  if (!find_root_bounds(text, schema, &root_open, &root_close, errors)) return false;
  if (schema.mode == "document") {
    if (!patch.ops.empty()) {
      errors->push_back({"E_XML_TABLE", "XML table '" + schema.table + "' is a document, not a record list"});
      return false;
    }
    *out = base;
    return true;
  }
  bool changed = false;
  for (const auto& op : patch.ops) {
    std::vector<ElementSpan> spans;
    if (!scan_elements(text, root_open, root_close, schema.element, &spans)) {
      errors->push_back({"E_XML_FORMAT", "malformed <" + schema.element + "> element"});
      return false;
    }
    auto found = spans.end();
    for (auto it = spans.begin(); it != spans.end(); ++it) {
      const std::string* key = attr_value(it->attrs, schema.key_attr);
      if (key && *key == op.key) { found = it; break; }
    }
    if (op.op == "delete") {
      if (found == spans.end()) {
        errors->push_back({"E_XML_NOT_FOUND", "delete key not found in table: " + op.key});
        return false;
      }
      size_t start = found->start;
      size_t end = found->end;
      size_t line_start = start;
      while (line_start > 0 && text[line_start - 1] != '\n') --line_start;
      bool only_ws = true;
      for (size_t i = line_start; i < start; ++i) {
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\r') { only_ws = false; break; }
      }
      if (only_ws) {
        size_t line_end = end;
        while (line_end < text.size() && (text[line_end] == ' ' || text[line_end] == '\t')) ++line_end;
        if (line_end + 1 < text.size() && text[line_end] == '\r' && text[line_end + 1] == '\n') line_end += 2;
        else if (line_end < text.size() && (text[line_end] == '\n' || text[line_end] == '\r')) line_end += 1;
        else line_end = end;
        if (line_end > end) { start = line_start; end = line_end; }
      }
      text.erase(start, end - start);
      root_close = text.rfind("</" + schema.root + ">");
      changed = true;
      continue;
    }
    // upsert
    if (op.element.size() != 0) {
      for (const auto& [name, value] : op.element) {
        if (name == schema.key_attr && value != op.key) {
          errors->push_back({"E_PATCH_KEY", "element key attribute '" + name + "' does not match op key"});
          return false;
        }
      }
    }
    if (found != spans.end()) {
      std::string element = format_element(schema, found->attrs, op, errors);
      size_t span_start = found->start;
      size_t span_end = found->end;
      text.replace(span_start, span_end - span_start, element);
      root_close = text.rfind("</" + schema.root + ">");
      changed = true;
      continue;
    }
    // insert before closing root, matching existing indentation and EOL
    std::string eol = text.find("\r\n") != std::string::npos ? "\r\n" : "\n";
    size_t close_line = root_close;
    while (close_line > 0 && text[close_line - 1] != '\n') --close_line;
    bool close_on_own_line = true;
    for (size_t i = close_line; i < root_close; ++i) {
      if (text[i] != ' ' && text[i] != '\t' && text[i] != '\r') { close_on_own_line = false; break; }
    }
    std::string root_indent;
    if (close_on_own_line) root_indent.assign(text, close_line, root_close - close_line);
    std::string elem_indent;
    if (close_on_own_line) {
      std::vector<ElementSpan> existing;
      if (scan_elements(text, root_open, root_close, schema.element, &existing) && !existing.empty()) {
        size_t ls = existing[0].start;
        while (ls > 0 && text[ls - 1] != '\n') --ls;
        for (size_t i = ls; i < existing[0].start; ++i) {
          if (text[i] == ' ' || text[i] == '\t') elem_indent.push_back(text[i]);
          else { elem_indent.clear(); break; }
        }
      }
      if (elem_indent.empty()) elem_indent = root_indent + "\t";
      // If close_line == root_close and root has trailing content on its line, insert inline.
      if (text[close_line] == '<') {
        // root closing tag is on its own line (possibly with indentation handled above)
      }
    }
    std::vector<Attr> none;
    std::string element = format_element(schema, none, op, errors);
    if (close_on_own_line) {
      text.insert(close_line, elem_indent + element + eol);
    } else {
      text.insert(root_close, element);
    }
    root_close = text.rfind("</" + schema.root + ">");
    changed = true;
  }
  if (!changed) {
    *out = base;
  } else {
    *out = std::vector<uint8_t>(text.begin(), text.end());
  }
  return true;
}

std::optional<std::vector<uint8_t>> apply_xml_patch_bytes(
    const std::vector<uint8_t>& base_bytes, std::string_view patch_json,
    const XmlSchema& schema, std::vector<TableError>* errors) {
  Json root;
  std::string error;
  if (!parse_json(patch_json, &root, &error)) {
    errors->push_back({"E_PATCH_FORMAT", "invalid patch JSON: " + error});
    return std::nullopt;
  }
  XmlPatch patch;
  if (!parse_xml_patch(root, &patch, errors)) return std::nullopt;
  const XmlTableSchema* entry = resolve_xml_table(schema, patch.table);
  if (!entry) {
    errors->push_back({"E_XML_TABLE", "no XML table schema for '" + patch.table + "'"});
    return std::nullopt;
  }
  std::vector<uint8_t> out;
  if (!apply_xml_patch(*entry, base_bytes, patch, &out, errors)) return std::nullopt;
  return out;
}

}  // namespace gt::mod::tables
