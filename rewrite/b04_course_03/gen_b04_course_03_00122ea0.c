/* GT PSP EBOOT 0x00122ea0 - leaf helper */
#include "b04_course_03.h"
float gen_b04_course_03_00122ea0(float fvalue, float fvalue2, Arg2Object_e3f4b8 *value3)
{
  float value_f;
  float scale_f;
  float ratio_f;
  if (gen_u8_004ee8ac != '\0')
  {
    return value3->f32_4;
  }
  scale_f = 1.0f;
  if (fvalue2 <= 1.0f)
  {
    scale_f = (float) FUN_00122d84(fvalue2, ((void *) value3) + 0x2c);
    scale_f = GenAddF(GenMulF(scale_f, 0.9f), 0.6f);
    value_f = value3->f32_8;
  }
  else
  {
    value_f = value3->f32_8;
  }
  value3->f32_8 = fvalue;
  ratio_f = GenSubF(fvalue, value_f);
  value3->f32_10 = value_f;
  if (3.1415927f < ratio_f)
  {
    ratio_f = GenSubF(ratio_f, 6.2831855f);
    label_1:
    value_f = value3->f32_4;

  }
  else
  {
    if (ratio_f < (-3.1415927f))
    {
      ratio_f = GenAddF(ratio_f, 6.2831855f);
      goto label_1;
    }
    value_f = value3->f32_4;
  }
  fvalue = GenSubF(fvalue, value_f);
  ratio_f = GenMulF(ratio_f, 5.0f);
  if (3.1415927f < fvalue)
  {
    fvalue = GenSubF(fvalue, 6.2831855f);
  }
  else
  {
    value_f = GenAddF(ratio_f, fvalue);
    if ((-3.1415927f) <= fvalue)
      goto label_2;
    fvalue = GenAddF(fvalue, 6.2831855f);
  }
  if (3.1415927f < fvalue)
  {
    fvalue = GenSubF(fvalue, 6.2831855f);
  }
  else
  {
    value_f = GenAddF(ratio_f, fvalue);
    if ((-3.1415927f) <= fvalue)
      goto label_2;
    fvalue = GenAddF(fvalue, 6.2831855f);
  }
  value_f = GenAddF(ratio_f, fvalue);
  label_2:
  ratio_f = GenMulF(value_f, 0.0f);

  if (0.0f <= fvalue2)
  {
    ratio_f = 1.0f;
    if (fvalue2 <= 1.0f)
    {
      ratio_f = fvalue2;
    }
    ratio_f = GenMulF(ratio_f, value_f);
  }
  FUN_c667_00122564(GenMulF(scale_f, ratio_f), value3);
  scale_f = GenAddF(value3->f32_4, GenMulF(value3->f32_c, gen_fdata_004d9d68));
  value3->f32_4 = scale_f;
  if (3.1415927f < scale_f)
  {
    scale_f = GenSubF(scale_f, 6.2831855f);
    value3->f32_4 = scale_f;
  }
  else
  {
    if ((-3.1415927f) <= scale_f)
    {
      return scale_f;
    }
    scale_f = GenAddF(scale_f, 6.2831855f);
    value3->f32_4 = scale_f;
  }
  return scale_f;
}
