/* GT PSP EBOOT 0x0025b2f0 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_0025b2f0(u32 value, R4uObj_0025b2f0_object2 *object2, u32 value3, u32 value4)
{
  R4uFrame_0025b2f0 frame;
  s32 state;
  GT_LOAD_FN(R4uVfn_0025b2f0_1, GT_LOAD_P(R4uVt_0025b2f0_object2, object2->f_0)->f_c)(frame.f_1c, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  r4u_callee_00265654(value, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
