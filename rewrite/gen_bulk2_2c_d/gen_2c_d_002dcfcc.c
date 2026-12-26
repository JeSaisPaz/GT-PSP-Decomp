/* GT PSP EBOOT 0x002dcfcc - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void gen_2c_d_002dcfcc(float value, u32 value2, s32 value3)
{
  u8 word;
  s32 state;
  u32 result;
  state = gen_callee_002d9cd4(value2, gen_str_0048d2e8);
  word = value3 < (-0x80);
  if (0x80 < value3)
  {
    value3 = 0x80;
  }
  if (state != 0)
  {
    if (word)
    {
      value3 = -0x80;
    }
    result = gen_callee_002dbc5c(value3);
    gen_callee_002dceb0(value, state, result, 0);
  }
  return;
}
