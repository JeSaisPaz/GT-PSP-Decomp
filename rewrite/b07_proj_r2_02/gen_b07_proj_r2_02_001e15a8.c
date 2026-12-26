/* GT PSP EBOOT 0x001e15a8 - leaf helper */
#include "b07_proj_r2_02.h"
float gen_b07_proj_r2_02_001e15a8(Arg0Object_f34195 *value)
{
  float value_f;
  value_f = 0.0f;
  if (0 < value->s32_158)
  {
    value_f = GenAddF(value->f32_164, GenMulF(GenAddF(value->f32_164, gt_fpu_cvt_s_w((s32) value->s16_12a)), (float) (value->s32_158 + (-1))));
  }
  return value_f;
}
