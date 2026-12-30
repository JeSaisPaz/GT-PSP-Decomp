#include "mod/tables/course_park.hpp"

namespace gt::mod::tables {

std::string mend_course(const ParkStore& store, const std::string& place, const std::string& now,
                        const std::function<bool(const std::string&)>& installed, const std::string& fallback) {
  const std::optional<std::string> kept = store.get(place);
  if (!installed(now)) {
    if (!now.empty()) store.set(place, now);
    return fallback;
  }
  if (!kept || (now == fallback && !installed(*kept))) return "";
  store.erase(place);  // it is back, or the player has chosen another course since
  return now == fallback ? *kept : "";
}

std::uint32_t mend_run(const ParkStore& store, int slot, std::uint32_t day, std::uint32_t row,
                       const std::function<bool(std::uint32_t)>& installed, std::uint32_t fallback) {
  const std::string place = "run." + std::to_string(slot), dated = std::to_string(day) + " ";
  if (const auto kept = store.get(place); kept && !kept->starts_with(dated)) store.erase(place);
  const auto row_of = [&](const std::string& run) { return static_cast<std::uint32_t>(std::stoul(run.substr(dated.size()))); };
  const std::string run = mend_course(store, place, dated + std::to_string(row),
                                      [&](const std::string& r) { return installed(row_of(r)); }, dated + std::to_string(fallback));
  return run.empty() ? row : row_of(run);
}

}  // namespace gt::mod::tables
