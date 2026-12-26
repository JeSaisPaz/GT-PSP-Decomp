/* GT PSP EBOOT 0x001e9acc - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e9acc(Arg0Object_f892c9 *value)
{
  s32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  ratio_f = value->f32_25c;
  if (ratio_f != 0.0f)
  {
    scale_f = GenAddF(ratio_f, value->f32_258);
    value_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_264));
    value->f32_258 = scale_f;
    if (value_f < scale_f)
    {
      if (value->u8_261 != '\0')
      {
        value->f32_258 = value_f;
        value->f32_25c = GenNegF(ratio_f);
        return;
      }
      if (value->u8_260 == '\0')
      {
        value->f32_25c = GenBitsF32((u32) 0);
        value->f32_258 = value_f;
        return;
      }
      state = value->s32_e68 + 1;
      value->s32_e68 = state;
      if (value->s32_e6c < state)
      {
        value->f32_258 = GenBitsF32((u32) 0x3f800000);
        value->u32_e68 = 0;
        return;
      }
      label_1:
      value->f32_258 = GenSubF(scale_f, ratio_f);

      return;
    }
    if (scale_f < 1.0f)
    {
      if (value->u8_261 != '\0')
      {
        value->f32_258 = GenBitsF32((u32) 0x3f800000);
        value->f32_25c = GenNegF(ratio_f);
        return;
      }
      if (value->u8_260 != '\0')
      {
        state = value->s32_e68 + 1;
        value->s32_e68 = state;
        if (value->s32_e6c < state)
        {
          value->f32_258 = value_f;
          value->u32_e68 = 0;
          return;
        }
        goto label_1;
      }
      value->f32_25c = GenBitsF32((u32) 0);
      value->f32_258 = GenBitsF32((u32) 0x3f800000);
    }
  }
  return;
}
