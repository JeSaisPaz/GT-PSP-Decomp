/* GT PSP EBOOT 0x003275e0 - leaf helper */
#include "gen_bulk2_2c_q.h"

s32 gen_2c_q_003275e0(u32 value)
{
  u8 word;
  s32 state;
  word = 0;
  while (state = gen_callee_00331da0(value), state == 0)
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
