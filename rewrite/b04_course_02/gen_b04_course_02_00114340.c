/* GT PSP EBOOT 0x00114340 - leaf helper */
#include "b04_course_02.h"
void *gen_b04_course_02_00114340(float value_float, float value2_float, float value3_float, float value4_float, Arg4Object_8c1e43 *value5)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  u32 value4 = gt_fpu_bits(value4_float);
  Frame_00114340 frame;
  frame.slot_20 = value;
  frame.slot_1c = value2;
  frame.slot_18 = value3;
  frame.slot_14 = value4;
  return FUN_00123758(value5->u32_c, &frame.slot_20);
}
