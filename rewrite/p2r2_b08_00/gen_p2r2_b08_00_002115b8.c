/* GT PSP EBOOT 0x002115b8 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_002115b8(Arg0Object_6be215 *value, Arg1Object_e46b3d *object2, Arg2Object_dcc0bc *object3, float *object4, float *object5)
{
  u32 word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  *object5 = 0.0f;
  *object4 = 10000.0f;
  if (GenMulF(GenAddF(value->f32_14, value->f32_1c), 0.5f) < GenMulF(GenAddF(object2->f32_0, object2->f32_8), 0.5f))
  {
    scale_f = value->f32_14;
    if (value->u8_10 != '\0')
    {
      scale_f = value->f32_1c;
    }
    ratio_f = GenAddF(GenSubF(object3->f32_0, scale_f), 1.0f);
    scale_f = GenAddF(GenSubF(object3->f32_8, scale_f), 1.0f);
    if (object3->f32_c <= value->f32_18)
    {
      factor_f = ratio_f;
      if (ratio_f < 0.0f)
      {
        factor_f = GenNegF(ratio_f);
      }
      value_f = scale_f;
      if (scale_f < 0.0f)
      {
        value_f = GenNegF(scale_f);
      }
      if (value_f <= factor_f)
      {
        ratio_f = scale_f;
      }
      factor_f = GenSubF(value->f32_18, object3->f32_c);
      scale_f = (float) FUN_b592_00362fbc(factor_f, ratio_f);
      ratio_f = GenMulF(ratio_f, ratio_f);
    }
    else
    {
      if (object3->f32_4 < value->f32_20)
      {
        if (0.0f <= ratio_f)
        {
          if ((0.0f <= scale_f) && (scale_f <= ratio_f))
          {
            ratio_f = scale_f;
          }
          *object4 = ratio_f;
          return 1;
        }
        if (0.0f <= scale_f)
        {
          *object4 = scale_f;
          return 1;
        }
        goto label_1;
      }
      factor_f = ratio_f;
      if (ratio_f < 0.0f)
      {
        factor_f = GenNegF(ratio_f);
      }
      value_f = scale_f;
      if (scale_f < 0.0f)
      {
        value_f = GenNegF(scale_f);
      }
      if (value_f <= factor_f)
      {
        ratio_f = scale_f;
      }
      factor_f = GenSubF(object3->f32_4, value->f32_20);
      scale_f = (float) FUN_b592_00362fbc(factor_f, ratio_f);
      ratio_f = GenMulF(ratio_f, ratio_f);
    }
    scale_f = GenMulF(GenDivF(scale_f, 3.1415927f), 180.0f);
    *object4 = GenSqrtF(GenAddF(ratio_f, GenMulF(factor_f, factor_f)));
    *object5 = scale_f;
    word = 1;
    if (value->f32_c <= scale_f)
    {
      word = 0;
    }
  }
  else
  {
    label_1:
    word = 0;

  }
  return word;
}
