/* GT PSP EBOOT 0x00114ec4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00114ec4(float fvalue, float value2_float, Arg2Object_efdde5 *value3)
{
  u32 value2 = gt_fpu_bits(value2_float);
  if (value3->f32_414 == fvalue)
  {
    value3->u32_88 = value2;
  }
  else
  {
    value3->f32_84 = GenMulF(value3->f32_84, GenDivF(fvalue, value3->f32_414));
    value3->u32_88 = value2;
  }
  value3->f32_414 = fvalue;
  return;
}
