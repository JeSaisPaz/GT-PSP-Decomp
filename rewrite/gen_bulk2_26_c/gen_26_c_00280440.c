/* GT PSP EBOOT 0x00280440 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00280440(u32 value, GenObj_26_c_arg1_1f0300 *object2, u32 value3, u32 value4)
{
  GenFrame_00280440 frame;
  s32 state;
  GT_LOAD_FN(GenVfn_00280440_1, GT_LOAD_P(GenVt_00280440_object2, object2->f_0)->f_c)(frame.f_1c, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  gen_callee_00265654(value, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
