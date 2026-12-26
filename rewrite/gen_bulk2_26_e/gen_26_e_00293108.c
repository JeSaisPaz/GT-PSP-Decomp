/* GT PSP EBOOT 0x00293108 - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_00293108(u32 value, GenObj_26_e_arg1_88a509 *object2, u32 value3, u32 value4)
{
  GenFrame_00293108 frame;
  s32 state;
  GT_LOAD_FN(GenVfn_00293108_1, GT_LOAD_P(GenVt_00293108_object2, object2->f_0)->f_c)(frame.f_1c, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  gen_callee_00265654(value, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
