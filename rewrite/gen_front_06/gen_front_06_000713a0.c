/* GT PSP EBOOT 0x000713a0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000713a0(u32 value, void *value2, u32 value3)
{
  s32 state;
  s32 state2;
  (void) value;
  if (((value2 == 0) || ((state = gen_callee_c16517_00066950(value2, gen_tbl_0049bf6c), state == 0))) || ((state2 = gen_callee_6fce6e_000669a0(value2, 2), state2 == 0)))
  {
    return;
  }
  gen_callee_7a67ff_000812bc(state2, value3);
  return;
}
