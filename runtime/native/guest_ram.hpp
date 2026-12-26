// psprecomp::Runtime whose guest RAM and EDRAM are the native mappings (runtime/native, G2/G3).
//
// The HLE reads and writes guest memory through Runtime::memory(); native game code dereferences the
// same addresses directly. Both hit one set of pages: main RAM is the arena at GT_ARENA_BASE, EDRAM a
// shared block at 0x04000000, handed to GuestMemory as ExternalStorage
// (tools/recomp/patches/0300-guest-memory-external-storage.patch). The PSP's uncached aliases
// (RAM 0x48000000, EDRAM 0x44000000) and the EDRAM mirrors map the same pages again.
#pragma once

#include "gt_arena.h"
#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <memory>
#include <string>

namespace gt::native {

// GuestMemory accepts the PSP's 32 MiB or 64 MiB. The HLE window is the larger one that fits the
// arena: --ram 32M gives exactly the recompiled build's 32 MiB view, 64M and up give 64 MiB.
inline constexpr std::uint32_t kHleRamSmall = static_cast<std::uint32_t>(GT_ARENA_HLE_RAM_SMALL);
inline constexpr std::uint32_t kHleRamLarge = static_cast<std::uint32_t>(GT_ARENA_HLE_RAM_LARGE);
[[nodiscard]] constexpr std::uint32_t hle_ram_size(std::uint64_t arena_size) noexcept
{
    return arena_size >= kHleRamLarge ? kHleRamLarge : kHleRamSmall;
}

inline constexpr std::uint32_t kEdramBase = GT_ARENA_EDRAM_BASE;
inline constexpr std::uint32_t kUncachedRamAlias = GT_ARENA_RAM_ALIAS_BASE;

// What make_arena_runtime() mapped, for the boot log.
struct GuestMappings {
    std::uint32_t ram_size{};
    bool ram_uncached_alias{}; // 0x48000000
    bool edram{};              // 0x04000000, mirrors and uncached aliases; otherwise GuestMemory owns EDRAM
    psprecomp::GuestMemory::ExternalStorage storage{}; // the pages, for a second Runtime on the same RAM
    std::string note;          // why an alias or EDRAM is missing
};

// Commits [GT_ARENA_BASE, +ram_size) (shared, so it can be aliased), maps EDRAM, and constructs the
// Runtime on those pages. The arena must already be reserved and hold ram_size bytes; throws
// psprecomp::Error otherwise.
std::unique_ptr<psprecomp::Runtime> make_arena_runtime(std::uint32_t ram_size, GuestMappings *mappings = nullptr);

} // namespace gt::native
