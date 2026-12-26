/* GT PSP EBOOT 0x00122564 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00122564(float fvalue, Arg1Object_115418 *value2)
{
  s32 offset;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  scale_f = value2->f32_c;
  factor_f = 1.0f;
  offset = 5;
  value_f = gen_data_004d9d68;
  do
  {
    ratio_f = 0.016683333f;
    offset = offset + (-1);
    if (value_f < 0.016683333f)
    {
      ratio_f = value_f;
    }
    if (0.0f < value_f)
    {
      factor_f = GenDivF(ratio_f, value_f);
    }
    value_f = GenSubF(value_f, ratio_f);
    scale_f = GenAddF(scale_f, GenMulF(ratio_f, GenDivF(GenAddF(GenMulF(factor_f, GenMulF(value2->f32_14, fvalue)), GenMulF(value2->f32_18, scale_f)), value2->f32_1c)));
    value2->f32_c = scale_f;
  }
  while ((1e-05f <= value_f) && (offset != 0));
  return;
}
