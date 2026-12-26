/* GT PSP EBOOT 0x001d5b90 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d5b90(Arg0Object_27828f *value, u32 value2)
{
  float value_f;
  s32 state;
  u32 word;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  if (value->u8_8d == '\0')
  {
    scale_f = value->f32_90;
    ratio_f = (float) FUN_5f0c_001a4e8c(value2);
    scale_f = GenAddF(scale_f, ratio_f);
  }
  else
  {
    scale_f = (float) FUN_001a4dfc(value2);
  }
  ratio_f = (float) FUN_001d4410(value);
  weight_f = value->f32_9c;
  word = 0;
  if (GenSubF(weight_f, ratio_f) < scale_f)
  {
    factor_f = (float) FUN_888e_001d43f4(value);
    state = value->s32_80;
    ratio_f = GenSubF(weight_f, GenAddF(ratio_f, factor_f));
    float over_f = GenSubF(scale_f, factor_f);
    if (state < 1)
    {
      word = 0;
      scale_f = factor_f;
      if (0.0f < ratio_f)
      {
        scale_f = (float) fn_str_hbinaryreader_0036328c(over_f, ratio_f);
        scale_f = GenAddF(factor_f, scale_f);
      }
    }
    else
    {
      if (value->u8_8d == '\0')
      {
        value_f = GenAddF(value->f32_a0, 1.0f);
        value->f32_a0 = value_f;
      }
      else
        if (0.0f < ratio_f)
      {
        value_f = GenBitsF32((u32) gt_fpu_trunc_w(GenDivF(GenSubF(scale_f, factor_f), ratio_f)));
        value->f32_a0 = value_f;
      }
      else
      {
        value->f32_a0 = GenBitsF32((u32) state);
        value_f = GenBitsF32((u32) state);
      }
      if (value_f < gt_fpu_from_bits(state))
      {
        if (0.0f < ratio_f)
        {
          word = 0;
          scale_f = (float) fn_str_hbinaryreader_0036328c(over_f, ratio_f);
          ratio_f = (float) FUN_888e_001d43f4(value);
          scale_f = GenAddF(scale_f, ratio_f);
        }
        else
        {
          scale_f = (float) FUN_888e_001d43f4(value);
          word = 0;
        }
      }
      else
      {
        value->f32_a0 = GenBitsF32((u32) state);
        if (weight_f < scale_f)
        {
          word = 1;
          scale_f = weight_f;
        }
        else
        {
          word = 0;
        }
      }
    }
  }
  FUN_001d5b88(scale_f, value);
  return word;
}
