/* GT PSP EBOOT 0x000f2c78 - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000f2c78(float fvalue, float fvalue2, Arg2Object_dcc0bc *object3, Arg3Object_e46b3d *object4, Arg4Object_658ea8 *value5, float *object6, Arg6Object_3030f0 *value7)
{
  s32 result;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  ratio_f = object3->f32_0;
  factor_f = object3->f32_8;
  weight_f = *object6;
  scale_f = value7->f32_10;
  object3->f32_4 = 0.0f;
  scale_f = GenMulF(GenMulF(weight_f, fvalue), scale_f);
  time_f = GenSqrtF(GenAddF(GenAddF(GenMulF(ratio_f, ratio_f), 0.0f), GenMulF(factor_f, factor_f)));
  result = 1;
  if (time_f != 0.0f)
  {
    if (time_f < GenMulF(scale_f, fvalue2))
    {
      object3->f32_0 = 0.0f;
      object3->f32_8 = 0.0f;
      return result;
    }
    delta_f = GenSubF(ratio_f, GenMulF(fvalue2, GenDivF(GenMulF(scale_f, ratio_f), time_f)));
    time_f = GenSubF(factor_f, GenMulF(fvalue2, GenDivF(GenMulF(scale_f, factor_f), time_f)));
    if (GenMulF(ratio_f, delta_f) < 0.0f)
    {
      delta_f = 0.0f;
      ratio_f = 0.0f;
    }
    else
    {
      ratio_f = GenMulF(delta_f, delta_f);
    }
    if (GenMulF(factor_f, time_f) < 0.0f)
    {
      time_f = 0.0f;
      factor_f = 0.0f;
    }
    else
    {
      factor_f = GenMulF(time_f, time_f);
    }
    if (GenSqrtF(GenAddF(GenAddF(ratio_f, 0.0f), factor_f)) < GenMulF(scale_f, fvalue2))
    {
      object3->f32_0 = 0.0f;
      object3->f32_8 = 0.0f;
      object3->f32_4 = 0.0f;
      return 1;
    }
    object3->f32_0 = delta_f;
    result = 0;
    object3->f32_8 = time_f;
    ratio_f = GenDivF(value5->f32_c, value5->f32_8);
    scale_f = object4->f32_8;
    object3->f32_0 = GenAddF(delta_f, GenMulF(fvalue2, GenAddF(GenMulF(weight_f, value7->f32_14), GenMulF(ratio_f, object4->f32_0))));
    object3->f32_8 = GenAddF(time_f, GenMulF(fvalue2, GenAddF(GenMulF(weight_f, value7->f32_18), GenMulF(ratio_f, scale_f))));
  }
  return result;
}
