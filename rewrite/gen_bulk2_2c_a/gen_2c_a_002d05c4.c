/* GT PSP EBOOT 0x002d05c4 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002d05c4(float fvalue, float fvalue2, void *object, s32 value4, u32 value5)
{
  GenObj_2c_a_arg2_88dbcf *value3;
  value3 = object + (value4 * 0x10) + 0x90;
  value3->f_c = value5 & 0xff;
  value3->f_18 = fvalue2;
  value3->f_10 = (s32) fvalue;
  gen_callee2_002d04b4(object);
  return;
}
