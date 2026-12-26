/* GT PSP EBOOT 0x0030787c - leaf helper */
#include "gen_bulk2_2c_i.h"

s32 gen_2c_i_0030787c(u32 value, u32 value2)
{
  GenFrame_0030787c frame;
  GenObj_2c_i_0030787c_tmp *entry;
  s32 state;
  entry = gen_callee_0030734c(value, value2, frame.f_20);
  state = 0;
  if (entry != 0)
  {
    state = gen_callee_00307104(entry);
    if (state == 0)
    {
      state = frame.f_20[0];
    }
    else
    {
      state = -entry->f_4;
    }
  }
  return state;
}
