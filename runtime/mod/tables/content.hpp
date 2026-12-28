// gt.content.v1 patches (gtts:data addCar, addMaker, addToDealer): a mod's new cars and brands, turned into the game's
// tables at the start, against the player's own disc.
//
// A new car's number (its row in GENERIC_CAR and the 16 bits the save keeps) comes from its id alone, never from
// which mods are installed or in what order: 0x4000 + FNV-1a(id) % 0xBF00. Two cars with one number cannot both be
// there; the one whose id sorts later is left out and both are named. The save names a mod's cars by id and mod
// (garage_park.hpp), so a car is never taken for another.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include "mod/tables/garage_park.hpp"
#include "mod/tables/json.hpp"
#include "mod/tables/specdb.hpp"

namespace gt::mod::tables {

struct ContentOp {
  std::string mod_id;
  std::string kind;  // car | maker | dealer
  std::string id;
  std::vector<std::pair<std::string, Json>> fields;
  // A file of the mod's folder (a maker's logo).
  std::function<bool(const std::string&, std::vector<std::uint8_t>*)> read_asset;
};

struct Image {
  std::uint32_t width = 0, height = 0;
  std::vector<std::uint32_t> rgba;  // R in the low byte, top row first
};

struct NewMaker {
  std::string label;
  std::uint8_t id = 0;  // its number in the maker and tuner lists of the program
  std::string name;
};

struct Content {
  std::vector<gt::mod::ModCar> cars;
  std::vector<NewMaker> makers;
  std::vector<std::string> warnings;
};

struct ContentFiles {
  // The current bytes of a game file (patched, or the disc's); null when there is none.
  std::function<const std::vector<std::uint8_t>*(const std::string&)> read;
  std::function<void(const std::string&, std::vector<std::uint8_t>)> write;
  // How a warning names a game file: its path, and the mods it is from.
  std::function<std::string(const std::string&)> name;
  // A PNG file as pixels; false when it is no PNG.
  std::function<bool(const std::vector<std::uint8_t>&, Image*)> decode_png;
};

std::uint32_t mod_car_number(std::string_view id);

// Parse one patch group of format gt.content.v1.
bool parse_content_patch(const Json& group, std::vector<ContentOp>* out, std::vector<TableError>* errors);

// Makes the cars, makers and dealer entries of `ops` (load order; a later op of one id replaces an earlier one).
// What cannot be made is named in Content::warnings and left out.
Content apply_content(const std::vector<ContentOp>& ops, const SpecdbSchema& schema, const ContentFiles& files);

// An RT03 text file with `values` set in `group`. False when the file has no such group.
bool rt2_set(const std::vector<std::uint8_t>& file, std::string_view group,
             const std::vector<std::pair<std::string, std::string>>& values, std::vector<std::uint8_t>* out);
bool rt2_get(const std::vector<std::uint8_t>& file, std::string_view group, std::string_view key, std::string* value);

}  // namespace gt::mod::tables
