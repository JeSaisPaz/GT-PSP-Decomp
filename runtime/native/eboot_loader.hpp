// EBOOT loader for the native x64 build (runtime/native, G2).
//
// The decrypted EBOOT (player's disc, build/EBOOT.dec.BIN) is loaded at its guest addresses with
// the recompiled build's own loader call (Elf32Image::load_and_relocate at
// psprecomp::kDefaultPspUserLoadBase), so guest RAM after loading is byte-identical to the
// recompiled build. Native code then needs the data words that hold code addresses (vtables,
// function-pointer tables, .ctors) to point at native functions instead: load_eboot() lists them
// and relocate_code_pointers() rewrites the ones the guest->native table knows.
#pragma once

#include "psprecomp/elf32.hpp"
#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

namespace gt::native {

// A relocated data word (R_MIPS_32 outside executable and loader-metadata sections) whose value
// is a guest code address.
struct CodePointerWord {
    std::uint32_t address{}; // guest address of the word
    std::uint32_t target{};  // guest code address it holds after relocation
};

struct GuestRange {
    std::uint32_t lo{};
    std::uint32_t hi{}; // exclusive
    std::string name;
};

struct EbootImage {
    explicit EbootImage(psprecomp::Elf32Image image) : elf(std::move(image)) {}

    psprecomp::Elf32Image elf;
    psprecomp::RelocationStats relocations{};
    psprecomp::PspModuleInfo module{};
    std::vector<psprecomp::PspImport> imports; // scan order = HLE import slot
    std::uint32_t load_base{};
    std::uint32_t image_end{};            // first guest byte past the PT_LOAD segments
    std::vector<GuestRange> code;         // executable sections (runtime addresses)
    std::vector<CodePointerWord> code_pointers;

    [[nodiscard]] bool is_code(std::uint32_t address) const noexcept;
    [[nodiscard]] std::uint32_t entry() const noexcept { return elf.runtime_entry(load_base); }
};

// Loads and relocates the ELF into rt.memory() exactly like gt_headless, then reads module info,
// the import table and the code-pointer words. Throws psprecomp::Error on a malformed image.
EbootImage load_eboot(psprecomp::Runtime &rt, const std::filesystem::path &elf_path,
                      std::uint32_t load_base = psprecomp::kDefaultPspUserLoadBase);

struct CodePointerRelocation {
    std::size_t rewritten{};
    std::vector<CodePointerWord> unresolved; // no table entry (jump tables, mid-function labels, gaps)
};

// Rewrites every listed word whose target has gt_native_fn_for_guest() to the native address.
// Unresolved words keep their guest address.
CodePointerRelocation relocate_code_pointers(psprecomp::GuestMemory &memory,
                                             const std::vector<CodePointerWord> &words);

} // namespace gt::native
