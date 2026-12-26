/* GT PSP EBOOT 0x0011edf4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011edf4(void *value, Arg1Object_a95d3a *object2)
{
  Frame_0011edf4 frame;
  value = ((u8 *) value) + 0x10;
  frame.slot_20 = object2->f32_0;
  frame.slot_1c = object2->f32_4;
  frame.slot_18 = object2->f32_8;
  frame.slot_14 = 0x3f800000;
  frame.slot_50 = 0x3f800000;
  frame.slot_3c = 0x3f800000;
  frame.slot_28 = 0x3f800000;
  frame.slot_40 = 0;
  frame.slot_30 = 0;
  frame.slot_4c = 0;
  frame.slot_2c = 0;
  frame.slot_48 = 0;
  frame.slot_38 = 0;
  frame.slot_44 = 0;
  frame.slot_34 = 0;
  frame.slot_24 = 0;
  FUN_0034a9d4(value, &frame.slot_50);
  FUN_0034b3b0(gt_fpu_from_bits(object2->u32_10), value);
  FUN_0034b2e4(object2->f32_c, value);
  FUN_3dfe_0034b47c(object2->f32_14, value);
  return;
}
