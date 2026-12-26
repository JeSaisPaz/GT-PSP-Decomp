/* GT PSP EBOOT 0x0012ffb8 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012ffb8(Arg0Object_5c4e7d *value)
{
  Frame_0012ffb8 frame;
  u8 result;
  u32 call_result;
  s32 state;
  call_result = FUN_001323fc();
  state = FUN_001328dc(call_result, ((u64) value->u32_dc << 32) | value->u32_d8);
  if (state != 0)
  {
    call_result = FUN_001323fc();
    FUN_00132584(call_result, ((u64) value->u32_dc << 32) | value->u32_d8, &frame);
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_29, frame.slot_2c);
    value->u8_14f = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_23, frame.slot_26);
    value->u8_150 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_1e, frame.slot_21);
    value->u8_151 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_18, frame.slot_1b);
    value->u8_152 = result;
  }
  return (u8) (state != 0);
}
