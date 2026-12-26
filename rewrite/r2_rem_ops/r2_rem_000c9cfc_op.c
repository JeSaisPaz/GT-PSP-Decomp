/* GT PSP EBOOT 0x000c9cfc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c9cfc_op(GenObj_rem_arg0_96d226 *value, GenObj_rem_arg1_d1038a *object2)
{
  u8 result;
  u32 result2;
  u32 result3;
  u32 result4;
  gen_callee_4d1526_000c9e3c(value, object2);
  result = GT_LOAD_FN(GenVfn_000c9cfc_1, GT_LOAD_P(GenVt_000c9cfc_object2, object2->f_0)->f_24)(object2);
  value->f_44 = result;
  result2 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9cfc_2, GT_LOAD_P(GenVt_000c9cfc_object2, object2->f_0)->f_28)(object2));
  value->f_48 = GenBitsF32((u32) result2);
  result3 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9cfc_2, GT_LOAD_P(GenVt_000c9cfc_object2, object2->f_0)->f_2c)(object2));
  value->f_4c = GenBitsF32((u32) result3);
  result4 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9cfc_2, GT_LOAD_P(GenVt_000c9cfc_object2, object2->f_0)->f_30)(object2));
  value->f_50 = GenBitsF32((u32) result4);
  return;
}
