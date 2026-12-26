/* GT PSP EBOOT 0x0014be10 - leaf helper */
#include "p2r3_b05_00.h"
u32 gen_p2r3_b05_00_0014be10(float fvalue, Arg1Object_7fdce9 *value2, float *object3, u8 *object4, float *object5, float *object6)
{
  u8 word;
  u8 value;
  LocalView_p2r3_b05_00_0014be10_tmp *aux_ptr;
  float *temp_ptr;
  s32 offset;
  u32 data_word;
  float *call_ptr;
  LocalView_p2r3_b05_00_0014be10_tmp4 *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  LocalView_p2r3_b05_00_0014be10_tmp *result;
  offset = 0;
  scale_f = 0.0f;
  object_ptr = GT_LOAD_P(LocalView_p2r3_b05_00_0014be10_tmp4, value2->ptr_8);
  word = gen_data_004eef54 != 0;
  weight_f = object_ptr->f32_6c4;
  value = GT_LOAD_P(LocalView_p2r3_b05_00_NestedView_0014be10_1, value2->ptr_c)->s8_270 == '\v';
  do
  {
    result = (LocalView_p2r3_b05_00_0014be10_tmp *) FUN_9ed2_00151300(value2, offset);
    offset = offset + 1;
    scale_f = GenAddF(scale_f, result->f32_54);
  }
  while (offset != 4);
  if (scale_f == 0.0f)
  {
    *object3 = 0.0f;
  }
  else
  {
    if (2.777778f < weight_f)
    {
      scale_f = 0.0f;
      call_ptr = (void *) GT_LOAD_P(LocalView_p2r3_b05_00_NestedView_0014be10_1, value2->ptr_c);
      offset = 0;
      do
      {
        result = (LocalView_p2r3_b05_00_0014be10_tmp *) FUN_9ed2_00151300(value2, offset);
        temp_ptr = FUN_c9b8_0013e68c(call_ptr, offset, result->u8_e9);
        offset = offset + 1;
        scale_f = GenAddF(scale_f, *temp_ptr);
      }
      while (offset != 4);
      ratio_f = object_ptr->f32_51c;
      offset = FUN_00157b08(value2);
      if (offset != 0)
      {
        if (0.0f < GenMulF(ratio_f, fvalue))
        {
          ratio_f = GenAddF(ratio_f, GenMulF(fvalue, gen_fdata_004eef58));
        }
        else
        {
          ratio_f = GenAddF(ratio_f, GenMulF(fvalue, gen_fdata_004eef5c));
        }
      }
      value_f = (float) FUN_00345f68(GenMulF(ratio_f, 0.5f));
      ratio_f = *call_ptr;
      *object4 = 0;
      ratio_f = GenDivF(GenMulF(weight_f, value_f), ratio_f);
      value_f = GenDivF(scale_f, GenMulF(weight_f, 4.0f));
      *object5 = value_f;
      *object6 = object_ptr->f32_520;
      if (value_f < ratio_f)
      {
        *object4 = 1;
        factor_f = (float) FUN_8982_00346430(GenMulF(value_f, *call_ptr), gt_fpu_from_bits(object_ptr->u32_6c4));
        *object6 = GenAddF(factor_f, factor_f);
        if (value || word)
        {
          ratio_f = value_f;
        }
        label_1:
        value_f = object_ptr->f32_6f8;

      }
      else
      {
        factor_f = GenNegF(value_f);
        if (ratio_f < factor_f)
        {
          *object4 = 1;
          value_f = (float) FUN_8982_00346430(GenMulF(value_f, *call_ptr), gt_fpu_from_bits(object_ptr->u32_6c4));
          *object6 = GenMulF(value_f, -2.0f);
          if (value || word)
          {
            ratio_f = factor_f;
          }
          goto label_1;
        }
        value_f = object_ptr->f32_6f8;
      }
      if (GenMulF(ratio_f, value_f) <= 0.0f)
      {
        scale_f = GenDivF(GenMulF(GenMulF(weight_f, value_f), 4.0f), scale_f);
        if (scale_f < 0.0f)
        {
          scale_f = GenNegF(scale_f);
        }
        if (scale_f <= gen_fdata_004eef64)
        {
          label_2:
          value_f = 1.0f;

        }
        else
          if (gen_data_004eef60 == 0)
        {
          scale_f = GenSubF(scale_f, gen_fdata_004eef64);
          weight_f = GenSubF(gen_fdata_004eef68, gen_fdata_004eef64);
          label_3:
          value_f = GenAddF(GenDivF(scale_f, weight_f), 1.0f);

          if (2.0f < value_f)
          {
            value_f = 2.0f;
          }
        }
        else
        {
          value_f = GenSubF(1.0f, GenDivF(GenSubF(scale_f, gen_fdata_004eef64), GenSubF(gen_fdata_004eef68, gen_fdata_004eef64)));
          if (value_f < 0.0f)
          {
            value_f = 0.0f;
          }
        }
      }
      else
      {
        if (0.0f < ratio_f)
        {
          if (ratio_f < value_f)
            goto label_4;
        }
        else
          if ((ratio_f < 0.0f) && (value_f < ratio_f))
        {
          label_4:
          scale_f = GenDivF(GenMulF(GenMulF(weight_f, GenSubF(value_f, ratio_f)), 4.0f), scale_f);

          if (scale_f < 0.0f)
          {
            scale_f = GenNegF(scale_f);
          }
          if (scale_f <= gen_fdata_004eef70)
            goto label_2;
          if (gen_data_004eef6c == 0)
          {
            scale_f = GenSubF(scale_f, gen_fdata_004eef70);
            weight_f = GenSubF(gen_fdata_004eef74, gen_fdata_004eef70);
            goto label_3;
          }
          value_f = GenSubF(1.0f, GenDivF(GenSubF(scale_f, gen_fdata_004eef70), GenSubF(gen_fdata_004eef74, gen_fdata_004eef70)));
          if (value_f < 0.0f)
          {
            value_f = 0.0f;
          }
          goto label_5;
        }
        value_f = GenDivF(value_f, ratio_f);
        if (gen_data_004eef78 != 0)
        {
          scale_f = GenDivF(GenMulF(GenMulF(ratio_f, weight_f), 4.0f), scale_f);
          if (scale_f < 0.0f)
          {
            scale_f = GenNegF(scale_f);
          }
          weight_f = 0.0f;
          if ((gen_fdata_004eef7c <= scale_f) && ((weight_f = 1.0f, scale_f <= gen_fdata_004eef80)))
          {
            weight_f = GenDivF(GenSubF(scale_f, gen_fdata_004eef7c), GenSubF(gen_fdata_004eef80, gen_fdata_004eef7c));
          }
          if (gen_data_004eef78 == 2)
          {
            weight_f = GenMulF(weight_f, weight_f);
          }
          scale_f = 0.0f;
          if ((value_f < 1.0f) && ((scale_f = 1.0f, 0.0f < value_f)))
          {
            scale_f = GenSubF(1.0f, value_f);
          }
          value_f = GenSubF(1.0f, GenMulF(weight_f, scale_f));
        }
      }
      label_5:
      data_word = 1;

      *object3 = ratio_f;
      goto label_6;
    }
    *object3 = 0.0f;
  }
  value_f = 1.0f;
  data_word = 0;
  *object4 = 0;
  *object6 = object_ptr->f32_520;
  label_6:
  object_ptr->f32_564 = value_f;

  FUN_001578c4(*object3, value2);
  return data_word;
}
