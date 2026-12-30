// The 64 byte name fields of the files of mods.
#pragma once

#include <algorithm>
#include <cstddef>

namespace gt::mod {

// 1 to 63 bytes of UTF-8 without control characters, then zeros.
inline bool name_ok(const char (&field)[64]) noexcept {
  const auto at = [&](std::size_t i) { return i < 64 ? static_cast<unsigned char>(field[i]) : 0u; };
  std::size_t i = 0;
  while (i < 64 && at(i) != 0) {
    const unsigned c = at(i);
    const std::size_t more = c < 0x80 ? 0 : c >= 0xc2 && c < 0xe0 ? 1 : c >= 0xe0 && c < 0xf0 ? 2 : c >= 0xf0 && c < 0xf5 ? 3 : 4;
    if (more == 4 || c < 0x20 || c == 0x7f) return false;
    for (std::size_t k = 1; k <= more; ++k)
      if ((at(i + k) & 0xc0u) != 0x80u) return false;
    const unsigned second = at(i + 1);
    if ((c == 0xc2 && second < 0xa0) || (c == 0xe0 && second < 0xa0) || (c == 0xed && second > 0x9f) ||
        (c == 0xf0 && second < 0x90) || (c == 0xf4 && second > 0x8f))
      return false;
    i += more + 1;
  }
  return i > 0 && i < 64 && std::all_of(field + i, field + 64, [](char c) { return c == 0; });
}

}  // namespace gt::mod
