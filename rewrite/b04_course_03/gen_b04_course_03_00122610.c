/* GT PSP EBOOT 0x00122610 - leaf helper */
#include "b04_course_03.h"
float gen_b04_course_03_00122610(float fvalue, Arg1Object_0ac1df *value2)
{
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  if (gen_u8_004ee8ac != '\0')
  {
    return value2->f32_4;
  }
  scale_f = value2->f32_8;
  value_f = value2->f32_20;
  fvalue = GenSubF(fvalue, scale_f);
  value2->f32_10 = scale_f;
  if (0.0f < value_f)
  {
    ratio_f = GenNegF(value_f);
    if (GenNegF(value_f) <= fvalue)
    {
      ratio_f = fvalue;
    }
    fvalue = ratio_f;
    if (value_f < ratio_f)
    {
      fvalue = value_f;
    }
  }
  ratio_f = value2->f32_4;
  value2->f32_8 = GenAddF(scale_f, fvalue);
  weight_f = value2->f32_24;
  factor_f = GenAddF(value2->f32_c, GenMulF(GenDivF(GenAddF(GenMulF(value2->f32_14, GenSubF(GenAddF(scale_f, fvalue), ratio_f)), GenMulF(value2->f32_18, value2->f32_c)), value2->f32_1c), gen_fdata_004d9d68));
  value2->f32_c = factor_f;
  if ((0.0f < weight_f) && (weight_f < factor_f))
  {
    value2->f32_c = weight_f;
  }
  delta_f = GenNegF(value2->f32_28);
  if ((0.0f < value2->f32_28) && (value2->f32_c < delta_f))
  {
    value2->f32_c = delta_f;
  }
  time_f = value2->f32_8;
  if (0.0f < GenSubF(time_f, ratio_f))
  {
    value2->f32_4 = GenAddF(ratio_f, GenMulF(value2->f32_c, gen_fdata_004d9d68));
  }
  else
  {
    value2->f32_c = GenBitsF32((u32) 0);
    value2->f32_4 = GenMulF(ratio_f, 0.8f);
    if (GenMulF(ratio_f, 0.8f) < time_f)
    {
      value2->f32_4 = time_f;
    }
  }
  return value2->f32_4;
}
