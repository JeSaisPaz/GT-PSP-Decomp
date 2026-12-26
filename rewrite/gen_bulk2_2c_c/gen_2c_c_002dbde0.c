/* GT PSP EBOOT 0x002dbde0 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002dbde0(u32 value, u32 value2)
{
  s32 state;
  state = gen_callee2_002d9cd4(value, gen_str_0048d144);
  if (state != 0)
  {
    gen_callee_002dbcec(state, value2);
  }
  return;
}
