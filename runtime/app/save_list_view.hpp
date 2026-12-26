// What the host draws over a picture of the game, with the game's fonts: the save list screen
// (hle/savedata_list.hpp) in the look of the game's own dialogs (dimmed background, its green and red buttons with
// a balloon on the focused one), and a notice of the port's own. MIT.
#pragma once

#include "hle/savedata_list.hpp"

#include <cstdint>

namespace gt::app {

// rgba: the frame at any size (480x272 times something), R in the low byte; stays opaque.
void draw_save_list(const gt::hle::savedata::SaveList &list, std::uint32_t *rgba, std::uint32_t width,
                    std::uint32_t height);

// Says across the bottom of the picture that this is the original one because no suitable graphics driver was
// found. language: the PSP system language (2 French, 3 Spanish, else English).
void draw_original_notice(std::uint32_t language, std::uint32_t *rgba, std::uint32_t width, std::uint32_t height);

}  // namespace gt::app
