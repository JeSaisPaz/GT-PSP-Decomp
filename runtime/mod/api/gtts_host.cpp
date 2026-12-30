#include "mod/api/gtts_host.hpp"

#include "mod/script_values.hpp"

#include <charconv>
#include <cmath>
#include <cstdio>
#include <exception>
#include <functional>
#include <map>

namespace gt::mod {
namespace {

const Value kNil;
HostContext g_context;
std::map<std::string, HostFunction, std::less<>>& functions() {
  static std::map<std::string, HostFunction, std::less<>> all;
  return all;
}

std::vector<std::pair<int, std::unique_ptr<RaceScope>>> g_scopes;
std::vector<void (*)(int)> g_on_stop;
std::uint32_t g_own_bits[2] = {};  // when no guard runs
std::uint32_t* g_off = g_own_bits;
std::vector<int> g_just_stopped;

std::uint32_t& word(int mod) { return g_off[mod >> 5 & 1]; }
constexpr std::uint32_t bit(int mod) { return 1u << (mod & 31); }

}  // namespace

std::optional<float> Value::number() const {
  if (const std::int32_t* i = integer()) return static_cast<float>(*i);
  if (const float* f = std::get_if<float>(&v); f != nullptr && std::isfinite(*f)) return *f;
  return std::nullopt;
}

const Value& Value::operator[](std::string_view key) const {
  if (const Map* m = map())
    for (const auto& [name, value] : *m)
      if (name == key) return value;
  return kNil;
}

const Value& arg(std::span<const Value> args, std::size_t i) { return i < args.size() ? args[i] : kNil; }

HostContext& context() { return g_context; }  // host_core.cpp keeps it
const HostContext& host_context() { return g_context; }

int acting(const HostContext& c, const Value& named) {
  const std::int32_t* mod = named.integer();
  return c.framed || mod == nullptr ? c.mod : *mod;
}

void host_register(std::string_view name, HostFunction function) { functions()[std::string(name)] = function; }

Value success(Value value) { return Value::Map{{"ok", true}, {"value", std::move(value)}}; }
Value failure(std::string_view code, std::string_view message) {
  return Value::Map{{"ok", false}, {"code", code}, {"message", message}};
}

void race_scope(int mod, std::unique_ptr<RaceScope> scope) { g_scopes.emplace_back(mod, std::move(scope)); }

static void restore(const std::function<bool(int)>& of) {
  for (std::size_t i = g_scopes.size(); i-- > 0;) {
    if (!of(g_scopes[i].first)) continue;
    const std::unique_ptr<RaceScope> scope = std::move(g_scopes[i].second);
    g_scopes.erase(g_scopes.begin() + static_cast<std::ptrdiff_t>(i));
    scope->restore();
  }
}
void leave_race() {
  restore([](int) { return true; });
}

void host_on_stop(void (*stopped)(int)) { g_on_stop.push_back(stopped); }

std::vector<HostMod>& host_mods() {
  static std::vector<HostMod> mods;
  return mods;
}
std::vector<int>& script_slots() {
  static std::vector<int> slots;
  return slots;
}
std::vector<std::string>& untold_stops() {
  static std::vector<std::string> names;
  return names;
}

void host_off_bits(std::uint32_t* bits) { g_off = bits; }
bool mod_stopped(int mod) { return mod >= 0 && (word(mod) & bit(mod)) != 0; }

const std::string& mod_fault(int mod) {
  static const std::string none;
  return mod >= 0 && static_cast<std::size_t>(mod) < host_mods().size() ? host_mods()[static_cast<std::size_t>(mod)].fault : none;
}

void mod_failed(int mod, std::string words) {
  if (mod < 0 || static_cast<std::size_t>(mod) >= host_mods().size()) return;
  host_mods()[static_cast<std::size_t>(mod)].fault = std::move(words);
  untold_stops().push_back(host_mods()[static_cast<std::size_t>(mod)].name);
  g_just_stopped.push_back(mod);
}

void stop_mod(int mod, std::string_view words) {
  if (mod < 0 || static_cast<std::size_t>(mod) >= host_mods().size() || mod_stopped(mod)) return;
  word(mod) |= bit(mod);
  std::fprintf(stderr, "[mods] %s: %.*s. The mod is off until the next start.\n",
               host_mods()[static_cast<std::size_t>(mod)].id.c_str(), static_cast<int>(words.size()), words.data());
  mod_failed(mod, std::string(words));
}

void unload_mod(int mod) {
  if (mod < 0 || static_cast<std::size_t>(mod) >= host_mods().size()) return;
  word(mod) |= bit(mod);
  g_just_stopped.push_back(mod);
}

void mod_back(int mod) {
  if (mod < 0 || static_cast<std::size_t>(mod) >= host_mods().size()) return;
  HostMod& known = host_mods()[static_cast<std::size_t>(mod)];
  word(mod) &= ~bit(mod);
  known.fault.clear();
  std::erase(untold_stops(), known.name);
}

// What a stopped mod changed is put back once no script call is in the way (host_core.cpp, each frame).
std::vector<int> settle_stops() {
  std::vector<int> mods = std::exchange(g_just_stopped, {});
  for (const int mod : mods) {
    restore([mod](int of) { return of == mod; });
    for (const auto stopped : g_on_stop) stopped(mod);
  }
  return mods;
}

void host_invoke(gt::pc::Engine& e, std::uint32_t out, std::uint32_t argc, std::uint32_t argv) {
  const auto name = argc >= 1 ? gt::pc::string_arg(e, e.load32(argv), 64) : std::nullopt;
  const char* wrong = nullptr;
  HostFunction function = nullptr;
  Value::List args;
  if (name)
    if (const auto it = functions().find(*name); it != functions().end()) function = it->second;
  if (function == nullptr) {
    wrong = "there is no such function";
  } else if (argc >= 2) {
    args = gt::pc::read_args(e, e.load32(argv + 4));
  }
  if (wrong == nullptr) {
    g_context.engine = &e;
    const int mod = gt::pc::running_mod(e);
    g_context.framed = mod >= 0;
    g_context.mod = mod >= 0 ? mod : g_context.told;
    try {
      g_context.again = nullptr;
      Value answer = function(g_context, args);
      if (g_context.again != nullptr) gt::pc::give_again(e, out, std::move(answer), *g_context.again);
      else gt::pc::give_value(e, out, answer);
      g_context.engine = nullptr;
      return;
    } catch (const std::exception& error) {
      wrong = "it failed";
      std::fprintf(stderr, "[mods] host call: %s\n", error.what());
    }
    g_context.engine = nullptr;
  }
  const auto mod = static_cast<std::size_t>(g_context.mod);
  std::fprintf(stderr, "[mods] %s: host call %s: %s\n", mod < host_mods().size() ? host_mods()[mod].id.c_str() : "gtts",
               name ? name->c_str() : "without a name", wrong);
}

}  // namespace gt::mod
