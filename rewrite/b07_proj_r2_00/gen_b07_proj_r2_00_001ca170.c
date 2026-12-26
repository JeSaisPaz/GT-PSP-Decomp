/* GT PSP EBOOT 0x001ca170 - leaf helper */
#include "b07_proj_r2_00.h"
s32 gen_b07_proj_r2_00_001ca170(Arg0Object_30b5b8 *value, s32 value2)
{
  s32 offset;
  offset = FUN_192f_001c9fc4(value);
  if (0 < offset)
  {
    if ((value->u32_14c & 4) != 0)
    {
      value2 = GenSrem(value2, offset);
      if (value2 < 0)
      {
        return value2 + offset;
      }
      return value2;
    }
    if (((-1) < value2) && ((offset = FUN_192f_001ca0f8(value), value2 < offset)))
    {
      return value2;
    }
  }
  return -1;
}
