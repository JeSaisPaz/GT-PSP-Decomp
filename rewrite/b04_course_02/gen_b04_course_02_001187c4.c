/* GT PSP EBOOT 0x001187c4 - leaf helper */
#include "b04_course_02.h"
Arg1Object_fb9e71 *gen_b04_course_02_001187c4(float fvalue, Arg1Object_fb9e71 *value2, u32 value3, Arg1Object_fb9e71 *value4, Arg1Object_fb9e71 *value5)
{
  s32 offset;
  s32 delta;
  float value_f;
  (void) value3;
  delta = 0;
  do
  {
    offset = delta * 4;
    value_f = *((float *) (((void *) value4) + offset));
    delta = delta + 1;
    *((float *) (((void *) value2) + offset)) = GenAddF(value_f, GenMulF(fvalue, GenSubF(*((float *) (((void *) value5) + offset)), value_f)));
    value_f = ((float *) (((void *) value4) + offset))[3];
    *((float *) (((u8 *) (((void *) value2) + 0xc)) + offset)) = GenAddF(value_f, GenMulF(fvalue, GenSubF(((float *) (((void *) value5) + offset))[3], value_f)));
  }
  while (delta != 3);
  value2->f32_18 = GenAddF(value4->f32_18, GenMulF(GenSubF(value5->f32_18, value4->f32_18), fvalue));
  return value2;
}
