/* Windows backend of the guest arena: VirtualAlloc reservation at GT_ARENA_BASE. Ranges that need a second
 * address are views of a section object. A view cannot replace part of a reservation, so gt_arena_commit_shared()
 * gives the reservation up and takes the same range again right away; it runs before the process has threads.
 * The program links with a high image base, so only the arena uses low addresses. */
#include "gt_arena.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static uint64_t g_arena_size;
static int g_last_os_error;
static HANDLE g_shared;
static uint64_t g_shared_size;
static void *g_views[16];
static unsigned g_view_count;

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
    void *got = VirtualAlloc(want, (SIZE_T)size, MEM_RESERVE, PAGE_NOACCESS);
    if (got == NULL) {
        g_last_os_error = (int)GetLastError();
        return g_last_os_error == ERROR_INVALID_ADDRESS ? GT_ARENA_ERR_OCCUPIED : GT_ARENA_ERR_NOMEM;
    }
    if (got != want) {
        VirtualFree(got, 0, MEM_RELEASE);
        g_last_os_error = ERROR_INVALID_ADDRESS;
        return GT_ARENA_ERR_OCCUPIED;
    }
    g_arena_size = size;
    return GT_ARENA_OK;
}

gt_arena_status gt_arena_reserve_in_main(uint64_t size, int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    return gt_arena_reserve(size);
}

gt_arena_status gt_arena_commit(uint32_t guest_addr, uint64_t size)
{
    if (g_arena_size == 0u)
        return GT_ARENA_ERR_STATE;
    const uint64_t lo = (uint64_t)guest_addr & ~(uint64_t)(GT_ARENA_GRANULE - 1u);
    const uint64_t hi = round_up((uint64_t)guest_addr + size, GT_ARENA_GRANULE);
    if (size == 0u || lo < GT_ARENA_BASE || hi > GT_ARENA_BASE + g_arena_size)
        return GT_ARENA_ERR_RANGE;
    if (VirtualAlloc((void *)(uintptr_t)lo, (SIZE_T)(hi - lo), MEM_COMMIT, PAGE_READWRITE) == NULL) {
        g_last_os_error = (int)GetLastError();
        return GT_ARENA_ERR_NOMEM;
    }
    return GT_ARENA_OK;
}

static HANDLE shared_memory(uint64_t size)
{
    HANDLE h = CreateFileMappingW(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, (DWORD)(size >> 32), (DWORD)size, NULL);
    if (h == NULL)
        g_last_os_error = (int)GetLastError();
    return h;
}

static gt_arena_status map_view(HANDLE section, uint32_t addr, uint64_t size)
{
    if (g_view_count == sizeof g_views / sizeof g_views[0])
        return GT_ARENA_ERR_STATE;
    void *want = (void *)(uintptr_t)addr;
    if (MapViewOfFileEx(section, FILE_MAP_ALL_ACCESS, 0, 0, (SIZE_T)size, want) == NULL) {
        g_last_os_error = (int)GetLastError();
        return g_last_os_error == ERROR_INVALID_ADDRESS ? GT_ARENA_ERR_OCCUPIED : GT_ARENA_ERR_NOMEM;
    }
    g_views[g_view_count++] = want;
    return GT_ARENA_OK;
}

static gt_arena_status map_outside(HANDLE section, uint32_t addr, uint64_t size)
{
    const uint64_t end = (uint64_t)addr + size;
    if (addr % GT_ARENA_GRANULE != 0u || end > 0x100000000ull ||
        (end > GT_ARENA_BASE && addr < GT_ARENA_BASE + g_arena_size))
        return GT_ARENA_ERR_RANGE;
    return map_view(section, addr, size);
}

gt_arena_status gt_arena_commit_shared(uint32_t guest_addr, uint64_t size)
{
    if (g_arena_size == 0u || g_shared != NULL)
        return GT_ARENA_ERR_STATE;
    if (guest_addr != GT_ARENA_BASE || size == 0u || size % GT_ARENA_GRANULE != 0u || size > g_arena_size)
        return GT_ARENA_ERR_RANGE;
    g_shared = shared_memory(size);
    if (g_shared == NULL)
        return GT_ARENA_ERR_NOMEM;
    VirtualFree((void *)(uintptr_t)GT_ARENA_BASE, 0, MEM_RELEASE);
    const gt_arena_status st = map_view(g_shared, guest_addr, size);
    if (st != GT_ARENA_OK)
        return st;
    if (size < g_arena_size && VirtualAlloc((void *)(uintptr_t)(GT_ARENA_BASE + size), (SIZE_T)(g_arena_size - size),
                                            MEM_RESERVE, PAGE_NOACCESS) == NULL) {
        g_last_os_error = (int)GetLastError();
        return GT_ARENA_ERR_OCCUPIED;
    }
    g_shared_size = size;
    return GT_ARENA_OK;
}

gt_arena_status gt_arena_alias(uint32_t alias_addr)
{
    return g_shared_size == 0u ? GT_ARENA_ERR_STATE : map_outside(g_shared, alias_addr, g_shared_size);
}

gt_arena_status gt_arena_map_block(uint64_t size, const uint32_t *addrs, unsigned count)
{
    if (size == 0u || size % GT_ARENA_GRANULE != 0u || addrs == NULL || count == 0u)
        return GT_ARENA_ERR_RANGE;
    HANDLE section = shared_memory(size);
    if (section == NULL)
        return GT_ARENA_ERR_NOMEM;
    gt_arena_status st = GT_ARENA_OK;
    for (unsigned i = 0; i < count && st == GT_ARENA_OK; ++i)
        st = map_outside(section, addrs[i], size);
    CloseHandle(section); /* the views keep the pages */
    return st;
}

void gt_arena_release(void)
{
    while (g_view_count != 0u)
        UnmapViewOfFile(g_views[--g_view_count]);
    if (g_shared != NULL) {
        CloseHandle(g_shared);
        g_shared = NULL;
    }
    if (g_arena_size == 0u)
        return;
    VirtualFree((void *)(uintptr_t)(GT_ARENA_BASE + (g_shared_size < g_arena_size ? g_shared_size : 0u)), 0, MEM_RELEASE);
    g_shared_size = 0u;
    g_arena_size = 0u;
}

/* Only the game image's file pages are patched (game_image.cpp); never writable and executable at once. */
int gt_code_writable(void *lo, size_t size, int writable)
{
    DWORD old;
    return VirtualProtect(lo, size, writable ? PAGE_WRITECOPY : PAGE_EXECUTE_READ, &old) ? 0 : -1;
}

uint64_t gt_arena_size(void)
{
    return g_arena_size;
}

uintptr_t gt_image_end(void)
{
    const unsigned char *image = (const unsigned char *)GetModuleHandleW(NULL);
    const IMAGE_DOS_HEADER *dos = (const IMAGE_DOS_HEADER *)image;
    const IMAGE_NT_HEADERS *nt = (const IMAGE_NT_HEADERS *)(image + dos->e_lfanew);
    return (uintptr_t)image + nt->OptionalHeader.SizeOfImage;
}

gt_arena_status gt_arena_check_image(void)
{
    return gt_image_end() <= GT_ARENA_BASE || (uintptr_t)GetModuleHandleW(NULL) >= GT_ARENA_BASE + g_arena_size
               ? GT_ARENA_OK
               : GT_ARENA_ERR_IMAGE;
}

int gt_arena_last_os_error(void)
{
    return g_last_os_error;
}
