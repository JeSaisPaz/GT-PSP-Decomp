/* GT PSP EBOOT 0x000c9c48 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c9c48_op(GenObj_rem_arg0_28e3d7 *value, GenObj_rem_arg1_4b8056 *object2)
{
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 result5;
  gen_callee_000c9e3c(value, object2);
  result2 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9c48_1_f, GT_LOAD_P(GenVt_000c9c48_object2, object2->f_0)->f_48)(object2));
  value->f_44 = GenBitsF32((u32) result2);
  result = GT_LOAD_FN(GenVfn_000c9c48_1, GT_LOAD_P(GenVt_000c9c48_object2, object2->f_0)->f_24)(object2, 0);
  value->f_48 = (value->f_48 & 0xfffffffe) | (result & 1);
  result3 = GT_LOAD_FN(GenVfn_000c9c48_1, GT_LOAD_P(GenVt_000c9c48_object2, object2->f_0)->f_28)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->f_48 = (value->f_48 & 0xfffffffd) | ((result3 & 1) << 1);
  result4 = GT_LOAD_FN(GenVfn_000c9c48_1, GT_LOAD_P(GenVt_000c9c48_object2, object2->f_0)->f_30)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->f_48 = (value->f_48 & 0xfffffffb) | ((result4 & 1) << 2);
  result5 = GT_LOAD_FN(GenVfn_000c9c48_1, GT_LOAD_P(GenVt_000c9c48_object2, object2->f_0)->f_34)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->f_48 = (value->f_48 & 0xfffffff7) | ((result5 & 1) << 3);
  return;
}
