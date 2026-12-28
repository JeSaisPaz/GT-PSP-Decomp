// Minimal strict JSON parser for table patch files (no third-party dependency).
#pragma once

#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace gt::mod::tables {

struct Json {
  enum class Type { Null, Bool, Number, String, Array, Object };
  Type type = Type::Null;
  bool boolean = false;
  double number = 0.0;
  bool number_is_uint = false;
  uint64_t uint_value = 0;
  std::string string;
  std::vector<Json> array;
  std::vector<std::pair<std::string, Json>> object;

  bool is_object() const { return type == Type::Object; }
  bool is_array() const { return type == Type::Array; }
  bool is_string() const { return type == Type::String; }
  bool is_number() const { return type == Type::Number; }
  bool is_bool() const { return type == Type::Bool; }
  const Json* get(std::string_view key) const {
    if (type != Type::Object) return nullptr;
    for (const auto& [k, v] : object) if (k == key) return &v;
    return nullptr;
  }
  std::string as_string(std::string_view fallback = {}) const {
    return type == Type::String ? string : std::string(fallback);
  }
};

class JsonParser {
 public:
  explicit JsonParser(std::string_view text) : text_(text) {}
  bool parse(Json* out, std::string* error) {
    skip_ws();
    if (!parse_value(out, error)) return false;
    skip_ws();
    if (pos_ != text_.size()) {
      *error = "trailing characters in JSON";
      return false;
    }
    return true;
  }

 private:
  void skip_ws() {
    while (pos_ < text_.size() && (text_[pos_] == ' ' || text_[pos_] == '\n' || text_[pos_] == '\r' || text_[pos_] == '\t')) ++pos_;
  }
  bool parse_value(Json* out, std::string* error) {
    skip_ws();
    if (pos_ >= text_.size()) { *error = "unexpected end of JSON"; return false; }
    char c = text_[pos_];
    if (c == '{' || c == '[') {
      // Each level is a call: a file of brackets would end the stack.
      if (depth_ == 64) { *error = "JSON nested too deep (more than 64 levels)"; return false; }
      ++depth_;
      const bool ok = c == '{' ? parse_object(out, error) : parse_array(out, error);
      --depth_;
      return ok;
    }
    if (c == '"') { out->type = Json::Type::String; return parse_string(&out->string, error); }
    if (c == 't') return literal("true", Json::Type::Bool, true, out, error);
    if (c == 'f') return literal("false", Json::Type::Bool, false, out, error);
    if (c == 'n') return literal("null", Json::Type::Null, false, out, error);
    if (c == '-' || (c >= '0' && c <= '9')) return parse_number(out, error);
    *error = std::string("unexpected character in JSON: ") + c;
    return false;
  }
  bool literal(std::string_view lit, Json::Type type, bool b, Json* out, std::string* error) {
    if (text_.substr(pos_, lit.size()) != lit) { *error = "invalid literal in JSON"; return false; }
    pos_ += lit.size();
    out->type = type;
    out->boolean = b;
    return true;
  }
  bool parse_object(Json* out, std::string* error) {
    ++pos_;
    out->type = Json::Type::Object;
    skip_ws();
    if (pos_ < text_.size() && text_[pos_] == '}') { ++pos_; return true; }
    while (true) {
      skip_ws();
      if (pos_ >= text_.size() || text_[pos_] != '"') { *error = "expected object key"; return false; }
      std::string key;
      if (!parse_string(&key, error)) return false;
      skip_ws();
      if (pos_ >= text_.size() || text_[pos_] != ':') { *error = "expected ':' after key"; return false; }
      ++pos_;
      Json value;
      if (!parse_value(&value, error)) return false;
      out->object.emplace_back(std::move(key), std::move(value));
      skip_ws();
      if (pos_ >= text_.size()) { *error = "unterminated object"; return false; }
      if (text_[pos_] == ',') { ++pos_; continue; }
      if (text_[pos_] == '}') { ++pos_; return true; }
      *error = "expected ',' or '}' in object";
      return false;
    }
  }
  bool parse_array(Json* out, std::string* error) {
    ++pos_;
    out->type = Json::Type::Array;
    skip_ws();
    if (pos_ < text_.size() && text_[pos_] == ']') { ++pos_; return true; }
    while (true) {
      Json value;
      if (!parse_value(&value, error)) return false;
      out->array.push_back(std::move(value));
      skip_ws();
      if (pos_ >= text_.size()) { *error = "unterminated array"; return false; }
      if (text_[pos_] == ',') { ++pos_; continue; }
      if (text_[pos_] == ']') { ++pos_; return true; }
      *error = "expected ',' or ']' in array";
      return false;
    }
  }
  bool parse_string(std::string* out, std::string* error) {
    ++pos_;  // opening quote
    out->clear();
    while (pos_ < text_.size()) {
      char c = text_[pos_++];
      if (c == '"') return true;
      if (static_cast<unsigned char>(c) < 0x20) { *error = "control character in string"; return false; }
      if (c != '\\') { out->push_back(c); continue; }
      if (pos_ >= text_.size()) { *error = "unterminated escape"; return false; }
      char e = text_[pos_++];
      switch (e) {
        case '"': out->push_back('"'); break;
        case '\\': out->push_back('\\'); break;
        case '/': out->push_back('/'); break;
        case 'b': out->push_back('\b'); break;
        case 'f': out->push_back('\f'); break;
        case 'n': out->push_back('\n'); break;
        case 'r': out->push_back('\r'); break;
        case 't': out->push_back('\t'); break;
        case 'u': {
          if (pos_ + 4 > text_.size()) { *error = "short unicode escape"; return false; }
          unsigned code = 0;
          for (int i = 0; i < 4; ++i) {
            char h = text_[pos_++];
            code <<= 4;
            if (h >= '0' && h <= '9') code |= static_cast<unsigned>(h - '0');
            else if (h >= 'a' && h <= 'f') code |= static_cast<unsigned>(h - 'a' + 10);
            else if (h >= 'A' && h <= 'F') code |= static_cast<unsigned>(h - 'A' + 10);
            else { *error = "bad unicode escape"; return false; }
          }
          // Only BMP UTF-8 encoding; surrogate escapes are rejected.
          if (code >= 0xD800 && code <= 0xDFFF) { *error = "surrogate escapes unsupported"; return false; }
          if (code < 0x80) out->push_back(static_cast<char>(code));
          else if (code < 0x800) {
            out->push_back(static_cast<char>(0xC0 | (code >> 6)));
            out->push_back(static_cast<char>(0x80 | (code & 0x3F)));
          } else {
            out->push_back(static_cast<char>(0xE0 | (code >> 12)));
            out->push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
            out->push_back(static_cast<char>(0x80 | (code & 0x3F)));
          }
          break;
        }
        default: *error = "bad JSON escape"; return false;
      }
    }
    *error = "unterminated string";
    return false;
  }
  bool parse_number(Json* out, std::string* error) {
    size_t start = pos_;
    if (text_[pos_] == '-') ++pos_;
    size_t digits = pos_;
    while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) ++pos_;
    if (pos_ == digits) { *error = "invalid number"; return false; }
    bool is_float = false;
    if (pos_ < text_.size() && text_[pos_] == '.') {
      is_float = true;
      ++pos_;
      size_t frac = pos_;
      while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) ++pos_;
      if (pos_ == frac) { *error = "invalid number fraction"; return false; }
    }
    if (pos_ < text_.size() && (text_[pos_] == 'e' || text_[pos_] == 'E')) {
      is_float = true;
      ++pos_;
      if (pos_ < text_.size() && (text_[pos_] == '+' || text_[pos_] == '-')) ++pos_;
      size_t exp = pos_;
      while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) ++pos_;
      if (pos_ == exp) { *error = "invalid number exponent"; return false; }
    }
    std::string token(text_.substr(start, pos_ - start));
    out->type = Json::Type::Number;
    if (!is_float && token[0] != '-') {
      char* end = nullptr;
      unsigned long long value = std::strtoull(token.c_str(), &end, 10);
      if (end && *end == '\0') {
        out->number_is_uint = true;
        out->uint_value = static_cast<uint64_t>(value);
      }
    }
    char* end = nullptr;
    double value = std::strtod(token.c_str(), &end);
    if (!end || *end != '\0' || !std::isfinite(value)) { *error = "number out of range"; return false; }
    out->number = value;
    return true;
  }

  std::string_view text_;
  size_t pos_ = 0;
  int depth_ = 0;
};

inline bool parse_json(std::string_view text, Json* out, std::string* error) {
  JsonParser parser(text);
  return parser.parse(out, error);
}

inline uint64_t json_uint(const Json& value, bool* ok) {
  if (value.type != Json::Type::Number) { *ok = false; return 0; }
  if (value.number_is_uint) { *ok = true; return value.uint_value; }
  if (value.number < 0 || std::floor(value.number) != value.number || value.number > 9007199254740991.0) {
    *ok = false;
    return 0;
  }
  *ok = true;
  return static_cast<uint64_t>(value.number);
}

}  // namespace gt::mod::tables
