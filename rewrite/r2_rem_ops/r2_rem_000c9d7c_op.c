/* GT PSP EBOOT 0x000c9d7c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c9d7c_op(GenObj_rem_arg0_1abdfd *object, GenObj_rem_arg1_23da5b *object2)
{
  u8 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 result5;
  u32 result6;
  result2 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9d7c_1, GT_LOAD_P(GenVt_000c9d7c_object2, object2->f_0)->f_8)(object2, object2));
  object->f_0 = GenBitsF32((u32) result2);
  result3 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9d7c_1, GT_LOAD_P(GenVt_000c9d7c_object2, object2->f_0)->f_10)(object2, 0));
  object->f_4 = GenBitsF32((u32) result3);
  result4 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9d7c_1, GT_LOAD_P(GenVt_000c9d7c_object2, object2->f_0)->f_14)(object2, 0));
  object->f_8 = GenBitsF32((u32) result4);
  result5 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9d7c_1, GT_LOAD_P(GenVt_000c9d7c_object2, object2->f_0)->f_c)(object2, 0));
  object->f_c = GenBitsF32((u32) result5);
  result6 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000c9d7c_1, GT_LOAD_P(GenVt_000c9d7c_object2, object2->f_0)->f_1c)(object2, 0));
  object->f_10 = GenBitsF32((u32) result6);
  GT_LOAD_FN(GenVfn_000c9d7c_2, GT_LOAD_P(GenVt_000c9d7c_object2, object2->f_0)->f_18)(object2, ((void *) object) + 0x14);
  result = GT_LOAD_FN(GenVfn_000c9d7c_3, GT_LOAD_P(GenVt_000c9d7c_object2, object2->f_0)->f_20)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  object->f_20 = result;
  return;
}
