// Live check of native functions (gt_native --verify-native): in a run where everything is recompiled,
// a chosen function's 1st, 2nd, 4th, ... 1024th call first runs twice in forked children, on private
// copies of guest memory: its native body (callees still recompiled), then its recompiled version. Result
// registers, guest RAM and EDRAM must match; the run itself then goes on recompiled. This finds what is
// wrong in the x64 build only (types, 8-byte pointer reads, prototypes), on the contexts the game reaches.
//
// Bytes the original computes from garbage do not count. After a difference, the recompiled version runs
// again with dead stack, scratch and saved registers inverted at entry (zero, if it does not return that
// way), and then the native body with those its callees see. What changes with them, along the same
// calls, is undefined. A failure's text starts with the first call the two versions make differently.
// The result of a tail call to a function without one, and native string literals with the EBOOT's text, are
// no differences. LONG: the recompiled version did not return within the limit either, so the check says nothing.
#pragma once

#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace gt::native {

// Starts checking: one TSV row per check in `report` (elf address, call number, status, detail), the
// output of a crashed child in `report`.d/ADDR.txt, both versions' calls in ADDR.calls.txt. `only`: ELF addresses, empty for every chosen
// function. `every_call` checks each call, not just those five. after_fork runs in each child. A function is not checked again after a failure. Needs an installed RecompBridge.
void start_native_verify(psprecomp::Runtime &host, const std::string &report, const std::vector<std::uint32_t> &only,
                         bool every_call, std::function<void()> after_fork);

// In a forked child, ends it: its guest run stopped before the checked function returned. Otherwise
// logs the totals (or nothing when no check was started).
void finish_native_verify(const std::string &stop_reason);

} // namespace gt::native
