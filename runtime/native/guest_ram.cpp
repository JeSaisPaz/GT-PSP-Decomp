// Guest RAM and EDRAM of the native build: arena pages handed to GuestMemory as ExternalStorage.
#include "guest_ram.hpp"

#include "gt_arena.h"
#include "psprecomp/common.hpp"

#include <iterator>
#include <string>

namespace gt::native {

std::unique_ptr<psprecomp::Runtime> make_arena_runtime(std::uint32_t ram_size, GuestMappings *mappings)
{
    GuestMappings m;
    m.ram_size = ram_size;
    if (gt_arena_size() < ram_size)
        throw psprecomp::Error("guest arena not reserved or smaller than the guest RAM window");

    // Main RAM: shared pages, so the uncached alias can map them too. A backend without shared
    // mappings (Win32 until G5) commits plain pages and runs without the alias.
    gt_arena_status st = gt_arena_commit_shared(GT_ARENA_BASE, ram_size);
    if (st == GT_ARENA_ERR_UNSUPPORTED) {
        m.note += "uncached RAM alias: " + std::string(gt_arena_status_str(st)) + "; ";
        st = gt_arena_commit(GT_ARENA_BASE, ram_size);
    } else if (st == GT_ARENA_OK) {
        // [0x48000000, +ram) must stay clear of the arena (arenas over 1 GiB reach it).
        if (static_cast<std::uint64_t>(GT_ARENA_BASE) + gt_arena_size() > kUncachedRamAlias) {
            m.note += "uncached RAM alias: overlaps the arena; ";
        } else if (const gt_arena_status a = gt_arena_alias(kUncachedRamAlias); a == GT_ARENA_OK) {
            m.ram_uncached_alias = true;
        } else {
            m.note += "uncached RAM alias: " + std::string(gt_arena_status_str(a)) + "; ";
        }
    }
    if (st != GT_ARENA_OK)
        throw psprecomp::Error(std::string("committing guest RAM failed: ") + gt_arena_status_str(st));

    // EDRAM: one 2 MiB block at its four mirrors, cached (0x04...) and uncached (0x44...).
    std::uint32_t edram_addrs[2u * psprecomp::GuestMemory::kVramMirrorCount];
    for (std::uint32_t i = 0; i < psprecomp::GuestMemory::kVramMirrorCount; ++i) {
        edram_addrs[i] = kEdramBase + i * psprecomp::GuestMemory::kVramSize;
        edram_addrs[psprecomp::GuestMemory::kVramMirrorCount + i] = 0x40000000u + edram_addrs[i];
    }
    static_assert(GT_ARENA_EDRAM_SPAN ==
                  static_cast<uint64_t>(psprecomp::GuestMemory::kVramMirrorCount) * psprecomp::GuestMemory::kVramSize,
                  "EDRAM reservation span matches the mirrors");
    // Native game code writes the EDRAM address window directly: a GuestMemory-owned copy would leave
    // those writes landing in whatever host mapping shares 0x04000000 (usually the heap).
    if (const gt_arena_status e = gt_arena_map_block(psprecomp::GuestMemory::kVramSize, edram_addrs,
                                                     static_cast<unsigned>(std::size(edram_addrs)));
        e != GT_ARENA_OK) {
        throw psprecomp::Error("EDRAM at " + psprecomp::hex32(kEdramBase) + " cannot be mapped: " +
                               gt_arena_status_str(e));
    }
    m.edram = true;

    psprecomp::GuestMemory::ExternalStorage storage{};
    storage.ram = reinterpret_cast<std::uint8_t *>(static_cast<std::uintptr_t>(GT_ARENA_BASE));
    if (m.edram) storage.vram = reinterpret_cast<std::uint8_t *>(static_cast<std::uintptr_t>(kEdramBase));
    auto rt = std::make_unique<psprecomp::Runtime>(ram_size, storage);
    if (rt->memory().ram_view().data() != storage.ram)
        throw psprecomp::Error("guest RAM is not the arena");
    m.storage = storage;
    if (mappings != nullptr) *mappings = std::move(m);
    return rt;
}

} // namespace gt::native
