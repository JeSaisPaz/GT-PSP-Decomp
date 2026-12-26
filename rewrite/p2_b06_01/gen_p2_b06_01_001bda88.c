/* GT PSP EBOOT 0x001bda88 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bda88(Arg0Object_3433d6 *value)
{
  if (value->u8_c8 == '\0')
  {
    FUN_001bda1c(gt_fpu_from_bits(0x3f800000), value, ((void *) value) + 0x80);
    return;
  }
  FUN_2e56_001bda1c(value->f32_a0, value, ((void *) value) + 0x90);
  return;
}
