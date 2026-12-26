/* GT PSP EBOOT 0x000f2ae4 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f2ae4(Arg0Object_83700c *object)
{
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  float offset_f;
  factor_f = 1.0f;
  rate_f = 0.0f;
  delta_f = 0.0f;
  weight_f = 0.0f;
  level_f = object->f32_4;
  time_f = GenSqrtF(GenAddF(GenMulF(object->f32_0, object->f32_0), GenMulF(object->f32_8, object->f32_8)));
  offset_f = GenSqrtF(GenAddF(GenMulF(time_f, time_f), GenMulF(level_f, level_f)));
  if (time_f != 0.0f)
  {
    value_f = FUN_000f3a88(*((float *) (((u8 *) object) + 0x0)), *((float *) (((u8 *) object) + 0x8)));
    scale_f = (float) FUN_003622c4(value_f);
    ratio_f = (float) FUN_00362524(value_f);
    if (time_f < level_f)
    {
      factor_f = GenDivF(level_f, offset_f);
      weight_f = GenSqrtF(GenSubF(1.0f, GenMulF(factor_f, factor_f)));
      delta_f = GenMulF(ratio_f, weight_f);
      weight_f = GenMulF(scale_f, weight_f);
    }
    else
    {
      time_f = GenDivF(time_f, offset_f);
      delta_f = GenMulF(ratio_f, time_f);
      weight_f = GenMulF(scale_f, time_f);
      factor_f = GenSqrtF(GenSubF(1.0f, GenMulF(time_f, time_f)));
      if (level_f < rate_f)
      {
        delta_f = GenMulF(ratio_f, time_f);
        factor_f = GenNegF(factor_f);
        weight_f = GenMulF(scale_f, time_f);
      }
    }
  }
  object->f32_18 = delta_f;
  object->f32_10 = factor_f;
  object->f32_14 = weight_f;
  return;
}
