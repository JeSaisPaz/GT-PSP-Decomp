/* GT PSP EBOOT 0x00427e98 - leaf helper */
#include "r8u_t16.h"

s32 r8u_t16_00427e98(u32 value, void *value2)
{
  s32 state;
  s32 state2;
  s32 state3;
  s32 offset;
  state = gen_callee_00427064(gt_ptr_from_u32(value), value2);
  state2 = gen_callee_0042709c(value, value2);
  offset = 0;
  if (state != state2)
  {
    state3 = state;
    do
    {
      state3 = gen_callee2_0035b100(state3);
      offset = offset + 1;
    }
    while (state3 != state2);
  }
  gen_callee_00427d64(value, state, state2);
  return offset;
}
