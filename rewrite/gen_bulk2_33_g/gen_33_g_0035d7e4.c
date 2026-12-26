/* GT PSP EBOOT 0x0035d7e4 - leaf helper */
#include "gen_bulk2_33_g.h"

s32 gen_33_g_0035d7e4(void *value, u32 value2, s32 value3, u32 value4, u32 value5)
{
  u32 result;
  s32 offset;
  s32 offset2;
  offset2 = 0;
  if (value3 != 0)
  {
    result = gen_callee2_0035d664(value);
    offset2 = gen_callee_0035d484(result, value2, value3);
    if (value3 != offset2)
    {
      return offset2;
    }
  }
  result = gen_callee_0035d664(value);
  offset = gen_callee_0035d484(result, value4, value5);
  return offset2 + offset;
}
