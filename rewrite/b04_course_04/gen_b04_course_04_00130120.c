/* GT PSP EBOOT 0x00130120 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00130120(Arg0Object_a48f77 *value, u32 value2)
{
  (void) value2;
  Frame_00130120 frame;
  u32 result;
  s32 state;
  u32 call_result;
  u32 out_value;
  call_result = value->u32_68;
  out_value = value->u32_6c;
  result = FUN_001323fc();
  state = FUN_9718_001328dc(result, ((u64) (u32) (out_value) << 32) | (u32) (call_result));
  if (state != 0)
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (out_value) << 32) | (u32) (call_result), frame.slot_40);
    value->u8_155 = frame.slot_1b;
  }
  return (u8) (state != 0);
}
