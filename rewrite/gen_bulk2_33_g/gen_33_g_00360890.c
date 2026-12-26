/* GT PSP EBOOT 0x00360890 - leaf helper */
#include "gen_bulk2_33_g.h"

u32 gen_33_g_00360890(GenVtObj_33_g_004d8110 *object, u32 value2, s32 value3)
{
  GenFrame_00360890 frame;
  u32 result;
  object->f_4 = (u32) (value3 != 0);
  GT_STORE_P(object->f_0 , gen_tbl_004d8110);
  frame.f_20[0] = value2;
  result = gen_callee_0035dbd0(frame.f_20);
  object->f_8 = result;
  return result;
}
