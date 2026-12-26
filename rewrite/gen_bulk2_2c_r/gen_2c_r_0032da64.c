/* GT PSP EBOOT 0x0032da64 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032da64(GenObj_2c_r_arg0_6216ce *value)
{
  s32 state;
  u8 word;
  state = gen_callee_0032d9fc();
  word = 1;
  if (state == 3)
  {
    state = value->f_18;
    if (state == 0)
    {
      state = gen_callee_0032d8e4(0x2c00);
      value->f_18 = state;
    }
    word = 0 < state;
  }
  return (u8) (word);
}
