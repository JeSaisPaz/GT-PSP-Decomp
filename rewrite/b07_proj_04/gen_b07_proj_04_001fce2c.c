/* GT PSP EBOOT 0x001fce2c - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fce2c(Arg0Object_295491 *value)
{
  Frame_001fce2c frame;
  LocalView_b07_proj_04_001fce2c_ptr *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fce2c_ptr, value->ptr_f4);
  if (object_ptr == 0)
  {
    time_f = 0.0f;
    delta_f = 0.0f;
  }
  else
  {
    time_f = 0.0f;
    delta_f = 0.0f;
    weight_f = 0.0f;
    value_f = 0.0f;
    do
    {
      factor_f = weight_f;
      ratio_f = value_f;
      if ((object_ptr->s32_e0 & 0x1000U) != 0)
      {
        frame.slot_30 = 0.0f;
        frame.slot_2c = 0.0f;
        frame.slot_28 = 0.0f;
        frame.slot_24 = 0.0f;
        GT_LOAD_FN(Vcall_001fce2c_1, GT_LOAD_P(Vtable_001fce2c_ptr, object_ptr->ptr_0)->ptr_1a8)(object_ptr, &frame.slot_28, &frame.slot_24);
        frame.slot_40 = 0.0f;
        frame.slot_3c[0] = 0.0f;
        FUN_00cf_001669c4(object_ptr, &frame.slot_40, frame.slot_3c, 0, 0);
        if (frame.slot_30 <= value_f)
        {
          ratio_f = frame.slot_30;
        }
        factor_f = weight_f;
        if (frame.slot_2c <= weight_f)
        {
          factor_f = frame.slot_2c;
        }
        scale_f = GenAddF(delta_f, value_f);
        if (GenAddF(delta_f, value_f) < GenAddF(frame.slot_30, frame.slot_28))
        {
          scale_f = GenAddF(frame.slot_30, frame.slot_28);
        }
        value_f = GenAddF(weight_f, time_f);
        if (GenAddF(weight_f, time_f) < GenAddF(frame.slot_2c, frame.slot_24))
        {
          value_f = GenAddF(frame.slot_2c, frame.slot_24);
        }
        delta_f = GenSubF(scale_f, ratio_f);
        time_f = GenSubF(value_f, factor_f);
      }
      object_ptr = FUN_00164a38(object_ptr);
      weight_f = factor_f;
      value_f = ratio_f;
    }
    while (object_ptr != 0);
  }
  frame.slot_40 = time_f;
  frame.slot_3c[0] = delta_f;
  FUN_b940_001669c4(value, 0, 0, frame.slot_3c, &frame.slot_40);
  return;
}
