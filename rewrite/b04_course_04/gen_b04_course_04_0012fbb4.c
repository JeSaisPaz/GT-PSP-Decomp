/* GT PSP EBOOT 0x0012fbb4 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012fbb4(Arg0Object_6cef77 *value)
{
  Frame_0012fbb4 frame;
  u32 result;
  s32 state;
  result = FUN_001323fc();
  state = FUN_001328dc(result, ((u64) value->u32_ac << 32) | value->u32_a8);
  if (state != 0)
  {
    result = FUN_001323fc();
    FUN_00132584(result, ((u64) value->u32_ac << 32) | value->u32_a8, &frame);
    value->u8_130 = frame.slot_21;
    value->u8_12b = frame.slot_26;
    value->u8_12c = frame.slot_25;
    value->u8_12d = frame.slot_24;
    value->u8_12e = frame.slot_23;
    value->u8_12f = frame.slot_22;
  }
  return (u8) (state != 0);
}
