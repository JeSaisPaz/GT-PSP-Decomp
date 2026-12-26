/* GT PSP EBOOT 0x0012cd20 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012cd20(u32 value, u32 value2, Arg2Object_5f4a0e *object3)
{
  Frame_0012cd20 frame;
  s32 state;
  state = FUN_0012cb60(value, value2, &frame.slot_30);
  if (state != 0)
  {
    object3->u32_1c = frame.slot_14;
    object3->u32_0 = frame.slot_30;
    object3->u32_4 = frame.slot_2c;
    object3->u32_8 = frame.slot_28;
    object3->u32_c = frame.slot_24;
    object3->u32_10 = frame.slot_20;
    object3->u32_14 = frame.slot_1c;
    object3->u32_18 = frame.slot_18;
  }
  return (u8) (state != 0);
}
