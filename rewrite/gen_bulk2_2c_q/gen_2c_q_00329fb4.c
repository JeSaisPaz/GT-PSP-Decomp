/* GT PSP EBOOT 0x00329fb4 - leaf helper */
#include "gen_bulk2_2c_q.h"

u64 gen_2c_q_00329fb4(void)
{
  u32 state;
  s32 state2;
  u32 state3;
  s32 state4;
  u64 result;
  u64 result2;
  state3 = 0xffffffff;
  state4 = -1;
  while (1)
  {
    result = gen_callee_00329ee4();
    result2 = gen_callee_00329f58();
    state = ((u32) result) - ((s32) result2);
    state2 = (((s32) (((u64) result) >> 0x20)) - ((s32) (((u64) result2) >> 0x20))) - ((u32) (((u32) result) < state));
    if ((state3 == state) && (state4 == state2))
      break;
    state3 = state;
    state4 = state2;
  }

  return (((u64) state4) << 32) | ((u32) state3);
}
