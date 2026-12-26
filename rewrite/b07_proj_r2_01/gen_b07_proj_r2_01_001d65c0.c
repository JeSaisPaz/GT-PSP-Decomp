/* GT PSP EBOOT 0x001d65c0 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d65c0(Arg0Object_293050 *object, u32 *object2)
{
  s32 offset;
  u32 result;
  s32 delta;
  FnPtr_001d65c0_ptr word;
  float value_f;
  float scale_f;
  u32 call_result;
  float ratio_f;
  float factor_f;
  float weight_f;
  delta = object->s32_a4;
  offset = GT_LOAD_FN(Vcall_001d65c0_1, GT_LOAD_P(Vtable_001d65c0_object, object->ptr_0)->ptr_1c8)(object, gt_u32_from_ptr(object2));
  result = 0;
  if (delta < offset)
  {
    ratio_f = (float) object->f32_90;
    factor_f = GenAddF(ratio_f, 0.008333334f);
    value_f = (float) FUN_888e_001d43f4(object);
    result = 0;
    if (value_f <= factor_f)
    {
      value_f = (float) FUN_001d4410(object);
      result = 0;
      if (GenSubF(ratio_f, 0.008333334f) <= GenSubF((float) object->f32_9c, value_f))
      {
        delta = object->s32_a4;
        factor_f = (float) object->f32_94;
        weight_f = (float) object->f32_98;
        value_f = (float) FUN_001d6558(object, delta, 0);
        offset = FUN_001d6370(object, delta);
        if (offset == 0)
        {
          scale_f = (float) FUN_001d6468(object, delta, 0);
          scale_f = GenSubF(GenSubF(ratio_f, factor_f), scale_f);
        }
        else
        {
          scale_f = (float) FUN_001d64e0(object, delta, 0);
          scale_f = GenSubF(GenSubF(weight_f, ratio_f), scale_f);
        }
        call_result = 0;
        if (((0.0f <= scale_f) && ((call_result = 0x3f800000, scale_f <= value_f))) && ((call_result = 0, 0.0f < value_f)))
        {
          word = GT_LOAD_FN(FnPtr_001d65c0_ptr, GT_LOAD_P(Vtable_001d65c0_object, object->ptr_0)->ptr_1d0);
          if (((s8) object->u8_8c) != '\0')
          {
            offset = GT_LOAD_FN(Vcall_001d65c0_1, GT_LOAD_P(Vtable_001d65c0_object, object->ptr_0)->ptr_1c8)(object, 0);
            delta = (offset - delta) + (-1);
          }
          result = (*word)(object, delta);
          call_result = gt_fpu_bits(FUN_001d3294(GenDivF(scale_f, value_f), gt_ptr_from_u32(result)));
        }
        result = 1;
        *object2 = call_result;
      }
    }
  }
  return result;
}
