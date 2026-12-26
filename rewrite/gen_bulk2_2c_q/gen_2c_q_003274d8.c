/* GT PSP EBOOT 0x003274d8 - leaf helper */
#include "gen_bulk2_2c_q.h"

s32 gen_2c_q_003274d8(u32 value, u32 value2)
{
  u8 word;
  s32 state;
  word = 0;
  while (state = gen_callee_00331840(value, value2), state == 0)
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
