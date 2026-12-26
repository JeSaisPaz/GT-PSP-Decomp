/* GT PSP EBOOT 0x000caa08 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000caa08_op(GenObj_rem_GenObjNest_000caa08_1 *value)
{
  return gen_callee_498477_000d1910(gt_ptr_from_u32(value->f_4 + 4));
}
