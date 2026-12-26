/* GT PSP EBOOT 0x002db7f8 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002db7f8(u32 value, u32 value2)
{
  s32 state;
  state = gen_callee_002d9d88(value, gen_arru8_0048d128);
  if (state != 0)
  {
    gen_callee_002db670(0, state, value2);
  }
  return;
}
