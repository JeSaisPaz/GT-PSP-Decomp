// sceIoDevctl 0x02425818, the memory stick size query: the argument holds a guest pointer to five words
// {max clusters, free clusters, max sectors, sector size, sectors per cluster}; GT multiplies words 1, 3
// and 4 for the free bytes (EBOOT 0x3303d0).
#pragma once

#include <array>
#include <cstdint>

namespace gt::hle {

// A fixed 2 GB stick with 1.5 GiB free: guest behaviour must not depend on the host disk.
inline constexpr std::array<std::uint32_t, 5> kMsSize{61440u, 49152u, 49152u, 512u, 64u};

template <class Memory>
std::uint32_t ms_size_devctl(Memory &mem, std::uint32_t arg, std::uint32_t arg_len) {
    constexpr std::uint32_t kBadArgument = 0x80220081u;
    if (arg == 0u || arg_len < 4u || !mem.contains(arg, 4u)) return kBadArgument;
    const std::uint32_t out = mem.load32(arg);
    if (!mem.contains(out, 4u * kMsSize.size())) return kBadArgument;
    for (std::uint32_t i = 0; i < kMsSize.size(); ++i) mem.store32(out + 4u * i, kMsSize[i]);
    return 0u;
}

} // namespace gt::hle
