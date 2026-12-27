// What gtts:physics, gtts:camera and gtts:scene share: all of it ends with the race screen or with its mod.
#pragma once

#include "mod/api/gtts_host.hpp"

#include <initializer_list>
#include <string_view>

namespace gt::mod {

// Before a mod changes something of the race: its end puts everything back.
void watch_race();
// Tells the log that `mod` has taken over `what` from the mods of `from`, a bit each.
void took_over(int mod, std::uint32_t from, std::string_view what);
Value invalid(std::string_view field, std::string_view words);
// Refuses the fields of `change` that are not among `names`: a slip of the pen would do nothing and say nothing.
Value only(const Value& change, std::initializer_list<std::string_view> names);
// A mod puts the car `car` (0 the player's) so many metres after the line, below 0 before it.
void car_placed(int car, float distance);

}  // namespace gt::mod
