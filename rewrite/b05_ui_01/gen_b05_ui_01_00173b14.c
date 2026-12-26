/* GT PSP EBOOT 0x00173b14 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00173b14(Arg0Object_beb1e5 *value, u32 value2, float *object3, float *object4)
{
  u32 result;
  s32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  value_f = (float) FUN_00173290(value, value2, 2);
  scale_f = (float) FUN_00173290(value, value2, 3);
  ratio_f = (float) FUN_001731f4(value, value2, 2);
  factor_f = (float) FUN_001731f4(value, value2, 3);
  result = FUN_014b_00173270(value, value2);
  delta_f = GenSqrtF(GenAddF(GenMulF(ratio_f, ratio_f), GenMulF(factor_f, factor_f)));
  time_f = (gen_data_004da764 * 5.0f) / 640.0f;
  weight_f = GenAddF(GenMulF(GenMulF(GenMulF(delta_f, delta_f), delta_f), GenSubF(time_f, 1.0f)), 1.0f);
  if (((((-0.2890625f) < ratio_f) && (ratio_f < 0.2890625f)) && ((-0.2890625f) < factor_f)) && (factor_f < 0.2890625f))
  {
    state = value->s32_178;
    if (state == 2)
    {
      if ((GenAbsF(GenSubF(ratio_f, value_f)) < 0.015625f) && (GenAbsF(GenSubF(factor_f, scale_f)) < 0.015625f))
      {
        weight_f = 0.0f;
      }
    }
    else
      if (state == 0)
    {
      if ((0.015625f <= GenAbsF(GenSubF(ratio_f, value_f))) || (0.015625f <= GenAbsF(GenSubF(factor_f, scale_f))))
      {
        gen_fdata_004f0078 = 1.0f;
      }
      else
      {
        gen_fdata_004f0078 = GenSubF(gen_fdata_004f0078, 0.1f);
      }
      if (gen_fdata_004f0078 < 0.0f)
      {
        gen_fdata_004f0078 = 0.0f;
        weight_f = GenMulF(weight_f, 0.0f);
      }
      else
      {
        weight_f = GenMulF(weight_f, gen_fdata_004f0078);
      }
    }
    else
      if (state == 1)
    {
      if ((0.015625f <= GenAbsF(GenSubF(ratio_f, value_f))) || (0.015625f <= GenAbsF(GenSubF(factor_f, scale_f))))
      {
        if (delta_f < gen_fdata_004f0074)
        {
          gen_u8_004da7b8 = '\x01';
        }
        else
          if (gen_fdata_004f0074 < delta_f)
        {
          gen_u8_004da7b8 = '\0';
        }
        gen_fdata_004f0074 = delta_f;
      }
      if (gen_u8_004da7b8 != '\0')
      {
        weight_f = 0.0f;
        goto label_1;
      }
      goto label_2;
    }
    if ((state == 3) && ((result & 0x400) == 0))
    {
      weight_f = 0.0f;
      goto label_1;
    }
  }
  label_2:
  if (weight_f < 0.0f)
  {
    weight_f = 0.0f;
  }

  label_1:
  if (time_f < weight_f)
  {
    weight_f = time_f;
  }

  if (0.0f < delta_f)
  {
    factor_f = GenDivF(factor_f, delta_f);
    ratio_f = GenDivF(ratio_f, delta_f);
  }
  *object3 = GenMulF(ratio_f, weight_f);
  *object4 = GenMulF(factor_f, weight_f);
  return;
}
