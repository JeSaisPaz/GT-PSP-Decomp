/* GT PSP EBOOT 0x003f607c - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f607c(s32 value, s32 value2, s32 value3)
{
  s32 result;
  s32 state;
  s32 state2;
  state2 = (value2 - value) >> 3;
  gen_callee_003f4fc0(value, value2, 7);
  if (7 < state2)
  {
    state = 7;
    do
    {
      gen_callee_003f54d8(value, value2, value3, state, state);
      result = state << 1;
      state = state << 2;
      gen_callee_003f5fac(value3, (state2 * 8) + value3, value, result, state);
    }
    while (state < state2);
  }
  return;
}
