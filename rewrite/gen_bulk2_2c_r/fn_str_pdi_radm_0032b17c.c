/* GT PSP EBOOT 0x0032b17c - leaf helper */
#include "gen_bulk2_2c_r.h"

s32 fn_str_pdi_radm_0032b17c(u32 value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s32 state;
  state = gen_callee_00476930(gen_str_004b1490, value2 ^ 1, value, 0);
  if (state < 0)
  {
    state = 0;
  }
  return state;
}
