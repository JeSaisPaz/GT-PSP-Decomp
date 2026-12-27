// Names of the new brands of mods in the program's maker and tuner lists.
#pragma once

#include <vector>

#include "mod/pc_natives.hpp"
#include "mod/tables/content.hpp"

namespace gt::mod {

void set_new_makers(std::vector<tables::NewMaker> makers);
// Once, after the game's own lists are set up (when it creates MSystemPatch).
void add_maker_names(gt::pc::Engine& engine);

}  // namespace gt::mod
