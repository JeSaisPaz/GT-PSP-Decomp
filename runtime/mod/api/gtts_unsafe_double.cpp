// Standalone test doubles for gtts:unsafe/{fs,json,mem}: fixture semantics
// plus an asserted call contract. Kept in sync by gtts_unsafe_contract_tests.
#include "mod/api/gtts_unsafe.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>

namespace gtts {

// ---------------------------------------------------------------------------
// FsDouble

FsDouble::FsDouble() {
  files_ = {
      {"readme.txt", "GTTS UI mod"},
      {"game/info.txt", "GT game data"},
      {"data/state.txt", "saved"},
  };
}

Result FsDouble::finish(const char* op, std::string_view path, const Result& result) {
  calls_.push_back(FsCallRecord{op, std::string(path), result.ok, result.ok ? "" : result.code});
  return result;
}

Result FsDouble::read_text(std::string_view path, std::string* out) {
  if (!permission_granted_) {
    return finish("readText", path,
                  Result::fail("permission_denied", "the mod does not have the fs permission"));
  }
  Result result = Result::fail("not_found", "file not found: " + std::string(path));
  for (const auto& entry : files_) {
    if (entry.first == path) {
      if (out) *out = entry.second;
      result = Result::success();
      break;
    }
  }
  return finish("readText", path, result);
}

Result FsDouble::write_text(std::string_view path, std::string_view content) {
  if (!permission_granted_) {
    return finish("writeText", path,
                  Result::fail("permission_denied", "the mod does not have the fs permission"));
  }
  if (content.size() > kFsMaxFileBytes) {
    return finish("writeText", path, Result::fail("file_too_large", "content exceeds 1 MiB"));
  }
  if (path.size() <= 5 || path.substr(0, 5) != "data/") {
    return finish("writeText", path, Result::fail("path_denied", "writes are restricted to data/..."));
  }
  for (auto& entry : files_) {
    if (entry.first == path) {
      entry.second = std::string(content);
      return finish("writeText", path, Result::success());
    }
  }
  files_.push_back({std::string(path), std::string(content)});
  return finish("writeText", path, Result::success());
}

Result FsDouble::list(std::string_view path, std::vector<std::string>* out) {
  if (!permission_granted_) {
    return finish("list", path,
                  Result::fail("permission_denied", "the mod does not have the fs permission"));
  }
  const std::string prefix = std::string(path) + "/";
  std::vector<std::string> names;
  bool exact_file = false;
  for (const auto& entry : files_) {
    if (entry.first == path) exact_file = true;
    if (entry.first.size() > prefix.size() && entry.first.compare(0, prefix.size(), prefix) == 0) {
      std::string rest = entry.first.substr(prefix.size());
      if (rest.find('/') == std::string::npos) names.push_back(rest);
    }
  }
  if (names.empty()) {
    if (exact_file) return finish("list", path, Result::fail("io_error", "not a directory: " + std::string(path)));
    return finish("list", path, Result::fail("not_found", "directory not found: " + std::string(path)));
  }
  std::sort(names.begin(), names.end());
  if (out) *out = std::move(names);
  return finish("list", path, Result::success());
}

Result FsDouble::exists(std::string_view path, bool* out) {
  if (!permission_granted_) {
    return finish("exists", path,
                  Result::fail("permission_denied", "the mod does not have the fs permission"));
  }
  bool present = false;
  const std::string prefix = std::string(path) + "/";
  for (const auto& entry : files_) {
    if (entry.first == path || entry.first.compare(0, prefix.size(), prefix) == 0) {
      present = true;
      break;
    }
  }
  if (out) *out = present;
  return finish("exists", path, Result::success());
}

std::string FsDouble::expect_calls(const std::vector<FsCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + "/" + expected[i].path +
             " ok=" + (expected[i].ok ? "1" : "0") + " code=" + expected[i].code + ", got " +
             calls_[i].op + "/" + calls_[i].path + " ok=" + (calls_[i].ok ? "1" : "0") + " code=" + calls_[i].code;
    }
  }
  return {};
}

// ---------------------------------------------------------------------------
// JsonDouble

namespace {

bool json_double_valid_utf8(std::string_view text) {
  size_t i = 0;
  while (i < text.size()) {
    const unsigned char c = static_cast<unsigned char>(text[i]);
    if (c < 0x80) {
      ++i;
      continue;
    }
    size_t len = 0;
    uint32_t cp = 0;
    if ((c & 0xe0) == 0xc0) {
      len = 2;
      cp = c & 0x1f;
      if (cp < 2) return false;
    } else if ((c & 0xf0) == 0xe0) {
      len = 3;
      cp = c & 0x0f;
    } else if ((c & 0xf8) == 0xf0) {
      len = 4;
      cp = c & 0x07;
      if (cp > 4) return false;
    } else {
      return false;
    }
    if (i + len > text.size()) return false;
    for (size_t k = 1; k < len; ++k) {
      const unsigned char next = static_cast<unsigned char>(text[i + k]);
      if ((next & 0xc0) != 0x80) return false;
      cp = (cp << 6) | (next & 0x3f);
    }
    if (len == 3 && (cp < 0x800 || (cp >= 0xd800 && cp <= 0xdfff))) return false;
    if (len == 4 && (cp < 0x10000 || cp > 0x10ffff)) return false;
    i += len;
  }
  return true;
}

bool json_double_string_allowed(std::string_view text) {
  return text.find('\0') == std::string_view::npos && json_double_valid_utf8(text);
}

size_t json_double_encoded_string_length(std::string_view text) {
  size_t len = 2;
  for (unsigned char c : text) {
    switch (c) {
      case '"':
      case '\\':
      case '\b':
      case '\f':
      case '\n':
      case '\r':
      case '\t':
        len += 2;
        break;
      default:
        len += (c < 0x20) ? 6 : 1;
        break;
    }
  }
  return len;
}

void json_double_write_string(const std::string& value, std::string& out) {
  static const char kHex[] = "0123456789abcdef";
  out.push_back('"');
  for (unsigned char c : value) {
    switch (c) {
      case '"': out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if (c < 0x20) {
          out += "\\u00";
          out.push_back(kHex[(c >> 4) & 0xf]);
          out.push_back(kHex[c & 0xf]);
        } else {
          out.push_back(static_cast<char>(c));
        }
    }
  }
  out.push_back('"');
}

Result json_double_write(const JsonValue& value, std::string& out, int depth) {
  if (out.size() > kJsonMaxBytes) {
    return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
  }
  switch (value.kind) {
    case JsonValue::Kind::Null:
      out += "null";
      break;
    case JsonValue::Kind::Bool:
      out += value.boolean ? "true" : "false";
      break;
    case JsonValue::Kind::Number: {
      if (!std::isfinite(value.number)) {
        return Result::fail("unsupported_value", "JSON cannot encode a non-finite number");
      }
      char buffer[64];
      auto res = std::to_chars(buffer, buffer + sizeof(buffer), value.number);
      if (res.ec != std::errc()) return Result::fail("unsupported_value", "number could not be serialized");
      out.append(buffer, static_cast<size_t>(res.ptr - buffer));
      break;
    }
    case JsonValue::Kind::String:
      if (!json_double_string_allowed(value.string)) {
        return Result::fail("unsupported_value", "JSON strings must be valid UTF-8 without NUL");
      }
      if (out.size() + json_double_encoded_string_length(value.string) > kJsonMaxBytes) {
        return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
      }
      json_double_write_string(value.string, out);
      break;
    case JsonValue::Kind::Array: {
      if (depth >= kJsonMaxDepth) return Result::fail("depth_exceeded", "JSON nesting exceeds 32 levels");
      out.push_back('[');
      for (size_t i = 0; i < value.array.size(); ++i) {
        if (i) out.push_back(',');
        if (out.size() > kJsonMaxBytes) return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
        Result r = json_double_write(value.array[i], out, depth + 1);
        if (!r.ok) return r;
      }
      out.push_back(']');
      break;
    }
    case JsonValue::Kind::Object: {
      if (depth >= kJsonMaxDepth) return Result::fail("depth_exceeded", "JSON nesting exceeds 32 levels");
      out.push_back('{');
      for (size_t i = 0; i < value.object.size(); ++i) {
        if (i) out.push_back(',');
        if (out.size() > kJsonMaxBytes) return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
        if (!json_double_string_allowed(value.object[i].first)) {
          return Result::fail("unsupported_value", "JSON strings must be valid UTF-8 without NUL");
        }
        if (out.size() + json_double_encoded_string_length(value.object[i].first) > kJsonMaxBytes) {
          return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
        }
        json_double_write_string(value.object[i].first, out);
        out.push_back(':');
        Result r = json_double_write(value.object[i].second, out, depth + 1);
        if (!r.ok) return r;
      }
      out.push_back('}');
      break;
    }
  }
  if (out.size() > kJsonMaxBytes) {
    return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
  }
  return Result::success();
}

class JsonDoubleParser {
 public:
  explicit JsonDoubleParser(std::string_view text) : text_(text) {}

  Result run(JsonValue* out) {
    skip_ws();
    if (pos_ == text_.size()) return Result::fail("invalid_input", "JSON input is empty");
    JsonValue value;
    Result r = value_at(0, &value);
    if (!r.ok) return r;
    skip_ws();
    if (pos_ != text_.size()) return Result::fail("invalid_json", "trailing characters after JSON value");
    if (out) *out = std::move(value);
    return Result::success();
  }

 private:
  void skip_ws() {
    while (pos_ < text_.size()) {
      char c = text_[pos_];
      if (c == ' ' || c == '\t' || c == '\n' || c == '\r') ++pos_;
      else break;
    }
  }
  bool take(char c) {
    if (pos_ < text_.size() && text_[pos_] == c) {
      ++pos_;
      return true;
    }
    return false;
  }
  bool hex4(uint32_t* out) {
    if (pos_ + 4 > text_.size()) return false;
    uint32_t v = 0;
    for (int i = 0; i < 4; ++i) {
      char c = text_[pos_ + i];
      v <<= 4;
      if (c >= '0' && c <= '9') v |= static_cast<uint32_t>(c - '0');
      else if (c >= 'a' && c <= 'f') v |= static_cast<uint32_t>(c - 'a' + 10);
      else if (c >= 'A' && c <= 'F') v |= static_cast<uint32_t>(c - 'A' + 10);
      else return false;
    }
    pos_ += 4;
    if (out) *out = v;
    return true;
  }
  static void utf8(std::string& out, uint32_t cp) {
    if (cp <= 0x7f) {
      out.push_back(static_cast<char>(cp));
    } else if (cp <= 0x7ff) {
      out.push_back(static_cast<char>(0xc0 | (cp >> 6)));
      out.push_back(static_cast<char>(0x80 | (cp & 0x3f)));
    } else if (cp <= 0xffff) {
      out.push_back(static_cast<char>(0xe0 | (cp >> 12)));
      out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3f)));
      out.push_back(static_cast<char>(0x80 | (cp & 0x3f)));
    } else {
      out.push_back(static_cast<char>(0xf0 | (cp >> 18)));
      out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3f)));
      out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3f)));
      out.push_back(static_cast<char>(0x80 | (cp & 0x3f)));
    }
  }
  Result string_at(std::string* out) {
    if (!take('"')) return Result::fail("invalid_json", "expected string");
    std::string value;
    while (pos_ < text_.size()) {
      unsigned char c = static_cast<unsigned char>(text_[pos_++]);
      if (c == '"') {
        if (!json_double_string_allowed(value)) {
          return Result::fail("invalid_json", "JSON strings must be valid UTF-8 without NUL");
        }
        if (out) *out = std::move(value);
        return Result::success();
      }
      if (c < 0x20) return Result::fail("invalid_json", "unescaped control character in string");
      if (c != '\\') {
        value.push_back(static_cast<char>(c));
        continue;
      }
      if (pos_ >= text_.size()) return Result::fail("invalid_json", "truncated escape");
      char esc = text_[pos_++];
      switch (esc) {
        case '"': value.push_back('"'); break;
        case '\\': value.push_back('\\'); break;
        case '/': value.push_back('/'); break;
        case 'b': value.push_back('\b'); break;
        case 'f': value.push_back('\f'); break;
        case 'n': value.push_back('\n'); break;
        case 'r': value.push_back('\r'); break;
        case 't': value.push_back('\t'); break;
        case 'u': {
          uint32_t cp = 0;
          if (!hex4(&cp)) return Result::fail("invalid_json", "invalid unicode escape");
          if (cp >= 0xd800 && cp <= 0xdbff) {
            if (pos_ + 1 >= text_.size() || text_[pos_] != '\\' || text_[pos_ + 1] != 'u') {
              return Result::fail("invalid_json", "unpaired high surrogate");
            }
            pos_ += 2;
            uint32_t low = 0;
            if (!hex4(&low) || low < 0xdc00 || low > 0xdfff) {
              return Result::fail("invalid_json", "invalid low surrogate");
            }
            cp = 0x10000 + ((cp - 0xd800) << 10) + (low - 0xdc00);
          } else if (cp >= 0xdc00 && cp <= 0xdfff) {
            return Result::fail("invalid_json", "unpaired low surrogate");
          }
          if (cp == 0) return Result::fail("invalid_json", "NUL is not supported in JSON strings");
          utf8(value, cp);
          break;
        }
        default:
          return Result::fail("invalid_json", "invalid escape sequence");
      }
    }
    return Result::fail("invalid_json", "unterminated string");
  }
  Result value_at(int depth, JsonValue* out) {
    skip_ws();
    if (pos_ >= text_.size()) return Result::fail("invalid_json", "unexpected end of JSON");
    char c = text_[pos_];
    if (c == '[') {
      if (depth >= kJsonMaxDepth) return Result::fail("depth_exceeded", "JSON nesting exceeds 32 levels");
      ++pos_;
      std::vector<JsonValue> items;
      skip_ws();
      if (take(']')) {
        if (out) *out = JsonValue::array_value(std::move(items));
        return Result::success();
      }
      while (true) {
        JsonValue item;
        Result r = value_at(depth + 1, &item);
        if (!r.ok) return r;
        items.push_back(std::move(item));
        skip_ws();
        if (take(',')) continue;
        if (take(']')) break;
        return Result::fail("invalid_json", "expected ',' or ']' in array");
      }
      if (out) *out = JsonValue::array_value(std::move(items));
      return Result::success();
    }
    if (c == '{') {
      if (depth >= kJsonMaxDepth) return Result::fail("depth_exceeded", "JSON nesting exceeds 32 levels");
      ++pos_;
      std::vector<std::pair<std::string, JsonValue>> entries;
      skip_ws();
      if (take('}')) {
        if (out) *out = JsonValue::object_value(std::move(entries));
        return Result::success();
      }
      while (true) {
        skip_ws();
        if (pos_ >= text_.size() || text_[pos_] != '"') {
          return Result::fail("invalid_json", "expected object key string");
        }
        std::string key;
        Result r = string_at(&key);
        if (!r.ok) return r;
        skip_ws();
        if (!take(':')) return Result::fail("invalid_json", "expected ':' after object key");
        JsonValue value;
        r = value_at(depth + 1, &value);
        if (!r.ok) return r;
        entries.emplace_back(std::move(key), std::move(value));
        skip_ws();
        if (take(',')) continue;
        if (take('}')) break;
        return Result::fail("invalid_json", "expected ',' or '}' in object");
      }
      if (out) *out = JsonValue::object_value(std::move(entries));
      return Result::success();
    }
    if (c == '"') {
      std::string str;
      Result r = string_at(&str);
      if (!r.ok) return r;
      if (out) *out = JsonValue::string_value(std::move(str));
      return Result::success();
    }
    if (text_.substr(pos_, 4) == "true") {
      pos_ += 4;
      if (out) *out = JsonValue::boolean_value(true);
      return Result::success();
    }
    if (text_.substr(pos_, 5) == "false") {
      pos_ += 5;
      if (out) *out = JsonValue::boolean_value(false);
      return Result::success();
    }
    if (text_.substr(pos_, 4) == "null") {
      pos_ += 4;
      if (out) *out = JsonValue::null();
      return Result::success();
    }
    if (c == '-' || (c >= '0' && c <= '9')) {
      const size_t start = pos_;
      if (take('-')) {
        if (pos_ >= text_.size()) return Result::fail("invalid_json", "truncated number");
      }
      if (pos_ >= text_.size() || text_[pos_] < '0' || text_[pos_] > '9') {
        return Result::fail("invalid_json", "invalid number");
      }
      if (text_[pos_] == '0') ++pos_;
      else while (pos_ < text_.size() && text_[pos_] >= '0' && text_[pos_] <= '9') ++pos_;
      if (pos_ < text_.size() && text_[pos_] == '.') {
        ++pos_;
        if (pos_ >= text_.size() || text_[pos_] < '0' || text_[pos_] > '9') {
          return Result::fail("invalid_json", "invalid fraction");
        }
        while (pos_ < text_.size() && text_[pos_] >= '0' && text_[pos_] <= '9') ++pos_;
      }
      if (pos_ < text_.size() && (text_[pos_] == 'e' || text_[pos_] == 'E')) {
        ++pos_;
        if (pos_ < text_.size() && (text_[pos_] == '+' || text_[pos_] == '-')) ++pos_;
        if (pos_ >= text_.size() || text_[pos_] < '0' || text_[pos_] > '9') {
          return Result::fail("invalid_json", "invalid exponent");
        }
        while (pos_ < text_.size() && text_[pos_] >= '0' && text_[pos_] <= '9') ++pos_;
      }
      const std::string token(text_.substr(start, pos_ - start));
      char* end = nullptr;
      const double value = std::strtod(token.c_str(), &end);
      if (!end || *end != '\0' || !std::isfinite(value)) {
        return Result::fail("invalid_json", "number out of range");
      }
      if (out) *out = JsonValue::number_value(value);
      return Result::success();
    }
    return Result::fail("invalid_json", "unexpected character in JSON");
  }

  std::string_view text_;
  size_t pos_ = 0;
};

}  // namespace

Result JsonDouble::parse(std::string_view text, JsonValue* out) {
  if (!permission_granted_) {
    Result denied = Result::fail("permission_denied", "the mod does not have the json permission");
    calls_.push_back(JsonCallRecord{"parse", false, denied.code});
    return denied;
  }
  Result result = [&]() {
    if (text.size() > kJsonMaxBytes) return Result::fail("size_exceeded", "JSON input exceeds 65536 bytes");
    JsonDoubleParser parser(text);
    return parser.run(out);
  }();
  calls_.push_back(JsonCallRecord{"parse", result.ok, result.ok ? "" : result.code});
  return result;
}

Result JsonDouble::stringify(const JsonValue& value, std::string* out) {
  if (!permission_granted_) {
    Result denied = Result::fail("permission_denied", "the mod does not have the json permission");
    calls_.push_back(JsonCallRecord{"stringify", false, denied.code});
    return denied;
  }
  Result result = [&]() {
    std::string encoded;
    Result r = json_double_write(value, encoded, 0);
    if (!r.ok) return r;
    if (encoded.size() > kJsonMaxBytes) {
      return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
    }
    if (out) *out = std::move(encoded);
    return Result::success();
  }();
  calls_.push_back(JsonCallRecord{"stringify", result.ok, result.ok ? "" : result.code});
  return result;
}

std::string JsonDouble::expect_calls(const std::vector<JsonCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op +
             " ok=" + (expected[i].ok ? "1" : "0") + " code=" + expected[i].code + ", got " +
             calls_[i].op + " ok=" + (calls_[i].ok ? "1" : "0") + " code=" + calls_[i].code;
    }
  }
  return {};
}

// ---------------------------------------------------------------------------
// MemDouble

MemDouble::MemDouble() {
  ranges_.push_back(Range{"test_block", std::vector<uint8_t>(64, 0), true, true});
  ranges_.push_back(Range{"ro_block", std::vector<uint8_t>(64, 0), true, false});
  ranges_.push_back(Range{"denied_block", std::vector<uint8_t>(16, 0), false, true});
}

MemDouble::Range* MemDouble::find_range(std::string_view name) {
  for (auto& range : ranges_) {
    if (range.name == name) return &range;
  }
  return nullptr;
}

void MemDouble::finish(const char* op, std::string_view range, int offset, int length, const Result& result) {
  calls_.push_back(MemCallRecord{op, std::string(range), offset, length, result.ok,
                                 result.ok ? "" : result.code});
}

Result MemDouble::read_int(std::string_view range_name, int offset, int* out) {
  Range* range = find_range(range_name);
  Result result;
  if (!permission_granted_) {
    result = Result::fail("denied", "the mod does not have the mem permission");
  } else if (!range) {
    result = Result::fail("unknown_range", "unknown memory range: " + std::string(range_name));
  } else if (!range->readable) {
    result = Result::fail("denied", "memory range is not readable: " + range->name);
  } else if (offset % 4 != 0) {
    result = Result::fail("misaligned", "offset must be 4-byte aligned: " + std::to_string(offset));
  } else if (offset < 0 || static_cast<size_t>(offset) + 4 > range->bytes.size()) {
    result = Result::fail("out_of_range", "read outside range: " + std::to_string(offset));
  } else {
    const uint8_t* p = range->bytes.data() + offset;
    const uint32_t bits = static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
                          (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
    if (out) *out = static_cast<int32_t>(bits);
    result = Result::success();
  }
  finish("readInt", range_name, offset, 4, result);
  return result;
}

Result MemDouble::write_int(std::string_view range_name, int offset, int value) {
  Range* range = find_range(range_name);
  Result result;
  if (!permission_granted_) {
    result = Result::fail("denied", "the mod does not have the mem permission");
  } else if (!range) {
    result = Result::fail("unknown_range", "unknown memory range: " + std::string(range_name));
  } else if (!range->writable) {
    result = Result::fail("denied", "memory range is not writable: " + range->name);
  } else if (offset % 4 != 0) {
    result = Result::fail("misaligned", "offset must be 4-byte aligned: " + std::to_string(offset));
  } else if (offset < 0 || static_cast<size_t>(offset) + 4 > range->bytes.size()) {
    result = Result::fail("out_of_range", "write outside range: " + std::to_string(offset));
  } else {
    const uint32_t bits = static_cast<uint32_t>(value);
    uint8_t* p = range->bytes.data() + offset;
    p[0] = static_cast<uint8_t>(bits & 0xff);
    p[1] = static_cast<uint8_t>((bits >> 8) & 0xff);
    p[2] = static_cast<uint8_t>((bits >> 16) & 0xff);
    p[3] = static_cast<uint8_t>((bits >> 24) & 0xff);
    result = Result::success();
  }
  finish("writeInt", range_name, offset, 4, result);
  return result;
}

Result MemDouble::read_bytes(std::string_view range_name, int offset, int length, std::string* out) {
  static const char kHex[] = "0123456789abcdef";
  Range* range = find_range(range_name);
  Result result;
  if (!permission_granted_) {
    result = Result::fail("denied", "the mod does not have the mem permission");
  } else if (!range) {
    result = Result::fail("unknown_range", "unknown memory range: " + std::string(range_name));
  } else if (!range->readable) {
    result = Result::fail("denied", "memory range is not readable: " + range->name);
  } else if (length < 1 || static_cast<size_t>(length) > kMemMaxBytesPerRead) {
    result = Result::fail("out_of_range", "length must be 1 to 256");
  } else if (offset < 0 || static_cast<size_t>(offset) + static_cast<size_t>(length) > range->bytes.size()) {
    result = Result::fail("out_of_range", "byte read outside range");
  } else {
    std::string hex;
    hex.reserve(static_cast<size_t>(length) * 2);
    for (int i = 0; i < length; ++i) {
      const uint8_t b = range->bytes[static_cast<size_t>(offset) + static_cast<size_t>(i)];
      hex.push_back(kHex[(b >> 4) & 0xf]);
      hex.push_back(kHex[b & 0xf]);
    }
    if (out) *out = std::move(hex);
    result = Result::success();
  }
  finish("readBytes", range_name, offset, length, result);
  return result;
}

std::string MemDouble::expect_calls(const std::vector<MemCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + "/" + expected[i].range +
             " off=" + std::to_string(expected[i].offset) + " len=" + std::to_string(expected[i].length) +
             " ok=" + (expected[i].ok ? "1" : "0") + " code=" + expected[i].code + ", got " +
             calls_[i].op + "/" + calls_[i].range + " off=" + std::to_string(calls_[i].offset) +
             " len=" + std::to_string(calls_[i].length) + " ok=" + (calls_[i].ok ? "1" : "0") +
             " code=" + calls_[i].code;
    }
  }
  return {};
}

}  // namespace gtts
