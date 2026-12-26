/* Linux backend of the guest arena: one PROT_NONE MAP_NORESERVE reservation at GT_ARENA_BASE,
 * committed range by range with mprotect (pages materialise on first touch). Ranges that need a
 * second address (the uncached RAM alias, EDRAM mirrors) are memfd pages mapped MAP_SHARED. */
#define _GNU_SOURCE
#include "gt_arena.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000 /* Linux 4.17; older kernels ignore it, caught below */
#endif

static uint64_t g_arena_size;
static uint64_t g_preinit_size;
static gt_arena_status g_preinit_status = GT_ARENA_ERR_STATE;
static int g_last_os_error;

/* The shared RAM range (gt_arena_commit_shared) and every mapping outside the arena. */
static int g_shared_fd = -1;
static uint32_t g_shared_addr;
static uint64_t g_shared_size;
static struct {
    void *addr;
    size_t size;
    unsigned group;
} g_outside[16];
static unsigned g_outside_count;
static unsigned g_block_count;

/* Fixed guest blocks outside the arena reserved in preinit, so a randomized [heap] cannot occupy
 * addresses native game code writes directly (EDRAM at 0x04000000/0x44000000, RAM alias 0x48000000). */
static struct {
    uint32_t addr;
    uint64_t size;
} g_fixed[3];
static unsigned g_fixed_count;

static uint64_t round_up(uint64_t v, uint64_t a)
{
    return (v + a - 1u) & ~(a - 1u);
}

gt_arena_status gt_arena_reserve(uint64_t size)
{
    if (g_arena_size != 0u)
        return GT_ARENA_ERR_STATE;
    if (size < GT_ARENA_MIN_SIZE || size > GT_ARENA_MAX_SIZE)
        return GT_ARENA_ERR_SIZE;
    size = round_up(size, GT_ARENA_GRANULE);
    void *want = (void *)(uintptr_t)GT_ARENA_BASE;
    void *got = mmap(want, (size_t)size, PROT_NONE,
                     MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    if (got == MAP_FAILED) {
        g_last_os_error = errno;
        return errno == EEXIST ? GT_ARENA_ERR_OCCUPIED : GT_ARENA_ERR_NOMEM;
    }
    if (got != want) {
        /* A kernel without MAP_FIXED_NOREPLACE treats the address as a hint. */
        munmap(got, (size_t)size);
        g_last_os_error = EEXIST;
        return GT_ARENA_ERR_OCCUPIED;
    }
    g_arena_size = size;
    return GT_ARENA_OK;
}

static gt_arena_status reserve_fixed(uint32_t addr, uint64_t size)
{
    if (g_fixed_count == sizeof g_fixed / sizeof g_fixed[0])
        return GT_ARENA_ERR_STATE;
    if ((uint64_t)addr + size > 0x100000000ull)
        return GT_ARENA_ERR_RANGE;
    void *want = (void *)(uintptr_t)addr;
    void *got = mmap(want, (size_t)size, PROT_NONE,
                     MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    if (got == MAP_FAILED) {
        g_last_os_error = errno;
        return errno == EEXIST ? GT_ARENA_ERR_OCCUPIED : GT_ARENA_ERR_NOMEM;
    }
    if (got != want) {
        /* A kernel without MAP_FIXED_NOREPLACE treats the address as a hint. */
        munmap(got, (size_t)size);
        g_last_os_error = EEXIST;
        return GT_ARENA_ERR_OCCUPIED;
    }
    g_fixed[g_fixed_count].addr = addr;
    g_fixed[g_fixed_count].size = size;
    ++g_fixed_count;
    return GT_ARENA_OK;
}

static void release_fixed(void)
{
    for (unsigned i = 0; i < g_fixed_count; ++i)
        munmap((void *)(uintptr_t)g_fixed[i].addr, (size_t)g_fixed[i].size);
    g_fixed_count = 0u;
}

gt_arena_status gt_arena_reserve_preinit(uint64_t size)
{
    const gt_arena_status st = gt_arena_reserve(size);
    if (st != GT_ARENA_OK) {
        g_preinit_status = st;
        return st;
    }
    const uint64_t arena_hi = (uint64_t)GT_ARENA_BASE + g_arena_size;
    const uint64_t alias_size = size >= GT_ARENA_HLE_RAM_LARGE ? GT_ARENA_HLE_RAM_LARGE : GT_ARENA_HLE_RAM_SMALL;
    gt_arena_status fixed = reserve_fixed(GT_ARENA_EDRAM_BASE, GT_ARENA_EDRAM_SPAN);
    if (fixed == GT_ARENA_OK && arena_hi <= GT_ARENA_EDRAM_ALIAS_BASE)
        fixed = reserve_fixed(GT_ARENA_EDRAM_ALIAS_BASE, GT_ARENA_EDRAM_SPAN);
    if (fixed == GT_ARENA_OK && arena_hi <= GT_ARENA_RAM_ALIAS_BASE)
        fixed = reserve_fixed(GT_ARENA_RAM_ALIAS_BASE, alias_size);
    if (fixed != GT_ARENA_OK) {
        release_fixed();
        munmap((void *)(uintptr_t)GT_ARENA_BASE, (size_t)g_arena_size);
        g_arena_size = 0u;
        g_preinit_status = fixed;
        return fixed;
    }
    g_preinit_status = GT_ARENA_OK;
    g_preinit_size = round_up(size, GT_ARENA_GRANULE);
    return GT_ARENA_OK;
}

gt_arena_status gt_arena_preinit_args(int argc, char *const argv[])
{
    uint64_t size = GT_ARENA_DEFAULT_SIZE;
    const gt_arena_status parsed = gt_arena_ram_arg(argc, argv, &size);
    if (parsed != GT_ARENA_OK) {
        g_preinit_status = parsed;
        return parsed;
    }
    return gt_arena_reserve_preinit(size);
}

gt_arena_status gt_arena_verify_preinit(uint64_t size)
{
    if (size < GT_ARENA_MIN_SIZE || size > GT_ARENA_MAX_SIZE)
        return GT_ARENA_ERR_SIZE;
    const uint64_t want = round_up(size, GT_ARENA_GRANULE);
    if (g_arena_size != 0u)
        return (g_arena_size == want && g_preinit_size == want) ? GT_ARENA_OK : GT_ARENA_ERR_STATE;
    return g_preinit_status == GT_ARENA_OK ? GT_ARENA_ERR_STATE : g_preinit_status;
}

int gt_arena_describe_overlap(uint64_t size, char *out, size_t cap)
{
    if (out == NULL || cap == 0u)
        return 0;
    out[0] = '\0';
    const uint64_t hi = GT_ARENA_BASE + round_up(size, GT_ARENA_GRANULE);
    FILE *maps = fopen("/proc/self/maps", "r");
    if (maps == NULL)
        return 0;
    char line[768];
    int found = 0;
    while (fgets(line, sizeof line, maps) != NULL) {
        unsigned long long lo = 0, end = 0;
        if (sscanf(line, "%llx-%llx", &lo, &end) != 2)
            continue;
        if (lo < hi && end > GT_ARENA_BASE) {
            size_t n = strcspn(line, "\n");
            if (n >= cap)
                n = cap - 1u;
            memcpy(out, line, n);
            out[n] = '\0';
            found = 1;
            break;
        }
    }
    fclose(maps);
    return found;
}

gt_arena_status gt_arena_commit(uint32_t guest_addr, uint64_t size)
{
    if (g_arena_size == 0u)
        return GT_ARENA_ERR_STATE;
    const uint64_t lo = (uint64_t)guest_addr & ~(uint64_t)(GT_ARENA_GRANULE - 1u);
    const uint64_t hi = round_up((uint64_t)guest_addr + size, GT_ARENA_GRANULE);
    if (size == 0u || lo < GT_ARENA_BASE || hi > GT_ARENA_BASE + g_arena_size)
        return GT_ARENA_ERR_RANGE;
    if (mprotect((void *)(uintptr_t)lo, (size_t)(hi - lo), PROT_READ | PROT_WRITE) != 0) {
        g_last_os_error = errno;
        return GT_ARENA_ERR_NOMEM;
    }
    return GT_ARENA_OK;
}

static int shared_memory(const char *name, uint64_t size)
{
    const int fd = memfd_create(name, MFD_CLOEXEC);
    if (fd < 0) {
        g_last_os_error = errno;
        return -1;
    }
    if (ftruncate(fd, (off_t)size) != 0) {
        g_last_os_error = errno;
        close(fd);
        return -1;
    }
    return fd;
}

/* group: views of the same pages share one (0: guest RAM, 1..: gt_arena_map_block calls). */
static gt_arena_status map_outside(int fd, uint32_t addr, uint64_t size, unsigned group)
{
    if (g_outside_count == sizeof g_outside / sizeof g_outside[0])
        return GT_ARENA_ERR_STATE;
    const uint64_t end = (uint64_t)addr + size;
    if (addr % GT_ARENA_GRANULE != 0u || end > 0x100000000ull ||
        (end > GT_ARENA_BASE && addr < GT_ARENA_BASE + g_arena_size))
        return GT_ARENA_ERR_RANGE;
    int reserved = 0;
    for (unsigned i = 0; i < g_fixed_count; ++i) {
        if (addr >= g_fixed[i].addr && end <= (uint64_t)g_fixed[i].addr + g_fixed[i].size) {
            reserved = 1;
            break;
        }
    }
    void *want = (void *)(uintptr_t)addr;
    /* Our preinit reservation (PROT_NONE) is replaceable; anything else is never clobbered. */
    void *got = mmap(want, (size_t)size, PROT_READ | PROT_WRITE,
                     MAP_SHARED | (reserved ? MAP_FIXED : MAP_FIXED_NOREPLACE), fd, 0);
    if (got == MAP_FAILED) {
        g_last_os_error = errno;
        return errno == EEXIST ? GT_ARENA_ERR_OCCUPIED : GT_ARENA_ERR_NOMEM;
    }
    if (got != want) {
        munmap(got, (size_t)size);
        g_last_os_error = EEXIST;
        return GT_ARENA_ERR_OCCUPIED;
    }
    g_outside[g_outside_count].addr = got;
    g_outside[g_outside_count].size = (size_t)size;
    g_outside[g_outside_count].group = group;
    ++g_outside_count;
    return GT_ARENA_OK;
}

gt_arena_status gt_arena_commit_shared(uint32_t guest_addr, uint64_t size)
{
    if (g_arena_size == 0u || g_shared_fd >= 0)
        return GT_ARENA_ERR_STATE;
    if (size == 0u || guest_addr % GT_ARENA_GRANULE != 0u || size % GT_ARENA_GRANULE != 0u ||
        guest_addr < GT_ARENA_BASE || (uint64_t)guest_addr + size > GT_ARENA_BASE + g_arena_size)
        return GT_ARENA_ERR_RANGE;
    const int fd = shared_memory("gt-guest-ram", size);
    if (fd < 0)
        return GT_ARENA_ERR_NOMEM;
    /* MAP_FIXED only replaces pages of our own reservation. */
    if (mmap((void *)(uintptr_t)guest_addr, (size_t)size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) ==
        MAP_FAILED) {
        g_last_os_error = errno;
        close(fd);
        return GT_ARENA_ERR_NOMEM;
    }
    g_shared_fd = fd;
    g_shared_addr = guest_addr;
    g_shared_size = size;
    return GT_ARENA_OK;
}

gt_arena_status gt_arena_alias(uint32_t alias_addr)
{
    if (g_shared_fd < 0)
        return GT_ARENA_ERR_STATE;
    return map_outside(g_shared_fd, alias_addr, g_shared_size, 0u);
}

gt_arena_status gt_arena_map_block(uint64_t size, const uint32_t *addrs, unsigned count)
{
    if (size == 0u || size % GT_ARENA_GRANULE != 0u || addrs == NULL || count == 0u)
        return GT_ARENA_ERR_RANGE;
    const int fd = shared_memory("gt-guest-block", size);
    if (fd < 0)
        return GT_ARENA_ERR_NOMEM;
    gt_arena_status st = GT_ARENA_OK;
    ++g_block_count;
    for (unsigned i = 0; i < count && st == GT_ARENA_OK; ++i)
        st = map_outside(fd, addrs[i], size, g_block_count);
    close(fd); /* the mappings keep the pages */
    return st;
}

static int write_all(int fd, const char *p, size_t n)
{
    while (n != 0u) {
        const ssize_t w = write(fd, p, n);
        if (w <= 0)
            return -1;
        p += w;
        n -= (size_t)w;
    }
    return 0;
}

/* Replaces every view of one group of shared pages by a view of a copy of them. */
static gt_arena_status privatize_group(char *ram, size_t ram_size, unsigned group)
{
    char *from = ram;
    size_t size = ram_size;
    for (unsigned i = 0; from == NULL && i < g_outside_count; ++i) {
        if (g_outside[i].group == group) {
            from = g_outside[i].addr;
            size = g_outside[i].size;
        }
    }
    if (from == NULL)
        return GT_ARENA_OK;
    const int fd = shared_memory("gt-guest-copy", size);
    if (fd < 0)
        return GT_ARENA_ERR_NOMEM;
    int failed = write_all(fd, from, size);
    if (!failed && ram != NULL)
        failed = mmap(ram, size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED;
    for (unsigned i = 0; !failed && i < g_outside_count; ++i)
        if (g_outside[i].group == group)
            failed = mmap(g_outside[i].addr, size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) ==
                     MAP_FAILED;
    if (failed)
        g_last_os_error = errno;
    close(fd);
    return failed ? GT_ARENA_ERR_NOMEM : GT_ARENA_OK;
}

gt_arena_status gt_arena_privatize(void)
{
    if (g_shared_fd < 0)
        return GT_ARENA_ERR_STATE;
    gt_arena_status st = privatize_group((char *)(uintptr_t)g_shared_addr, (size_t)g_shared_size, 0u);
    for (unsigned g = 1u; g <= g_block_count && st == GT_ARENA_OK; ++g)
        st = privatize_group(NULL, 0u, g);
    return st;
}

void gt_arena_release(void)
{
    for (unsigned i = 0; i < g_outside_count; ++i)
        munmap(g_outside[i].addr, g_outside[i].size);
    g_outside_count = 0u;
    g_block_count = 0u;
    release_fixed();
    if (g_shared_fd >= 0) {
        close(g_shared_fd);
        g_shared_fd = -1;
        g_shared_size = 0u;
    }
    if (g_arena_size == 0u)
        return;
    munmap((void *)(uintptr_t)GT_ARENA_BASE, (size_t)g_arena_size);
    g_arena_size = 0u;
}

int gt_code_writable(void *lo, size_t size, int writable)
{
    return mprotect(lo, size, PROT_READ | PROT_EXEC | (writable ? PROT_WRITE : 0));
}

uint64_t gt_arena_size(void)
{
    return g_arena_size;
}

uintptr_t gt_image_end(void)
{
    extern char _end[]; /* GNU ld: first byte past .bss */
    return (uintptr_t)_end;
}

gt_arena_status gt_arena_check_image(void)
{
    extern char __executable_start[];
    return gt_image_end() <= GT_ARENA_BASE || (uintptr_t)__executable_start >= GT_ARENA_BASE + g_arena_size
               ? GT_ARENA_OK
               : GT_ARENA_ERR_IMAGE;
}

int gt_arena_last_os_error(void)
{
    return g_last_os_error;
}
