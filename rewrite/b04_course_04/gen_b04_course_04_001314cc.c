/* GT PSP EBOOT 0x001314cc - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_001314cc(Arg0Object_886282 *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  Frame_001314cc frame;
  u32 result;
  s32 state;
  result = FUN_001323fc();
  state = FUN_e041_00132584(result, ((u64) value4 << 32) | value3, &frame);
  result = 0;
  if (state != 0)
  {
    value->u16_120 = frame.slot_4e;
    value->u8_122 = frame.slot_3c;
    value->u8_148 = frame.slot_42;
    value->u8_14a = frame.slot_41;
    value->u8_14c = frame.slot_40;
    value->u8_149 = frame.slot_3f;
    value->u8_14b = frame.slot_3e;
    value->u8_14d = frame.slot_3d;
    value->u8_129 = frame.slot_44;
    value->u8_12a = frame.slot_43;
    value->u8_13e = frame.slot_37;
    value->u8_13f = frame.slot_36;
    value->u8_140 = frame.slot_35;
    value->u8_141 = frame.slot_34;
    value->u8_142 = frame.slot_33;
    value->u8_143 = frame.slot_32;
    value->u8_144 = frame.slot_31;
    value->u8_131 = frame.slot_3b;
    value->u8_145 = frame.slot_30;
    value->u8_132 = frame.slot_3a;
    value->u8_138 = frame.slot_39;
    value->u8_139 = frame.slot_38;
    value->u8_146 = frame.slot_2f;
    value->u8_147 = frame.slot_2e;
    value->u16_134 = frame.slot_4c;
    value->u16_136 = frame.slot_4a;
    value->u8_13a = frame.slot_48;
    value->u8_13b = frame.slot_46;
    value->u8_14e = frame.slot_2c;
    value->u8_14f = frame.slot_2d;
    state = FUN_0012e4b4(value);
    result = 1;
    if (state != 0)
    {
      value->u16_156 = frame.slot_50;
    }
  }
  return result;
}
