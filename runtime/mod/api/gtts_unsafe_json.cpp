// gtts:unsafe/json live implementation: bounded strict-JSON parser and
// serializer producing plain values with no host references. MIT licensed.
#include "mod/api/gtts_unsafe.hpp"

#include <charconv>
#include <cmath>
#include <cstdlib>

namespace gtts {

JsonValue JsonValue::boolean_value(bool v) {
  JsonValue out;
  out.kind = Kind::Bool;
  out.boolean = v;
  return out;
}

JsonValue JsonValue::number_value(double v) {
  JsonValue out;
  out.kind = Kind::Number;
  out.number = v;
  return out;
}

JsonValue JsonValue::string_value(std::string v) {
  JsonValue out;
  out.kind = Kind::String;
  out.string = std::move(v);
  return out;
}

JsonValue JsonValue::array_value(std::vector<JsonValue> v) {
  JsonValue out;
  out.kind = Kind::Array;
  out.array = std::move(v);
  return out;
}

JsonValue JsonValue::object_value(std::vector<std::pair<std::string, JsonValue>> v) {
  JsonValue out;
  out.kind = Kind::Object;
  out.object = std::move(v);
  return out;
}

namespace {

bool valid_utf8(std::string_view text) {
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
      if (cp < 2) return false;  // overlong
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

bool json_string_allowed(std::string_view text) {
  return text.find('\0') == std::string_view::npos && valid_utf8(text);
}

size_t json_encoded_string_length(std::string_view text) {
  size_t len = 2;  // quotes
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

void append_utf8(std::string& out, uint32_t cp) {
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

class Parser {
 public:
  explicit Parser(std::string_view text) : text_(text) {}

  Result run(JsonValue* out) {
    skip_ws();
    if (pos_ == text_.size()) return Result::fail("invalid_input", "JSON input is empty");
    JsonValue value;
    Result r = parse_value(0, &value);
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

  bool consume(char c) {
    if (pos_ < text_.size() && text_[pos_] == c) {
      ++pos_;
      return true;
    }
    return false;
  }

  Result parse_value(int depth, JsonValue* out) {
    skip_ws();
    if (pos_ >= text_.size()) return Result::fail("invalid_json", "unexpected end of JSON");
    char c = text_[pos_];
    if (c == '{') return parse_object(depth, out);
    if (c == '[') return parse_array(depth, out);
    if (c == '"') {
      std::string str;
      Result r = parse_string(&str);
      if (!r.ok) return r;
      if (out) *out = JsonValue::string_value(std::move(str));
      return Result::success();
    }
    if (c == 't' || c == 'f' || c == 'n') return parse_literal(out);
    if (c == '-' || (c >= '0' && c <= '9')) return parse_number(out);
    return Result::fail("invalid_json", "unexpected character in JSON");
  }

  Result parse_literal(JsonValue* out) {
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
    return Result::fail("invalid_json", "invalid JSON literal");
  }

  Result parse_number(JsonValue* out) {
    const size_t start = pos_;
    if (consume('-')) {
      if (pos_ >= text_.size()) return Result::fail("invalid_json", "truncated number");
    }
    if (pos_ >= text_.size() || text_[pos_] < '0' || text_[pos_] > '9') {
      return Result::fail("invalid_json", "invalid number");
    }
    if (text_[pos_] == '0') {
      ++pos_;
    } else {
      while (pos_ < text_.size() && text_[pos_] >= '0' && text_[pos_] <= '9') ++pos_;
    }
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

  bool read_hex4(uint32_t* out) {
    if (pos_ + 4 > text_.size()) return false;
    uint32_t value = 0;
    for (int i = 0; i < 4; ++i) {
      char c = text_[pos_ + i];
      value <<= 4;
      if (c >= '0' && c <= '9') value |= static_cast<uint32_t>(c - '0');
      else if (c >= 'a' && c <= 'f') value |= static_cast<uint32_t>(c - 'a' + 10);
      else if (c >= 'A' && c <= 'F') value |= static_cast<uint32_t>(c - 'A' + 10);
      else return false;
    }
    pos_ += 4;
    if (out) *out = value;
    return true;
  }

  Result parse_string(std::string* out) {
    if (!consume('"')) return Result::fail("invalid_json", "expected string");
    std::string value;
    while (pos_ < text_.size()) {
      unsigned char c = static_cast<unsigned char>(text_[pos_++]);
      if (c == '"') {
        if (!json_string_allowed(value)) {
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
          if (!read_hex4(&cp)) return Result::fail("invalid_json", "invalid unicode escape");
          if (cp >= 0xd800 && cp <= 0xdbff) {
            if (pos_ + 1 >= text_.size() || text_[pos_] != '\\' || text_[pos_ + 1] != 'u') {
              return Result::fail("invalid_json", "unpaired high surrogate");
            }
            pos_ += 2;
            uint32_t low = 0;
            if (!read_hex4(&low) || low < 0xdc00 || low > 0xdfff) {
              return Result::fail("invalid_json", "invalid low surrogate");
            }
            cp = 0x10000 + ((cp - 0xd800) << 10) + (low - 0xdc00);
          } else if (cp >= 0xdc00 && cp <= 0xdfff) {
            return Result::fail("invalid_json", "unpaired low surrogate");
          }
          if (cp == 0) return Result::fail("invalid_json", "NUL is not supported in JSON strings");
          append_utf8(value, cp);
          break;
        }
        default:
          return Result::fail("invalid_json", "invalid escape sequence");
      }
    }
    return Result::fail("invalid_json", "unterminated string");
  }

  Result parse_array(int depth, JsonValue* out) {
    if (depth >= kJsonMaxDepth) return Result::fail("depth_exceeded", "JSON nesting exceeds 32 levels");
    ++pos_;  // '['
    std::vector<JsonValue> items;
    skip_ws();
    if (consume(']')) {
      if (out) *out = JsonValue::array_value(std::move(items));
      return Result::success();
    }
    while (true) {
      JsonValue item;
      Result r = parse_value(depth + 1, &item);
      if (!r.ok) return r;
      items.push_back(std::move(item));
      skip_ws();
      if (consume(',')) continue;
      if (consume(']')) break;
      return Result::fail("invalid_json", "expected ',' or ']' in array");
    }
    if (out) *out = JsonValue::array_value(std::move(items));
    return Result::success();
  }

  Result parse_object(int depth, JsonValue* out) {
    if (depth >= kJsonMaxDepth) return Result::fail("depth_exceeded", "JSON nesting exceeds 32 levels");
    ++pos_;  // '{'
    std::vector<std::pair<std::string, JsonValue>> entries;
    skip_ws();
    if (consume('}')) {
      if (out) *out = JsonValue::object_value(std::move(entries));
      return Result::success();
    }
    while (true) {
      skip_ws();
      if (pos_ >= text_.size() || text_[pos_] != '"') {
        return Result::fail("invalid_json", "expected object key string");
      }
      std::string key;
      Result r = parse_string(&key);
      if (!r.ok) return r;
      skip_ws();
      if (!consume(':')) return Result::fail("invalid_json", "expected ':' after object key");
      JsonValue value;
      r = parse_value(depth + 1, &value);
      if (!r.ok) return r;
      entries.emplace_back(std::move(key), std::move(value));
      skip_ws();
      if (consume(',')) continue;
      if (consume('}')) break;
      return Result::fail("invalid_json", "expected ',' or '}' in object");
    }
    if (out) *out = JsonValue::object_value(std::move(entries));
    return Result::success();
  }

  std::string_view text_;
  size_t pos_ = 0;
};

Result write_json_string(const std::string& value, std::string& out) {
  if (!json_string_allowed(value)) {
    return Result::fail("unsupported_value", "JSON strings must be valid UTF-8 without NUL");
  }
  if (out.size() + json_encoded_string_length(value) > kJsonMaxBytes) {
    return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
  }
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
  return Result::success();
}

Result write_json_value(const JsonValue& value, std::string& out, int depth) {
  if (out.size() > kJsonMaxBytes) {
    return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
  }
  Result result = Result::success();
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
      return write_json_string(value.string, out);
    case JsonValue::Kind::Array: {
      if (depth >= kJsonMaxDepth) return Result::fail("depth_exceeded", "JSON nesting exceeds 32 levels");
      out.push_back('[');
      for (size_t i = 0; i < value.array.size(); ++i) {
        if (i) out.push_back(',');
        if (out.size() > kJsonMaxBytes) return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
        Result r = write_json_value(value.array[i], out, depth + 1);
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
        Result kr = write_json_string(value.object[i].first, out);
        if (!kr.ok) return kr;
        out.push_back(':');
        Result r = write_json_value(value.object[i].second, out, depth + 1);
        if (!r.ok) return r;
      }
      out.push_back('}');
      break;
    }
  }
  if (out.size() > kJsonMaxBytes) {
    return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
  }
  return result;
}

}  // namespace

Result JsonCodec::parse(std::string_view text, JsonValue* out) {
  if (!permission_granted_) {
    return Result::fail("permission_denied", "the mod does not have the json permission");
  }
  if (text.size() > kJsonMaxBytes) {
    return Result::fail("size_exceeded", "JSON input exceeds 65536 bytes");
  }
  Parser parser(text);
  return parser.run(out);
}

Result JsonCodec::stringify(const JsonValue& value, std::string* out) {
  if (!permission_granted_) {
    return Result::fail("permission_denied", "the mod does not have the json permission");
  }
  std::string result;
  Result r = write_json_value(value, result, 0);
  if (!r.ok) return r;
  if (result.size() > kJsonMaxBytes) {
    return Result::fail("size_exceeded", "JSON output exceeds 65536 bytes");
  }
  if (out) *out = std::move(result);
  return Result::success();
}

Result call_json_parse(IJson& json, std::string_view text, JsonValue* out) {
  return json.parse(text, out);
}

Result call_json_stringify(IJson& json, const JsonValue& value, std::string* out) {
  return json.stringify(value, out);
}

}  // namespace gtts
