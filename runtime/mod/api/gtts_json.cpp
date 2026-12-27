// json_parse and json_write (gtts_host.hpp).
#include "mod/api/gtts_host.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>

namespace gt::mod {
namespace {

constexpr int kMaxDepth = 32;
constexpr std::size_t kMaxBytes = std::size_t{4} << 20;  // of what gtts:save keeps in all

void put_utf8(std::string& out, std::uint32_t c) {
  if (c < 0x80) {
    out += static_cast<char>(c);
  } else if (c < 0x800) {
    out += static_cast<char>(0xc0 | c >> 6);
    out += static_cast<char>(0x80 | (c & 0x3f));
  } else if (c < 0x10000) {
    out += static_cast<char>(0xe0 | c >> 12);
    out += static_cast<char>(0x80 | (c >> 6 & 0x3f));
    out += static_cast<char>(0x80 | (c & 0x3f));
  } else {
    out += static_cast<char>(0xf0 | c >> 18);
    out += static_cast<char>(0x80 | (c >> 12 & 0x3f));
    out += static_cast<char>(0x80 | (c >> 6 & 0x3f));
    out += static_cast<char>(0x80 | (c & 0x3f));
  }
}

// The bytes of the UTF-8 character at `i`, 0 when it is none.
std::size_t utf8_length(std::string_view s, std::size_t i) {
  const auto at = [&](std::size_t k) { return k < s.size() ? static_cast<unsigned char>(s[k]) : 0u; };
  const unsigned c = at(i);
  if (c < 0x80) return 1;
  const std::size_t n = c >= 0xc2 && c < 0xe0 ? 2 : c >= 0xe0 && c < 0xf0 ? 3 : c >= 0xf0 && c < 0xf5 ? 4 : 0;
  for (std::size_t k = 1; k < n; ++k)
    if ((at(i + k) & 0xc0u) != 0x80u) return 0;
  // Overlong forms, halves of UTF-16 pairs, and past the last character.
  if ((c == 0xe0 && at(i + 1) < 0xa0) || (c == 0xed && at(i + 1) > 0x9f) || (c == 0xf0 && at(i + 1) < 0x90) ||
      (c == 0xf4 && at(i + 1) > 0x8f))
    return 0;
  return n;
}

struct Parser {
  std::string_view s;
  std::size_t at = 0;
  const char* wrong = nullptr;

  bool fail(const char* words) {
    if (wrong == nullptr) wrong = words;
    return false;
  }
  char peek() {
    while (at < s.size() && (s[at] == ' ' || s[at] == '\t' || s[at] == '\n' || s[at] == '\r')) ++at;
    return at < s.size() ? s[at] : '\0';
  }
  bool take(char c) {
    if (peek() != c) return false;
    ++at;
    return true;
  }
  bool word(std::string_view w) {
    if (s.substr(at, w.size()) != w) return fail("an unknown word");
    at += w.size();
    return true;
  }
  bool hex(std::uint32_t& out) {
    const auto [end, error] = std::from_chars(s.data() + at, s.data() + std::min(at + 4, s.size()), out, 16);
    if (error != std::errc() || end != s.data() + at + 4) return fail("a bad \\u in a text");
    at += 4;
    return true;
  }
  bool text(std::string& out) {
    ++at;
    while (at < s.size() && s[at] != '"') {
      if (static_cast<unsigned char>(s[at]) < 0x20) return fail("a control character in a text");
      if (s[at] != '\\') {
        const std::size_t n = utf8_length(s, at);
        if (n == 0) return fail("a text is not UTF-8");
        out.append(s, at, n);
        at += n;
        continue;
      }
      const char c = at + 1 < s.size() ? s[at + 1] : '\0';
      at += 2;
      static constexpr std::string_view kFrom = "\"\\/bfnrt", kTo = "\"\\/\b\f\n\r\t";
      if (const std::size_t i = kFrom.find(c); c != '\0' && i != kFrom.npos) {
        out += kTo[i];
      } else if (c == 'u') {
        std::uint32_t first = 0, second = 0;
        if (!hex(first)) return false;
        if (first >= 0xd800 && first < 0xdc00) {
          if (s.substr(at, 2) != "\\u") return fail("a bad \\u in a text");
          at += 2;
          if (!hex(second)) return false;
          if (second < 0xdc00 || second > 0xdfff) return fail("a bad \\u in a text");
          first = 0x10000 + ((first - 0xd800) << 10) + (second - 0xdc00);
        } else if (first == 0 || (first >= 0xdc00 && first <= 0xdfff)) {
          return fail("a bad \\u in a text");
        }
        put_utf8(out, first);
      } else {
        return fail("a bad \\ in a text");
      }
    }
    if (at >= s.size()) return fail("a text without an end");
    ++at;
    return true;
  }
  bool number(Value& out) {
    const std::size_t begin = at;
    const auto digits = [&] {
      const std::size_t first = at;
      while (at < s.size() && s[at] >= '0' && s[at] <= '9') ++at;
      return at - first;
    };
    if (s[at] == '-') ++at;
    const std::size_t whole = at;
    bool good = digits() > 0 && (s[whole] != '0' || at == whole + 1), fraction = false;
    if (good && at < s.size() && s[at] == '.') {
      ++at;
      fraction = true;
      good = digits() > 0;
    }
    if (good && at < s.size() && (s[at] == 'e' || s[at] == 'E')) {
      ++at;
      fraction = true;
      if (at < s.size() && (s[at] == '+' || s[at] == '-')) ++at;
      good = digits() > 0;
    }
    if (!good) return fail("a bad number");
    std::int32_t i = 0;
    if (!fraction && std::from_chars(s.data() + begin, s.data() + at, i).ec == std::errc()) {
      out = i;
      return true;
    }
    double d = 0;
    if (std::from_chars(s.data() + begin, s.data() + at, d).ec != std::errc() || std::fabs(d) > 3.4028234e38)
      return fail("a number that is too large");
    out = static_cast<float>(d);
    return true;
  }
  bool value(Value& out, int depth) {
    if (depth > kMaxDepth) return fail("lists or objects nested too deeply");
    switch (peek()) {
      case '{': {
        ++at;
        Value::Map map;
        if (!take('}')) {
          do {
            if (peek() != '"') return fail("a field without a name");
            std::string name;
            if (!text(name)) return false;
            if (!take(':')) return fail("a field without a ':'");
            Value field;
            if (!value(field, depth + 1)) return false;
            map.emplace_back(std::move(name), std::move(field));
          } while (take(','));
          if (!take('}')) return fail("an object without an end");
        }
        out = std::move(map);
        return true;
      }
      case '[': {
        ++at;
        Value::List list;
        if (!take(']')) {
          do {
            Value item;
            if (!value(item, depth + 1)) return false;
            list.push_back(std::move(item));
          } while (take(','));
          if (!take(']')) return fail("a list without an end");
        }
        out = std::move(list);
        return true;
      }
      case '"': {
        std::string t;
        if (!text(t)) return false;
        out = std::move(t);
        return true;
      }
      case 't': out = true; return word("true");
      case 'f': out = false; return word("false");
      case 'n': return word("null");
      case '\0': return fail("the text ends too early");
      default: return number(out);
    }
  }
};

bool write_text(std::string& out, const std::string& s, std::string& error) {
  out += '"';
  for (std::size_t i = 0; i < s.size();) {
    const std::size_t n = utf8_length(s, i);
    const auto c = static_cast<unsigned char>(s[i]);
    if (n == 0 || c == 0) {
      error = "a text is not UTF-8";
      return false;
    }
    if (c == '"' || c == '\\') {
      out += '\\';
      out += s[i];
    } else if (c == '\n') {
      out += "\\n";
    } else if (c < 0x20) {
      char escaped[8];
      std::snprintf(escaped, sizeof escaped, "\\u%04x", c);
      out += escaped;
    } else {
      out.append(s, i, n);
    }
    i += n;
  }
  out += '"';
  return true;
}

bool write(std::string& out, const Value& value, int depth, std::string& error) {
  if (depth > kMaxDepth || out.size() > kMaxBytes) {
    error = depth > kMaxDepth ? "lists or objects nested too deeply" : "too large";
    return false;
  }
  char number[32];
  if (value.nil()) {
    out += "null";
  } else if (const bool* b = value.boolean()) {
    out += *b ? "true" : "false";
  } else if (const std::int32_t* i = value.integer()) {
    out.append(number, std::to_chars(number, number + sizeof number, *i).ptr);
  } else if (const std::string* t = value.text()) {
    return write_text(out, *t, error);
  } else if (const Value::List* list = value.list()) {
    out += '[';
    for (std::size_t i = 0; i < list->size(); ++i) {
      if (i > 0) out += ',';
      if (!write(out, (*list)[i], depth + 1, error)) return false;
    }
    out += ']';
  } else if (const Value::Map* map = value.map()) {
    out += '{';
    for (std::size_t i = 0; i < map->size(); ++i) {
      if (i > 0) out += ',';
      if (!write_text(out, (*map)[i].first, error)) return false;
      out += ':';
      if (!write(out, (*map)[i].second, depth + 1, error)) return false;
    }
    out += '}';
  } else {
    const std::optional<float> f = value.number();
    if (!f) {
      error = value.object() != nullptr ? "it is, or holds, an object of a class, or it holds itself or is too large" : "a number is not finite";
      return false;
    }
    const std::string_view text(number, std::to_chars(number, number + sizeof number, *f).ptr);
    out += text;
    if (text.find_first_of(".e") == text.npos) out += ".0";  // it stays a float when read again
  }
  return true;
}

}  // namespace

std::optional<Value> json_parse(std::string_view text, std::string& error) {
  Parser parser{text};
  Value out;
  if (text.size() > kMaxBytes) {
    error = "too large";
    return std::nullopt;
  }
  if (!parser.value(out, 0) || (parser.peek() != '\0' && !parser.fail("something after the end")) ||
      (parser.at != text.size() && !parser.fail("something after the end"))) {
    error = std::string(parser.wrong) + " (at character " + std::to_string(parser.at + 1) + ")";
    return std::nullopt;
  }
  return out;
}

std::optional<std::string> json_write(const Value& value, std::string& error) {
  std::string out;
  if (!write(out, value, 0, error) || (out.size() > kMaxBytes && (error = "too large", true))) return std::nullopt;
  return out;
}

}  // namespace gt::mod
