/* GT PSP EBOOT 0x001fcd00 - leaf helper */
#include "b07_proj_04.h"
Arg0Object_dcc0bc *gen_b07_proj_04_001fcd00(Arg0Object_dcc0bc *object, Arg1Object_31f1b8 *value2)
{
  Frame_001fcd00 frame;
  s32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  object->f32_0 = 0.0f;
  object->f32_4 = 0.0f;
  object->f32_8 = 0.0f;
  object->f32_c = 0.0f;
  state = value2->s32_f4;
  if (state != 0)
  {
    do
    {
      frame.slot_30 = 0.0f;
      frame.slot_2c = 0.0f;
      frame.slot_28 = 0.0f;
      frame.slot_24 = 0.0f;
      FUN_257a_0016635c(state, &frame.slot_30, &frame.slot_2c, &frame.slot_28, &frame.slot_24);
      factor_f = object->f32_0;
      weight_f = factor_f;
      if (frame.slot_30 <= factor_f)
      {
        weight_f = frame.slot_30;
      }
      scale_f = object->f32_4;
      ratio_f = scale_f;
      if (frame.slot_2c <= scale_f)
      {
        ratio_f = frame.slot_2c;
      }
      value_f = GenAddF(factor_f, object->f32_8);
      if (GenAddF(factor_f, object->f32_8) < GenAddF(frame.slot_30, frame.slot_28))
      {
        value_f = GenAddF(frame.slot_30, frame.slot_28);
      }
      scale_f = GenAddF(scale_f, object->f32_c);
      if (scale_f < GenAddF(frame.slot_2c, frame.slot_24))
      {
        scale_f = GenAddF(frame.slot_2c, frame.slot_24);
      }
      object->f32_0 = weight_f;
      object->f32_8 = GenSubF(value_f, weight_f);
      object->f32_4 = ratio_f;
      object->f32_c = GenSubF(scale_f, ratio_f);
      state = FUN_6e44_00164a38(state);
    }
    while (state != 0);
  }
  return object;
}
