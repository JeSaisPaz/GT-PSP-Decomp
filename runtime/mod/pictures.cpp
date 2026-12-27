#include "mod/pictures.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>

#include "ge/texture.hpp"

namespace gt::mod {
namespace {

// `from` at another size, each pixel the mean of what it covers. Colour counts by its alpha.
gt::ge::Picture resized(const gt::ge::Picture& from, std::uint32_t width, std::uint32_t height) {
  gt::ge::Picture to{width, height, std::vector<std::uint32_t>(std::size_t{width} * height)};
  const double sx = static_cast<double>(from.width) / width, sy = static_cast<double>(from.height) / height;
  for (std::uint32_t y = 0; y < height; ++y) {
    const double top = y * sy, bottom = std::min<double>(top + sy, from.height);
    for (std::uint32_t x = 0; x < width; ++x) {
      const double left = x * sx, right = std::min<double>(left + sx, from.width);
      double alpha = 0, colour[3] = {}, area = 0;
      for (auto v = static_cast<std::uint32_t>(top); v < bottom; ++v) {
        const double down = std::min<double>(v + 1, bottom) - std::max<double>(v, top);
        const std::uint32_t* row = &from.rgba[std::size_t{v} * from.width];
        for (auto u = static_cast<std::uint32_t>(left); u < right; ++u) {
          const double part = down * (std::min<double>(u + 1, right) - std::max<double>(u, left));
          const double weight = part * (row[u] >> 24);
          area += part;
          alpha += weight;
          for (int c = 0; c < 3; ++c) colour[c] += weight * (row[u] >> (8 * c) & 255u);
        }
      }
      std::uint32_t pixel = static_cast<std::uint32_t>(std::lround(alpha / area)) << 24;
      if (alpha > 0)
        for (int c = 0; c < 3; ++c) pixel |= static_cast<std::uint32_t>(std::lround(colour[c] / alpha)) << (8 * c);
      to.rgba[std::size_t{y} * width + x] = pixel;
    }
  }
  return to;
}

}  // namespace

bool picture_name(std::string_view name) {
  const auto letter = [](char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); };
  return !name.empty() && name.size() <= 32 && letter(name[0]) &&
         std::all_of(name.begin(), name.end(), [&](char c) { return letter(c) || c == '_' || c == '.' || c == '-'; });
}

std::vector<std::uint8_t> texture_file(const std::uint32_t* rgba, std::uint32_t width, std::uint32_t height) {
  // The layout of the game's own piece_gt5m/license_course_map_menu/*.img.
  constexpr std::uint32_t kInfo = 0x40, kImage = 0x11c, kPixels = 0x140;
  const std::uint32_t across = std::bit_ceil(width), down = std::bit_ceil(height);
  const std::uint32_t wlog = std::countr_zero(across), hlog = std::countr_zero(down);
  const std::uint32_t stride = std::max(across, 4u), bytes = stride * 4 * ((height + 7) & ~7u), size = kPixels + bytes;
  std::vector<std::uint8_t> out(size);
  const auto put = [&](std::uint32_t at, std::uint32_t v) { std::memcpy(&out[at], &v, 4); };
  const std::uint32_t scale[2] = {std::bit_cast<std::uint32_t>(static_cast<float>(width) / static_cast<float>(across)),
                                  std::bit_cast<std::uint32_t>(static_cast<float>(height) / static_cast<float>(down))};
  put(0x00, 0x54585333);  // "3SXT"
  put(0x04, size);
  put(0x14, 1 | 1u << 16);  // one texture, one image
  put(0x18, kInfo);
  put(0x1c, kImage);
  put(0x20, size);
  put(0x40, 0xd8);
  put(0x48, scale[0]);
  put(0x4c, scale[1]);
  put(0x50, 0x80000000);
  put(0x54, 0x80000000);
  // GE commands: filter, wrap, mode (swizzled), RGBA8888 and what goes with them.
  constexpr std::uint32_t kState[] = {0xc0000100, 0xc1000000, 0xc2000001, 0xc3000103, 0xc4000000, 0xc5ff0000,
                                      0xc6000101, 0xc7000101, 0xc8000000, 0xc9008100, 0xca000000};
  for (std::uint32_t i = 0; i < std::size(kState); ++i) put(0x58 + 4 * i, kState[i]);
  put(0x8c, stride | wlog << 16 | hlog << 24);
  put(0xc8, 0xffff0000);  // no palette, image 0
  put(0xd4, size - kInfo);
  const std::uint32_t kList[] = {0xa0000000, 0xa8000000 | stride, 0xb8000000 | wlog | hlog << 8,
                                 0x48000000 | scale[0] >> 8, 0x49000000 | scale[1] >> 8, 0x4a800000, 0x4b800000,
                                 0xc0000100, 0xc2000001, 0xc3000103, 0xc6000101, 0xc7000101, 0xc8000000, 0xc9008100,
                                 0xca000000, 0xcb000000, 0x0b000000};
  for (std::uint32_t i = 0; i < std::size(kList); ++i) put(0xd8 + 4 * i, kList[i]);
  put(kImage, kPixels);
  put(kImage + 4, bytes);
  put(kImage + 8, 0x01010308);
  put(kImage + 12, width | height << 16);
  put(kImage + 16, 1);
  std::vector<std::uint32_t> linear(bytes / 4);
  for (std::uint32_t y = 0; y < height; ++y)
    std::copy_n(rgba + std::size_t{y} * width, width, &linear[std::size_t{y} * stride]);
  gt::ge::swizzle_texture(reinterpret_cast<const std::uint8_t*>(linear.data()), &out[kPixels], stride * 4, bytes / (stride * 4));
  return out;
}

std::vector<gt::ge::OwnPicture>& hd_pictures() {
  static std::vector<gt::ge::OwnPicture> pictures;
  return pictures;
}

bool add_picture(const std::string& name, std::span<const std::uint8_t> png,
                 std::vector<gt::vfs::Vfs::ModOverride>& files, std::string& error) {
  gt::ge::Picture picture;
  if (png.size() > kPictureBytes) {
    error = "is larger than " + std::to_string(kPictureBytes >> 20) + " MiB";
    return false;
  }
  static_assert(kPictureSide == 2048, "decode_png allows as much");
  if (!gt::ge::decode_png(png, picture, &error, false)) {
    error = "cannot be used: " + error;
    return false;
  }
  const auto file = std::make_shared<const std::vector<std::uint8_t>>(png.begin(), png.end());
  for (const PictureBox& box : kPictureBoxes) {
    const double scale = std::min({1.0, static_cast<double>(box.width) / picture.width, static_cast<double>(box.height) / picture.height});
    const auto side = [&](std::uint32_t n) { return std::max<std::uint32_t>(static_cast<std::uint32_t>(std::lround(n * scale)), 1); };
    const gt::ge::Picture made = resized(picture, side(picture.width), side(picture.height));
    files.push_back({"piece_gt5m/gtmod/" + name + "_" + box.size + ".img", texture_file(made.rgba.data(), made.width, made.height)});
    hd_pictures().push_back({gt::ge::texture_key(made.rgba.data(), made.width, made.height), made.width, made.height, file});
  }
  return true;
}

}  // namespace gt::mod
