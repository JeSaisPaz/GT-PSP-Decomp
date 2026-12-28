// The pictures of mods: PNG files in the folder pictures of a mod, which its scripts put on the game's menus
// (gtts:ui drawPicture and registerMenuTile). The game's own widgets draw them, so each becomes a few
// texture files of its volume, at the PSP's sizes; the GPU renderer shows the PNG itself in their place.
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "ge/hdtex.hpp"
#include "vfs/vfs.hpp"

namespace gt::mod {

// The limits of rust/gtcore/src/picture.rs, which gtmod and the Workshop's scan apply.
inline constexpr std::size_t kPictureBytes = std::size_t{2} << 20;  // one file
inline constexpr std::uint32_t kPictureSide = 2048;
inline constexpr std::size_t kModPictures = 256;
// All of one mod's together: each is held for the whole run, so their number alone is no bound.
inline constexpr std::size_t kModPictureBytes = std::size_t{128} << 20;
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

// What the GPU renderer shows for those textures (HdTextures::Options::pictures).
std::vector<gt::ge::OwnPicture>& hd_pictures();

// A texture file of the game (3SXT, one RGBA8888 picture of up to 512x512). `rgba`: R in the low byte.
std::vector<std::uint8_t> texture_file(const std::uint32_t* rgba, std::uint32_t width, std::uint32_t height);

}  // namespace gt::mod
