/* GT PSP EBOOT 0x0012ca28 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ca28(u32 value, u32 value2, Arg2Object_5f8e73 *object3)
{
  Frame_0012ca28 frame;
  u32 result;
  s32 state;
  (void) value2;
  result = FUN_001323fc();
  state = FUN_00132544(result, value, 0x27, &frame.slot_20);
  if (state != 0)
  {
    object3->u32_8 = frame.slot_18;
    object3->u32_0 = frame.slot_20;
    object3->u32_4 = frame.slot_1c;
  }
  return (u8) (state != 0);
}
