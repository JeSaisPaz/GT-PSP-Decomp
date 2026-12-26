// Guest arena: --ram parsing, fixed-address reservation, commit, and refusal when the range is taken.
#include "gt_arena.h"

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <sys/mman.h>

#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif

static int g_failures = 0;
#define CHECK(cond)                                                                    \
    do {                                                                               \
        if (!(cond)) {                                                                 \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                              \
        }                                                                              \
    } while (0)

static void test_parse_size()
{
    std::uint64_t v = 0;
    CHECK(gt_arena_parse_size("512M", &v) == GT_ARENA_OK && v == (512ull << 20));
    CHECK(gt_arena_parse_size("512mib", &v) == GT_ARENA_OK && v == (512ull << 20));
    CHECK(gt_arena_parse_size("1G", &v) == GT_ARENA_OK && v == (1ull << 30));
    CHECK(gt_arena_parse_size("3584MB", &v) == GT_ARENA_OK && v == GT_ARENA_MAX_SIZE);
    CHECK(gt_arena_parse_size("0x20000000", &v) == GT_ARENA_OK && v == 0x20000000ull);
    CHECK(gt_arena_parse_size("65536k", &v) == GT_ARENA_OK && v == (64ull << 20));
    CHECK(gt_arena_parse_size("33554432", &v) == GT_ARENA_OK && v == (32ull << 20));
    CHECK(gt_arena_parse_size("", &v) == GT_ARENA_ERR_SIZE);
    CHECK(gt_arena_parse_size("M", &v) == GT_ARENA_ERR_SIZE);
    CHECK(gt_arena_parse_size("12Q", &v) == GT_ARENA_ERR_SIZE);
    CHECK(gt_arena_parse_size("1Gx", &v) == GT_ARENA_ERR_SIZE);
    CHECK(gt_arena_parse_size("99999999999999999999", &v) == GT_ARENA_ERR_SIZE);
    CHECK(gt_arena_parse_size("0xffffffffffffffffG", &v) == GT_ARENA_ERR_SIZE);
}

static void test_ram_arg()
{
    std::uint64_t v = 0;
    char a0[] = "gt_native", a1[] = "--elf", a2[] = "x.bin", a3[] = "--ram", a4[] = "1G";
    char *with_space[] = {a0, a1, a2, a3, a4};
    CHECK(gt_arena_ram_arg(5, with_space, &v) == GT_ARENA_OK && v == (1ull << 30));
    char *absent[] = {a0, a1, a2};
    CHECK(gt_arena_ram_arg(3, absent, &v) == GT_ARENA_OK && v == GT_ARENA_DEFAULT_SIZE);
    char e1[] = "--ram=256M";
    char *with_eq[] = {a0, e1};
    CHECK(gt_arena_ram_arg(2, with_eq, &v) == GT_ARENA_OK && v == (256ull << 20));
    char *missing_value[] = {a0, a3};
    CHECK(gt_arena_ram_arg(2, missing_value, &v) == GT_ARENA_ERR_SIZE);
    char small[] = "--ram=16M", huge[] = "--ram=4G", junk[] = "--ram=lots";
    char *too_small[] = {a0, small};
    char *too_big[] = {a0, huge};
    char *not_a_size[] = {a0, junk};
    CHECK(gt_arena_ram_arg(2, too_small, &v) == GT_ARENA_ERR_SIZE);
    CHECK(gt_arena_ram_arg(2, too_big, &v) == GT_ARENA_ERR_SIZE);
    CHECK(gt_arena_ram_arg(2, not_a_size, &v) == GT_ARENA_ERR_SIZE);
}

static void test_reserve_commit_release()
{
    CHECK(gt_arena_check_image() == GT_ARENA_OK);
    CHECK(gt_image_end() < GT_ARENA_BASE);
    CHECK(gt_arena_commit(GT_ARENA_BASE, 4096) == GT_ARENA_ERR_STATE);
    CHECK(gt_arena_reserve(16ull << 20) == GT_ARENA_ERR_SIZE);
    CHECK(gt_arena_reserve(GT_ARENA_MAX_SIZE + GT_ARENA_GRANULE) == GT_ARENA_ERR_SIZE);

    CHECK(gt_arena_reserve(64ull << 20) == GT_ARENA_OK);
    CHECK(gt_arena_size() == (64ull << 20));
    CHECK(gt_arena_reserve(64ull << 20) == GT_ARENA_ERR_STATE);
    CHECK(gt_arena_commit(GT_ARENA_BASE, 1u << 20) == GT_ARENA_OK);
    auto *lo = reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(GT_ARENA_BASE));
    auto *hi = reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(GT_ARENA_BASE + (1u << 20) - 4u));
    CHECK(*lo == 0u && *hi == 0u); // committed pages start zeroed
    *lo = 0xdeadbeefu;
    *hi = 0x01234567u;
    CHECK(*lo == 0xdeadbeefu && *hi == 0x01234567u);
    CHECK(gt_arena_commit(GT_ARENA_BASE - GT_ARENA_GRANULE, 4096) == GT_ARENA_ERR_RANGE);
    CHECK(gt_arena_commit(GT_ARENA_BASE + (64u << 20) - 4096u, 8192) == GT_ARENA_ERR_RANGE);
    gt_arena_release();
    CHECK(gt_arena_size() == 0u);
}

static void test_occupied_range_is_refused()
{
    // Something else already owns one page in the middle of the would-be arena.
    void *const page_addr = reinterpret_cast<void *>(static_cast<std::uintptr_t>(GT_ARENA_BASE + 0x00100000u));
    void *page = mmap(page_addr, 4096, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    CHECK(page == page_addr);
    if (page != page_addr) return;
    std::memcpy(page, "owner", 6);
    CHECK(gt_arena_reserve(64ull << 20) == GT_ARENA_ERR_OCCUPIED);
    CHECK(gt_arena_size() == 0u);
    CHECK(std::memcmp(page, "owner", 6) == 0); // the reservation attempt did not clobber it
    char conflict[256];
    CHECK(gt_arena_describe_overlap(64ull << 20, conflict, sizeof conflict) == 1);
    CHECK(std::strstr(conflict, "08100000-") != nullptr);
    CHECK(gt_arena_reserve_preinit(64ull << 20) == GT_ARENA_ERR_OCCUPIED);
    CHECK(gt_arena_verify_preinit(64ull << 20) == GT_ARENA_ERR_OCCUPIED);
    munmap(page, 4096);
    CHECK(gt_arena_reserve(GT_ARENA_MIN_SIZE) == GT_ARENA_OK);
    gt_arena_release();
}

static void test_preinit_reservation()
{
    CHECK(gt_arena_verify_preinit(64ull << 20) == GT_ARENA_ERR_STATE); // main has not run preinit
    CHECK(gt_arena_reserve_preinit(64ull << 20) == GT_ARENA_OK);
    CHECK(gt_arena_size() == (64ull << 20));
    CHECK(gt_arena_verify_preinit(64ull << 20) == GT_ARENA_OK);
    CHECK(gt_arena_verify_preinit(32ull << 20) == GT_ARENA_ERR_STATE);
    gt_arena_release();
}

static bool maps_has_line(const char *begin)
{
    FILE *f = std::fopen("/proc/self/maps", "r");
    if (f == nullptr) return false;
    char line[512];
    bool found = false;
    while (std::fgets(line, sizeof line, f) != nullptr) {
        if (std::strncmp(line, begin, std::strlen(begin)) == 0) {
            found = true;
            // Protected reservation, anonymous (no path).
            const char *perms = line + std::strlen(begin);
            if (std::strncmp(perms, " ---p ", 6) != 0) found = false;
            break;
        }
    }
    std::fclose(f);
    return found;
}

// The host heap is randomized: before this reservation, EDRAM at 0x04000000 was only mapped in
// make_arena_runtime, after loading the game image had grown [heap] across it. Guest code writes
// that window directly, so those writes hit heap objects (free_fiber crash at 63.9 s).
static void test_preinit_reserves_guest_blocks()
{
    CHECK(gt_arena_reserve_preinit(64ull << 20) == GT_ARENA_OK);
    CHECK(maps_has_line("04000000-04800000"));
    CHECK(maps_has_line("44000000-44800000"));
    CHECK(maps_has_line("48000000-4c000000"));
    // Something that tries to grow the heap over a guest block must be refused.
    errno = 0;
    void *const stolen = mmap(reinterpret_cast<void *>(static_cast<std::uintptr_t>(0x04000000u)), 0x200000u,
                              PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    CHECK(stolen == MAP_FAILED && errno == EEXIST);
    if (stolen != MAP_FAILED) munmap(stolen, 0x200000u);
    // The shared views still replace our own reservations: EDRAM mirrors, uncached mirrors, RAM alias.
    CHECK(gt_arena_commit_shared(GT_ARENA_BASE, 64ull << 20) == GT_ARENA_OK);
    CHECK(gt_arena_alias(0x48000000u) == GT_ARENA_OK);
    std::uint32_t edram[8];
    for (std::uint32_t i = 0; i < 4u; ++i) {
        edram[i] = 0x04000000u + i * 0x200000u;
        edram[4u + i] = 0x44000000u + i * 0x200000u;
    }
    CHECK(gt_arena_map_block(0x200000u, edram, 8u) == GT_ARENA_OK);
    *reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(0x04000010u)) = 0x5EEDF00Du;
    CHECK(*reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(0x04600010u)) == 0x5EEDF00Du);
    CHECK(*reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(0x44600010u)) == 0x5EEDF00Du);
    gt_arena_release();
    // After release the addresses are free for the next owner (no stale reservation).
    void *const free_again = mmap(reinterpret_cast<void *>(static_cast<std::uintptr_t>(0x04000000u)), 4096u,
                                  PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    CHECK(free_again == reinterpret_cast<void *>(static_cast<std::uintptr_t>(0x04000000u)));
    if (free_again != MAP_FAILED) munmap(free_again, 4096u);
}

int main()
{
    test_parse_size();
    test_ram_arg();
    test_reserve_commit_release();
    test_preinit_reservation();
    test_preinit_reserves_guest_blocks();
    test_occupied_range_is_refused();
    if (g_failures == 0) std::puts("native_arena_tests: ok");
    return g_failures == 0 ? 0 : 1;
}
