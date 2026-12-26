/* GT PSP EBOOT 0x001e0ec8 - leaf helper */
#include "b07_proj_r2_02.h"
s32 gen_b07_proj_r2_02_001e0ec8(Arg0Object_22443f *value)
{
  s32 result;
  result = -1;
  if (((-1) < value->s32_19c) && (0 < value->s32_158))
  {
    result = GenSrem(value->s32_19c, value->s32_158);
  }
  return result;
}
