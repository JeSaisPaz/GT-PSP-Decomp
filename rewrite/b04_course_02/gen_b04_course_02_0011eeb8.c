/* GT PSP EBOOT 0x0011eeb8 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011eeb8(u32 value, Arg1Object_b98ef9 *value2)
{
  Frame_0011eeb8 frame;
  (void) value;
  frame.slot_20 = value2->f32_40;
  frame.slot_18 = value2->f32_48;
  frame.slot_1c = value2->f32_44;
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
  FUN_0034a9d4(value2, &frame.slot_50);
  FUN_650c_0034b3b0(gt_fpu_from_bits(value2->u32_54), value2);
  FUN_c667_0034b2e4(value2->f32_50, value2);
  FUN_650c_0034b47c(GenNegF(value2->f32_58), value2);
  return;
}
