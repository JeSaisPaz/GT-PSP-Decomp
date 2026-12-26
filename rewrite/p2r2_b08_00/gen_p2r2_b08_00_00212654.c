/* GT PSP EBOOT 0x00212654 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00212654(float value_float, float value2_float, Arg2Object_ec23b3 *object3, u32 value4)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  float value_f;
  float scale_f;
  float ratio_f;
  object3->f32_4 = GenBitsF32((u32) value);
  object3->f32_8 = GenBitsF32((u32) value2);
  object3->u32_0 = value4;
  object3->u8_11 = 1;
  object3->u32_c = 0;
  object3->u8_10 = 0;
  object3->u32_14 = 0;
  object3->u32_20 = 0;
  object3->u32_18 = 0;
  object3->u32_1c = 0;
  object3->u32_30 = 0;
  object3->u32_28 = 0;
  object3->u32_2c = 0;
  object3->u32_24 = 0;
  object3->u32_34 = 0;
  object3->u32_38 = 0;
  object3->u32_44 = 0;
  object3->u32_40 = 0;
  scale_f = (float) object3->f32_4;
  ratio_f = (float) object3->f32_8;
  object3->u32_3c = 0;
  value_f = GenSqrtF(GenAddF(GenMulF(scale_f, scale_f), GenMulF(ratio_f, ratio_f)));
  object3->u32_48 = 0;
  if (!((0.0f) < (value_f)))
  {
    object3->f32_8 = GenBitsF32((u32) 0);
    object3->f32_4 = GenBitsF32((u32) 0x3f800000);
    return;
  }
  object3->f32_8 = GenDivF(ratio_f, value_f);
  object3->f32_4 = GenDivF(scale_f, value_f);
  return;
}
