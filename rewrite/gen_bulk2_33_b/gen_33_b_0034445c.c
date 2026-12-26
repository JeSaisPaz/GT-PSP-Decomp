/* GT PSP EBOOT 0x0034445c - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_0034445c(GenObj_33_b_arg0_82a9c3 *object, GenObj_33_b_arg1_4582c9 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  if ((-1) < object2->f_0)
  {
    GT_LOAD_FN(GenVfn_0034445c_1, GT_LOAD_P(GenVt_0034445c_object, object->f_0)->f_a4)(object, object2->f_0, gt_ptr_from_u32(value3), value4, value5, value6, fvalue7, fvalue8, fvalue9, fvalue10);
    return;
  }
  if (object2->f_40 != 0)
  {
    gen_callee_00328e7c(object->f_28, object2->f_40);
  }
  gen_callee2_00328e7c(object->f_28, object2);
  return;
}
