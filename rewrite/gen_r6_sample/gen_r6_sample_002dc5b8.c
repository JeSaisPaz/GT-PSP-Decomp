/* GT PSP EBOOT 0x002dc5b8 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_002dc5b8(u32 value, s32 value2)
{
  u8 word;
  s32 offset;
  u32 result;
  offset = gen_callee_002d9cd4(value, gen_str_0048d16c);
  word = value2 < (-0x80);
  if (0x80 < value2)
  {
    value2 = 0x80;
  }
  if (offset != 0)
  {
    if (word)
    {
      value2 = -0x80;
    }
    result = gen_callee_002dbc5c(value2);
    gen_callee_002d4cb0(offset + 0x3c, 7, result);
  }
  return;
}
