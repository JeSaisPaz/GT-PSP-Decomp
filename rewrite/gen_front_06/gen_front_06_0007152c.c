/* GT PSP EBOOT 0x0007152c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007152c(u32 value, void *value2)
{
  s32 state;
  s32 state2;
  (void) value;
  state = gen_callee_02250e_003778c4(value2, gen_arru8_0049bf84);
  if ((state == 0) || ((state2 = gen_callee_83afe4_00331fd8(value2, gen_arru8_0049bf8c), state2 == 0)))
  {
    return 1;
  }
  return 0;
}
