#pragma once

#include "psprecomp/allegrex_context.hpp"

#include <cstdint>

namespace psprecomp {
class Runtime;
}

namespace gt_diff {
void capture_entry(psprecomp::Runtime& rt, const psprecomp::AllegrexContext& ctx, std::uint32_t addr);
}
