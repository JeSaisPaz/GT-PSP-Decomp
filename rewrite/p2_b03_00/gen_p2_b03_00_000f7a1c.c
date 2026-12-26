/* GT PSP EBOOT 0x000f7a1c - leaf helper */
#include "p2_b03_00.h"
float gen_p2_b03_00_000f7a1c(Arg0Object_31e67e *object, u32 value2, Arg2Object_cd63f9 *object3)
{
  Frame_000f7a1c frame;
  float *aux_ptr;
  if (object->s32_4 == 0)
  {
    if (object->s32_0 == 0)
    {
      return 0.0f;
    }
    frame.slot_1c = object3->u32_4;
    frame.slot_20 = object3->u32_0;
    frame.slot_28 = (float) FUN_00100e08(object->s32_0, value2, &frame.slot_20);
    frame.slot_30 = 0.0f;
    aux_ptr = &frame.slot_28;
    if (frame.slot_28 <= 0.0f)
    {
      aux_ptr = &frame.slot_30;
    }
  }
  else
  {
    frame.slot_14 = object3->u32_4;
    frame.slot_18 = object3->u32_0;
    frame.slot_24 = (float) FUN_000fe65c(object->s32_4, value2, &frame.slot_18);
    frame.slot_2c = 0.0f;
    aux_ptr = &frame.slot_24;
    if (frame.slot_24 <= 0.0f)
    {
      aux_ptr = &frame.slot_2c;
    }
  }
  return *aux_ptr;
}
