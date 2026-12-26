/* GT PSP EBOOT 0x00122d84 - leaf helper */
#include "b04_course_03.h"
float gen_b04_course_03_00122d84(float fvalue, Arg1Object_1c5ea1 *value2)
{
  u32 result;
  float value_f;
  result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
  value_f = (float) FUN_5f0c_0031aff8(result);
  if (gen_u8_004ee8ac == '\0')
  {
    if (value2->s32_2c < 2)
    {
      value2->s32_2c = value2->s32_2c + 1;
    }
    else
    {
      value2->u32_2c = 0;
      if (0.8358334f < value_f)
      {
        result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
        value_f = (float) FUN_5f0c_0031aff8(result);
        value2->f32_8 = GenMulF(value_f, 256.0f);
      }
    }
    if (1.0f < fvalue)
    {
      value2->f32_8 = GenBitsF32((u32) 0x43800000);
    }
    FUN_c667_00122564(GenSubF(value2->f32_8, value2->f32_4), value2);
    value_f = GenAddF(value2->f32_4, GenMulF(value2->f32_c, gen_fdata_004d9d68));
    value2->f32_4 = value_f;
  }
  else
  {
    value_f = value2->f32_4;
  }
  return GenMulF(value_f, 0.00390625f);
}
