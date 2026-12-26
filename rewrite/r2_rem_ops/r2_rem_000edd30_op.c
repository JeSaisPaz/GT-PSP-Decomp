/* GT PSP EBOOT 0x000edd30 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000edd30_op(GenObj_rem_arg0_77f1f9 *value, GenObj_rem_arg1_03ffee *value2, u32 value3, GenObj_rem_arg3_99abfb *object4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  u32 result;
  u32 result2;
  (void) value3;
  result2 = value->f_8_u32;
  result = GT_LOAD_FN(GenVfn_000edd30_1, GT_LOAD_P(GenVt_000edd30_object4, object4->f_0)->f_24)(object4, value2, gt_ptr_from_u32(value3), gt_u32_from_ptr(object4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  gen_callee_000edb60(result2, result);
  gen_callee_000f1b6c(value->f_8 + 0x844, value2->f_1c);
  gen_callee_002edde0(value2->f_4, value->f_8_u32, 0x10000);
  return;
}
