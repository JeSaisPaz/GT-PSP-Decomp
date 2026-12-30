// The player's saved course choices (chosen course, arcade course, favourites, diary of course runs): a choice that names
// a track which is not there is replaced by the first course of the game before the game uses it, and the name is kept
// with the career in the mods' save store (save_store.hpp, kCareer) so that it comes back with its track.
#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>

namespace gt::mod::tables {

struct ParkStore {
  std::function<std::optional<std::string>(const std::string&)> get;
  std::function<void(const std::string&, const std::string&)> set;
  std::function<void(const std::string&)> erase;
};

// What has to stand in the saved `place` instead of `now`: `fallback` while `now` is not installed, the name kept aside
// once it is installed again and the place still holds the fallback. "" when `now` stays. A `now` of "" names nothing
// that could be kept.
std::string mend_course(const ParkStore& store, const std::string& place, const std::string& now,
                        const std::function<bool(const std::string&)>& installed, const std::string& fallback);

// The same for the run in the diary's place `slot`, told from a later one in the same place by its day: the row to have.
std::uint32_t mend_run(const ParkStore& store, int slot, std::uint32_t day, std::uint32_t row,
                       const std::function<bool(std::uint32_t)>& installed, std::uint32_t fallback);

}  // namespace gt::mod::tables
