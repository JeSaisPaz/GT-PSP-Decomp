/* GT PSP EBOOT 0x0010c9a0 - leaf helper */
#include "b04_course_r2_00.h"
#include "../include/gt_fpu.h"
float gen_b04_course_r2_00_0010c9a0(float fvalue, Arg1Object_ebb5a6 *value2)
{
  s8 state;
  s32 status;
  s32 offset;
  float *aux_ptr;
  LocalView_b04_course_r2_00_0010c9a0_fval2 *object_ptr;
  LocalView_b04_course_r2_00_0010c9a0_fval3 *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_0010c9a0_fval2, value2->ptr_40);
  if (object_ptr == 0)
  {
    return 0.0f;
  }
  value_f = object_ptr->f32_0;
  if (fvalue < value_f)
  {
    if (value2->s8_47 == '\x01')
    {
      factor_f = 1.1754944e-38f;
      if (1.1754944e-38f <= value_f)
      {
        factor_f = value_f;
      }
      return GenMulF(fvalue, GenDivF(object_ptr->f32_4, factor_f));
    }
    if (value2->s8_47 != '\x02')
    {
      return 0.0f;
    }
    state = value2->s8_46;
    value_f = object_ptr->f32_c;
    factor_f = object_ptr->f32_8;
  }
  else
  {
    status = (s32) value2->s8_44;
    if (status < 1)
    {
      label_1:
      return gt_fpu_from_bits(((u32 *) object_ptr)[(status * 4) + 1]);

    }
    item_ptr = (void *) object_ptr;
    if (object_ptr->f32_10 <= fvalue)
    {
      aux_ptr = ((void *) object_ptr) + 0x20;
      offset = 0;
      do
      {
        item_ptr = ((void *) item_ptr) + 0x10;
        offset = offset + 1;
        if (offset == status)
          goto label_1;
        value_f = *aux_ptr;
        aux_ptr = (float *) (((u8 *) aux_ptr) + 16);
      }
      while (value_f <= fvalue);
    }
    state = value2->s8_46;
    value_f = item_ptr->f32_c;
    factor_f = item_ptr->f32_8;
  }
  if (state == '\x01')
  {
    scale_f = (float) FUN_003807a8(fvalue);
    value_f = GenAddF(value_f, GenMulF(factor_f, GenMulF(scale_f, 0.30103f)));
  }
  else
  {
    if ('\x01' < state)
    {
      if (state == '\x02')
      {
        scale_f = 2.3025851f;
        ratio_f = GenAddF(value_f, GenMulF(fvalue, factor_f));
      }
      else
      {
        if (state != '\x03')
        {
          return 0.0f;
        }
        scale_f = (float) FUN_003807a8(fvalue);
        ratio_f = 2.3025851f;
        scale_f = GenAddF(value_f, GenMulF(factor_f, GenMulF(scale_f, 0.30103f)));
      }
      value_f = (float) FUN_00380954(GenMulF(scale_f, ratio_f));
      return value_f;
    }
    if (state == '\0')
    {
      value_f = GenAddF(value_f, GenMulF(fvalue, factor_f));
    }
    else
    {
      value_f = 0.0f;
    }
  }
  return value_f;
}
