/* GT PSP EBOOT 0x000f3660 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f3660(float value, Arg1Object_9a096e *value2, Arg2Object_75b92f *object3)
{
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  scale_f = object3->f32_4;
  value_f = value2->f32_1c;
  factor_f = object3->f32_0;
  ratio_f = 0.0f;
  time_f = GenDivF(GenMulF(GenMulF(GenMulF(value2->f32_28, 0.5f), value2->f32_20), scale_f), value2->f32_24);
  if (0.1f <= value2->f32_4)
  {
    ratio_f = (float) fn_str_hbinaryreader_b592_00363720(GenDivF(value2->f32_4, object3->f32_1c), object3->f32_14);
    ratio_f = GenMulF(object3->f32_18, ratio_f);
  }
  delta_f = object3->f32_24;
  weight_f = GenMulF(ratio_f, object3->f32_28);
  value2->f32_10 = GenSubF(value2->f32_10, GenMulF(ratio_f, delta_f));
  value2->f32_18 = GenSubF(value2->f32_18, weight_f);
  FUN_000f2a74(time_f, GenMulF(factor_f, GenSubF(1.0f, GenDivF(scale_f, value_f))), value, &value2->f32_10);
  value2->f32_10 = GenAddF(GenMulF(ratio_f, delta_f), value2->f32_10);
  value2->f32_14 = GenAddF(value2->f32_14, 0.0f);
  value2->f32_18 = GenAddF(weight_f, value2->f32_18);
  FUN_000f2804(value, value2, &value2->f32_10);
  return;
}
