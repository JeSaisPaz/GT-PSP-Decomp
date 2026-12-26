/* GT PSP EBOOT 0x001b4260 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b4260(Arg0Object_98e4da *value, u32 value2, u32 value3)
{
  u32 result;
  if ((value->s32_124 == 0) || (value->u8_158 == '\0'))
  {
    result = fn_str_oncancel_0016be3c(value, value2, value3);
    return result;
  }
  FUN_001b40ac(value, value2, 1);
  return 2;
}
