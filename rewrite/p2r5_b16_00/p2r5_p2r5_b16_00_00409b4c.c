/* GT PSP EBOOT 0x00409b4c - leaf helper */
#include "p2r5_b16_00.h"
void p2r5_p2r5_b16_00_00409b4c(Arg0Object_9d3597 *value, void *value2, Arg0Object_9d3597 *value3)
{
  if (value != value2)
  {
    do
    {
      if (value3 != value)
      {
        FUN_001601c4(value, value3);
        value->u32_10 = value3->u32_10;
      }
      value = ((void *) value) + 0x20;
    }
    while (value != value2);
  }
  return;
}
