// gtts:time: the checks of its timers, the clock of the PC, chance, and texts of times and money.
#include "core/core.hpp"
#include "mod/api/gtts_host.hpp"

#include <chrono>
#include <cstdio>
#include <ctime>
#include <random>

namespace gt::mod {

float since_frame();  // host_core.cpp: milliseconds of the running frame

namespace {

constexpr std::int32_t kLongest = 86'400'000, kTimers = 64;

// [ms, handler, again, the mod's timers]: the time to wait and the time of a round.
Value check(HostContext&, std::span<const Value> args) {
  const std::optional<float> ms = arg(args, 0).number();
  const bool* again = arg(args, 2).boolean();
  const std::int32_t* mine = arg(args, 3).integer();
  if (!ms || *ms < (again != nullptr && *again ? 1.0f : 0.0f) || *ms > static_cast<float>(kLongest))
    return failure("invalid_value", "ms must be a number of milliseconds up to a day, and at least 1 for every()");
  if (!callable(arg(args, 1))) return failure("invalid_handler", "the handler is no function");
  if (mine == nullptr || *mine >= kTimers) return failure("too_many", "at most 64 timers per mod");
  // The next frame takes off the whole of this one, with what was over of it before now.
  return success(Value::List{*ms + since_frame(), *ms});
}

Value clock(HostContext&, std::span<const Value>) {
  const std::time_t now = std::time(nullptr);
  std::tm t{};
#ifdef _WIN32
  localtime_s(&t, &now);
#else
  localtime_r(&now, &t);
#endif
  return success(Value::Map{{"year", t.tm_year + 1900}, {"month", t.tm_mon + 1}, {"day", t.tm_mday}, {"hour", t.tm_hour},
                            {"minute", t.tm_min}, {"second", t.tm_sec}, {"weekday", t.tm_wday}});
}

Value milliseconds(HostContext&, std::span<const Value>) {
  return static_cast<std::int32_t>(gt::core::virtual_time_us() / 1000u & 0x7fffffffu);
}

// One generator for each mod, the last for none: a mod that sets its seed gets the same numbers again, whatever
// others draw. The game's own chance is never touched.
std::mt19937& chance(int mod) {
  static std::mt19937 all[kMaxMods + 1];
  static const bool seeded = [] {
    std::random_device device;
    for (std::mt19937& one : all) one.seed(device());
    return true;
  }();
  (void)seeded;
  return all[mod < 0 ? kMaxMods : mod];
}

Value random(HostContext& c, std::span<const Value> args) {
  const std::int32_t *low = arg(args, 0).integer(), *high = arg(args, 1).integer();
  if (low == nullptr || high == nullptr) return 0;
  const auto [from, to] = std::minmax(*low, *high);
  // Written out: the library's distributions give other numbers on other systems.
  const std::uint64_t range = static_cast<std::uint64_t>(static_cast<std::int64_t>(to) - from) + 1;
  const std::uint64_t drawn = (static_cast<std::uint64_t>(chance(c.mod)()) * range) >> 32;
  return static_cast<std::int32_t>(from + static_cast<std::int64_t>(drawn));
}

Value seed(HostContext& c, std::span<const Value> args) {
  const std::int32_t* value = arg(args, 0).integer();
  if (value == nullptr) return failure("invalid_value", "seed must be a whole number");
  chance(c.mod).seed(static_cast<std::uint32_t>(*value));
  return success();
}

Value format(HostContext&, std::span<const Value> args) {
  const std::optional<float> number = arg(args, 0).number();
  const std::int32_t* whole = arg(args, 0).integer();
  const std::int32_t ms = whole != nullptr ? *whole : number && *number < 2e9f ? static_cast<std::int32_t>(*number) : -1;
  if (ms < 0) return "--'--.---";
  char text[32];
  std::snprintf(text, sizeof text, "%d'%02d.%03d", ms / 60000, ms / 1000 % 60, ms % 1000);
  return text;
}

Value credits(HostContext&, std::span<const Value> args) {
  const std::int32_t* amount = arg(args, 0).integer();
  if (amount == nullptr) return "Cr. -";
  std::string digits = std::to_string(*amount);
  for (std::size_t i = digits.size(); i > 3 && digits[i - 4] != '-'; i -= 3) digits.insert(i - 3, ",");
  return "Cr. " + digits;
}

}  // namespace

void register_time_host() {
  host_register("time.check", &check);
  host_register("time.clock", &clock);
  host_register("time.milliseconds", &milliseconds);
  host_register("time.random", &random);
  host_register("time.seed", &seed);
  host_register("time.format", &format);
  host_register("time.credits", &credits);
}

}  // namespace gt::mod
