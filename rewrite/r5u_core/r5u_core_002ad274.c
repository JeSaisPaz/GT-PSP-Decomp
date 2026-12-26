/* GT PSP EBOOT 0x002ad274 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002ad274(u32 value, R5uObj_002ad274_object2 *object2, u32 value3, u32 value4)
{
  R5uFrame_002ad274 frame;
  s32 state;
  GT_LOAD_FN(R5uVfn_002ad274_1, GT_LOAD_P(R5uVt_002ad274_object2, object2->f_0)->f_c)(frame.f_1c, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  r5u_callee2_00265654(value, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
