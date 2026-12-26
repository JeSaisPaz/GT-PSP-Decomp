/* GT PSP EBOOT 0x003202ac - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_003202ac(GenObj_2c_p_arg0_d03d33 *value, s32 value2)
{
  s32 state;
  gen_callee_003304e0(((u8 *) value) + 0x1c);
  if (value2 != 0)
  {
    gen_callee_00320a8c(value, value2);
  }
  state = value->f_c;
  gen_callee_0033057c(((void *) value) + 0x1c);
  if (state == 0)
  {
    return;
  }
  gen_callee_00324c74(((void *) value) + 0x44);
  return;
}
