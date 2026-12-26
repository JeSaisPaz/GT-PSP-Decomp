/* GT PSP EBOOT 0x000f2a74 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f2a74(float fvalue, float fvalue2, float fvalue3, Arg3Object_c76783 *object4)
{
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  value_f = object4->f32_4;
  scale_f = object4->f32_0;
  ratio_f = object4->f32_8;
  factor_f = GenAddF(GenMulF(GenMulF(fvalue, fvalue3), GenSqrtF(GenAddF(GenAddF(GenMulF(scale_f, scale_f), GenMulF(value_f, value_f)), GenMulF(ratio_f, ratio_f)))), 1.0f);
  if (factor_f != 0.0f)
  {
    value_f = GenDivF(value_f, factor_f);
    object4->f32_8 = GenDivF(ratio_f, factor_f);
    object4->f32_0 = GenDivF(scale_f, factor_f);
    object4->f32_4 = value_f;
  }
  object4->f32_4 = GenSubF(value_f, GenMulF(fvalue3, fvalue2));
  return;
}
