// pc_natives.hpp for code that runs recompiled (psprecomp): gt_play, gt_headless, and the
// recompiled side of gt_native.
#pragma once

#include <cstdint>
#include <functional>

#include "mod/pc_natives.hpp"
#include "psprecomp/runtime.hpp"

namespace gt::pc {

// Free guest addresses: the code pointers of the natives in a recompiled-only build.
inline constexpr std::uint32_t kRecompiledFns[kNatives] = {0x20u, 0x24u, 0x28u, 0x2cu, 0x30u, 0x34u, 0x38u};

// Runs the natives when recompiled code calls `fns`. `host` must outlive `rt`.
void bind_recompiled(psprecomp::Runtime& rt, Host& host, const std::uint32_t (&fns)[kNatives]);

// Call on recompiled function entries: adds the natives when the game adds its own installedPatch
// to MSystemPatch. Returns true once they are added.
bool recompiled_entry(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx, std::uint32_t pc,
                      const std::uint32_t (&fns)[kNatives]);

// Recompiled-only build: bind, and take the raw-hook slot, chaining to `previous`, the hook that
// holds it. With `fog_scale` ours stays and multiplies the course's fog distances by what it returns;
// else `previous` gets the slot back once the natives are added.
void install_pc_natives(psprecomp::Runtime& rt, Host& host, std::function<float()> fog_scale = {},
                        psprecomp::Runtime::RawHookPrologueFn previous = nullptr);

}  // namespace gt::pc
