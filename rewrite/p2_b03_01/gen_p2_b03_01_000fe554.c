/* GT PSP EBOOT 0x000fe554 - leaf helper */
#include "p2_b03_01.h"
u32 gen_p2_b03_01_000fe554(Arg0Object_bad5dd *value, u32 value2, Arg2Object_c76783 *object3)
{
  Frame_000fe554 frame;
  u32 result;
  frame.slot_3c = (float) object3->f32_4;
  frame.slot_30 = value->f32_24;
  result = 0;
  if (frame.slot_30 <= frame.slot_3c)
  {
    if ((value->s32_8c == 0) || (value->s32_90 == 0))
    {
      frame.slot_28 = object3->f32_0;
      if (value->f32_30 <= frame.slot_3c)
      {
        frame.slot_3c = value->f32_30;
      }
      frame.slot_20 = object3->f32_8;
      frame.slot_18 = 0xbf800000;
      frame.slot_1c = 0;
      frame.slot_14 = 0;
      frame.slot_24 = frame.slot_3c;
      result = FUN_00104a14(value2, value, &frame.slot_28);
    }
    else
    {
      frame.slot_40 = object3->f32_0;
      if (value->f32_30 <= frame.slot_3c)
      {
        frame.slot_3c = value->f32_30;
      }
      frame.slot_38 = object3->f32_8;
      frame.slot_34 = frame.slot_40;
      frame.slot_2c = frame.slot_38;
      result = FUN_000fddb8(value, value2, ((void *) value) + 0x20, &frame.slot_40, &frame.slot_34, 0, value->s32_94 + (-1), 0);
    }
  }
  return result;
}
