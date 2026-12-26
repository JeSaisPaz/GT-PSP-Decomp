/* GT PSP EBOOT 0x001d5da4 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d5da4(Arg0Object_8e034c *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  float value_f;
  float scale_f;
  if (value->u8_8c == value2)
  {
    return;
  }
  value_f = (float) FUN_888e_001d43f4(value);
  scale_f = (float) FUN_001d4410(value);
  value->u8_8c = value2;
  FUN_001d5b88(GenAddF(scale_f, GenSubF(GenSubF(value->f32_9c, GenAddF(value_f, scale_f)), GenSubF(value->f32_90, value_f))), value);
  return;
}
