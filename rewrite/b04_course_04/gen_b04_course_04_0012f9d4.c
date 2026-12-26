/* GT PSP EBOOT 0x0012f9d4 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f9d4(Arg0Object_d6b3a3 *value)
{
  Frame_0012f9d4 frame;
  u8 result;
  u32 call_result;
  s32 state;
  call_result = FUN_001323fc();
  state = FUN_001328dc(call_result, ((u64) value->u32_3c << 32) | value->u32_38);
  if (state != 0)
  {
    call_result = FUN_001323fc();
    FUN_00132584(call_result, ((u64) value->u32_3c << 32) | value->u32_38, &frame);
    result = FUN_0012e4ec(value, frame.slot_1e, frame.slot_1c, frame.slot_1d);
    value->u8_126 = result;
  }
  return (u8) (state != 0);
}
