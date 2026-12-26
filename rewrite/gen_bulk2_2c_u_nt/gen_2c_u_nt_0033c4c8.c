/* GT PSP EBOOT 0x0033c4c8 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

void gen_2c_u_nt_0033c4c8(GenObj_2c_u_nt_arg0_aaa845 *value)
{
  s32 state;
  if (value->f_d0 == 0)
  {
    state = value->f_c8;
  }
  else
  {
    gen_callee_003284dc(((u8 *) value) + 0xcc);
    state = value->f_c8;
  }
  if (state != 0)
  {
    value->f_c8_u32 = 0;
  }
  return;
}
