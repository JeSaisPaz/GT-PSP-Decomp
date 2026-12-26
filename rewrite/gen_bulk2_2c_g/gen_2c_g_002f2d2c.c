/* GT PSP EBOOT 0x002f2d2c - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f2d2c(GenObj_2c_g_arg0_475f3a *value, GenObj_2c_g_arg1_d7c580 *value2, s32 value3)
{
  u32 result;
  if ((value2->f_8a < 0) || (value->f_26 == 0))
  {
    result = 0;
  }
  else
  {
    result = *((u32 *) (((value2->f_8a * 0xc) + GT_LOAD_P(void, value->f_2c)) + 8));
  }
  gen_callee_0034e40c(value2, *((u32 *) ((GT_LOAD_P(void, value->f_1c) + (value2->f_8e * 0x20)) + 0x1c)), result);
  if (value3 < 0)
  {
    return;
  }
  gen_callee_0034e560(value2, 8, value3);
  return;
}
