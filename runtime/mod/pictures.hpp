// The pictures of mods. First, PNG files in the folder pictures of a mod, which its scripts put on the game's menus
// (gtts:ui drawPicture and registerMenuTile). The game's own widgets draw them, so each becomes a few
// texture files of its volume, at the PSP's sizes; the GPU renderer shows the PNG itself in their place. The same for
// the PNG files of a new car's colours, which become the car's pictures in the game's lists (add_car_pictures).
// A mod may have a thousand: at the start only the headers are read, and a file is made when the game looks it up.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "ge/hdtex.hpp"
#include "mod/tables/content.hpp"
#include "vfs/vfs.hpp"

namespace gt::mod {

// The limits of rust/gtcore/src/picture.rs, which gtmod and the Workshop's scan apply.
inline constexpr std::size_t kPictureBytes = std::size_t{2} << 20;  // one file
inline constexpr std::uint32_t kPictureSide = 2048;
inline constexpr std::size_t kModPictures = 1000;
// 1 to 32 of [a-z0-9_.-], the first one a letter or a digit.
bool picture_name(std::string_view name);

// The texture files of a picture, "piece_gt5m/gtmod/<name>_<size>.img": `size` is the box it was made
// to fit, without being enlarged. runtime/mod/gtts/ui.ts takes the smallest that is large enough.
struct PictureBox {
  char size;
  std::uint32_t width, height;
};
inline constexpr PictureBox kPictureBoxes[] = {{'d', 60, 34}, {'c', 120, 68}, {'b', 240, 136}, {'a', 480, 272}};

// Adds the files of `png` to `files` and the picture to hd_pictures(). False with `error` set when it is
// damaged or over a limit.
bool add_picture(const std::string& name, std::span<const std::uint8_t> png,
                 std::vector<gt::vfs::Vfs::ModOverride>& files, std::string& error);

// The same for the PNG file `png` of a mod, of which only the header is read now; `files` make theirs when the game
// looks them up, and tell picture_shown() of them.
bool add_picture_file(const std::string& name, const std::filesystem::path& png,
                      std::vector<gt::vfs::Vfs::ModOverride>& files, std::string& error);

// What the GPU renderer shows for those textures (HdTextures::Options::pictures).
std::vector<gt::ge::OwnPicture>& hd_pictures();
// Which picture of a mod lies at the top left of a decoded texture, "<mod>/pictures/<name>.png", or "" (test
// connection).
std::string picture_file(const std::uint32_t* rgba, std::uint32_t width, std::uint32_t height);

// Set while the GPU renderer draws: the texture files of add_picture_file() hold no more than a mark it knows their
// pictures by. Without it (Original) they hold the picture itself.
inline bool g_pictures_marked = false;

// A texture file of the game (3SXT, one RGBA8888 picture of up to 512x512). `rgba`: R in the low byte.
std::vector<std::uint8_t> texture_file(const std::uint32_t* rgba, std::uint32_t width, std::uint32_t height);

// The pictures of mods' new cars (gtts:data addCar) in the game's lists: car/thumbnail and car/thumbnail_L of every
// colour number the save can keep, each made when the game first reads it, so that they cost the start nothing. A
// number the car does not have, as after an update of its mod, shows the first colour. `read` reads the game's volume;
// `aside`: beside the volume's table (vfs::Vfs::ModOverride).
void add_car_pictures(std::span<const tables::CarPictures> cars,
                      const std::function<bool(const std::string&, std::vector<std::uint8_t>*)>& read, bool aside,
                      std::vector<gt::vfs::Vfs::ModOverride>& files, const std::function<void(const std::string&)>& log);

// The pictures made since the last call, for the GPU renderer (HdTextures::Options::later).
std::vector<gt::ge::OwnPicture> new_pictures();

}  // namespace gt::mod
