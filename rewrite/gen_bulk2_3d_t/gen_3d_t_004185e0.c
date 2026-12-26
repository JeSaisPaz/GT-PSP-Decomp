/* GT PSP EBOOT 0x004185e0 - leaf helper */
#include "gen_bulk2_3d_t.h"

s32 gen_3d_t_004185e0(u32 value, void *value2)
{
  s32 state;
  s32 state2;
  s32 state3;
  s32 offset;
  state = gen_callee_00417af8(gt_ptr_from_u32(value), value2);
  state2 = gen_callee_00417a58(value, value2);
  offset = 0;
  if (state != state2)
  {
    state3 = state;
    do
    {
      state3 = gen_callee_0035b100(state3);
      offset = offset + 1;
    }
    while (state3 != state2);
  }
  gen_callee_004184b8(value, state, state2);
  return offset;
}
