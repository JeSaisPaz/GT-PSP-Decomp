/* GT PSP EBOOT 0x0006578c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006578c(s32 value, u32 value2)
{
  s32 state;
  gen_callee_340e1e_003304e0(value);
  state = gen_callee_46bb63_00066020(value + 0x1b0, gen_tbl_0049b650, 0);
  if (state != 0)
  {
    gen_callee_a0d838_0006a008(state, value2);
  }
  gen_callee_811320_0033057c(value);
  return;
}
