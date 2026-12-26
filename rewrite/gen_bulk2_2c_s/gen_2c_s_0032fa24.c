/* GT PSP EBOOT 0x0032fa24 - leaf helper */
#include "gen_bulk2_2c_s.h"

s32 gen_2c_s_0032fa24(u32 value)
{
  s32 state;
  gen_callee_0032f950(value);
  while (state = gen_callee_00476840(value), (state != 0) && (state != (-0x7ffdfcdd)))
  {
    gen_callee_0032a064();
  }

  return state;
}
