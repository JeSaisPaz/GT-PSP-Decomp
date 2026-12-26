/* GT PSP EBOOT 0x001bde34 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bde34(Arg0Object_f4c296 *value)
{
  u32 result;
  if ((value->u32_60 & 0x200) == 0)
  {
    return;
  }
  result = FUN_0020b8c8(value);
  value->u32_78 = result;
  if (value->u8_c8 == '\0')
  {
    FUN_001bda1c(gt_fpu_from_bits(value->u32_a0), value, ((void *) value) + 0x90);
    return;
  }
  FUN_001bda1c(gt_fpu_from_bits(0x3f800000), value, ((void *) value) + 0x80);
  return;
}
