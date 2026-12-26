/* GT PSP EBOOT 0x000f1bd8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f1bd8(Arg0Object_4ba1af *value)
{
  s32 offset;
  s32 delta;
  value->u32_4 = 0;
  value->u32_8 = 0;
  if (0 < value->s32_10)
  {
    delta = 0;
    offset = 0;
    do
    {
      FUN_000f1bb8(value, &value->u32_8, value->s32_c + offset);
      delta = delta + 1;
      offset = offset + 0x10c;
    }
    while (delta < value->s32_10);
  }
  return;
}
