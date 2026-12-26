/* GT PSP EBOOT 0x0011d584 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011d584(Arg0Object_d8e502 *value)
{
  LocalView_b04_course_02_0011d584_ptr *object_ptr;
  s32 state;
  s32 status;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  s32 mode;
  s32 flag;
  s32 kind;
  s32 result;
  s32 code;
  s32 category;
  ratio_f = -0.5f;
  object_ptr = FUN_7699_001220ec(value->u32_8);
  value_f = (float) GT_LOAD_FN(Vcall_0011d584_1, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr, 0);
  scale_f = (float) GT_LOAD_FN(Vcall_0011d584_1, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr, 4);
  state = GT_LOAD_FN(Vcall_0011d584_2, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 1);
  if (state == 0)
  {
    ratio_f = 0.0f;
  }
  mode = GT_LOAD_FN(Vcall_0011d584_2, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 2);
  if (mode != 0)
  {
    ratio_f = 0.5f;
  }
  factor_f = -0.5f;
  flag = GT_LOAD_FN(Vcall_0011d584_2, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 3);
  if (flag == 0)
  {
    factor_f = 0.0f;
  }
  kind = GT_LOAD_FN(Vcall_0011d584_2, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 4);
  if (kind != 0)
  {
    factor_f = 0.5f;
  }
  result = GT_LOAD_FN(Vcall_0011d584_2, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 0x13);
  status = GT_LOAD_FN(Vcall_0011d584_2, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 0x12);
  if (value->u8_34 == '\0')
  {
    if (result == 0)
    {
      if (status == 0)
      {
        ratio_f = GenAddF(value->f32_2c, GenMulF(ratio_f, 0.1f));
        value->f32_2c = ratio_f;
        if (ratio_f < 0.0f)
        {
          value->f32_2c = GenBitsF32((u32) 0);
        }
        scale_f = GenAddF(value->f32_c, GenMulF(scale_f, 0.02f));
        value->f32_c = scale_f;
        if (3.1415927f < scale_f)
        {
          value->f32_c = GenSubF(scale_f, 6.2831855f);
        }
        else
          if (scale_f < (-3.1415927f))
        {
          value->f32_c = GenAddF(scale_f, 6.2831855f);
        }
        value_f = GenAddF(value->f32_10, GenMulF(value_f, 0.02f));
        value->f32_10 = value_f;
        if (3.1415927f < value_f)
        {
          value->f32_10 = GenSubF(value_f, 6.2831855f);
        }
        else
        {
          if ((-3.1415927f) <= value_f)
          {
            (void) result;
            goto label_1;
          }
          value->f32_10 = GenAddF(value_f, 6.2831855f);
        }
      }
      else
      {
        value->f32_1c = GenAddF(value->f32_1c, GenMulF(GenAddF(factor_f, value_f), 0.02f));
        value->f32_20 = GenAddF(value->f32_20, GenMulF(GenAddF(ratio_f, scale_f), -0.02f));
      }
    }
    else
    {
      value_f = GenAddF(value->f32_30, GenDivF(ratio_f, 3.0f));
      value->f32_14 = GenAddF(value->f32_14, GenMulF(factor_f, -0.01f));
      if (value_f < 1e-06f)
      {
        value_f = 1e-06f;
      }
      else
        if (180.0f < value_f)
      {
        value_f = 180.0f;
      }
      value->f32_30 = value_f;
    }
    (void) result;
  }
  else
  {
    (void) result;
  }
  label_1:
  code = GT_LOAD_FN(Vcall_0011d584_2, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0x1c);

  if (code == 0)
  {
    (void) code;
  }
  else
  {
    value->u8_34 = value->u8_34 ^ 1;
    (void) code;
  }
  category = GT_LOAD_FN(Vcall_0011d584_2, GT_LOAD_P(Vtable_0011d584_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0x1b);
  if (category != 0)
  {
    value->f32_c = GenBitsF32((u32) 0);
    value->u32_18 = 0;
    value->f32_10 = GenBitsF32((u32) 0);
    value->f32_14 = GenBitsF32((u32) 0);
    value->f32_1c = GenBitsF32((u32) 0);
    value->u32_28 = 0;
    value->f32_20 = GenBitsF32((u32) 0);
    value->u32_24 = 0;
    value->f32_30 = GenBitsF32((u32) 0x42480000);
    value->f32_2c = GenBitsF32((u32) 0x40a00000);
    value->u8_34 = 0;
  }
  return;
}
