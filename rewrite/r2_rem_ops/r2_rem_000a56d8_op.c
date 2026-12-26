/* GT PSP EBOOT 0x000a56d8 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a56d8_op(GenObj_rem_arg0_1574aa *value)
{
  u32 result;
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000a56d8_1, value->f_8) == 0)
  {
    return 0.0f;
  }
  result = gt_fpu_bits(gen_callee_00152740(GT_LOAD_P(GenObj_rem_GenObjNest_000a56d8_1, value->f_8)->f_c, value->f_4));
  return gt_fpu_from_bits(result);
}
