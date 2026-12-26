// Maps a compiled game image (gt_game_image.h) at its fixed addresses and connects it to this host.
#pragma once

#include "gt_game_image.h"

#include <filesystem>

namespace gt::native {

// Throws psprecomp::Error when the file is damaged or its addresses are taken. The image stays mapped until the
// process ends.
const GtGameImage &load_game_image(const std::filesystem::path &path);

// gt_game.bin in this program's folder, or an empty path when there is none.
std::filesystem::path game_image_beside_program();

} // namespace gt::native
