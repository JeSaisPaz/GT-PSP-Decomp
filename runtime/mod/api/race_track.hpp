// The game's side of a mod's track: its files at the time of day that was chosen, and the rules of track_rules.hpp.
#pragma once

#include <cstdint>
#include <string>

namespace gt::mod::race {

// The game reads crs/<file>x and so on for the course of row `row` from now on. False where there is no such course.
bool name_course(std::uint32_t row, const std::string& file);
void track_grid();                                              // the cars are put on the grid
void track_step(std::uint32_t session, std::uint32_t world, float step);  // and are about to move

}  // namespace gt::mod::race
