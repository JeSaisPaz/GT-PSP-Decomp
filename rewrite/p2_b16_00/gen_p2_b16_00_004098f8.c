/* GT PSP EBOOT 0x004098f8 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_004098f8(Arg0Object_9d3597 *value, s32 value2, Arg0Object_9d3597 *value3)
{
  s32 offset;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      if (value != 0)
      {
        FUN_0016018c(value, value3);
        value->u32_10 = value3->u32_10;
      }
      value = ((void *) value) + 0x20;
    }
    while (value2 != offset);
  }
  return;
}
