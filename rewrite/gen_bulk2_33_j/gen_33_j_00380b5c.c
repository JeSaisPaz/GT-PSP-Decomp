/* GT PSP EBOOT 0x00380b5c - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_00380b5c(u32 value, s32 value2, u32 value3)
{
  s32 state;
  if (value2 == 0)
  {
    return gen_callee_00476800(0x1e, value, 0, value3);
  }
  else
  {
    state = gen_callee_004767f8(0x1e, value, (u32) value2, value3);
    if ((-1) < state)
    {
      return gen_callee_00476808(0x1e, value);
    }
  }
  return state;
}
