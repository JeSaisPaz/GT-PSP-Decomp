/* GT PSP EBOOT 0x00103910 - leaf helper */
#include "b04_course_r2_00.h"
float gen_b04_course_r2_00_00103910(float fvalue, Arg1Object_baa837 *object2)
{
  float *aux_ptr;
  s32 offset;
  s32 word;
  s32 *temp_ptr;
  s32 delta;
  s32 value;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  delta = object2->s32_0;
  if (delta < 2)
  {
    offset = 1;
    if (delta != 1)
      goto label_1;
    label_2:
    offset = delta + (-1);

    value = delta + (-2);
  }
  else
  {
    value = 0;
    word = 2;
    offset = 1;
    temp_ptr = (void *) object2;
    if (fvalue < ((float) object2->f32_14))
      goto label_3;
    do
    {
      offset = offset + 1;
      if (delta == offset)
        goto label_2;
      aux_ptr = (void *) (((u8 *) temp_ptr) + 36);
      temp_ptr = (s32 *) (((u8 *) temp_ptr) + 16);
    }
    while ((*aux_ptr) <= fvalue);
    label_1:
    value = offset + (-1);

  }
  word = offset << 1;
  label_3:
  factor_f = GenSubF(((float *) object2)[(word * 2) + 1], ((float *) object2)[(value * 4) + 1]);

  if (factor_f == 0.0f)
  {
    factor_f = 1.0f;
  }
  ratio_f = ((float *) object2)[(value * 4) + 4];
  value_f = GenDivF(GenSubF(fvalue, ((float *) object2)[(value * 4) + 1]), factor_f);
  scale_f = GenDivF(GenSubF(((float *) object2)[(word * 2) + 2], ((float *) object2)[(value * 4) + 2]), factor_f);
  return GenAddF(((float *) object2)[(value * 4) + 2], GenMulF(factor_f, GenMulF(value_f, GenAddF(ratio_f, GenMulF(value_f, GenAddF(GenAddF(GenSubF(GenMulF(ratio_f, -2.0f), ((float *) object2)[(word * 2) + 3]), GenMulF(scale_f, 3.0f)), GenMulF(value_f, GenAddF(GenAddF(ratio_f, ((float *) object2)[(word * 2) + 3]), GenMulF(scale_f, -2.0f)))))))));
}
