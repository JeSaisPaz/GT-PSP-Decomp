/* GT PSP EBOOT 0x00122a14 - leaf helper */
#include "b04_course_03.h"
float gen_b04_course_03_00122a14(float fvalue, Arg1Object_61329b *value2)
{
  float value_f;
  if (gen_u8_004ee8ac == '\0')
  {
    FUN_c667_00122564(GenSubF(fvalue, value2->f32_10), value2);
    value_f = GenMulF(value2->f32_c, gen_fdata_004d9d68);
    value2->f32_10 = fvalue;
    value_f = GenAddF(value2->f32_4, value_f);
    value2->f32_4 = value_f;
    if (value_f < (-1.0f))
    {
      value_f = -1.0f;
    }
    else
      if (1.0f < value_f)
    {
      value_f = 1.0f;
    }
  }
  else
  {
    value_f = value2->f32_4;
  }
  return value_f;
}
