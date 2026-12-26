/* GT PSP EBOOT 0x001e0de0 - leaf helper */
#include "b07_proj_r2_02.h"
s32 gen_b07_proj_r2_02_001e0de0(Arg0Object_2ef876 *value, s32 value2, s32 value3)
{
  if ((value2 < value->s32_154) && (value3 < value->s32_158))
  {
    return value3 + (value2 * value->s32_158);
  }
  return -1;
}
