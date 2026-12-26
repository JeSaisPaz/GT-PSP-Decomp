/* GT PSP EBOOT 0x000ca9dc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ca9dc_op(GenObj_rem_GenObjNest_000ca9dc_1 *value)
{
  return gen_callee_000d0d9c(gt_ptr_from_u32(value->f_4 + 4));
}
