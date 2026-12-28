// The game's clock for tests of host functions: the real header needs the recompiler's checkout.
#pragma once

#include <cstdint>

namespace gt::core {
inline std::uint64_t g_virtual_time_ns = 0;
inline std::uint64_t virtual_time_us() { return g_virtual_time_ns / 1000; }
}  // namespace gt::core
