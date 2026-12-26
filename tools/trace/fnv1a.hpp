// FNV-1a 64-bit state hash shared by tools/trace/gt_trace.hpp and trace_ppsspp.py.
#pragma once
#include <cstdint>
#include <cstdio>
#include <string>

namespace gt::trace::detail {

inline std::string fnv1a64(const uint8_t* data, size_t len) {
  uint64_t h = 0xcbf29ce484222325ULL;
  for (size_t i = 0; i < len; ++i) {
    h ^= data[i];
    h *= 0x100000001b3ULL;
  }
  char out[17];
  std::snprintf(out, sizeof out, "%016llx", (unsigned long long)h);
  return std::string(out, 16);
}

}  // namespace gt::trace::detail
