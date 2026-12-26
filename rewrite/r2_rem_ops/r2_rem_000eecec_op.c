/* GT PSP EBOOT 0x000eecec - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eecec_op(GenObj_rem_GenObjNest_000eecec_1 *value, s32 value2)
{
  u32 result;
  value->f_28 = gt_fpu_from_bits(0xffffffff);
  value->f_24 = value2;
  if (value2 != 0)
  {
    result = gen_callee_002f2ea8(value2, gen_str_0049cb7c);
    value->f_28 = gt_fpu_from_bits(result);
  }
  return;
}
