/* GT PSP EBOOT 0x00324bbc - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00324bbc(GenObj_2c_p_arg0_9d2f0c *value, u32 value2, u32 value3, u8 value4)
{
  value->f_57 = value4;
  value->f_68 = value2;
  value->f_6c = value3;
  return gen_callee_00324768(value);
}
