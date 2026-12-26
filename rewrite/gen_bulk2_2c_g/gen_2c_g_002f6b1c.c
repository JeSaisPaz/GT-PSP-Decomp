/* GT PSP EBOOT 0x002f6b1c - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f6b1c(GenObj_2c_g_arg0_fe919e *value, u32 value2, u32 value3)
{
  s32 state;
  gen_callee_0034e93c(((void *) value) + 0x2c, value->f_10, value->f_14, value->f_18, value->f_1c);
  state = gen_callee_0034ecec(((void *) value) + 0x2c, value3, value2);
  return (u8) (state != 0);
}
