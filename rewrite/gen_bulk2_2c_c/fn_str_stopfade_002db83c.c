/* GT PSP EBOOT 0x002db83c - leaf helper */
#include "gen_bulk2_2c_c.h"

void fn_str_stopfade_002db83c(float value, u32 value2)
{
  s32 state;
  state = gen_callee_002d9d88(value2, gen_str_0048d130);
  if (state != 0)
  {
    gen_callee_002db670(value, state, 0);
  }
  return;
}
