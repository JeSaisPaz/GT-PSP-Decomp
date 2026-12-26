/* GT PSP EBOOT 0x00120690 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00120690(Arg0Object_c2d74b *value, Arg1Object_fa49df *object2)
{
  Frame_00120690 frame;
  float value_f;
  float scale_f;
  if (value->u8_35 == '\0')
  {
    FUN_0011d584(value);
  }
  else
  {
    object2->f32_28 = GenBitsF32((u32) 0x3f800000);
    object2->f32_0 = GenBitsF32((u32) 0x3f800000);
    object2->f32_14 = GenBitsF32((u32) 0x3f800000);
    object2->u32_10 = 0;
    object2->u32_20 = 0;
    object2->u32_4 = 0;
    object2->u32_24 = 0;
    object2->u32_8 = 0;
    object2->u32_18 = 0;
    scale_f = GenAddF(value->f32_10, 0.005f);
    value_f = GenSubF(scale_f, 6.2831855f);
    value->f32_10 = scale_f;
    if ((3.1415927f < scale_f) || ((value_f = GenAddF(scale_f, 6.2831855f), scale_f < (-3.1415927f))))
    {
      value->f32_10 = value_f;
    }
    value->f32_c = GenBitsF32((u32) 0xbecad962);
    value->f32_20 = GenBitsF32((u32) 0x3f000000);
    value->f32_2c = GenBitsF32((u32) 0x40733333);
    value->f32_30 = GenBitsF32((u32) 0x42680000);
  }
  frame.slot_3c = GenBitsF32((u32) 0x3f19999a);
  frame.slot_70 = 0x3f800000;
  frame.slot_5c = 0x3f800000;
  frame.slot_48 = 0x3f800000;
  frame.slot_34 = 0x3f800000;
  frame.slot_60 = 0;
  frame.slot_50 = 0;
  frame.slot_40 = GenBitsF32((u32) 0);
  frame.slot_6c = 0;
  frame.slot_4c = 0;
  frame.slot_68 = 0;
  frame.slot_58 = 0;
  frame.slot_38 = GenBitsF32((u32) 0);
  frame.slot_64 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0;
  FUN_0034a9d4(object2, &frame.slot_70);
  FUN_c667_0034b3b0(value->f32_10, object2);
  FUN_c667_0034b2e4(value->f32_c, object2);
  FUN_c667_0034b47c(value->f32_14, object2);
  frame.slot_40 = value->f32_1c;
  frame.slot_3c = value->f32_20;
  frame.slot_38 = value->f32_2c;
  frame.slot_34 = 0x3f800000;
  frame.slot_70 = 0x3f800000;
  frame.slot_5c = 0x3f800000;
  frame.slot_48 = 0x3f800000;
  frame.slot_60 = 0;
  frame.slot_50 = 0;
  frame.slot_6c = 0;
  frame.slot_4c = 0;
  frame.slot_68 = 0;
  frame.slot_58 = 0;
  frame.slot_64 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0;
  FUN_0034a9d4(object2, &frame.slot_70);
  object2->f32_70 = value->f32_30;
  return;
}
