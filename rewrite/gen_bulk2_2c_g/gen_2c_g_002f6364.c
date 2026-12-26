/* GT PSP EBOOT 0x002f6364 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f6364(GenObj_2c_g_arg0_8703b9 *value, u32 value2, u8 value3, u32 value4)
{
  s32 offset;
  if (value->f_10 != 0)
  {
    offset = 0;
    do
    {
      gen_callee_002f6208(value, value2, value3, offset, value4);
      offset = offset + 1;
    }
    while (offset < ((s32) ((u32) value->f_10_u16)));
  }
  return;
}
