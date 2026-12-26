/* GT PSP EBOOT 0x00306034 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00306034(u32 value, u32 value2)
{
  GenFrame_00306034 frame;
  s32 state;
  u32 result;
  gen_callee2_00305f98(frame.f_40);
  state = gen_callee_00305438(value, frame.f_40);
  result = 0;
  if (state != 0)
  {
    result = gen_callee3_003056dc(value2, frame.f_40);
  }
  return result;
}
