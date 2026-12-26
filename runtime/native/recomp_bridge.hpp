// Hybrid builds: runs the RECOMPILED version (work/recomp/generated units) of chosen EBOOT functions
// inside the native build, chosen at run time (gt_native --recomp-list).
//
//   native -> recompiled  the native function's entry is patched with a jump to gt_recomp_entry
//                         (recomp_bridge_x64.S), so every call reaches the bridge: direct calls, function
//                         pointers, thread entries, callbacks. Arguments move from the SysV registers to
//                         the PSP ones (EABI: a0-a3,t0-t3, f12-f19, stack) by the function's signature
//                         (GtNativeFnEntry::sig), and v0/v1/f0 back.
//   recompiled -> native  Runtime::raw_hook_prologue at every generated function entry (and the dispatch
//                         loop, for returns and indirect jumps) sends functions that are not chosen back
//                         to their native code.
//   imports, loop edges   as native code's: the fiber parks and the HLE scheduler decides what runs next.
//
// Recompiled code runs on the calling guest thread's fiber. All its state is in an AllegrexContext and
// guest memory: generated frames are fully unwound whenever native code or an import runs, so thread
// switches never leave one behind. It uses the thread's own guest stack, continuing below the last
// recompiled frame; native frames stay on the fiber stack.
#pragma once

#include "gt_game_image.h"
#include "psprecomp/runtime.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace gt::native {

// ra of a native -> recompiled call; no guest code there.
inline constexpr std::uint32_t kReturnPc = 0x00000014u;

class RecompBridge {
public:
    // `code` holds the recompiled functions (psprecomp::register_generated_functions) and shares guest
    // RAM with the host's Runtime. Call after gt_native_fn_register and before guest code runs.
    explicit RecompBridge(psprecomp::Runtime &code);
    ~RecompBridge();
    RecompBridge(const RecompBridge &) = delete;
    RecompBridge &operator=(const RecompBridge &) = delete;

    // Selection, one item per line, later lines win: "all", "ADDR" or "ADDR-ADDR" (inclusive), with a
    // leading "!" for native; ADDR is an ELF VA or a guest address, "#" starts a comment. Throws
    // psprecomp::Error on a malformed line or an address that cannot run recompiled.
    void select(const std::string &list_text);
    // Patches the chosen functions' native entries, in `game` or, without one, in this program. Once,
    // after select().
    void install(const GtGameImage *game = nullptr);

    // A host function recompiled code may call through a code pointer, with a0, a1 and a2 (the PC
    // natives, pc_natives_native.hpp).
    void add_host_native(void (*fn)(std::uint32_t, std::uint32_t, std::uint32_t));
    // True when the function at this guest address was chosen to run recompiled.
    bool runs_recompiled(std::uint32_t guest) const;
    // Also called at every recompiled function entry.
    void set_entry_listener(void (*listener)(psprecomp::Runtime &, psprecomp::AllegrexContext &,
                                             std::uint32_t pc));

    struct Stats {
        std::size_t functions{};  // native table entries that are functions (imports excluded)
        std::size_t selected{};   // run recompiled
        std::size_t reached{};    // of those, entered at least once
        std::uint64_t to_recomp{}, to_native{}; // bridge crossings
    };
    Stats stats() const noexcept;
    // Chosen functions entered so far, ELF VAs ascending.
    std::vector<std::uint32_t> reached() const;

private:
    std::vector<std::uintptr_t> patched_;
};

struct HostCall;

// Called at the entry of a chosen function, on its fiber, before it runs recompiled (recomp_verify.cpp).
struct EntryCheck {
    bool (*due)(std::uint32_t guest);
    void (*run)(HostCall &host, const psprecomp::AllegrexContext &ctx, std::uint32_t guest);
    // Every call that reaches a recompiled function, before it runs; `from_native`: made by native code.
    // `bad_pointers`: bit i when argument i was a pointer above 4 GiB, which the callee gets cut to 32 bits.
    void (*called)(const psprecomp::AllegrexContext &ctx, std::uint32_t guest, bool from_native,
                   std::uint32_t bad_pointers);
};
void set_entry_check(const EntryCheck *check) noexcept;
// Runs a chosen function to its return on this fiber: recompiled, or its native body, whose entry this
// process then keeps unpatched.
void run_to_return(HostCall &host, psprecomp::AllegrexContext &ctx, std::uint32_t guest, bool native);
// GtNativeFnEntry::sig of a function, "" when it cannot be called natively from recompiled code.
const char *native_signature(std::uint32_t guest) noexcept;

// Crash handler: native code jumped to a guest code address (a code pointer recompiled code built from
// immediates). Returns where to continue, or 0 if `pc` is not a known function. *r11 receives the
// guest address gt_recomp_entry expects.
std::uintptr_t redirect_guest_code_jump(std::uintptr_t pc, std::uint64_t *r11) noexcept;

} // namespace gt::native
