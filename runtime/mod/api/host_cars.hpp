// What gtts:cars needs from outside the game's script VM.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "mod/tables/content.hpp"

namespace gt::mod {

// The reader of the disc's files (base tables) and the brands mods added: the names of brands.
void set_car_host(std::function<bool(const std::string&, std::vector<std::uint8_t>*)> read,
                  std::vector<tables::NewMaker> makers);

}  // namespace gt::mod
