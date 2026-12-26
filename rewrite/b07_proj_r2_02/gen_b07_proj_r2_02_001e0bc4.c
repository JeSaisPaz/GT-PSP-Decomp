/* GT PSP EBOOT 0x001e0bc4 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e0bc4(Arg0Object_9496b0 *value, Arg1Object_201696 *object2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  float value_f;
  float scale_f;
  value_f = value->f32_18;
  scale_f = value->f32_1c;
  object2->u32_0 = 0;
  object2->u32_4 = 0;
  object2->f32_8 = value_f;
  object2->u32_c = 0;
  if (value3 == '\0')
  {
    object2->f32_1c = scale_f;
    object2->f32_18 = value_f;
    object2->f32_10 = GenBitsF32((u32) 0);
    object2->f32_14 = scale_f;
    return;
  }
  object2->f32_1c = scale_f;
  object2->f32_10 = value_f;
  object2->f32_14 = scale_f;
  object2->f32_18 = GenBitsF32((u32) 0);
  return;
}
