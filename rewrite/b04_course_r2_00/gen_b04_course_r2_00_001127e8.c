/* GT PSP EBOOT 0x001127e8 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001127e8(Arg0Object_6ab06f *value)
{
  float value_f;
  float scale_f;
  u32 result;
  float ratio_f;
  float factor_f;
  u64 call_result;
  u64 out_value;
  if (value->s32_4 != 0)
  {
    ratio_f = 0.5f;
    if (value->u8_8 != '\0')
    {
      FUN_003304e0(((void *) value) + 0x38);
      value_f = (float) FUN_000cebc8(value->f32_10, GT_LOAD_P(void, value->voidptr_4));
      factor_f = value->f32_18;
      value->f32_10 = value_f;
      scale_f = (float) FUN_000cec28(GT_LOAD_P(void, value->voidptr_4));
      if (GenMulF(scale_f, ratio_f) < GenAbsF(GenSubF(value_f, factor_f)))
      {
        scale_f = value->f32_10;
        value_f = (float) FUN_000cec28(GT_LOAD_P(void, value->voidptr_4));
        if (scale_f < GenMulF(value_f, ratio_f))
        {
          value_f = value->f32_18;
          ratio_f = (float) FUN_000cec28(GT_LOAD_P(void, value->voidptr_4));
          value->f32_18 = GenSubF(value_f, ratio_f);
        }
        else
        {
          value_f = value->f32_18;
          ratio_f = (float) FUN_000cec28(GT_LOAD_P(void, value->voidptr_4));
          value->f32_18 = GenAddF(value_f, ratio_f);
        }
        ratio_f = value->f32_18;
      }
      else
      {
        ratio_f = value->f32_18;
      }
      call_result = FUN_0036cf28(ratio_f);
      out_value = FUN_0036cf28(GenSubF(value->f32_10, ratio_f));
      out_value = FUN_0036d394((s32) out_value, (s32) (((u64) out_value) >> 0x20), 0x47ae147b, 0x3fb47ae1);
      call_result = FUN_0036d328((s32) call_result, (s32) (((u64) call_result) >> 0x20), (s32) out_value, (s32) (((u64) out_value) >> 0x20));
      result = gt_fpu_bits(FUN_0036dec8((s32) call_result, (s32) (((u64) call_result) >> 0x20)));
      value->f32_18 = GenBitsF32((u32) result);
      FUN_001127b4(value);
      FUN_0033057c(((void *) value) + 0x38);
      return;
    }
  }
  return;
}
