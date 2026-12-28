#include "mod/pictures.hpp"

#include <algorithm>
#include <bit>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <mutex>
#include <system_error>
#include <utility>

#include "ge/texture.hpp"
#include "mod/api/gtts_host.hpp"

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

using Bytes = std::vector<std::uint8_t>;
using Shared = std::shared_ptr<const Bytes>;

// The large picture of a car, as large as the game's; the small one has the size of the game's own.
constexpr std::uint32_t kLargeWidth = 224, kLargeHeight = 168;

std::mutex g_new_lock;  // the game reads its files on a thread of its own
std::vector<gt::ge::OwnPicture> g_new;

// The GPU renderer shows `png` where the game draws `shown`, which holds it with its shape kept.
void show(const std::uint32_t* shown, std::uint32_t width, std::uint32_t height, const Shared& png) {
  const std::lock_guard<std::mutex> held(g_new_lock);
  g_new.push_back({gt::ge::texture_key(shown, width, height), width, height, png, true});
}

// A new car's picture of one colour: a PNG of its mod, or the pictures of the car it is like.
struct CarColour {
  Shared like, like_large;
  std::string png, what;
  std::function<bool(const std::string&, Bytes*)> read;
  std::function<void(const std::string&)> log;

  // The PNG's bytes and pixels; null when there is none or it cannot be used.
  Shared load(gt::ge::Picture* picture) const {
    if (png.empty()) return nullptr;
    auto bytes = std::make_shared<Bytes>();
    std::string why = "there is no such file";
    if (read && read(png, bytes.get())) {
      why = "it is larger than " + std::to_string(kPictureBytes >> 20) + " MiB";
      if (bytes->size() <= kPictureBytes && gt::ge::decode_png(*bytes, *picture, &why, false)) return bytes;
    }
    log(what + png + " cannot be used: " + why);
    return nullptr;
  }

  Bytes small() const {
    gt::ge::Picture picture;
    if (const Shared file = load(&picture)) {
      Bytes out;
      tables::Image shown;
      if (tables::palette_picture(*like, {picture.width, picture.height, std::move(picture.rgba)}, &out, &shown)) {
        show(shown.rgba.data(), shown.width, shown.height, file);
        return out;
      }
    }
    return *like;
  }

  Bytes large(std::size_t size) const {
    gt::ge::Picture picture;
    Bytes out;
    if (const Shared file = load(&picture)) {
      const double scale = std::min(static_cast<double>(kLargeWidth) / picture.width, static_cast<double>(kLargeHeight) / picture.height);
      const auto side = [&](std::uint32_t n, std::uint32_t most) {
        return std::clamp<std::uint32_t>(static_cast<std::uint32_t>(std::lround(n * scale)), 1, most);
      };
      const gt::ge::Picture made = resized(picture, side(picture.width, kLargeWidth), side(picture.height, kLargeHeight));
      std::vector<std::uint32_t> shown(std::size_t{kLargeWidth} * kLargeHeight, 0);
      for (std::uint32_t y = 0; y < made.height; ++y)
        std::copy_n(&made.rgba[std::size_t{y} * made.width], made.width,
                    &shown[std::size_t{y + (kLargeHeight - made.height) / 2} * kLargeWidth + (kLargeWidth - made.width) / 2]);
      out = texture_file(shown.data(), kLargeWidth, kLargeHeight);
      show(shown.data(), kLargeWidth, kLargeHeight, file);
    } else {
      out = *like_large;
    }
    out.resize(size);
    return out;
  }
};

}  // namespace

std::vector<gt::ge::OwnPicture> new_pictures() {
  const std::lock_guard<std::mutex> held(g_new_lock);
  return std::exchange(g_new, {});
}

void add_car_pictures(std::span<const tables::CarPictures> cars,
                      const std::function<bool(const std::string&, Bytes*)>& read, bool aside,
                      std::vector<gt::vfs::Vfs::ModOverride>& files, const std::function<void(const std::string&)>& log) {
  if (cars.empty()) return;
  const std::vector<std::uint32_t> blank(std::size_t{kLargeWidth} * kLargeHeight, 0);
  const std::size_t own_size = texture_file(blank.data(), kLargeWidth, kLargeHeight).size();
  for (const tables::CarPictures& car : cars) {
    const auto like = [&](const char* folder, std::size_t colour) -> Shared {
      char path[96];
      std::snprintf(path, sizeof path, "%s%s.%02zu", folder, car.like.c_str(), colour);
      auto bytes = std::make_shared<Bytes>();
      return read && read(path, bytes.get()) ? bytes : nullptr;
    };
    const Shared first = like("car/thumbnail/", 0), first_large = like("car/thumbnail_L/", 0);
    if (!first || !first_large) {
      log("[mods] " + car.mod + ": car " + car.label + ": the game has no pictures of " + car.like);
      continue;
    }
    for (std::size_t i = 0; i < tables::kCarColours; ++i) {
      CarColour colour{first, first_large, {}, "[mods] " + car.mod + ": car " + car.label + ": ", car.read_asset, log};
      if (car.colours.empty()) {
        if (const Shared own = like("car/thumbnail/", i)) colour.like = own;
        if (const Shared own = like("car/thumbnail_L/", i)) colour.like_large = own;
      } else {
        colour.png = car.colours[i < car.colours.size() ? i : 0];
      }
      const std::size_t small = colour.like->size(), large = std::max(own_size, colour.like_large->size());
      char name[8];
      std::snprintf(name, sizeof name, ".%02zu", i);
      files.push_back({"car/thumbnail/" + car.label + name, {}, aside, [colour] { return colour.small(); },
                       static_cast<std::uint32_t>(small)});
      files.push_back({"car/thumbnail_L/" + car.label + name, {}, aside, [colour, large] { return colour.large(large); },
                       static_cast<std::uint32_t>(colour.png.empty() ? colour.like_large->size() : large)});
      if (colour.png.empty()) files.back().make = [bytes = colour.like_large] { return *bytes; };
    }
  }
}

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

namespace {

// The size of a width x height picture made to fit `box` without being enlarged, at least 2 (a mark's two pixels).
std::pair<std::uint32_t, std::uint32_t> fitted(std::uint32_t width, std::uint32_t height, const PictureBox& box) {
  const double scale = std::min({1.0, static_cast<double>(box.width) / width, static_cast<double>(box.height) / height});
  const auto side = [&](std::uint32_t n) { return std::max<std::uint32_t>(static_cast<std::uint32_t>(std::lround(n * scale)), 2); };
  return {side(width), side(height)};
}

struct Named {
  std::uint32_t width, height;
  std::string name;  // add_picture's
};
std::map<std::string, Named>& picture_names() {  // by texture key
  static std::map<std::string, Named> names;
  return names;
}

// The texture file of the picture in `path` at width x height, as the game looks it up.
std::vector<std::uint8_t> made_file(const std::filesystem::path& path, std::uint32_t width, std::uint32_t height, std::uint32_t mark,
                                    const std::string& name) {
  std::vector<std::uint32_t> pixels(std::size_t{width} * height);
  if (g_pictures_marked) {
    pixels[0] = gt::ge::kOwnMark;
    pixels[1] = mark;
    const std::lock_guard<std::mutex> held(g_new_lock);
    g_new.push_back({{}, width, height, nullptr, false, path, mark});
  } else {
    std::ifstream in(path, std::ios::binary);
    std::vector<std::uint8_t> bytes(kPictureBytes);
    in.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    bytes.resize(static_cast<std::size_t>(in.gcount()));
    gt::ge::Picture picture;
    std::string why;
    if (gt::ge::decode_png(bytes, picture, &why, false))
      pixels = resized(picture, width, height).rgba;
    else
      std::fprintf(stderr, "[mods] %s: %s\n", path.string().c_str(), why.c_str());  // it stays clear
    // No mark in the texture: picture_file() knows it by what it shows, as add_picture's.
    const std::string key = gt::ge::texture_key(pixels.data(), width, height);
    const std::lock_guard<std::mutex> held(g_new_lock);
    picture_names()[key] = {width, height, name};
  }
  return texture_file(pixels.data(), width, height);
}

// The bytes of texture_file(), without making it.
std::uint32_t texture_file_size(std::uint32_t width, std::uint32_t height) {
  return 0x140 + std::max(std::bit_ceil(width), 4u) * 4 * ((height + 7) & ~7u);
}

std::map<std::uint32_t, std::string>& marked_names() {  // add_picture_file's, by mark
  static std::map<std::uint32_t, std::string> names;
  return names;
}

}  // namespace

bool add_picture_file(const std::string& name, const std::filesystem::path& png,
                      std::vector<gt::vfs::Vfs::ModOverride>& files, std::string& error) {
  std::error_code ec;
  const auto size = std::filesystem::file_size(png, ec);
  std::uint8_t head[33];
  if (ec || size > kPictureBytes || !std::ifstream(png, std::ios::binary).read(reinterpret_cast<char*>(head), sizeof head)) {
    error = "cannot be read or is larger than " + std::to_string(kPictureBytes >> 20) + " MiB";
    return false;
  }
  std::uint32_t width = 0, height = 0;
  if (!gt::ge::png_header(head, width, height, &error, false)) {
    error = "cannot be used: " + error;
    return false;
  }
  static std::uint32_t marks = 0;
  for (const PictureBox& box : kPictureBoxes) {
    const auto [w, h] = fitted(width, height, box);
    const std::uint32_t mark = ++marks & 0xFFFFFFu;
    marked_names()[mark] = name;
    gt::vfs::Vfs::ModOverride file{"piece_gt5m/gtmod/" + name + "_" + box.size + ".img", {}, true};
    file.make = [png, w, h, mark, name] { return made_file(png, w, h, mark, name); };
    file.size = texture_file_size(w, h);
    files.push_back(std::move(file));
  }
  return true;
}

std::string picture_file(const std::uint32_t* rgba, std::uint32_t width, std::uint32_t height) {
  const std::string* found = nullptr;
  if (width >= 2 && rgba[0] == gt::ge::kOwnMark) {
    if (const auto it = marked_names().find(rgba[1]); it != marked_names().end()) found = &it->second;
  }
  // The game pads a picture to sides of powers of two, with whatever lies behind it: look at each size there is.
  const std::lock_guard<std::mutex> held(g_new_lock);
  std::vector<std::uint32_t> part;
  for (const auto& [key, named] : picture_names()) {
    if (found != nullptr) break;
    if (std::bit_ceil(named.width) != width || std::bit_ceil(named.height) != height) continue;
    part.clear();
    for (std::uint32_t y = 0; y < named.height; ++y)
      part.insert(part.end(), rgba + std::size_t{y} * width, rgba + std::size_t{y} * width + named.width);
    if (gt::ge::texture_key(part.data(), named.width, named.height) == key) found = &named.name;
  }
  if (found == nullptr) return {};
  // "<mod's number>_<name>"; the port's own arrows and dots have no number.
  const std::string& name = *found;
  const std::size_t split = std::min(name.find('_'), name.size());
  int number = -1;
  const auto read = std::from_chars(name.data(), name.data() + split, number);
  if (split == name.size() || read.ec != std::errc() || read.ptr != name.data() + split || number < 0 ||
      static_cast<std::size_t>(number) >= host_mods().size())
    return name;
  return host_mods()[static_cast<std::size_t>(number)].id + "/pictures/" + name.substr(split + 1) + ".png";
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
    const auto [w, h] = fitted(picture.width, picture.height, box);
    const gt::ge::Picture made = resized(picture, w, h);
    files.push_back({"piece_gt5m/gtmod/" + name + "_" + box.size + ".img", texture_file(made.rgba.data(), made.width, made.height)});
    hd_pictures().push_back({gt::ge::texture_key(made.rgba.data(), made.width, made.height), made.width, made.height, file});
    picture_names()[hd_pictures().back().key] = {made.width, made.height, name};
  }
  return true;
}

}  // namespace gt::mod
