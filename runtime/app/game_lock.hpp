// The lock of a running game, on `<data folder>/logs/lock` (rust/launcher/src/lock.rs).
#pragma once

#include <filesystem>

namespace gt::app {

// The launcher holds the lock while it waits for the game. Should it end first, the game takes the lock over and
// keeps it to its own end, so that no second game and no save import runs beside it. Without the file: nothing.
void hold_game_lock(const std::filesystem::path &file);

}  // namespace gt::app
