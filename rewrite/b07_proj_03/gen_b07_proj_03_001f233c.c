/* GT PSP EBOOT 0x001f233c - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f233c(Arg0Object_8074f3 *value, Arg1Object_92fc59 *value2)
{
  u8 word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  FUN_0020b560(value, value2);
  if (value2 != 0)
  {
    scale_f = value2->f32_80;
    value_f = value2->f32_84;
    factor_f = value2->f32_88;
    ratio_f = value2->f32_8c;
    delta_f = value2->f32_90;
    weight_f = value2->f32_94;
    word = value2->u8_98;
    value->u8_99 = value2->u8_99;
    value->f32_80 = scale_f;
    value->f32_84 = value_f;
    value->f32_88 = factor_f;
    value->f32_8c = ratio_f;
    value->f32_90 = delta_f;
    value->f32_94 = weight_f;
    value->u8_98 = word;
    value->u32_78 = 0;
    value->u32_7c = 0;
  }
  return;
}
