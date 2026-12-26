/* GT PSP EBOOT 0x000f7970 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f7970(Arg0Object_767d5c *value, s32 value2)
{
  s32 offset;
  s32 delta;
  if (value->s32_14 != 0)
  {
    value->s32_14 = value2 + value->s32_14;
  }
  if (value->s32_18 != 0)
  {
    value->s32_18 = value2 + value->s32_18;
  }
  if (value->s32_1c != 0)
  {
    value->s32_1c = value2 + value->s32_1c;
  }
  if (value->s32_10 != 0)
  {
    value->s32_10 = value2 + value->s32_10;
  }
  if (value->u16_8 != 0)
  {
    delta = 0;
    offset = value->s32_14;
    while (1)
    {
      FUN_000f7578(offset + (delta * 8), value2);
      delta = delta + 1;
      if (((s32) ((u32) value->u16_8)) <= delta)
        break;
      offset = value->s32_14;
    }

  }
  return;
}
