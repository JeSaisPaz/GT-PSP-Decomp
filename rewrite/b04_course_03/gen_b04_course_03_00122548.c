/* GT PSP EBOOT 0x00122548 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00122548(float fvalue, float value2_float, float value3_float, Arg3Object_78efa4 *value4)
{
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  float value_f;
  value_f = gen_data_004d9d68;
  value4->u32_28 = value2;
  value4->u32_24 = value3;
  value4->f32_20 = GenMulF(value_f, fvalue);
  return;
}
