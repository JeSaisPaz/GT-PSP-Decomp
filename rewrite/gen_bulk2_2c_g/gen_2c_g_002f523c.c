/* GT PSP EBOOT 0x002f523c - leaf helper */
#include "gen_bulk2_2c_g.h"

s32 gen_2c_g_002f523c(GenObj_2c_g_arg0_f82f01 *value)
{
  GenFrame_002f523c frame;
  u32 *handle;
  frame.f_20 = 1;
  frame.f_1c[0] = 1;
  if (GT_LOAD_P(GenObj_2c_g_GenObjNest_002f523c_1, value->f_84) != 0)
  {
    frame.f_20 = (u32) GT_LOAD_P(GenObj_2c_g_GenObjNest_002f523c_1, value->f_84)->f_6;
  }
  if (value->f_48 != 0)
  {
    frame.f_1c[0] = gen_callee2_002f2e90(gt_ptr_from_u32(value->f_48));
  }
  handle = (void *) frame.f_1c;
  if (frame.f_1c[0] <= ((s32) frame.f_20))
  {
    handle = &frame.f_20;
  }
  return *handle;
}
