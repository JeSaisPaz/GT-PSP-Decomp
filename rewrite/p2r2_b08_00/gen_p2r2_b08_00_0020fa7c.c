/* GT PSP EBOOT 0x0020fa7c - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020fa7c(float value_float, Arg1Object_60518b *value2)
{
  u32 value = gt_fpu_bits(value_float);
  FUN_00330888(((void *) value2) + 0x10);
  if (((u8) value2->s8_1f6) != '\0')
  {
    FUN_002c9174(gt_fpu_from_bits(value), ((void *) value2) + 0x240);
  }
  return FUN_00330b24(((void *) value2) + 0x10);
}
