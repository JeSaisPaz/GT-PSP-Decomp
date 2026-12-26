/* GT PSP EBOOT 0x00067c7c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00067c7c(u32 value)
{
  s32 state;
  s32 state2;
  s32 offset;
  state = gen_callee_605fed_000672e0(gt_ptr_from_u32(value));
  if (0 < state)
  {
    offset = 0;
    do
    {
      state2 = gen_callee_f0e4c4_00067c5c(value, offset);
      offset = offset + 1;
      if ((state2 != 0) && ((state2 = gen_callee_35e578_000669a0(state2, 5), state2 != 0)))
      {
        gen_callee_963c25_0006b89c(0.0f, state2);
      }
    }
    while (state != offset);
  }
  return gen_callee_f1694f_000671a0(value);
}
