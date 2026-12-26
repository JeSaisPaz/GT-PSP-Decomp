/* GT PSP EBOOT 0x0032397c - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_0032397c(GenObj_2c_p_arg0_61c282 *value)
{
  u32 result;
  result = 1;
  if (((u8) value->f_84) != '\0')
  {
    result = gen_callee_003238a0(value, 0, (s32) ((s8) ('\b' - ((u8) value->f_84))));
  }
  return result;
}
