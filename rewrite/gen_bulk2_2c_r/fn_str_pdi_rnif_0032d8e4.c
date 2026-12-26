/* GT PSP EBOOT 0x0032d8e4 - leaf helper */
#include "gen_bulk2_2c_r.h"

s32 fn_str_pdi_rnif_0032d8e4(u32 value)
{
  s32 state;
  state = gen_callee_00476930(gen_str_004b149c, 1, value, 0);
  if (state < 0)
  {
    state = 0;
  }
  return state;
}
