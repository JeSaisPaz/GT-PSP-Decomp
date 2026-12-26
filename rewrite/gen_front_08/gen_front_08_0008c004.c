/* GT PSP EBOOT 0x0008c004 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008c004(u32 value, u32 value2, s32 value3)
{
  s32 state;
  s32 state2;
  state = gen_callee_48e1f4_0008bf7c(value, value2);
  if ((state == 0) || ((state2 = gen_callee_445fa3_0008be78(value, value2), state2 <= value3)))
  {
    return 0;
  }
  return 1;
}
