/* GT PSP EBOOT 0x002f1830 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002f1830(void *value, Arg1Object_c76783 *object2, Arg2Object_dcc0bc *object3, Arg1Object_c76783 *object4, u32 value5)
{
  Frame_002f1830 frame;
  frame.slot_28 = object2->f32_8;
  frame.slot_30 = object2->f32_0;
  frame.slot_2c = object2->f32_4;
  frame.slot_24 = 0x3f800000;
  frame.slot_60 = 0x3f800000;
  frame.slot_4c = 0x3f800000;
  frame.slot_38 = 0x3f800000;
  frame.slot_50 = 0;
  frame.slot_40 = 0;
  frame.slot_5c = 0;
  frame.slot_3c = 0;
  frame.slot_58 = 0;
  frame.slot_48 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0;
  frame.slot_34 = 0;
  FUN_0034a9d4(value, &frame.slot_60);
  frame.slot_b0 = object3->f32_0;
  frame.slot_ac = object3->f32_4;
  frame.slot_a8 = object3->f32_8;
  frame.slot_a4 = object3->f32_c;
  FUN_5c11_00347114(0, 0, 0, &frame.slot_b0, frame.slot_a0);
  FUN_0034a9d4(value, frame.slot_a0);
  if (object4 != 0)
  {
    switch (value5)
    {
      case 0:
        FUN_0034b47c(object4->f32_8, value);
        FUN_0034b3b0(object4->f32_4, value);
        FUN_0034b2e4(object4->f32_0, value);
        break;

      case 1:
        FUN_0034b2e4(object4->f32_0, value);
        FUN_0034b47c(object4->f32_8, value);
        FUN_0034b3b0(object4->f32_4, value);
        break;

      case 2:
        FUN_0034b3b0(object4->f32_4, value);
        FUN_0034b2e4(object4->f32_0, value);
        FUN_0034b47c(object4->f32_8, value);
        break;

      case 3:
        FUN_0034b3b0(object4->f32_4, value);
        FUN_0034b47c(object4->f32_8, value);
        FUN_0034b2e4(object4->f32_0, value);
        break;

      case 4:
        FUN_0034b47c(object4->f32_8, value);
        FUN_0034b2e4(object4->f32_0, value);
        FUN_0034b3b0(object4->f32_4, value);
        break;

      case 5:
        FUN_0034b2e4(object4->f32_0, value);
        FUN_0034b3b0(object4->f32_4, value);
        FUN_0034b47c(object4->f32_8, value);

    }

  }
  return;
}
