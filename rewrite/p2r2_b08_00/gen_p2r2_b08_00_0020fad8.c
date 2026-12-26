/* GT PSP EBOOT 0x0020fad8 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020fad8(float value_float, Arg1Object_60518b *value2)
{
  FUN_00330888(((void *) value2) + 0x10);
  if (((u8) value2->s8_1f6) != '\0')
  {
    FUN_002c91f8(value_float, ((void *) value2) + 0x240);
  }
  return FUN_00330b24(((void *) value2) + 0x10);
}
