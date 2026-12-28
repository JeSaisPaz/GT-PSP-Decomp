// The engines mods give to cars, in the running game (gtts:data addCar and setCarModel, `engine`).
//
// Every picture 0x0011170c works out how each car sounds: an engine and an exhaust, each a source in the world with a
// place, a loudness and an engine speed, which the game's sound library turns into voices of the PSP's mixer. For a car
// with own recordings those two play a silent loop (tables/engine_files.hpp), and our mixer puts the recordings into
// their voices (hle/sas.hpp). So distance, direction, the camera, pause, replay, the player's volume, echo and the change
// of pitch as cars go by stay the game's.
#pragma once

#include <cstdint>
#include <vector>

#include "mod/tables/engine_files.hpp"

namespace gt::mod {

// The engines the merged tables name. At the start of the game.
void set_engines(std::vector<tables::Engine> engines);
// The game has worked out how a car sounds: `sound` its CarSound.
void car_sound(std::uint32_t sound, int gear);

}  // namespace gt::mod
