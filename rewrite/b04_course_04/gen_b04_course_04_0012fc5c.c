/* GT PSP EBOOT 0x0012fc5c - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012fc5c(Arg0Object_54ffa1 *value)
{
  Frame_0012fc5c frame;
  u8 result;
  u16 call_result;
  u32 out_value;
  s32 state;
  out_value = FUN_001323fc();
  state = FUN_001328dc(out_value, ((u64) value->u32_4c << 32) | value->u32_48);
  out_value = 0;
  if (state != 0)
  {
    out_value = FUN_001323fc();
    FUN_00132584(out_value, ((u64) value->u32_4c << 32) | value->u32_48, &frame);
    value->u8_139 = frame.slot_88;
    value->u8_138 = frame.slot_8b;
    result = FUN_0012e4ec(value, frame.slot_a5, frame.slot_a3, frame.slot_a4);
    value->u8_131 = result;
    result = FUN_0012e4ec(value, frame.slot_a2, frame.slot_a0, frame.slot_a1);
    value->u8_13d = frame.slot_79;
    value->u8_13c = frame.slot_7a;
    value->u8_132 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_69, frame.slot_6c);
    value->u8_13e = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_66, frame.slot_6c);
    value->u8_13f = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_62, frame.slot_65);
    value->u8_140 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_5f, frame.slot_65);
    value->u16_164 = frame.slot_ae;
    value->u8_141 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_5b, frame.slot_5e);
    value->u8_142 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_58, frame.slot_5e);
    value->u8_143 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_54, frame.slot_57);
    value->u8_144 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_51, frame.slot_57);
    value->u8_145 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_4b, frame.slot_4e);
    value->u8_146 = result;
    result = FUN_48c6_0012e4ec(value, 1, frame.slot_47, frame.slot_4a);
    value->u8_147 = result;
    value->u16_166 = frame.slot_a8;
    if (frame.slot_43 == '\0')
    {
      call_result = FUN_2e67_0012e4ec(value, (s32) frame.slot_c0, (s32) frame.slot_bc, (s32) frame.slot_be);
      value->u16_134 = call_result;
      call_result = FUN_2e67_0012e4ec(value, (s32) frame.slot_ba, (s32) frame.slot_b6, (s32) frame.slot_b8);
      value->u16_136 = call_result;
    }
    out_value = 1;
    if (frame.slot_45 == '\0')
    {
      result = FUN_0012e4ec(value, frame.slot_80, frame.slot_7e, frame.slot_7f);
      value->u8_13a = result;
      result = FUN_0012e4ec(value, frame.slot_7d, frame.slot_7b, frame.slot_7c);
      out_value = 1;
      value->u8_13b = result;
    }
  }
  return out_value;
}
