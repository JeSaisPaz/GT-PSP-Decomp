/* GT PSP EBOOT 0x000a44b0 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

void r2_rem_000a44b0_op(GenObj_rem_arg0_829123 *value, GenObj_rem_arg1_a332c8 *object2)
{
  void *handle;
  u32 result;
  u32 result2;
  gen_callee_000c9cfc(value, object2);
  GT_LOAD_FN(GenVfn_000a44b0_1, GT_LOAD_P(GenVt_000a44b0_object2, object2->f_0)->f_40)(object2, ((void *) value) + 0x9c);
  GT_LOAD_FN(GenVfn_000a44b0_1, GT_LOAD_P(GenVt_000a44b0_object2, object2->f_0)->f_44)(object2, ((void *) value) + 0x54);
  handle = GT_LOAD_FN(GenVfn_000a44b0_2, GT_LOAD_P(GenVt_000a44b0_object2, object2->f_0)->f_3c)(object2);
  if (handle == 0)
  {
    value->f_ac = value->f_ac & 0xfffffffe;
    handle = (void *) GT_LOAD_P(GenVt_000a44b0_object2, object2->f_0);
  }
  else
  {
    gen_callee_000f6224(&value->f_ac, handle);
    handle = (void *) GT_LOAD_P(GenVt_000a44b0_object2, object2->f_0);
  }
  result = gt_fpu_bits(GT_LOAD_FN(GenVfn_000a44b0_3, GT_LOAD_P(GenVt_000a44b0_object2, object2->f_0)->f_34)(object2));
  value->f_b0 = gt_fpu_from_bits(result);
  result2 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000a44b0_3, GT_LOAD_P(GenVt_000a44b0_object2, object2->f_0)->f_38)(object2));
  value->f_b4 = gt_fpu_from_bits(result2);
  return;
}
