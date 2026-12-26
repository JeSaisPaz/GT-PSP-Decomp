/* GT PSP EBOOT 0x0012cca8 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012cca8(u32 value, Arg1Object_5f4a0e *object2)
{
  Frame_0012cca8 frame;
  s32 state;
  state = FUN_0012cc0c(value, &frame.slot_30);
  if (state != 0)
  {
    object2->u32_1c = frame.slot_14;
    object2->u32_0 = frame.slot_30;
    object2->u32_4 = frame.slot_2c;
    object2->u32_8 = frame.slot_28;
    object2->u32_c = frame.slot_24;
    object2->u32_10 = frame.slot_20;
    object2->u32_14 = frame.slot_1c;
    object2->u32_18 = frame.slot_18;
  }
  return (u8) (state != 0);
}
