/* GT PSP EBOOT 0x0012f8c4 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012f8c4(Arg0Object_5e87c1 *value)
{
  Frame_0012f8c4 frame;
  u8 result;
  u16 call_result;
  u32 out_value;
  s32 state;
  out_value = FUN_001323fc();
  state = FUN_001328dc(out_value, ((u64) value->u32_44 << 32) | value->u32_40);
  if (state != 0)
  {
    out_value = FUN_001323fc();
    FUN_00132584(out_value, ((u64) value->u32_44 << 32) | value->u32_40, &frame);
    value->u16_10a = frame.slot_40;
    value->u16_10c = frame.slot_3e;
    value->u16_10e = frame.slot_3c;
    value->u16_110 = frame.slot_3a;
    value->u16_112 = frame.slot_38;
    value->u16_114 = frame.slot_36;
    value->u16_116 = frame.slot_34;
    value->u16_118 = frame.slot_32;
    value->u16_11a = frame.slot_30;
    value->u16_11c = frame.slot_2e;
    value->u16_108 = frame.slot_2a;
    value->u16_11e = frame.slot_2c;
    call_result = FUN_0012e4ec(value, frame.slot_28, frame.slot_24, frame.slot_26);
    value->u16_120 = call_result;
    result = FUN_0012e4ec(value, frame.slot_1a, frame.slot_18, frame.slot_19);
    value->u8_122 = result;
    value->u16_124 = call_result;
  }
  return (u8) (state != 0);
}
