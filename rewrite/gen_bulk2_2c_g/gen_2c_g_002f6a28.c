/* GT PSP EBOOT 0x002f6a28 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f6a28(GenObj_2c_g_arg0_eb104c *value, u32 value2)
{
  s32 state;
  gen_callee_0034ecdc(((void *) value) + 0x2c, value->f_4, value->f_8);
  state = gen_callee_0034ecec(((void *) value) + 0x2c, value2, 0);
  return (u8) (state != 0);
}
