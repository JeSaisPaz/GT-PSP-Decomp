// The library's own needs: whose code runs, frames, the end of a race, what mods there are, JSON, clock and chance.
#include "core/core.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/pc_natives.hpp"
#include "mod/profile.hpp"
#include "mod/save_store.hpp"
#include "mod/script_mods.hpp"
#include "mod/script_values.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <ctime>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>

#include <intrin.h>
#endif

#ifndef GT_BEYOND_VERSION  // CMake and build_gt.sh take it from rust/Cargo.toml
#define GT_BEYOND_VERSION "0.0.0"
#endif

namespace gt::mod {

HostContext& context();  // gtts_host.cpp
void sample_input();    // host_input.cpp

namespace {

// The work of this thread so far, and how many ns one of its units is: other programs on a busy PC do not count
// against a mod. Windows tells it in cycles of the time stamp counter, whose pace the time since the start tells.
#ifdef _WIN32
std::int64_t worked() {
  ULONG64 cycles = 0;
  QueryThreadCycleTime(GetCurrentThread(), &cycles);
  return static_cast<std::int64_t>(cycles);
}
double unit() {
  using Clock = std::chrono::steady_clock;
  static const Clock::time_point start = Clock::now();
  static const std::uint64_t first = __rdtsc();
  const double passed = std::chrono::duration<double, std::nano>(Clock::now() - start).count();
  return passed / static_cast<double>(__rdtsc() - first + 1);
}
#else
std::int64_t worked() {
  timespec t{};
  clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t);
  return t.tv_sec * std::int64_t{1'000'000'000} + t.tv_nsec;
}
double unit() { return 1; }
#endif

// A mod's functions may take 2 ms of a frame. One that takes more for a second is switched off; a single long
// frame counts as ten budgets at most.
constexpr std::int64_t kBudget = 2'000'000, kMost = 10 * kBudget;
constexpr std::uint64_t kSecond = 1'000'000;
constexpr int kLeastFrames = 15;
std::int64_t g_used[kMaxMods] = {}, g_over[kMaxMods] = {};
int g_frames = 0;
std::uint64_t g_window = 0, g_last = 0;
std::int64_t g_since = 0;
int g_pays = -1;  // the mod the time counts for since then

// [mod]: its code runs from here on; -1 for none. Whether it may. What a mod's function sets off, the functions of other
// mods among it, counts for that mod: none can put its time on another.
Value own(HostContext& c, std::span<const Value> args) {
  const std::int64_t now = worked();
  if (g_pays >= 0) g_used[g_pays] += now - g_since;
  g_since = now;
  const std::int32_t* mod = arg(args, 0).integer();
  c.told = mod != nullptr && *mod >= 0 && *mod < kMaxMods ? *mod : -1;
  g_pays = c.framed ? c.mod : c.told;
  return !mod_stopped(c.told);
}

// The mod whose code is running, -1 for none.
Value running(HostContext& c, std::span<const Value>) { return c.mod; }

// [place]: the game is in the menus (0), a race (1) or a replay (2) from here on.
Value place(HostContext& c, std::span<const Value> args) {
  const std::int32_t* place = arg(args, 0).integer();
  c.place = place != nullptr && *place == 1 ? Place::Race : place != nullptr && *place == 2 ? Place::Replay : Place::Menu;
  return {};
}

std::vector<int> g_ended;  // mods whose end the scripts have not been told

// The mods that were stopped since the last call.
Value ended(HostContext&, std::span<const Value>) {
  const std::vector<int> mods = std::exchange(g_ended, {});
  return Value::List(mods.begin(), mods.end());
}

// The mod the test connection reads again, to run now that the old one is cleared away: [mod, slot...] or [].
Value reload(HostContext&, std::span<const Value>) {
  const std::vector<int> again = take_reload();
  return Value::List(again.begin(), again.end());
}

// [mod]: it has run.
Value reloaded(HostContext&, std::span<const Value> args) {
  if (const std::int32_t* mod = arg(args, 0).integer()) reload_done(*mod);
  return {};
}

// A frame begins; its length in ms, below zero by one more when core.ended has something to tell.
Value frame(HostContext& c, std::span<const Value>) {
  for (const int mod : settle_stops()) g_ended.push_back(mod);
  ++c.frame;
  sample_input();
  const std::uint64_t now = gt::core::virtual_time_us();
  const std::uint64_t delta = g_last == 0 ? 0 : now - g_last;
  g_last = now;
  const double ns = unit();
  for (int i = 0; i < kMaxMods; ++i) g_over[i] += std::min(static_cast<std::int64_t>(static_cast<double>(std::exchange(g_used[i], 0)) * ns), kMost);
  if (++g_frames >= kLeastFrames && now - g_window >= kSecond) {
    for (int i = 0; i < kMaxMods; ++i) {
      const std::int64_t used = std::exchange(g_over[i], 0) / g_frames;
      if (used <= kBudget || (static_cast<std::size_t>(i) < host_mods().size() && host_mods()[static_cast<std::size_t>(i)].part)) continue;
      char words[96];
      std::snprintf(words, sizeof words, "its functions take %.1f ms of every frame, and may take 2",
                    static_cast<double>(used) / 1e6);
      stop_mod(i, words);
    }
    g_frames = 0;
    g_window = now;
  }
  const float ms = static_cast<float>(delta) / 1000.0f;
  return g_ended.empty() ? ms : -1.0f - ms;
}

std::size_t parts() {
  return static_cast<std::size_t>(std::count_if(host_mods().begin(), host_mods().end(), [](const HostMod& m) { return m.part; }));
}

// How many mods there can be: their numbers are below it.
Value most(HostContext&, std::span<const Value>) { return kMaxMods; }

Value slots(HostContext&, std::span<const Value>) { return static_cast<std::int32_t>(script_slots().size()); }

constexpr const char* kWake = "wake";

// [i]: the i-th script of the library, nil past the last.
Value library(HostContext&, std::span<const Value> args) {
  const std::int32_t* i = arg(args, 0).integer();
  const char* name = i != nullptr && *i >= 0 ? library_script(static_cast<std::size_t>(*i)) : nullptr;
  return name != nullptr ? Value(std::string("/scripts/gtmod/") + name) : Value();
}

Value mod_of(HostContext&, std::span<const Value> args) {
  const std::int32_t* slot = arg(args, 0).integer();
  if (slot == nullptr || *slot < 0 || static_cast<std::size_t>(*slot) >= script_slots().size()) return -1;
  return script_slots()[static_cast<std::size_t>(*slot)];
}

// [mod, name]: whether that mod ships the picture.
Value picture(HostContext&, std::span<const Value> args) {
  const std::int32_t* mod = arg(args, 0).integer();
  const std::string* name = arg(args, 1).text();
  if (mod == nullptr || name == nullptr || *mod < 0 || static_cast<std::size_t>(*mod) >= host_mods().size()) return false;
  const std::vector<std::string>& all = host_mods()[static_cast<std::size_t>(*mod)].pictures;
  return std::find(all.begin(), all.end(), *name) != all.end();
}

Value race_left(HostContext&, std::span<const Value>) {
  leave_race();
  return {};
}

std::string id_of(int mod) {
  return mod >= 0 && static_cast<std::size_t>(mod) < host_mods().size() ? host_mods()[static_cast<std::size_t>(mod)].id : "";
}

// [on]: whether the running part of the game is to be there from the next start of the game on.
Value wake(HostContext& c, std::span<const Value> args) {
  const bool* on = arg(args, 0).boolean();
  if (on == nullptr || id_of(c.mod).empty()) return false;
  auto& store = gt::save::mod_store();
  return *on ? store.set(id_of(c.mod), kWake, "true") : (store.erase(id_of(c.mod), kWake), true);
}

}  // namespace

bool g_wake_parts = false;

bool scripts_awake() {
  static const bool early = [] {
    if (g_wake_parts || script_slots().size() > parts()) return true;
    return std::any_of(host_mods().begin(), host_mods().end(),
                       [](const HostMod& m) { return gt::save::mod_store().get(m.id, kWake) != nullptr; });
  }();
  return early;
}

float since_frame() { return g_last == 0 ? 0.0f : static_cast<float>(gt::core::virtual_time_us() - g_last) / 1000.0f; }

bool callable(const Value& value) {
  const GameObject* object = value.object();
  if (object == nullptr) return false;
  const std::uint32_t kind = context().engine->load32(object->address);
  return kind == gt::pc::kFunctionVtbl || kind == gt::pc::kMethodVtbl;
}

namespace {

// [value]: the library asks before it keeps a handler, as calling anything else later fails outside the mod's own call.
Value can_call(HostContext&, std::span<const Value> args) { return callable(arg(args, 0)); }

// [text, words before it]: a line of the running mod for the log.
Value log(HostContext& c, std::span<const Value> args) {
  std::string error;
  const std::string* text = arg(args, 0).text();
  const std::string line = text != nullptr ? *text : json_write(arg(args, 0), error).value_or("(an object)");
  const std::string* before = arg(args, 1).text();
  std::fprintf(stderr, "[mods] %s: %s%.*s\n", id_of(c.mod).c_str(), before != nullptr ? before->c_str() : "",
               static_cast<int>(std::min(line.size(), std::size_t{2000})), line.c_str());
  return {};
}

Value about(const HostMod& mod) { return Value::Map{{"id", mod.id}, {"name", mod.name}, {"version", mod.version}}; }

Value mods(HostContext&, std::span<const Value>) {
  Value::List list;
  for (std::size_t i = 0; i < host_mods().size(); ++i)
    if (!host_mods()[i].part && !mod_stopped(static_cast<int>(i))) list.push_back(about(host_mods()[i]));
  return success(std::move(list));
}

Value info(HostContext& c, std::span<const Value>) {
  if (id_of(c.mod).empty()) return failure("unavailable", "no mod is running");
  Value::Map map = *about(host_mods()[static_cast<std::size_t>(c.mod)]).map();
  map.emplace_back("apiVersion", Profile::kApiVersion);
  map.emplace_back("gameVersion", GT_BEYOND_VERSION);
  return success(std::move(map));
}

// [to, name, data, waiting]: who gets the message, and from whom.
Value send(HostContext& c, std::span<const Value> args) {
  const std::string *to = arg(args, 0).text(), *name = arg(args, 1).text(), *data = arg(args, 2).text();
  const std::int32_t* waiting = arg(args, 3).integer();
  if (to == nullptr || name == nullptr || data == nullptr)
    return failure("invalid_value", "modId, name and data must be texts");
  if (name->empty() || name->size() > 64 || data->size() > 65536)
    return failure("invalid_value", "a name has 1 to 64 bytes, data at most 65536");
  if (waiting == nullptr || *waiting >= 256) return failure("too_many", "at most 256 messages per frame");
  Value::List receivers;
  for (std::size_t i = 0; i < host_mods().size(); ++i) {
    const int mod = static_cast<int>(i);
    if (!mod_stopped(mod) && !host_mods()[i].part && (*to == "*" ? mod != c.mod : host_mods()[i].id == *to)) receivers.push_back(mod);
  }
  if (receivers.empty() && *to != "*") return failure("unknown_mod", "no mod " + *to + " is running");
  return success(Value::Map{{"to", std::move(receivers)}, {"from", id_of(c.mod)}});
}

Value parse(HostContext&, std::span<const Value> args) {
  const std::string* text = arg(args, 0).text();
  if (text == nullptr) return failure("invalid_value", "text: a text is needed");
  std::string error;
  auto value = json_parse(*text, error);
  return value ? success(std::move(*value)) : failure("invalid_json", error);
}

Value stringify(HostContext&, std::span<const Value> args) {
  std::string error;
  auto text = json_write(arg(args, 0), error);
  return text ? success(std::move(*text)) : failure("invalid_value", error);
}

}  // namespace

void register_core_host() {
  host_register("core.own", &own);
  host_register("core.mod", &running);
  host_register("core.place", &place);
  host_register("core.ended", &ended);
  host_register("core.reload", &reload);
  host_register("core.reloaded", &reloaded);
  host_register("core.frame", &frame);
  host_register("core.most", &most);
  host_register("core.slots", &slots);
  host_register("core.wake", &wake);
  host_register("core.library", &library);
  host_register("core.mod_of", &mod_of);
  host_register("core.picture", &picture);
  host_register("core.race_left", &race_left);
  host_register("core.callable", &can_call);
  host_register("core.log", &log);
  host_register("mods.list", &mods);
  host_register("mods.info", &info);
  host_register("mods.send", &send);
  host_register("json.parse", &parse);
  host_register("json.stringify", &stringify);
}

#define HOST_MODULE(area) void register_##area##_host();
#include "mod/api/host_modules.inc"
#undef HOST_MODULE

void register_host_functions() {
#define HOST_MODULE(area) register_##area##_host();
#include "mod/api/host_modules.inc"
#undef HOST_MODULE
}

}  // namespace gt::mod
