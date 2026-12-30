// gt.content.v1 patches (gtts:data addCar, setCarModel, addMaker, addToDealer): a mod's new cars and brands, and what it
// changes on the game's cars, turned into the game's tables at the start, against the player's own disc. A new car is like
// one of the game's or, as "<mod id>:<car id>", like one of another mod, with what that mod gives it at this start.
//
// A new car's number (its row in GENERIC_CAR and the 16 bits the save keeps) comes from its id alone, never from
// which mods are installed or in what order: 0x4000 + FNV-1a(id) % 0xBF00. Where two ids give one number, the launcher
// gives the newer car a free one for good (rust/gtcore car_numbers.rs); without it the one whose id sorts later is left
// out and both are named. Of two mods with a car of one id, the second in load order is refused. The save names a mod's
// cars by id and mod (garage_park.hpp), so a car is never taken for another, whatever its number.
//
// Many mods may define one new brand: the first in load order gives its name, country and logo, the others' cars and
// dealer entries join it. A car parameter has a field for the brand's number (its tuner id), saved with it, so the number
// comes from the id too: 128 + FNV-1a(id) % 128, moved like a car's where two clash (without the launcher: to the next
// free one). Up to 0.3.2 it was the brand's place among the new ones; a save of then (dealer, favourites) holds 0 there
// and needs nothing done.
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "mod/tables/engine_files.hpp"
#include "mod/tables/garage_park.hpp"
#include "mod/tables/json.hpp"
#include "mod/tables/specdb.hpp"

namespace gt::mod::tables {

struct ContentOp {
  std::string mod_id;
  std::string kind;  // car | model (a car of the game, changed) | maker | dealer
  std::string id;
  std::vector<std::pair<std::string, Json>> fields;
  // A file of the mod's folder (a maker's logo).
  std::function<bool(const std::string&, std::vector<std::uint8_t>*)> read_asset;
  // The folder of the car the launcher painted for a livery of the mod, "" when there is none.
  std::function<std::filesystem::path(const std::string&)> made_car;
};

// A model or picture made:<livery> is not the mod's file but one the launcher painted (rust/launcher liveries.rs).
inline constexpr std::string_view kMade = "made:";

struct Image {
  std::uint32_t width = 0, height = 0;
  std::vector<std::uint32_t> rgba;  // R in the low byte, top row first
};

struct NewMaker {
  std::string label;
  std::uint8_t id = 0;  // its number in the maker and tuner lists of the program
  std::string name;
};

// The pictures of a new car in the game's lists, car/thumbnail/<label>.NN and car/thumbnail_L/<label>.NN
// (mod/pictures.hpp add_car_pictures). `like`: a car of the game.
struct CarPictures {
  std::string mod, label, like;
  // Of each of its own colours the PNG file of the mod, "" for the picture of `like`. Empty: it has the colours of
  // `like`, and their pictures.
  std::vector<std::string> colours;
  std::function<bool(const std::string&, std::vector<std::uint8_t>*)> read_asset;
};

// A car, new or the game's, with a model of its own. `names`: what its rows of VARIATION call its files now, a name no
// other car has, and the name of the game's files that stand for all the model does not have.
struct CarModelFile {
  std::string mod, label, file;  // `file`: cars/<name>.gtcar in the mod's folder
  std::vector<std::pair<std::string, std::string>> names;
  std::filesystem::path made;  // the file itself, for one the launcher painted
};

inline constexpr std::size_t kCarColours = 32;  // the save keeps a car's colours as 32 bytes

struct Content {
  std::vector<gt::mod::ModCar> cars;
  std::vector<CarPictures> pictures;
  std::vector<NewMaker> makers;
  std::vector<Engine> engines;  // of the cars that sound as a mod says
  std::vector<CarModelFile> models;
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
std::uint32_t mod_brand_number(std::string_view id);

// `image` fitted into `like`, a picture file of the game of 4 or 8 bits a pixel (3SXT, swizzled, with a palette), shape
// kept and centred. `shown` receives the pixels as the game draws them. False when `like` is not such a file.
bool palette_picture(const std::vector<std::uint8_t>& like, const Image& image, std::vector<std::uint8_t>* out,
                     Image* shown = nullptr);

// Parse one patch group of format gt.content.v1.
bool parse_content_patch(const Json& group, std::vector<ContentOp>* out, std::vector<TableError>* errors);

// Makes the cars, makers and dealer entries of `ops` (load order; a later op of one mod replaces its earlier one of
// the same id). `car_numbers` and `brand_numbers` have those that do not get mod_car_number and mod_brand_number. What
// cannot be made is named in Content::warnings and left out.
Content apply_content(const std::vector<ContentOp>& ops, const SpecdbSchema& schema, const ContentFiles& files,
                      const std::map<std::string, std::uint32_t>& car_numbers = {},
                      const std::map<std::string, std::uint32_t>& brand_numbers = {});

// An RT03 text file with `values` set in `group`. False when the file has no such group.
bool rt2_set(const std::vector<std::uint8_t>& file, std::string_view group,
             const std::vector<std::pair<std::string, std::string>>& values, std::vector<std::uint8_t>* out);
bool rt2_get(const std::vector<std::uint8_t>& file, std::string_view group, std::string_view key, std::string* value);

}  // namespace gt::mod::tables
