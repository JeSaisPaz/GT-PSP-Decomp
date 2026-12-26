/* GT PSP EBOOT 0x00100a04 - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_00100a04(Arg0Object_392a13 *value, u32 value2, Arg2Object_c76783 *object3)
{
  Frame_00100a04 frame;
  u32 result;
  frame.slot_2c = (float) object3->f32_4;
  frame.slot_20 = value->f32_24;
  result = 0;
  if (!((frame.slot_2c) < (frame.slot_20)))
  {
    frame.slot_30 = object3->f32_0;
    if (value->f32_30 < frame.slot_2c)
    {
      frame.slot_2c = value->f32_30;
    }
    frame.slot_28 = object3->f32_8;
    frame.slot_24 = frame.slot_30;
    frame.slot_1c = frame.slot_28;
    result = FUN_001001c8(value, value2, ((void *) value) + 0x20, &frame.slot_30, &frame.slot_24, 0, value->u16_4c - 1, 0);
  }
  return result;
}
