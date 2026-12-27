// gtts:std: what TypeScript can do with a text or a number and the game's scripts cannot. Texts are UTF-8 and
// positions count characters (code points), as JavaScript counts them for every letter the game can show.
// Arguments of the wrong kind answer nil.
#include "mod/api/gtts_host.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>

namespace gt::mod {
namespace {

// The most a function makes: the guard's limit for one text.
constexpr std::size_t kLongest = 262144;

using Chars = std::u32string;

Chars decode(std::string_view s) {
  Chars out;
  out.reserve(s.size());
  for (std::size_t i = 0; i < s.size();) {
    const auto lead = static_cast<unsigned char>(s[i]);
    const std::size_t n = lead < 0x80 ? 1 : lead >= 0xf0 ? 4 : lead >= 0xe0 ? 3 : lead >= 0xc0 ? 2 : 1;
    char32_t c = n == 1 ? lead : lead & (0x7f >> n);
    std::size_t k = 1;
    for (; k < n && i + k < s.size() && (static_cast<unsigned char>(s[i + k]) & 0xc0) == 0x80; ++k)
      c = (c << 6) | (static_cast<unsigned char>(s[i + k]) & 0x3f);
    // A byte that starts no whole character stands for itself.
    if (k != n) c = lead, k = 1;
    out.push_back(c);
    i += k;
  }
  return out;
}

void encode(std::string& out, char32_t c) {
  if (c < 0x80) {
    out.push_back(static_cast<char>(c));
    return;
  }
  const int n = c >= 0x10000 ? 4 : c >= 0x800 ? 3 : 2;
  out.push_back(static_cast<char>((0xf0 << (4 - n)) | (c >> (6 * (n - 1)))));
  for (int k = n - 2; k >= 0; --k) out.push_back(static_cast<char>(0x80 | ((c >> (6 * k)) & 0x3f)));
}

std::string encode(std::u32string_view chars) {
  std::string out;
  out.reserve(chars.size());
  for (const char32_t c : chars) encode(out, c);
  return out;
}

std::optional<double> real(const Value& v) {
  if (const std::int32_t* i = v.integer()) return *i;
  if (const float* f = std::get_if<float>(&v.v)) return *f;
  return std::nullopt;
}

// A position or count argument: `or_else` when it is left out.
std::int64_t index(std::span<const Value> args, std::size_t i, std::int64_t or_else) {
  const std::optional<double> x = real(arg(args, i));
  if (!x || std::isnan(*x)) return or_else;
  return static_cast<std::int64_t>(std::clamp(std::trunc(*x), -1e12, 1e12));
}

// From the end when negative, inside [0, size].
std::int64_t place(std::int64_t i, std::int64_t size) { return std::clamp<std::int64_t>(i < 0 ? i + size : i, 0, size); }

struct Text {
  bool ok = false;
  Chars chars;
  std::int64_t size() const { return static_cast<std::int64_t>(chars.size()); }
};

Text text(std::span<const Value> args, std::size_t i) {
  const std::string* s = arg(args, i).text();
  return s == nullptr ? Text{} : Text{true, decode(*s)};
}

Value part(const Text& t, std::int64_t from, std::int64_t to) {
  return to <= from ? Value("") : Value(encode(std::u32string_view(t.chars).substr(from, to - from)));
}

// Length and s[i] are what a loop over a text asks each round: they read the bytes where they are.
bool starts_character(char c) { return (static_cast<unsigned char>(c) & 0xc0) != 0x80; }

Value length(HostContext&, std::span<const Value> args) {
  const std::string* s = arg(args, 0).text();
  return s ? Value(static_cast<std::int32_t>(std::count_if(s->begin(), s->end(), starts_character))) : Value();
}

// .at(i): from the end when negative, nil outside.
Value at(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  std::int64_t i = index(args, 1, 0);
  if (i < 0) i += t.size();
  return t.ok && i >= 0 && i < t.size() ? part(t, i, i + 1) : Value();
}

// .charAt(i): "" outside.
Value char_at(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  const std::int64_t i = index(args, 1, 0);
  if (!t.ok) return {};
  return i >= 0 && i < t.size() ? part(t, i, i + 1) : Value("");
}

// s[i]: nil outside.
Value item(HostContext&, std::span<const Value> args) {
  const std::string* s = arg(args, 0).text();
  std::int64_t i = index(args, 1, -1);
  if (s == nullptr || i < 0) return {};
  for (auto from = s->begin(); from != s->end();) {
    const auto to = std::find_if(from + 1, s->end(), starts_character);
    if (i-- == 0) return Value(std::string(from, to));
    from = to;
  }
  return {};
}

Value code_at(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  const std::int64_t i = index(args, 1, 0);
  return t.ok && i >= 0 && i < t.size() ? Value(static_cast<std::int32_t>(t.chars[i])) : Value();
}

Value slice(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  if (!t.ok) return {};
  return part(t, place(index(args, 1, 0), t.size()), place(index(args, 2, t.size()), t.size()));
}

Value substring(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  if (!t.ok) return {};
  std::int64_t a = std::clamp<std::int64_t>(index(args, 1, 0), 0, t.size());
  std::int64_t b = std::clamp<std::int64_t>(index(args, 2, t.size()), 0, t.size());
  if (a > b) std::swap(a, b);
  return part(t, a, b);
}

Value substr(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  if (!t.ok) return {};
  const std::int64_t from = place(index(args, 1, 0), t.size());
  return part(t, from, from + std::clamp<std::int64_t>(index(args, 2, t.size()), 0, t.size() - from));
}

// Where `what` is in `t` from `from` on, or -1.
std::int64_t find(const Text& t, const Text& what, std::int64_t from) {
  const std::size_t at = t.chars.find(what.chars, static_cast<std::size_t>(std::clamp<std::int64_t>(from, 0, t.size())));
  return at == Chars::npos ? -1 : static_cast<std::int64_t>(at);
}

Value index_of(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0), what = text(args, 1);
  if (!t.ok || !what.ok) return {};
  return static_cast<std::int32_t>(find(t, what, index(args, 2, 0)));
}

Value last_index_of(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0), what = text(args, 1);
  if (!t.ok || !what.ok) return {};
  const std::int64_t from = std::clamp<std::int64_t>(index(args, 2, t.size()), 0, t.size());
  const std::size_t at = t.chars.rfind(what.chars, static_cast<std::size_t>(from));
  return at == Chars::npos ? Value(-1) : Value(static_cast<std::int32_t>(at));
}

Value includes(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0), what = text(args, 1);
  if (!t.ok || !what.ok) return {};
  return find(t, what, index(args, 2, 0)) >= 0;
}

Value starts_with(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0), what = text(args, 1);
  if (!t.ok || !what.ok) return {};
  const std::int64_t from = std::clamp<std::int64_t>(index(args, 2, 0), 0, t.size());
  return std::u32string_view(t.chars).substr(from).starts_with(what.chars);
}

Value ends_with(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0), what = text(args, 1);
  if (!t.ok || !what.ok) return {};
  const std::int64_t to = std::clamp<std::int64_t>(index(args, 2, t.size()), 0, t.size());
  return std::u32string_view(t.chars).substr(0, to).ends_with(what.chars);
}

Value split(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  if (!t.ok) return {};
  const std::int64_t limit = index(args, 2, t.size() + 1);
  Value::List out;
  const auto add = [&](std::int64_t from, std::int64_t to) {
    if (limit < 0 || static_cast<std::int64_t>(out.size()) < limit) out.push_back(part(t, from, to));
  };
  const Text sep = text(args, 1);
  if (!sep.ok) {
    add(0, t.size());
  } else if (sep.chars.empty()) {
    for (std::int64_t i = 0; i < t.size(); ++i) add(i, i + 1);
  } else {
    std::int64_t from = 0;
    for (std::int64_t at = find(t, sep, 0); at >= 0; at = find(t, sep, from)) {
      add(from, at);
      from = at + sep.size();
    }
    add(from, t.size());
  }
  return out;
}

Value replace_some(std::span<const Value> args, bool all) {
  const std::string *s = arg(args, 0).text(), *what = arg(args, 1).text(), *with = arg(args, 2).text();
  if (s == nullptr || what == nullptr || with == nullptr) return {};
  std::string out;
  std::size_t from = 0;
  if (what->empty()) {
    if (!all) return *with + *s;
    for (const char32_t c : decode(*s)) {
      if (out.size() < kLongest) out += *with;
      encode(out, c);
    }
    return out + *with;
  }
  for (std::size_t at = s->find(*what); at != std::string::npos && out.size() < kLongest; at = s->find(*what, from)) {
    out.append(*s, from, at - from);
    out += *with;
    from = at + what->size();
    if (!all) break;
  }
  out.append(*s, from);
  return out;
}

Value replace(HostContext&, std::span<const Value> args) { return replace_some(args, false); }
Value replace_all(HostContext&, std::span<const Value> args) { return replace_some(args, true); }

// The letters of Latin, Greek and Cyrillic alphabets; other characters stay.
char32_t upper(char32_t c) {
  if (c < 0x80) return c >= 'a' && c <= 'z' ? c - 32 : c;
  if ((c >= 0xe0 && c <= 0xfe && c != 0xf7) || (c >= 0x3b1 && c <= 0x3c9 && c != 0x3c2) || (c >= 0x430 && c <= 0x44f))
    return c - 32;
  if (c == 0xff) return 0x178;
  if (((c >= 0x100 && c <= 0x137) || (c >= 0x14a && c <= 0x177)) && (c & 1)) return c - 1;
  if (((c >= 0x139 && c <= 0x148) || (c >= 0x179 && c <= 0x17e)) && !(c & 1)) return c - 1;
  if (c >= 0x450 && c <= 0x45f) return c - 80;
  return c;
}

char32_t lower(char32_t c) {
  if (c < 0x80) return c >= 'A' && c <= 'Z' ? c + 32 : c;
  if ((c >= 0xc0 && c <= 0xde && c != 0xd7) || (c >= 0x391 && c <= 0x3a9 && c != 0x3a2) || (c >= 0x410 && c <= 0x42f))
    return c + 32;
  if (c == 0x178) return 0xff;
  if (((c >= 0x100 && c <= 0x137) || (c >= 0x14a && c <= 0x177)) && !(c & 1)) return c + 1;
  if (((c >= 0x139 && c <= 0x148) || (c >= 0x179 && c <= 0x17e)) && (c & 1)) return c + 1;
  if (c >= 0x400 && c <= 0x40f) return c + 80;
  return c;
}

template <char32_t (*kMap)(char32_t)>
Value mapped(HostContext&, std::span<const Value> args) {
  Text t = text(args, 0);
  if (!t.ok) return {};
  for (char32_t& c : t.chars) c = kMap(c);
  return encode(t.chars);
}

// JavaScript's white space.
bool space(char32_t c) {
  return c == ' ' || (c >= 9 && c <= 13) || c == 0xa0 || c == 0x1680 || (c >= 0x2000 && c <= 0x200a) || c == 0x2028 ||
         c == 0x2029 || c == 0x202f || c == 0x205f || c == 0x3000 || c == 0xfeff;
}

template <bool kStart, bool kEnd>
Value trimmed(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  if (!t.ok) return {};
  std::int64_t a = 0, b = t.size();
  while (kStart && a < b && space(t.chars[a])) ++a;
  while (kEnd && b > a && space(t.chars[b - 1])) --b;
  return part(t, a, b);
}

template <bool kStart>
Value pad(HostContext&, std::span<const Value> args) {
  const Text t = text(args, 0);
  if (!t.ok) return {};
  const Text given = text(args, 2);
  const std::u32string fill = given.ok ? given.chars : std::u32string(U" ");
  const std::int64_t want = std::min<std::int64_t>(index(args, 1, 0), static_cast<std::int64_t>(kLongest));
  Chars padding;
  while (!fill.empty() && static_cast<std::int64_t>(padding.size()) < want - t.size()) padding += fill;
  padding.resize(static_cast<std::size_t>(std::max<std::int64_t>(want - t.size(), 0)));
  if (fill.empty()) padding.clear();
  return encode(kStart ? padding + t.chars : t.chars + padding);
}

Value repeat(HostContext&, std::span<const Value> args) {
  const std::string* s = arg(args, 0).text();
  if (s == nullptr) return {};
  std::string out;
  const std::int64_t n = index(args, 1, 0);
  for (std::int64_t i = 0; i < n && !s->empty() && out.size() + s->size() <= kLongest; ++i) out += *s;
  return out;
}

Value compare(HostContext&, std::span<const Value> args) {
  const Text a = text(args, 0), b = text(args, 1);
  if (!a.ok || !b.ok) return {};
  const int order = a.chars.compare(b.chars);
  return order < 0 ? -1 : order > 0 ? 1 : 0;
}

// x.toFixed(digits).
Value fixed(HostContext&, std::span<const Value> args) {
  const std::optional<double> x = real(arg(args, 0));
  if (!x) return {};
  if (std::isnan(*x)) return "NaN";
  if (std::isinf(*x)) return *x > 0 ? "Infinity" : "-Infinity";
  char out[400];
  std::snprintf(out, sizeof out, "%.*f", static_cast<int>(std::clamp<std::int64_t>(index(args, 1, 0), 0, 20)), *x);
  return out;
}

// A number as the game's scripts hold it: an int when it is one.
Value number(double x) {
  if (x == std::trunc(x) && x >= -2147483648.0 && x <= 2147483647.0 && !(x == 0 && std::signbit(x)))
    return static_cast<std::int32_t>(x);
  return static_cast<float>(x);
}

std::string_view trim_ascii(std::string_view s) {
  while (!s.empty() && space(static_cast<unsigned char>(s.front()))) s.remove_prefix(1);
  while (!s.empty() && space(static_cast<unsigned char>(s.back()))) s.remove_suffix(1);
  return s;
}

// Number(s), parseFloat(s) and parseInt(s, radix); NaN for what is none.
Value to_number(HostContext&, std::span<const Value> args) {
  if (const std::optional<double> x = real(arg(args, 0))) return number(*x);
  if (const bool* b = arg(args, 0).boolean()) return *b ? 1 : 0;
  const std::string* s = arg(args, 0).text();
  if (s == nullptr) return 0;
  const std::string t(trim_ascii(*s));
  if (t.empty()) return 0;
  char* end = nullptr;
  const double x = std::strtod(t.c_str(), &end);
  if (end != t.c_str() + t.size() || (t.find_first_of("nN") != std::string::npos && !std::isinf(x)))
    return std::nanf("");
  return number(x);
}

Value parse_float(HostContext&, std::span<const Value> args) {
  const std::string* s = arg(args, 0).text();
  if (s == nullptr) {
    const std::optional<double> x = real(arg(args, 0));
    return x ? number(*x) : Value(std::nanf(""));
  }
  const std::string t(trim_ascii(*s));
  const std::size_t digit = t.find_first_not_of("+-");
  if (digit == std::string::npos || (t.compare(digit, 8, "Infinity") != 0 && t.find_first_of(".0123456789", digit) != digit))
    return std::nanf("");
  // strtod reads hexadecimal too, parseFloat does not.
  if (t.compare(digit, 2, "0x") == 0 || t.compare(digit, 2, "0X") == 0) return 0;
  char* end = nullptr;
  const double x = std::strtod(t.c_str(), &end);
  return end == t.c_str() ? Value(std::nanf("")) : number(x);
}

Value parse_int(HostContext&, std::span<const Value> args) {
  const std::string* s = arg(args, 0).text();
  if (s == nullptr) {
    const std::optional<double> x = real(arg(args, 0));
    return x ? number(std::trunc(*x)) : Value(std::nanf(""));
  }
  std::string_view t = trim_ascii(*s);
  bool negative = false;
  if (!t.empty() && (t.front() == '+' || t.front() == '-')) {
    negative = t.front() == '-';
    t.remove_prefix(1);
  }
  std::int64_t radix = index(args, 1, 10);
  if ((radix == 16 || index(args, 1, 0) == 0) && (t.starts_with("0x") || t.starts_with("0X"))) {
    t.remove_prefix(2);
    radix = 16;
  }
  if (radix == 0) radix = 10;
  if (radix < 2 || radix > 36) return std::nanf("");
  double x = 0;
  std::size_t n = 0;
  for (; n < t.size(); ++n) {
    const char c = t[n];
    const int digit = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'z' ? c - 'a' + 10 : c >= 'A' && c <= 'Z' ? c - 'A' + 10 : 99;
    if (digit >= radix) break;
    x = x * static_cast<double>(radix) + digit;
  }
  if (n == 0) return std::nanf("");
  return number(negative ? -x : x);
}

Value random(HostContext&, std::span<const Value>) {
  // Its own generator: the game's stays as it is.
  static std::mt19937 generator{std::random_device{}()};
  return std::uniform_real_distribution<float>(0.0f, 1.0f)(generator) * 0.99999994f;
}

Value atan2_of(HostContext&, std::span<const Value> args) {
  const std::optional<double> y = real(arg(args, 0)), x = real(arg(args, 1));
  if (!y || !x) return {};
  return static_cast<float>(std::atan2(*y, *x));
}

}  // namespace

void register_text_host() {
  host_register("text.length", &length);
  host_register("text.at", &at);
  host_register("text.charAt", &char_at);
  host_register("text.item", &item);
  host_register("text.charCodeAt", &code_at);
  host_register("text.slice", &slice);
  host_register("text.substring", &substring);
  host_register("text.substr", &substr);
  host_register("text.indexOf", &index_of);
  host_register("text.lastIndexOf", &last_index_of);
  host_register("text.includes", &includes);
  host_register("text.startsWith", &starts_with);
  host_register("text.endsWith", &ends_with);
  host_register("text.split", &split);
  host_register("text.replace", &replace);
  host_register("text.replaceAll", &replace_all);
  host_register("text.upper", &mapped<upper>);
  host_register("text.lower", &mapped<lower>);
  host_register("text.trim", &trimmed<true, true>);
  host_register("text.trimStart", &trimmed<true, false>);
  host_register("text.trimEnd", &trimmed<false, true>);
  host_register("text.padStart", &pad<true>);
  host_register("text.padEnd", &pad<false>);
  host_register("text.repeat", &repeat);
  host_register("text.compare", &compare);
  host_register("num.fixed", &fixed);
  host_register("num.from", &to_number);
  host_register("num.parseFloat", &parse_float);
  host_register("num.parseInt", &parse_int);
  host_register("math.random", &random);
  host_register("math.atan2", &atan2_of);
}

}  // namespace gt::mod
