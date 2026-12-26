/* GT PSP EBOOT 0x002de434 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002de434(u32 value, s32 value2, s32 value3)
{
  u8 word;
  u8 word2;
  u32 result;
  u32 result2;
  word = value2 < (-0x80);
  if (0x80 < value2)
  {
    value2 = 0x80;
  }
  word2 = value3 < (-0x80);
  if (0x80 < value3)
  {
    value3 = 0x80;
  }
  if (word)
  {
    value2 = -0x80;
  }
  if (word2)
  {
    value3 = -0x80;
  }
  result = gen_callee_002dbc5c(value2);
  result2 = gen_callee_002dbc5c(value3);
  gen_callee_002de2e8(value, result, result2);
  return;
}
