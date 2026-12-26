/* GT PSP EBOOT 0x00409880 - leaf helper */
#include "p2r5_b16_00.h"
Arg2Object_9d3597 *p2r5_p2r5_b16_00_00409880(Arg2Object_9d3597 *value, void *value2, Arg2Object_9d3597 *value3)
{
  void *aux_ptr;
  if (value != value2)
  {
    do
    {
      aux_ptr = ((void *) value) + 0x20;
      if (value3 != 0)
      {
        FUN_6c6e_0016018c(value3, value);
        value3->u32_10 = value->u32_10;
      }
      value3 = ((void *) value3) + 0x20;
      value = aux_ptr;
    }
    while (value2 != aux_ptr);
  }
  return value3;
}
