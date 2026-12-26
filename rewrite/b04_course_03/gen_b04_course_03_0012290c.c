/* GT PSP EBOOT 0x0012290c - leaf helper */
#include "b04_course_03.h"
float gen_b04_course_03_0012290c(float fvalue, Arg1Object_aba833 *value2)
{
  float value_f;
  float scale_f;
  float ratio_f;
  if (gen_u8_004ee8ac != '\0')
  {
    return value2->f32_4;
  }
  value_f = value2->f32_20;
  ratio_f = value2->f32_8;
  value2->f32_10 = ratio_f;
  fvalue = GenSubF(fvalue, ratio_f);
  if (0.0f < value_f)
  {
    if (fvalue < GenNegF(value_f))
    {
      fvalue = GenNegF(value_f);
    }
    if (fvalue <= value_f)
      goto label_1;
  }
  else
  {
    label_1:
    value_f = fvalue;

  }
  value2->f32_8 = GenAddF(ratio_f, value_f);
  FUN_c667_00122564(GenSubF(GenAddF(ratio_f, value_f), value2->f32_4), value2);
  ratio_f = value2->f32_24;
  value_f = value2->f32_c;
  if (0.0f < ratio_f)
  {
    if (value_f <= ratio_f)
    {
      ratio_f = value2->f32_28;
      goto label_2;
    }
    value2->f32_c = ratio_f;
    value_f = ratio_f;
  }
  ratio_f = value2->f32_28;
  label_2:
  scale_f = GenNegF(ratio_f);

  if ((0.0f < ratio_f) && (value_f < scale_f))
  {
    value2->f32_c = scale_f;
    value_f = scale_f;
  }
  value_f = GenAddF(value2->f32_4, GenMulF(value_f, gen_fdata_004d9d68));
  value2->f32_4 = value_f;
  return value_f;
}
