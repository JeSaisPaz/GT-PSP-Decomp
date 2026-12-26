// Shared snapshot format for the differential harness.
#pragma once

#include <cstdint>
#include <cstring>
#include <vector>

namespace gt_diff {

inline constexpr std::uint32_t kPageSize = 4096u;
inline constexpr std::uint32_t kRamBase = 0x08000000u;
inline constexpr std::uint32_t kRamSize = 32u * 1024u * 1024u;
inline constexpr std::uint32_t kVramBase = 0x04000000u;
inline constexpr std::uint32_t kVramSize = 2u * 1024u * 1024u;
inline constexpr std::uint32_t kRamPages = kRamSize / kPageSize;
inline constexpr std::uint32_t kVramPages = kVramSize / kPageSize;
inline constexpr std::uint32_t kTotalPages = kRamPages + kVramPages;

inline constexpr char kContextMagic[8] = {'G','T','D','C','T','X','0','1'};
inline constexpr char kBaseMagic[8] = {'G','T','D','B','A','S','E','1'};
inline constexpr std::uint32_t kFormatVersion = 1u;

struct ContextHeader {
    char magic[8];
    std::uint32_t addr;
    std::uint32_t format_version;
    std::uint32_t gpr[32];
    std::uint32_t hi;
    std::uint32_t lo;
    std::uint32_t pc;
    std::uint32_t fcr31;
    std::uint32_t fpr_bits[32];
    std::uint32_t vfpu_bits[128];
    std::uint32_t vfpu_ctrl[16];
    std::uint32_t thread_uid;
    char thread_name[64];
};

struct PageRef {
    std::uint8_t region;
    std::uint32_t index;
};

struct ContextFile {
    ContextHeader header{};
    std::vector<PageRef> changed_pages;
    std::vector<std::uint8_t> page_bytes;
};

inline void append_u32(std::vector<std::uint8_t>& out, std::uint32_t v) {
    std::uint8_t b[4];
    std::memcpy(b, &v, 4);
    out.insert(out.end(), b, b + 4);
}

inline bool read_u32(const std::vector<std::uint8_t>& in, std::size_t& off, std::uint32_t& v) {
    if (off + 4u > in.size()) return false;
    std::memcpy(&v, in.data() + off, 4);
    off += 4u;
    return true;
}

} // namespace gt_diff
