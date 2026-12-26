// Kernel boot state for the native build: the same HLE objects gt_headless creates before
// module_start runs (runtime/app/gt_headless.cpp), so both builds start from one guest state.
#pragma once

#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <string>

namespace gt::native {

struct KernelBoot {
    std::uint32_t gp{};          // module info gp
    std::uint32_t entry{};       // guest entry address (module_start)
    std::uint32_t image_lo{};    // loaded image [lo, hi) reserved in user memory; lo == hi: none
    std::uint32_t image_hi{};
    std::string module_args{"disc0:/PSP_GAME/SYSDIR/EBOOT.BIN"}; // PPSSPP's module_start argp block
};

// User memory, the boot kernel UIDs (idle0, idle1, module, root), the root thread record and stack,
// the runtime return trampolines (0x0 thread return, 0x4 callback return, 0xC deferred HLE) and
// rt.cpu() ready to enter boot.entry on the root thread. Call after gt::hle::register_all.
void boot_kernel(psprecomp::Runtime &rt, const KernelBoot &boot);

} // namespace gt::native
