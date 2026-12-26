/* GT PSP EBOOT 0x000fc158 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000fc158(Arg0Object_cfa30b *value, u32 value2, Arg2Object_8f92c4 *value3)
{
  Frame_000fc158 frame;
  float *aux_ptr;
  LocalView_p2_b03_00_000fc158_ptr *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  aux_ptr = &frame.slot_40;
  if (value3 != 0)
  {
    delta_f = value3->f32_4;
    weight_f = value3->f32_8;
    frame.slot_34 = FUN_000fc10c(value->f32_420, gt_fpu_from_bits(value->u32_424), delta_f, weight_f);
    frame.slot_30 = FUN_753d_000fc10c(value->f32_410, value->f32_414, delta_f, weight_f);
    frame.slot_2c = FUN_753d_000fc10c(value->f32_418, value->f32_41c, delta_f, weight_f);
    thunk_FUN_7637_000fc0c4(((void *) value) + 0xc, value2, &frame.slot_34);
    factor_f = value->f32_40c;
    scale_f = value->f32_408;
    value_f = value3->f32_8;
    ratio_f = value3->f32_4;
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fc158_ptr, value3->ptr_c);
    if (object_ptr != 0)
    {
      object_ptr->f32_0 = value->f32_430;
      object_ptr->f32_4 = value->f32_434;
      object_ptr->f32_8 = value->f32_438;
      object_ptr->f32_c = GenMulF(GenMulF(GenAddF(factor_f, GenMulF(value_f, GenSubF(scale_f, factor_f))), ratio_f), value->f32_43c);
      object_ptr->f32_14 = value->f32_440;
      value_f = (float) FUN_753d_000fc10c(value->f32_428, value->f32_42c, value3->f32_4, value3->f32_8);
      frame.slot_3c[0] = 0.0f;
      frame.slot_40 = value->f32_1c;
      if (value->f32_1c <= 0.0f)
      {
        aux_ptr = frame.slot_3c;
      }
      scale_f = *aux_ptr;
      if (1.0f <= scale_f)
      {
        scale_f = 1.0f;
      }
      object_ptr->f32_10 = GenMulF(value_f, scale_f);
      object_ptr->f32_18 = value->f32_3f8;
      object_ptr->f32_1c = value->f32_3fc;
      object_ptr->f32_20 = value->f32_400;
      object_ptr->f32_24 = value->f32_404;
    }
  }
  return;
}
