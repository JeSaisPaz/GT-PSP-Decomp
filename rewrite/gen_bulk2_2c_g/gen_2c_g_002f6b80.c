/* GT PSP EBOOT 0x002f6b80 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f6b80(GenObj_2c_g_arg0_0cafd8 *value, u32 value2)
{
  void *handle;
  s32 state;
  handle = ((void *) value) + 0x2c;
  gen_callee_0034ecdc(handle, value->f_4, value->f_8);
  gen_callee_0034e93c(handle, value->f_10, value->f_14, value->f_18, value->f_1c);
  state = gen_callee_0034ecec(handle, value2, value->f_d4);
  return (u8) (state != 0);
}
