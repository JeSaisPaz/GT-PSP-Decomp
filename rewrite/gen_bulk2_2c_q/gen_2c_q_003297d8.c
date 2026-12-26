/* GT PSP EBOOT 0x003297d8 - leaf helper */
#include "gen_bulk2_2c_q.h"

s32 gen_2c_q_003297d8(u32 value)
{
  GenFrame_003297d8 frame;
  s32 state;
  frame.f_20[0] = 2;
  state = gen_callee_00476828(value, 0x3416102, frame.f_20, 4, 0, 0);
  if (state < 0)
  {
    gen_data_00564cf8 = 7;
  }
  return state;
}
