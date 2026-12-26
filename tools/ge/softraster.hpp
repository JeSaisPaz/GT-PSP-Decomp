// Test/tool wrapper around the Exact-mode renderer (runtime/ge/softraster)
// plus a PNG writer for tools. MIT licensed; own code.
#pragma once

#include <cstdint>
#include <string>

#include "ge/softraster/softraster.hpp"

namespace gt::ge {

// Writes an RGBA8888 image (R low byte) as an RGB PNG (stored deflate).
bool write_png_rgb(const std::string& path, const uint32_t* rgba, uint32_t width, uint32_t height);
// The same with its alpha channel.
bool write_png_rgba(const std::string& path, const uint32_t* rgba, uint32_t width, uint32_t height);

} // namespace gt::ge
