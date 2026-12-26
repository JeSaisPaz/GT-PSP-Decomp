/* GT PSP EBOOT 0x00212dc0 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00212dc0(Arg0Object_0e669a *object, u32 value2)
{
  Frame_00212dc0 frame;
  float value_f;
  float scale_f;
  if ((0.0f < object->f32_0) || (0.0f < object->f32_4))
  {
    FUN_420f_00209048(value2, &frame.slot_30, &frame.slot_2c, &frame.slot_28, &frame.slot_24);
    value_f = GenAddF(object->f32_0, (float) (frame.slot_30 + frame.slot_2c));
    object->f32_0 = value_f;
    scale_f = GenAddF(object->f32_4, (float) (frame.slot_28 + frame.slot_24));
    object->f32_4 = scale_f;
    if (value_f < 0.0f)
    {
      object->f32_0 = 0.0f;
    }
    if (scale_f < 0.0f)
    {
      object->f32_4 = 0.0f;
    }
  }
  return;
}
