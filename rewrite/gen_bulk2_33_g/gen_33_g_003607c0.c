/* GT PSP EBOOT 0x003607c0 - leaf helper */
#include "gen_bulk2_33_g.h"

s32 gen_33_g_003607c0(GenVtObj_33_g_004d8110 *object, s32 value2)
{
  u32 result;
  object->f_4 = (u32) (value2 != 0);
  GT_STORE_P(object->f_0 , gen_tbl_004d8110);
  result = gen_callee_00358230();
  object->f_8 = result;
  return result;
}
