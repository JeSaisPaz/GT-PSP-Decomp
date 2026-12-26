// EBOOT loader for the native build: see eboot_loader.hpp.
#include "eboot_loader.hpp"

#include "gt_native_fn.h"
#include "psprecomp/common.hpp"

#include <algorithm>
#include <string_view>

namespace gt::native {
namespace {
constexpr std::uint32_t kShfAlloc = 0x2u;
constexpr std::uint32_t kShfExecInstr = 0x4u;
constexpr std::uint32_t kPtLoad = 1u;
constexpr std::uint32_t kRMips32 = 2u;

// Sections whose code addresses only the loader or the MIPS unwinder read: import/export
// tables, module info and C++ EH data stay guest addresses.
bool keeps_guest_code_addresses(std::string_view name)
{
    for (std::string_view prefix : {".lib.ent", ".lib.stub", ".rodata.sceModuleInfo", ".rodata.sceResident",
                                    ".rodata.sceNid", ".eh_frame", ".gcc_except_table"}) {
        if (name.substr(0, prefix.size()) == prefix) return true;
    }
    return false;
}
} // namespace

bool EbootImage::is_code(std::uint32_t address) const noexcept
{
    return std::any_of(code.begin(), code.end(),
                       [address](const GuestRange &r) { return address >= r.lo && address < r.hi; });
}

EbootImage load_eboot(psprecomp::Runtime &rt, const std::filesystem::path &elf_path, std::uint32_t load_base)
{
    EbootImage img{psprecomp::Elf32Image::from_file(elf_path)};
    img.load_base = load_base;
    // Same call as runtime/app/gt_headless.cpp: guest RAM matches the recompiled build byte for byte.
    img.relocations = img.elf.load_and_relocate(rt.memory(), load_base);
    auto module = img.elf.find_module_info(rt.memory(), load_base);
    if (!module) throw psprecomp::Error("module info not found in " + elf_path.string());
    img.module = *module;
    img.imports = img.elf.scan_imports(rt.memory(), img.module);

    for (std::size_t i = 0; i < img.elf.segments().size(); ++i) {
        const auto &seg = img.elf.segments()[i];
        if (seg.type != kPtLoad) continue;
        img.image_end = std::max(img.image_end, img.elf.segment_runtime_address(i, load_base) + seg.memory_size);
    }

    std::vector<GuestRange> data; // allocated, non-executable, whose code pointers become native
    for (const auto &s : img.elf.sections()) {
        if ((s.flags & kShfAlloc) == 0u || s.size == 0u) continue;
        const std::uint32_t lo = img.elf.section_runtime_address(s, load_base);
        GuestRange r{lo, lo + s.size, s.name};
        if ((s.flags & kShfExecInstr) != 0u) img.code.push_back(std::move(r));
        else if (!keeps_guest_code_addresses(s.name)) data.push_back(std::move(r));
    }
    std::sort(data.begin(), data.end(), [](const GuestRange &a, const GuestRange &b) { return a.lo < b.lo; });

    const auto &mem = rt.memory();
    for (const auto &site : img.elf.relocation_sites(load_base)) {
        if (site.type != kRMips32) continue;
        auto it = std::upper_bound(data.begin(), data.end(), site.patch_address,
                                   [](std::uint32_t a, const GuestRange &r) { return a < r.lo; });
        if (it == data.begin() || site.patch_address + 4u > std::prev(it)->hi) continue;
        const std::uint32_t target = mem.load32(site.patch_address);
        if (img.is_code(target)) img.code_pointers.push_back({site.patch_address, target});
    }
    return img;
}

CodePointerRelocation relocate_code_pointers(psprecomp::GuestMemory &memory, const std::vector<CodePointerWord> &words)
{
    CodePointerRelocation out;
    for (const auto &w : words) {
        const void *fn = gt_native_fn_for_guest(w.target);
        const auto native = reinterpret_cast<std::uintptr_t>(fn);
        if (fn == nullptr || native > 0xFFFFFFFFu) {
            out.unresolved.push_back(w);
            continue;
        }
        memory.store32(w.address, static_cast<std::uint32_t>(native));
        ++out.rewritten;
    }
    return out;
}

} // namespace gt::native
