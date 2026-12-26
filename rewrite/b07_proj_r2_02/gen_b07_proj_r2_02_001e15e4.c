/* GT PSP EBOOT 0x001e15e4 - leaf helper */
#include "b07_proj_r2_02.h"
float gen_b07_proj_r2_02_001e15e4(Arg0Object_286670 *value)
{
  s16 word;
  s32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  state = FUN_001e0ec8(value);
  value_f = 0.0f;
  if ((-1) < state)
  {
    word = value->s16_12a;
    value_f = value->f32_164;
    scale_f = (float) FUN_001e0e3c(value);
    ratio_f = (float) FUN_001e15a8(value);
    state = FUN_001e0ec8(value);
    value_f = GenSubF(GenMulF(scale_f, value->f32_144), GenAddF(GenMulF(GenAddF(value_f, gt_fpu_cvt_s_w((s32) word)), gt_fpu_cvt_s_w(state)), GenMulF(value->f32_144, value->f32_164)));
    if ((value->u32_150 & 4) == 0)
    {
      if (scale_f <= ratio_f)
      {
        if (0.0f < value_f)
        {
          value_f = 0.0f;
        }
        if (scale_f <= GenAddF(value_f, ratio_f))
        {
          return value_f;
        }
        value_f = GenSubF(scale_f, ratio_f);
      }
      else
      {
        value_f = GenMulF(GenSubF(scale_f, ratio_f), value->f32_14c);
      }
    }
  }
  return value_f;
}
