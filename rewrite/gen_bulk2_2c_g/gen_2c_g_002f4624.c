/* GT PSP EBOOT 0x002f4624 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f4624(GenObj_2c_g_arg0_3e09e6 *object, u32 value2)
{
  u32 result;
  if (object->f_7 == '\0')
  {
    return;
  }
  result = 0xffffffff;
  if ((object->f_0 & 0x80) != 0)
  {
    result = (u32) object->f_6;
  }
  gen_callee_002f8c0c(value2, object->f_28, object->f_7, result, (object->f_0 & 0x1ff) >> 8);
  return;
}
