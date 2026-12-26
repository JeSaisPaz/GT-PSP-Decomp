// EBOOT loader: guest RAM in the arena equals the recompiled build's load (the same lcs-recomp
// loader into a plain GuestMemory, as gt_headless does), and code-pointer words are listed and
// relocated through the guest->native table. Needs build/EBOOT.dec.BIN; skips (77) without it.
#include "eboot_loader.hpp"
#include "guest_ram.hpp"
#include "arena_preinit.h"
#include "gt_native_fn.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <string>

static int g_failures = 0;
#define CHECK(cond)                                                                    \
    do {                                                                               \
        if (!(cond)) {                                                                 \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                              \
        }                                                                              \
    } while (0)

extern "C" std::uint32_t loader_test_native_target(std::uint32_t a) { return a + 1u; }

int main(int argc, char **argv)
{
    const std::filesystem::path eboot = argc > 1 ? argv[1] : GT_REPO_ROOT "/build/EBOOT.dec.BIN";
    if (!std::filesystem::exists(eboot)) {
        std::printf("native_loader_tests: skipped (no %s)\n", eboot.string().c_str());
        return 77;
    }
    if (const gt_arena_status st = gt_arena_verify_preinit(64ull << 20); st != GT_ARENA_OK) {
        std::fprintf(stderr, "arena reserve failed: %s\n", gt_arena_status_str(st));
        return 1;
    }
    gt::native::GuestMappings mappings;
    auto rt = gt::native::make_arena_runtime(gt::native::kHleRamSmall, &mappings);
    auto *const arena = reinterpret_cast<std::uint8_t *>(static_cast<std::uintptr_t>(GT_ARENA_BASE));
    CHECK(rt->memory().ram_view().data() == arena);
    CHECK(rt->memory().ram_view().size() == gt::native::kHleRamSmall);

    // Native code and the HLE see the same bytes through the PSP's aliases: a native store to the
    // uncached RAM alias or to an EDRAM mirror is what GuestMemory reads at the canonical address.
    CHECK(mappings.ram_uncached_alias && mappings.edram);
    if (mappings.ram_uncached_alias) {
        *reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(gt::native::kUncachedRamAlias + 0x7ff0u)) =
            0xA1B2C3D4u;
        CHECK(rt->memory().load32(GT_ARENA_BASE + 0x7ff0u) == 0xA1B2C3D4u);
        rt->memory().store32(GT_ARENA_BASE + 0x7ff0u, 0u);
    }
    if (mappings.edram) {
        *reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(0x44600010u)) = 0x5EEDF00Du;
        CHECK(rt->memory().load32(gt::native::kEdramBase + 0x10u) == 0x5EEDF00Du);
        CHECK(*reinterpret_cast<volatile std::uint32_t *>(static_cast<std::uintptr_t>(0x04200010u)) == 0x5EEDF00Du);
        rt->memory().store32(gt::native::kEdramBase + 0x10u, 0u);
    }

    gt::native::EbootImage img = gt::native::load_eboot(*rt, eboot);

    // Reference: the recompiled build's loader path into its own GuestMemory.
    psprecomp::GuestMemory ref(gt::native::kHleRamSmall);
    const auto ref_elf = psprecomp::Elf32Image::from_file(eboot);
    const auto ref_stats = ref_elf.load_and_relocate(ref, psprecomp::kDefaultPspUserLoadBase);
    CHECK(img.relocations.total == ref_stats.total && img.relocations.invalid == ref_stats.invalid);
    CHECK(img.load_base == psprecomp::kDefaultPspUserLoadBase);
    CHECK(img.image_end > img.load_base && img.image_end <= GT_ARENA_BASE + gt::native::kHleRamSmall);

    // Every allocated section, and the whole image, byte-identical.
    int data_sections = 0;
    for (const auto &s : img.elf.sections()) {
        if ((s.flags & 0x2u) == 0u || s.size == 0u) continue;
        const std::uint32_t off = img.elf.section_runtime_address(s) - GT_ARENA_BASE;
        const bool same = std::memcmp(arena + off, ref.bytes().data() + off, s.size) == 0;
        if (!same) std::fprintf(stderr, "section %s differs from the recompiled load\n", s.name.c_str());
        CHECK(same);
        if (s.name.rfind(".rodata", 0) == 0 || s.name == ".data" || s.name.rfind(".bss", 0) == 0 ||
            s.name == ".sbss")
            ++data_sections;
    }
    CHECK(data_sections > 100); // .rodata*, .data, .sbss, .bss* of this EBOOT
    const std::uint32_t img_off = img.load_base - GT_ARENA_BASE;
    CHECK(std::memcmp(arena + img_off, ref.bytes().data() + img_off, img.image_end - img.load_base) == 0);

    // Import table (HLE slots) as the recompiled codegen sees it.
    const auto ref_module = ref_elf.find_module_info(ref, psprecomp::kDefaultPspUserLoadBase);
    CHECK(ref_module.has_value());
    if (ref_module) {
        const auto ref_imports = ref_elf.scan_imports(ref, *ref_module);
        CHECK(img.imports.size() == ref_imports.size() && img.imports.size() == 329u);
        for (std::size_t i = 0; i < std::min(img.imports.size(), ref_imports.size()); ++i)
            CHECK(img.imports[i].nid == ref_imports[i].nid && img.imports[i].stub_address == ref_imports[i].stub_address);
    }

    // Code-pointer words: inside non-code sections, pointing into code; .ctors is all code pointers.
    CHECK(!img.code_pointers.empty());
    std::map<std::string, int> per_section;
    for (const auto &w : img.code_pointers) {
        CHECK(img.is_code(w.target));
        CHECK(!img.is_code(w.address));
        CHECK(rt->memory().load32(w.address) == w.target);
        for (const auto &s : img.elf.sections()) {
            const std::uint32_t lo = img.elf.section_runtime_address(s);
            if ((s.flags & 0x2u) != 0u && w.address >= lo && w.address < lo + s.size) ++per_section[s.name];
        }
    }
    CHECK(per_section[".ctors"] > 0);
    CHECK(per_section.count(".lib.stub") == 0 && per_section.count(".eh_frame") == 0);
    for (const auto &[name, n] : per_section) std::printf("  code pointers in %-24s %6d\n", name.c_str(), n);

    // With an empty table nothing is rewritten.
    gt_native_fn_clear();
    auto none = gt::native::relocate_code_pointers(rt->memory(), img.code_pointers);
    CHECK(none.rewritten == 0u && none.unresolved.size() == img.code_pointers.size());

    // One table entry rewrites exactly the words holding that target.
    const std::uint32_t target = img.code_pointers.front().target;
    std::size_t holders = 0;
    for (const auto &w : img.code_pointers) holders += w.target == target ? 1u : 0u;
    const GtNativeFnEntry entry{target, reinterpret_cast<const void *>(&loader_test_native_target)};
    CHECK(gt_native_fn_register(&entry, 1) == 0);
    CHECK(gt_native_fn_for_guest(target) == entry.native_fn);
    CHECK(gt_guest_for_native_fn(entry.native_fn) == target);
    const auto native_u32 = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(entry.native_fn));
    CHECK(gt_native_code_to_guest(native_u32) == target);
    CHECK(gt_native_code_to_guest(target) == target);
    const GtNativeFnEntry clash{target, reinterpret_cast<const void *>(&main)};
    CHECK(gt_native_fn_register(&clash, 1) == -1 && gt_native_fn_for_guest(target) == entry.native_fn);
    auto one = gt::native::relocate_code_pointers(rt->memory(), img.code_pointers);
    CHECK(one.rewritten == holders && one.unresolved.size() == img.code_pointers.size() - holders);
    for (const auto &w : img.code_pointers)
        CHECK(rt->memory().load32(w.address) == (w.target == target ? native_u32 : w.target));
    gt_native_fn_clear();

    std::printf("native_loader_tests: %zu relocations, %zu code-pointer words, image end 0x%08x: %s\n",
                static_cast<std::size_t>(img.relocations.total), img.code_pointers.size(), img.image_end,
                g_failures == 0 ? "ok" : "FAILED");
    return g_failures == 0 ? 0 : 1;
}
