/* Guest arena for the native x64 build.
 *
 * Guest RAM lives at its PSP address: the arena is reserved at GT_ARENA_BASE (0x08000000) from
 * .preinit_array, before any C++ or library initializer can map the host heap into it, so every
 * address the game sees fits in 32 bits. The reservation is virtual memory only; callers commit
 * the ranges they use (gt_arena_commit). Plain C so the rewrite side and the C++ host can both
 * include it. */
#ifndef GT_ARENA_H
#define GT_ARENA_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GT_ARENA_BASE 0x08000000u
/* Fixed guest addresses outside the arena that native code dereferences directly (EDRAM's
 * cached and uncached mirrors, the uncached RAM alias). Linux .preinit_array reserves them before
 * any initializer can place the randomized [heap] there. */
#define GT_ARENA_EDRAM_BASE 0x04000000u
#define GT_ARENA_EDRAM_ALIAS_BASE 0x44000000u
#define GT_ARENA_EDRAM_SPAN (8ull << 20) /* kVramMirrorCount * kVramSize = 4 * 2 MiB */
#define GT_ARENA_RAM_ALIAS_BASE 0x48000000u
#define GT_ARENA_HLE_RAM_SMALL (32ull << 20)
#define GT_ARENA_HLE_RAM_LARGE (64ull << 20)
#define GT_ARENA_DEFAULT_SIZE (512ull << 20)
/* The HLE sees the PSP RAM window [0x08000000, 0x0A000000); the arena never shrinks below it. */
#define GT_ARENA_MIN_SIZE (32ull << 20)
/* About 3.5 GiB: GT_ARENA_BASE + GT_ARENA_MAX_SIZE = 0xE8000000 stays below 4 GiB. */
#define GT_ARENA_MAX_SIZE 0xE0000000ull
/* Reserve/commit granularity: 64 KiB, the Windows allocation granularity (a page multiple on Linux). */
#define GT_ARENA_GRANULE 0x10000u

typedef enum gt_arena_status {
    GT_ARENA_OK = 0,
    GT_ARENA_ERR_SIZE,     /* size unparseable or outside [GT_ARENA_MIN_SIZE, GT_ARENA_MAX_SIZE] */
    GT_ARENA_ERR_OCCUPIED, /* part of [GT_ARENA_BASE, +size) is already mapped */
    GT_ARENA_ERR_NOMEM,    /* the OS refused the reservation or commit */
    GT_ARENA_ERR_STATE,    /* reserve while reserved, or commit before reserve */
    GT_ARENA_ERR_RANGE,    /* commit range outside the reservation */
    GT_ARENA_ERR_IMAGE,    /* the executable image reaches the arena (needs a non-PIE low image) */
    GT_ARENA_ERR_UNSUPPORTED /* this backend has no shared mappings */
} gt_arena_status;

/* Reserves [GT_ARENA_BASE, GT_ARENA_BASE + size) without replacing any existing mapping; size is
 * rounded up to GT_ARENA_GRANULE. Normally called from .preinit_array via the helpers below. */
gt_arena_status gt_arena_reserve(uint64_t size);
#ifndef _WIN32
/* Linux .preinit_array entry points: no allocation. */
gt_arena_status gt_arena_preinit_args(int argc, char *const argv[]);
gt_arena_status gt_arena_reserve_preinit(uint64_t size);
/* True when preinit reserved exactly round_up(size); otherwise the preinit failure status. */
gt_arena_status gt_arena_verify_preinit(uint64_t size);
/* Copies the first /proc/self/maps line overlapping the would-be arena into out; 1 when found. */
int gt_arena_describe_overlap(uint64_t size, char *out, size_t cap);
#endif
#ifdef _WIN32
/* Windows entry point: VirtualAlloc reservation at the fixed base. */
gt_arena_status gt_arena_reserve_in_main(uint64_t size, int argc, char *argv[]);
#endif
/* Makes [guest_addr, guest_addr + size) readable and writable (rounded out to GT_ARENA_GRANULE).
 * Pages are zero until first written. */
gt_arena_status gt_arena_commit(uint32_t guest_addr, uint64_t size);

/* Commits [guest_addr, +size) as shared memory (granule-aligned, inside the reservation, zero-filled)
 * so gt_arena_alias() can map the same pages at a second address. One shared range per arena. */
gt_arena_status gt_arena_commit_shared(uint32_t guest_addr, uint64_t size);

/* Maps the shared range's pages again at alias_addr, outside the arena: e.g. the PSP's uncached RAM
 * alias 0x48000000 over 0x08000000. Never replaces an existing mapping (GT_ARENA_ERR_OCCUPIED). */
gt_arena_status gt_arena_alias(uint32_t alias_addr);

/* Maps one fresh zero-filled shared block of size bytes at every address in addrs (outside the arena),
 * e.g. EDRAM at 0x04000000 with its mirrors and uncached aliases. Never replaces a mapping. */
gt_arena_status gt_arena_map_block(uint64_t size, const uint32_t *addrs, unsigned count);
/* In a forked child: gives this process its own copy of all shared pages (RAM, its alias, the blocks), so
 * its writes stay out of the parent's memory. Not from a fiber: their stacks are among those pages. */
gt_arena_status gt_arena_privatize(void);
/* Unmaps the whole reservation (tests and shutdown). */
void gt_arena_release(void);
/* Reserved size in bytes, 0 when nothing is reserved. */
uint64_t gt_arena_size(void);

/* Parses "536870912", "0x20000000", "512M", "512MB", "512MiB", "1G" (binary units, K/M/G, any
 * case). Does not allocate. */
gt_arena_status gt_arena_parse_size(const char *text, uint64_t *size);
/* Finds "--ram <size>" or "--ram=<size>" in argv without allocating; *size is
 * GT_ARENA_DEFAULT_SIZE when the flag is absent. The result is range-checked. */
gt_arena_status gt_arena_ram_arg(int argc, char *const argv[], uint64_t *size);

/* Makes machine code (whole pages) writable while its functions are patched, then executable only. 0 or -1. */
int gt_code_writable(void *lo, size_t size, int writable);

/* First address past the executable image (Linux: the linker's _end). */
uintptr_t gt_image_end(void);
/* GT_ARENA_OK when the image ends below GT_ARENA_BASE. */
gt_arena_status gt_arena_check_image(void);

const char *gt_arena_status_str(gt_arena_status status);
/* errno (Linux) or GetLastError() (Windows) of the last failed OS call, 0 if none. */
int gt_arena_last_os_error(void);

#ifdef __cplusplus
}
#endif

#endif
