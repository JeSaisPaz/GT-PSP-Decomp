/* GT PSP EBOOT 0x00343530 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00343530(GenObj_33_b_arg0_af9f2a *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  GT_LOAD_FN(GenVfn_00343530_1, GT_LOAD_P(GenVt_00343530_object, object->f_0)->f_14)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7);
  gen_callee_003432ac(object, 1);
  GT_LOAD_FN(GenVfn_00343530_2, GT_LOAD_P(GenVt_00343530_object, object->f_0)->f_18)(object);
  gen_data_00565508 = gen_data_00565508 + 1;
  return;
}
