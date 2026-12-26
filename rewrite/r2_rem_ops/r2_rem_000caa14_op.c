/* GT PSP EBOOT 0x000caa14 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000caa14_op(GenObj_rem_GenObjNest_000caa14_1 *value)
{
  return (u8) (gen_callee_00113898(gt_ptr_from_u32(GT_LOAD_P(GenObj_rem_GenObjNest_000caa14_2, value->f_4)->f_5c8)));
}
