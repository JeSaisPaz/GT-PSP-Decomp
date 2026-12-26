/* GT PSP EBOOT 0x001e156c - leaf helper */
#include "b07_proj_r2_02.h"
float gen_b07_proj_r2_02_001e156c(Arg0Object_6edb99 *value)
{
  float value_f;
  value_f = 0.0f;
  if (0 < value->s32_154)
  {
    value_f = GenAddF(value->f32_160, GenMulF(GenAddF(value->f32_160, gt_fpu_cvt_s_w((s32) value->s16_128)), (float) (value->s32_154 + (-1))));
  }
  return value_f;
}
