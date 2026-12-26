#pragma once

// Recompiled Adhoc VM oracle entry point.
//
// Called from gt_headless's isolated oracle branch after runtime/heap/HLE/ctor
// initialization and before game module_start. Builds fresh guest Adhoc VM state
// from the fixture only and emits a runner summary JSON (gtts-trace-v1 is adapted
// by tools/gtts/diff/engines/common.mjs) to trace_out.

#include <string>

#include "core/core.hpp"
#include <psprecomp/runtime.hpp>

namespace gt::adhoc {

struct RecompiledOracleRequest {
    std::string fixture_path;
    std::string module_path;
    std::string entry_name;
    std::string trace_out;
    std::string patch_level = "0101";
};

// Returns 0 on success, non-zero on error. Always attempts to write trace_out
// with a plain runner summary JSON when fixture parsing succeeded.
int gt_adhoc_oracle_run(psprecomp::Runtime& rt,
                        psprecomp::AllegrexContext& ctx,
                        const std::string& fixture_path,
                        const std::string& module_path,
                        const std::string& entry_name,
                        const std::string& trace_out,
                        const std::string& patch_level);

}  // namespace gt::adhoc
