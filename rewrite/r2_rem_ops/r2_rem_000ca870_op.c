/* GT PSP EBOOT 0x000ca870 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 r2_rem_000ca870_op(GenObj_rem_arg0_cd38bc *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  u32 result;
  s32 result2;
  result2 = object->f_4;
  result = GT_LOAD_FN(GenVfn_000ca870_1, GT_LOAD_P(GenVt_000ca870_object, object->f_0)->f_44)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6);
  return gen_callee_000d6e00(result2, result);
}
