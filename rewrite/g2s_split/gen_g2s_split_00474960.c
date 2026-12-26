/* GT PSP EBOOT 0x00474960 - leaf helper */
#include "g2s_split.h"
Arg0Object_45b11c *gen_g2s_split_00474960(Arg0Object_45b11c *value, s32 value2, s32 value3)
{
  s32 state;
  state = FUN_0035d534(((void *) value) + 0x24);
  if (state == 0)
  {
    if (value2 == 0)
    {
      if (value3 == 0)
      {
        value->u32_7c = 1;
      }
    }
    else
      if (0 < value3)
    {
      value->s32_78 = value2;
      value->s32_7c = value3;
    }
  }
  return value;
}
