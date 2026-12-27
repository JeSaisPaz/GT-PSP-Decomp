// The menu project a page of a mod is drawn with (projects/gt5m/gtmod): the port's own layout and script, and for its
// pictures those of the game's menus, taken from the player's disc at the start.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "vfs/vfs.hpp"

namespace gt::mod {

using ReadVolume = std::function<bool(const std::string& path, std::vector<std::uint8_t>* out)>;

// Adds the project's files. False when a picture of the game is missing; then no page can be opened.
bool add_page_files(const ReadVolume& read, std::vector<gt::vfs::Vfs::ModOverride>& files);
bool pages_ready();

}  // namespace gt::mod
