/* GT PSP EBOOT 0x0032e228 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032e228(u32 value)
{
  u32 word;
  s32 state;
  word = 1;
  if (gen_u8_0056516c == '\0')
  {
    gen_callee_0032aeb8(gen_arrs32_00565124);
    state = gen_callee_0032e1c8(value);
    if (state == 0)
    {
      gen_callee_0032ae2c(gen_arrs32_00565124);
      word = 0;
    }
    else
    {
      gen_callee_0032aeb8(gen_arrs32_00565110);
      word = 1;
    }
  }
  return word;
}
