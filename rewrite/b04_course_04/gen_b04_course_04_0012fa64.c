/* GT PSP EBOOT 0x0012fa64 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012fa64(Arg0Object_aacbf6 *value)
{
  Frame_0012fa64 frame;
  u8 result;
  u32 call_result;
  s32 state;
  call_result = FUN_001323fc();
  state = FUN_001328dc(call_result, ((u64) value->u32_24 << 32) | value->u32_20);
  if (state != 0)
  {
    call_result = FUN_001323fc();
    FUN_00132584(call_result, ((u64) value->u32_24 << 32) | value->u32_20, &frame);
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_1a, frame.slot_1d);
    value->u8_127 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_16, frame.slot_19);
    value->u8_128 = result;
  }
  return (u8) (state != 0);
}
