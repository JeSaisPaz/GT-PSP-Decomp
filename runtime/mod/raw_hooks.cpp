#include "mod/raw_hooks.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <utility>

namespace gt::mod {

// ---- RawGuestArena ---------------------------------------------------------

RawGuestArena::RawGuestArena(uint32_t base, uint32_t size, uint8_t fill)
    : base_(base), bytes_(static_cast<size_t>(size), fill) {}

bool RawGuestArena::in_bounds(uint32_t addr, uint32_t len) const {
  if (addr < base_) return false;
  const uint64_t off = static_cast<uint64_t>(addr) - base_;
  return off + len <= bytes_.size();
}

bool RawGuestArena::valid(uint32_t addr, uint32_t len) const { return in_bounds(addr, len); }

bool RawGuestArena::read_bytes(uint32_t addr, void* dst, uint32_t len) const {
  if (dst == nullptr || !in_bounds(addr, len)) return false;
  if (len != 0) std::memcpy(dst, bytes_.data() + (addr - base_), len);
  return true;
}

bool RawGuestArena::write_bytes(uint32_t addr, const void* src, uint32_t len) {
  if (src == nullptr || !in_bounds(addr, len)) return false;
  if (len != 0) std::memcpy(bytes_.data() + (addr - base_), src, len);
  return true;
}

// ---- context ---------------------------------------------------------------

bool RawHookContext::call_orig(RawCall& call, RawHookError* err) {
  if (!orig) {
    if (err) *err = RawHookError{"no_original", "replace hook has no original continuation"};
    return false;
  }
  orig_called = true;
  orig_result = orig(call, err);
  return orig_result;
}

// ---- type names ------------------------------------------------------------

bool parse_raw_arg_type(std::string_view text, RawArgType* out) {
  if (out == nullptr) return false;
  if (text == "void") { *out = RawArgType::Void; return true; }
  if (text == "nil") { *out = RawArgType::Nil; return true; }
  if (text == "int") { *out = RawArgType::Int; return true; }
  if (text == "uint") { *out = RawArgType::UInt; return true; }
  if (text == "long") { *out = RawArgType::Long; return true; }
  if (text == "ulong") { *out = RawArgType::ULong; return true; }
  if (text == "float") { *out = RawArgType::Float; return true; }
  if (text == "double") { *out = RawArgType::Double; return true; }
  if (text.rfind("GuestPtr<", 0) == 0 && text.back() == '>') { *out = RawArgType::GuestPtr; return true; }
  return false;
}

const char* raw_arg_type_name(RawArgType type) {
  switch (type) {
    case RawArgType::Void: return "void";
    case RawArgType::Nil: return "nil";
    case RawArgType::Int: return "int";
    case RawArgType::UInt: return "uint";
    case RawArgType::Long: return "long";
    case RawArgType::ULong: return "ulong";
    case RawArgType::Float: return "float";
    case RawArgType::Double: return "double";
    case RawArgType::GuestPtr: return "GuestPtr<void>";
  }
  return "int";
}

// ---- registry JSON scanner -------------------------------------------------

namespace {

void skip_ws(std::string_view s, size_t* p) {
  while (*p < s.size() && (s[*p] == ' ' || s[*p] == '\n' || s[*p] == '\r' || s[*p] == '\t')) ++*p;
}

bool parse_string(std::string_view s, size_t* p, std::string* out) {
  skip_ws(s, p);
  if (*p >= s.size() || s[*p] != '"') return false;
  ++*p;
  out->clear();
  while (*p < s.size()) {
    char c = s[(*p)++];
    if (c == '"') return true;
    if (c != '\\') {
      out->push_back(c);
      continue;
    }
    if (*p >= s.size()) return false;
    char e = s[*p++];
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
        if (*p + 4 > s.size()) return false;
        std::string hex(s.substr(*p, 4));
        *p += 4;
        unsigned code = static_cast<unsigned>(std::strtoul(hex.c_str(), nullptr, 16));
        if (code < 0x80) out->push_back(static_cast<char>(code));
        else out->push_back('?');
        break;
      }
      default: return false;
    }
  }
  return false;
}

bool parse_uint(std::string_view s, size_t* p, uint64_t* out) {
  skip_ws(s, p);
  size_t start = *p;
  uint64_t v = 0;
  while (*p < s.size() && std::isdigit(static_cast<unsigned char>(s[*p]))) {
    v = v * 10 + static_cast<uint64_t>(s[*p] - '0');
    ++*p;
  }
  if (*p == start) return false;
  *out = v;
  return true;
}

bool skip_value(std::string_view s, size_t* p) {
  skip_ws(s, p);
  if (*p >= s.size()) return false;
  char c = s[*p];
  if (c == '"') { std::string tmp; return parse_string(s, p, &tmp); }
  if (c == '{' || c == '[') {
    char open = c, close = c == '{' ? '}' : ']';
    int depth = 0;
    bool in_str = false, esc = false;
    while (*p < s.size()) {
      char x = s[(*p)++];
      if (in_str) {
        if (esc) esc = false;
        else if (x == '\\') esc = true;
        else if (x == '"') in_str = false;
        continue;
      }
      if (x == '"') in_str = true;
      else if (x == open) ++depth;
      else if (x == close) {
        if (--depth == 0) return true;
      }
    }
    return false;
  }
  while (*p < s.size() && s[*p] != ',' && s[*p] != '}' && s[*p] != ']' &&
         !std::isspace(static_cast<unsigned char>(s[*p]))) ++*p;
  return true;
}

bool parse_string_array(std::string_view s, size_t* p, std::vector<std::string>* out) {
  out->clear();
  skip_ws(s, p);
  if (*p >= s.size() || s[*p] != '[') return false;
  ++*p;
  for (;;) {
    skip_ws(s, p);
    if (*p < s.size() && s[*p] == ']') { ++*p; return true; }
    std::string item;
    if (!parse_string(s, p, &item)) return false;
    out->push_back(std::move(item));
    skip_ws(s, p);
    if (*p < s.size() && s[*p] == ',') { ++*p; continue; }
    if (*p < s.size() && s[*p] == ']') { ++*p; return true; }
    return false;
  }
}

bool parse_entry(std::string_view s, size_t* p, RawFunctionInfo* out) {
  skip_ws(s, p);
  if (*p >= s.size() || s[*p] != '{') return false;
  ++*p;
  *out = RawFunctionInfo{};
  for (;;) {
    skip_ws(s, p);
    if (*p < s.size() && s[*p] == '}') { ++*p; break; }
    std::string key;
    if (!parse_string(s, p, &key)) return false;
    skip_ws(s, p);
    if (*p >= s.size() || s[*p] != ':') return false;
    ++*p;
    skip_ws(s, p);
    if (key == "addr") {
      std::string addr;
      if (!parse_string(s, p, &addr)) return false;
      out->addr = static_cast<uint32_t>(std::strtoul(addr.c_str(), nullptr, 0));
    } else if (key == "size") {
      uint64_t v = 0;
      if (!parse_uint(s, p, &v)) return false;
      out->size = static_cast<uint32_t>(v);
    } else if (key == "name") {
      if (!parse_string(s, p, &out->name)) return false;
    } else if (key == "aliases") {
      if (!parse_string_array(s, p, &out->aliases)) return false;
    } else if (key == "source") {
      if (!parse_string(s, p, &out->source)) return false;
    } else if (key == "signature") {
      skip_ws(s, p);
      if (*p >= s.size() || s[*p] != '{') return false;
      ++*p;
      for (;;) {
        skip_ws(s, p);
        if (*p < s.size() && s[*p] == '}') { ++*p; break; }
        std::string skey;
        if (!parse_string(s, p, &skey)) return false;
        skip_ws(s, p);
        if (*p >= s.size() || s[*p] != ':') return false;
        ++*p;
        if (skey == "ret") {
          std::string ret;
          if (!parse_string(s, p, &ret)) return false;
          parse_raw_arg_type(ret, &out->signature.ret);
        } else if (skey == "args") {
          std::vector<std::string> args;
          if (!parse_string_array(s, p, &args)) return false;
          for (const auto& a : args) {
            RawArgType t = RawArgType::Int;
            if (parse_raw_arg_type(a, &t)) out->signature.args.push_back(t);
            else out->signature.args.push_back(RawArgType::Int);
          }
        } else if (!skip_value(s, p)) {
          return false;
        }
        skip_ws(s, p);
        if (*p < s.size() && s[*p] == ',') { ++*p; continue; }
        if (*p < s.size() && s[*p] == '}') { ++*p; break; }
        return false;
      }
    } else if (!skip_value(s, p)) {
      return false;
    }
    skip_ws(s, p);
    if (*p < s.size() && s[*p] == ',') { ++*p; continue; }
    if (*p < s.size() && s[*p] == '}') { ++*p; break; }
    return false;
  }
  out->hookable = out->size > 0 && !out->source.empty();
  return true;
}

}  // namespace

bool RawHookRegistry::load_file(const std::string& path, std::string* error) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    if (error) *error = "cannot open registry " + path;
    return false;
  }
  std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  return load_text(text, error);
}

bool RawHookRegistry::load_text(std::string_view json, std::string* error) {
  entries_.clear();
  by_text_.clear();
  by_addr_.clear();
  size_t pos = json.find("\"entries\"");
  if (pos == std::string_view::npos) {
    if (error) *error = "registry JSON has no entries array";
    return false;
  }
  pos = json.find('[', pos);
  if (pos == std::string_view::npos) {
    if (error) *error = "registry JSON entries is not an array";
    return false;
  }
  ++pos;
  for (;;) {
    skip_ws(json, &pos);
    if (pos >= json.size()) {
      if (error) *error = "unterminated registry entries array";
      return false;
    }
    if (json[pos] == ']') break;
    if (json[pos] == ',') { ++pos; continue; }
    RawFunctionInfo info;
    if (!parse_entry(json, &pos, &info)) {
      if (error) *error = "malformed registry function entry";
      return false;
    }
    entries_.push_back(std::make_unique<RawFunctionInfo>(std::move(info)));
  }
  rebuild_indexes();
  return true;
}

void RawHookRegistry::rebuild_indexes() {
  by_text_.clear();
  by_addr_.clear();
  for (size_t i = 0; i < entries_.size(); ++i) {
    const auto& e = *entries_[i];
    by_addr_[e.addr] = i;
    if (!e.name.empty()) by_text_[e.name] = i;
    for (const auto& a : e.aliases) if (!a.empty()) by_text_[a] = i;
  }
}

void RawHookRegistry::add(RawFunctionInfo info) {
  size_t idx = entries_.size();
  entries_.push_back(std::make_unique<RawFunctionInfo>(std::move(info)));
  const auto& e = *entries_.back();
  by_addr_[e.addr] = idx;
  if (!e.name.empty()) by_text_[e.name] = idx;
  for (const auto& a : e.aliases) if (!a.empty()) by_text_[a] = idx;
}

const RawFunctionInfo* RawHookRegistry::resolve(std::string_view name_or_addr) const {
  if (name_or_addr.empty()) return nullptr;
  if (name_or_addr.rfind("0x", 0) == 0 || name_or_addr.rfind("0X", 0) == 0) {
    char* end = nullptr;
    std::string tmp(name_or_addr);
    unsigned long v = std::strtoul(tmp.c_str(), &end, 16);
    if (end != tmp.c_str() && *end == '\0') return find_addr(static_cast<uint32_t>(v));
  }
  auto it = by_text_.find(std::string(name_or_addr));
  if (it != by_text_.end()) return entries_[it->second].get();
  // Allow module-qualified target forms by trying the last :: segment.
  size_t sep = name_or_addr.rfind("::");
  if (sep != std::string_view::npos) {
    it = by_text_.find(std::string(name_or_addr.substr(sep + 2)));
    if (it != by_text_.end()) return entries_[it->second].get();
  }
  return nullptr;
}

const RawFunctionInfo* RawHookRegistry::find_addr(uint32_t addr) const {
  auto it = by_addr_.find(addr);
  return it == by_addr_.end() ? nullptr : entries_[it->second].get();
}

bool RawHookRegistry::is_hookable(const RawFunctionInfo& info, std::string* reason) const {
  if (!info.hookable || info.size == 0) {
    if (reason) *reason = "function is not hookable (inlined/no entry)";
    return false;
  }
  if (info.source.empty()) {
    if (reason) *reason = "function has no source entry";
    return false;
  }
  return true;
}

// ---- dispatcher ------------------------------------------------------------

bool RawHookDispatcher::parse_mode(std::string_view mode, RawHookMode* out) {
  if (out == nullptr) return false;
  if (mode == "before") { *out = RawHookMode::Before; return true; }
  if (mode == "after") { *out = RawHookMode::After; return true; }
  if (mode == "replace") { *out = RawHookMode::Replace; return true; }
  return false;
}

const char* RawHookDispatcher::mode_name(RawHookMode mode) {
  switch (mode) {
    case RawHookMode::Before: return "before";
    case RawHookMode::After: return "after";
    case RawHookMode::Replace: return "replace";
  }
  return "before";
}

void RawHookDispatcher::clear_hooks() {
  hooks_.clear();
}

RawHookDispatcher::RegisterResult RawHookDispatcher::register_hook(
    const ProfileRawHook& hook, const std::string& mod_id, bool mod_unsafe, RawHookCallback callback) {
  RawHookMode mode;
  if (!parse_mode(hook.mode, &mode)) {
    return {false, "invalid_mode", "invalid raw hook mode: " + hook.mode};
  }
  return register_hook_name(hook.function, mode, mod_id, mod_unsafe, std::move(callback));
}

RawHookDispatcher::RegisterResult RawHookDispatcher::register_hook_name(
    std::string_view function_name, RawHookMode mode, const std::string& mod_id, bool mod_unsafe,
    RawHookCallback callback) {
  if (!callback) return {false, "invalid_handler", "raw hook handler is empty"};
  if (!mod_unsafe) {
    return {false, "unsafe_required", "raw hooks require unsafe = true for mod '" + mod_id + "'"};
  }
  if (registry_ == nullptr) return {false, "no_registry", "raw hook registry is not loaded"};
  const RawFunctionInfo* fn = registry_->resolve(function_name);
  if (fn == nullptr) return {false, "unknown_function", "unknown raw hook function: " + std::string(function_name)};
  std::string reason;
  if (!registry_->is_hookable(*fn, &reason)) return {false, "not_hookable", reason};
  HookEntry entry;
  entry.mod_id = mod_id;
  entry.mode = mode;
  entry.callback = std::move(callback);
  entry.sequence = next_sequence_++;
  hooks_[fn->addr].push_back(std::move(entry));
  return {true, "", ""};
}

bool RawHookDispatcher::has_hook(uint32_t addr) const {
  auto it = hooks_.find(addr);
  return it != hooks_.end() && !it->second.empty();
}

size_t RawHookDispatcher::hook_count(uint32_t addr) const {
  auto it = hooks_.find(addr);
  return it == hooks_.end() ? 0 : it->second.size();
}

namespace {
thread_local uint32_t g_raw_dispatch_depth = 0;
struct DepthGuard {
  uint32_t* depth;
  DepthGuard(uint32_t* d, uint32_t delta) : depth(d) { *depth += delta; }
  ~DepthGuard() { *depth -= 1; }
};
}  // namespace

bool RawHookDispatcher::dispatch_inner(uint32_t addr, RawCall* call, const OriginalFn& original,
                                       RawHookError* error) {
  if (call == nullptr) {
    if (error) *error = RawHookError{"bad_call", "null raw call"};
    return false;
  }
  call->function = addr;
  auto it = hooks_.find(addr);
  if (it == hooks_.end() || it->second.empty()) {
    return original ? original(*call, error) : true;
  }
  if (g_raw_dispatch_depth >= max_depth_) {
    RawHookError err{"recursion_limit", "raw hook recursion depth exceeded"};
    errors_.push_back(err);
    if (error) *error = err;
    return false;
  }
  DepthGuard depth_guard(&g_raw_dispatch_depth, 1);
  // Snapshot so hooks registered during a callback affect only later calls.
  const std::vector<HookEntry> entries = it->second;

  bool skip_original = false;
  for (const auto& entry : entries) {
    if (entry.mode != RawHookMode::Before) continue;
    RawHookContext ctx;
    ctx.mode = RawHookMode::Before;
    ctx.function = addr;
    ctx.memory = memory_;
    entry.callback(ctx, *call);
    if (ctx.failed) errors_.push_back(ctx.error);
    if (ctx.has_return) {
      call->ret = ctx.return_value;
      call->has_ret = true;
    }
    if (ctx.skip_original) skip_original = true;
  }

  if (!skip_original) {
    OriginalFn chain = original;
    for (auto rit = entries.rbegin(); rit != entries.rend(); ++rit) {
      if (rit->mode != RawHookMode::Replace) continue;
      const RawHookCallback cb = rit->callback;
      OriginalFn next = chain;
      chain = [cb, next, addr, this](RawCall& c, RawHookError* e) -> bool {
        RawHookContext ctx;
        ctx.mode = RawHookMode::Replace;
        ctx.function = addr;
        ctx.memory = memory_;
        ctx.orig = [&](RawCall& inner, RawHookError* inner_err) {
          ctx.orig_called = true;
          ctx.orig_result = next(inner, inner_err);
          return ctx.orig_result;
        };
        const bool prior_has_ret = c.has_ret;
        cb(ctx, c);
        if (ctx.failed) {
          if (e) *e = ctx.error;
          errors_.push_back(ctx.error);
          return false;
        }
        if (ctx.has_return) {
          c.ret = ctx.return_value;
          c.has_ret = true;
          return true;
        }
        if (ctx.orig_called) return ctx.orig_result;
        if (c.has_ret && !prior_has_ret) return true;
        return next(c, e);
      };
    }
    if (chain) {
      if (!chain(*call, error)) return false;
    }
  }

  for (const auto& entry : entries) {
    if (entry.mode != RawHookMode::After) continue;
    RawHookContext ctx;
    ctx.mode = RawHookMode::After;
    ctx.function = addr;
    ctx.memory = memory_;
    entry.callback(ctx, *call);
    if (ctx.failed) errors_.push_back(ctx.error);
    if (ctx.has_return) {
      call->ret = ctx.return_value;
      call->has_ret = true;
    }
  }
  return true;
}

bool RawHookDispatcher::invoke(uint32_t addr, RawCall* call, const OriginalFn& original,
                               RawHookError* error) {
  ++invocations_;
  if (!enabled_ || !has_hook(addr)) {
    if (original) return original(*call, error);
    return true;
  }
  return dispatch_inner(addr, call, original, error);
}

bool RawHookDispatcher::invoke_name(std::string_view name_or_addr, RawCall* call,
                                    const OriginalFn& original, RawHookError* error) {
  if (registry_ == nullptr) {
    if (error) *error = RawHookError{"no_registry", "raw hook registry is not loaded"};
    return false;
  }
  const RawFunctionInfo* fn = registry_->resolve(name_or_addr);
  if (fn == nullptr) {
    if (error) *error = RawHookError{"unknown_function", "unknown function: " + std::string(name_or_addr)};
    return false;
  }
  return invoke(fn->addr, call, original, error);
}

}  // namespace gt::mod
