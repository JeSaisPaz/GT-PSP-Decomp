/* GT PSP EBOOT 0x00130090 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00130090(Arg0Object_cb5409 *value)
{
  Frame_00130090 frame;
  u8 result;
  u32 call_result;
  s32 state;
  call_result = FUN_001323fc();
  state = FUN_001328dc(call_result, ((u64) value->u32_e4 << 32) | value->u32_e0);
  if (state != 0)
  {
    call_result = FUN_001323fc();
    FUN_00132584(call_result, ((u64) value->u32_e4 << 32) | value->u32_e0, &frame);
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_19, frame.slot_18);
    value->u8_14e = result;
  }
  return (u8) (state != 0);
}
