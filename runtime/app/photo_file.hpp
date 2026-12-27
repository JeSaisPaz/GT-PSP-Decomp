// The photos of the photo mode as files.
#pragma once

#include "platform/photo_fault.hpp"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace gt::app {

// Rows from the top, three bytes a pixel, through zlib as they come: a picture of 400 MB needs no second copy.
platform::PhotoFault write_photo(const std::filesystem::path &path, const std::vector<std::uint32_t> &rgba, std::uint32_t width,
                                 std::uint32_t height);
// "Car - course - 2026-12-27 14.05.33.png" with what no file system takes left out, and a number when it is taken.
std::filesystem::path photo_path(const std::filesystem::path &folder, const std::string &car, const std::string &course,
                                 const std::string &when);

// A photo of ours again, made small enough for the screen by whole steps; empty when the file is not one.
struct SmallPhoto {
    std::vector<std::uint32_t> rgba;
    std::uint32_t width = 0, height = 0;
};
SmallPhoto read_photo(const std::filesystem::path &path, std::uint32_t most_across);

} // namespace gt::app
