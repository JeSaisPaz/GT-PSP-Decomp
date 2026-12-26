/* GT PSP EBOOT 0x002ddf58 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_002ddf58(s32 value, s32 value2)
{
  u8 word;
  u8 word2;
  u32 result;
  u32 result2;
  word = value < (-0x80);
  if (0x80 < value)
  {
    value = 0x80;
  }
  word2 = value2 < (-0x80);
  if (word)
  {
    value = -0x80;
  }
  if (0x80 < value2)
  {
    value2 = 0x80;
  }
  if (word2)
  {
    value2 = -0x80;
  }
  result = gen_callee_002dbc5c(value);
  result2 = gen_callee_002dbc5c(value2);
  gen_callee_002ddee4(result, result2);
  return;
}
