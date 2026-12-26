/* GT PSP EBOOT 0x00122784 - leaf helper */
#include "b04_course_03.h"
#include "../include/gt_fpu.h"
float gen_b04_course_03_00122784(float fvalue, Arg1Object_0516bb *value2)
{
  u32 word;
  float value_f;
  if (gen_u8_004ee8ac != '\0')
  {
    return value2->f32_4;
  }
  word = gt_fpu_bits(value2->f32_8);
  value2->f32_8 = fvalue;
  fvalue = GenSubF(fvalue, value2->f32_4);
  value2->u32_10 = word;
  if (3.1415927f < fvalue)
  {
    fvalue = GenSubF(fvalue, 6.2831855f);
  }
  else
  {
    if ((-3.1415927f) <= fvalue)
      goto label_1;
    fvalue = GenAddF(fvalue, 6.2831855f);
  }
  if (3.1415927f < fvalue)
  {
    fvalue = GenSubF(fvalue, 6.2831855f);
  }
  else
    if (fvalue < (-3.1415927f))
  {
    fvalue = GenAddF(fvalue, 6.2831855f);
  }
  label_1:
  FUN_00122564(fvalue, value2);

  value_f = GenAddF(value2->f32_4, GenMulF(value2->f32_c, gen_fdata_004d9d68));
  value2->f32_4 = value_f;
  if (3.1415927f < value_f)
  {
    value_f = GenSubF(value_f, 6.2831855f);
    value2->f32_4 = value_f;
  }
  else
  {
    if ((-3.1415927f) <= value_f)
    {
      return value_f;
    }
    value_f = GenAddF(value_f, 6.2831855f);
    value2->f32_4 = value_f;
  }
  return value_f;
}
