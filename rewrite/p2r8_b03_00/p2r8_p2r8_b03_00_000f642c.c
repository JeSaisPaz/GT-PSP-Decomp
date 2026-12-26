/* GT PSP EBOOT 0x000f642c - leaf helper */
#include "p2r8_b03_00.h"
u32 p2r8_p2r8_b03_00_000f642c(float fvalue, Arg1Object_fa23ba *value2, Arg2Object_e46b3d *object3, u32 value4)
{
  Frame_000f642c frame;
  s16 word;
  LocalView_p2r8_b03_00_000f642c_fval *object_ptr;
  Arg2Object_e46b3d *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  rate_f = object3->f32_8;
  time_f = object3->f32_0;
  frame.slot_50 = value4;
  frame.slot_4c = value4;
  FUN_000f6d1c(&frame.slot_30, GT_LOAD_P(void, value2->voidptr_4), &frame.slot_50);
  while (1)
  {
    if (((void *) GT_LOAD_P(s16, frame.slot_28)) <= ((void *) GT_LOAD_P(LocalView_p2r8_b03_00_NestedView_000f642c_1, frame.slot_2c)))
    {
      return 0;
    }
    if (GT_LOAD_P(LocalView_p2r8_b03_00_000f642c_fval, frame.slot_30) == 0)
      break;
    word = GT_LOAD_P(LocalView_p2r8_b03_00_NestedView_000f642c_1, frame.slot_2c)->u32_0;
    GT_STORE_P(frame.slot_2c , (LocalView_p2r8_b03_00_NestedView_000f642c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b03_00_NestedView_000f642c_1, frame.slot_2c)) + 4));
    object_ptr = (void *) ((u8 *) GT_LOAD_P(LocalView_p2r8_b03_00_000f642c_fval, frame.slot_30) + (word * 0x10));
    item_ptr = ((void *) object_ptr) + 0x10;
    if (object_ptr->s16_c < 0)
    {
      item_ptr = ((void *) item_ptr) + ((object_ptr->s16_c * 4) * 4);
    }
    weight_f = GenSubF(rate_f, object_ptr->f32_8);
    delta_f = GenSubF(time_f, object_ptr->f32_0);
    value_f = GenSubF(item_ptr->f32_8, object_ptr->f32_8);
    scale_f = GenSubF(item_ptr->f32_0, object_ptr->f32_0);
    factor_f = GenAddF(GenMulF(scale_f, scale_f), GenMulF(value_f, value_f));
    value_f = GenAddF(GenMulF(scale_f, delta_f), GenMulF(value_f, weight_f));
    if (0.0f <= value_f)
    {
      scale_f = GenSubF(time_f, item_ptr->f32_0);
      ratio_f = GenSubF(rate_f, item_ptr->f32_8);
      scale_f = GenAddF(GenMulF(scale_f, scale_f), GenMulF(ratio_f, ratio_f));
      if (value_f <= factor_f)
      {
        scale_f = GenSubF(GenAddF(GenMulF(delta_f, delta_f), GenMulF(weight_f, weight_f)), GenDivF(GenMulF(value_f, value_f), factor_f));
      }
      if (scale_f < GenMulF(fvalue, fvalue))
      {
        return 1;
      }
    }
    else
      if (GenAddF(GenMulF(delta_f, delta_f), GenMulF(weight_f, weight_f)) < GenMulF(fvalue, fvalue))
    {
      return 1;
    }
  }

  return 0;
}
