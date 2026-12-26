/* GT PSP EBOOT 0x0032755c - leaf helper */
#include "gen_bulk2_2c_q.h"

s32 gen_2c_q_0032755c(u32 value, u32 value2)
{
  u8 word;
  s32 state;
  word = 0;
  while (state = gen_callee_00331ddc(value, value2), state == 0)
  {
    gen_callee_0032a064();
    if (!word)
    {
      word = 1;
      gen_callee_00327490(1);
    }
  }

  if (word)
  {
    gen_callee_00327490(0xffffffff);
  }
  return state;
}
