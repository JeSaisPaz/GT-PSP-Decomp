/* GT PSP EBOOT 0x000ca828 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ca828_op(GenObj_rem_GenObjNest_000ca828_1 *value)
{
  return (u8) (gen_callee_44d2cb_00113888(gt_ptr_from_u32(GT_LOAD_P(GenObj_rem_GenObjNest_000ca828_2, value->f_4)->f_5c8)));
}
