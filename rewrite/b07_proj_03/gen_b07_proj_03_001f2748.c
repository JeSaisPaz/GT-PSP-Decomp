/* GT PSP EBOOT 0x001f2748 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f2748(Arg0Object_30f759 *value, u32 value2)
{
  u8 state;
  u32 word;
  LocalView_b07_proj_03_001f2748_ptr *object_ptr;
  u32 data_word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  weight_f = value->f32_88;
  scale_f = (float) FUN_5f0c_001a4e8c(value2);
  weight_f = GenMulF(weight_f, scale_f);
  if (value->u8_98 == 0)
  {
    scale_f = value->f32_80;
    factor_f = value->f32_84;
    if (scale_f < factor_f)
    {
      weight_f = GenNegF(weight_f);
      ratio_f = GenSubF(scale_f, GenAbsF(value->f32_90));
    }
    else
    {
      ratio_f = GenAddF(scale_f, GenAbsF(value->f32_90));
    }
  }
  else
  {
    factor_f = value->f32_84;
    scale_f = value->f32_80;
    if (scale_f < factor_f)
    {
      ratio_f = GenAddF(factor_f, GenAbsF(value->f32_94));
    }
    else
    {
      weight_f = GenNegF(weight_f);
      ratio_f = GenSubF(factor_f, GenAbsF(value->f32_94));
    }
  }
  value_f = value->f32_7c;
  if ((value->u32_60 & 0x80000) == 0)
  {
    value_f = GenAddF(weight_f, value_f);
    value->f32_7c = value_f;
  }
  if (weight_f < 0.0f)
  {
    if (ratio_f <= value_f)
    {
      data_word = 0;
      goto label_1;
    }
    state = value->u8_99;
  }
  else
  {
    data_word = 0;
    if (value_f <= ratio_f)
      goto label_1;
    state = value->u8_99;
  }
  value->f32_7c = ratio_f;
  data_word = 1;
  if (state != '\0')
  {
    data_word = 0;
    value->u8_98 = value->u8_98 ^ 1;
  }
  label_1:
  word = 1;

  if ((value->u32_60 & 0x40000) != 0)
  {
    ratio_f = factor_f;
    if (factor_f <= scale_f)
    {
      ratio_f = scale_f;
      scale_f = factor_f;
    }
    if (value->f32_8c == 0.0f)
    {
      weight_f = value->f32_7c;
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c);
      if (object_ptr != 0)
      {
        factor_f = value->f32_7c;
        if (weight_f < 0.0f)
        {
          if (factor_f <= scale_f)
          {
            factor_f = scale_f;
          }
          if (ratio_f <= factor_f)
          {
            factor_f = ratio_f;
          }
          GT_LOAD_FN(Vcall_001f2748_1, GT_LOAD_P(Vtable_001f2748_ptr, object_ptr->ptr_0)->ptr_1b8)(factor_f, object_ptr, 0);
          weight_f = GenAddF(value->f32_7c, GenAbsF(value->f32_8c));
          if (weight_f <= scale_f)
          {
            weight_f = scale_f;
          }
          if (ratio_f <= weight_f)
          {
            weight_f = ratio_f;
          }
          GT_LOAD_FN(Vcall_001f2748_1, GT_LOAD_P(Vtable_001f2748_obj1, ((LocalView_b07_proj_03_001f2748_obj1 *) GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c))->ptr_0)->ptr_1b8)(weight_f, GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c), 1);
          weight_f = GenAddF(value->f32_7c, GenAbsF(value->f32_8c));
        }
        else
        {
          if (factor_f <= scale_f)
          {
            factor_f = scale_f;
          }
          if (ratio_f <= factor_f)
          {
            factor_f = ratio_f;
          }
          GT_LOAD_FN(Vcall_001f2748_1, GT_LOAD_P(Vtable_001f2748_ptr, object_ptr->ptr_0)->ptr_1b8)(factor_f, object_ptr, 0);
          weight_f = GenSubF(value->f32_7c, GenAbsF(value->f32_8c));
          if (weight_f <= scale_f)
          {
            weight_f = scale_f;
          }
          if (ratio_f <= weight_f)
          {
            weight_f = ratio_f;
          }
          GT_LOAD_FN(Vcall_001f2748_1, GT_LOAD_P(Vtable_001f2748_obj1, ((LocalView_b07_proj_03_001f2748_obj1 *) GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c))->ptr_0)->ptr_1b8)(weight_f, GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c), 1);
          weight_f = GenSubF(value->f32_7c, GenAbsF(value->f32_8c));
        }
        if (weight_f <= scale_f)
        {
          weight_f = scale_f;
        }
        if (ratio_f <= weight_f)
        {
          weight_f = ratio_f;
        }
        GT_LOAD_FN(Vcall_001f2748_1, GT_LOAD_P(Vtable_001f2748_obj1, ((LocalView_b07_proj_03_001f2748_obj1 *) GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c))->ptr_0)->ptr_1b8)(weight_f, GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c), 2);
        weight_f = value->f32_7c;
        if (weight_f <= scale_f)
        {
          weight_f = scale_f;
        }
        if (ratio_f <= weight_f)
        {
          weight_f = ratio_f;
        }
        GT_LOAD_FN(Vcall_001f2748_1, GT_LOAD_P(Vtable_001f2748_obj1, ((LocalView_b07_proj_03_001f2748_obj1 *) GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c))->ptr_0)->ptr_1b8)(weight_f, GT_LOAD_P(LocalView_b07_proj_03_001f2748_ptr, value->ptr_9c), 3);
        return data_word;
      }
      weight_f = value->f32_7c;
    }
    if (weight_f <= scale_f)
    {
      weight_f = scale_f;
    }
    if (ratio_f <= weight_f)
    {
      weight_f = ratio_f;
    }
    FUN_00163538(weight_f, value->u32_78);
    word = data_word;
  }
  return word;
}
