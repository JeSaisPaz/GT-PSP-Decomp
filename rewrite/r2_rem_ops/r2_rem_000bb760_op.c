/* GT PSP EBOOT 0x000bb760 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000bb760_op(GenObj_rem_arg0_4366cd *object, GenObj_rem_arg1_361697 *object2)
{
  s32 state;
  u32 *handle;
  u32 result;
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000bb760_1, object2->f_4)->f_69e == '\0')
  {
    handle = gen_callee_000db13c(object2->f_8, object2->f_c);
    result = gen_callee_000b9c24(gt_fpu_from_bits(*handle), gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_GenObjNest_000bb760_1, object2->f_4)->f_10), gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_GenObjNest_000bb760_1, object2->f_4)->f_14), gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_GenObjNest_000bb760_2, object2->f_0)->f_8), object, 0);
    return result;
  }
  state = GT_LOAD_FN(GenVfn_000bb760_1, GT_LOAD_P(GenVt_000bb760_object, object->f_0)->f_18)(object, 3);
  if (state == 0)
  {
    handle = gen_callee_000db13c(object2->f_8, object2->f_c);
    result = gen_callee_000b7ed4(gt_fpu_from_bits(*handle), gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_GenObjNest_000bb760_1, object2->f_4)->f_10), gt_fpu_from_bits(GT_LOAD_P(GenObj_rem_GenObjNest_000bb760_1, object2->f_4)->f_14), object, 0);
    return result;
  }
  return 3;
}
