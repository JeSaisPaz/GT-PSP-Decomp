/* GT PSP EBOOT 0x0032978c - leaf helper */
#include "gen_bulk2_2c_q.h"

s32 gen_2c_q_0032978c(u32 value)
{
  GenFrame_0032978c frame;
  s32 state;
  frame.f_20[0] = 1;
  state = gen_callee_00476828(value, 0x3416102, frame.f_20, 4, 0, 0);
  if (state < 0)
  {
    gen_data_00564cf8 = 7;
  }
  return state;
}
