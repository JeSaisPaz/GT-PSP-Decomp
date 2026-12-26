/* GT PSP EBOOT 0x00101eb4 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00101eb4(float value_float, Arg1Object_51f084 *value2, u32 value3)
{
  u32 value = gt_fpu_bits(value_float);
  FUN_00101e90(value2->u32_4, value3, value_float);
  FUN_deaa_00101e90(gt_fpu_from_bits(value), value2->u32_8, value3);
  FUN_deaa_00101e90(gt_fpu_from_bits(value), value2->u32_c, value3);
  FUN_deaa_00101e90(gt_fpu_from_bits(value), value2->u32_10, value3);
  FUN_deaa_00101e90(gt_fpu_from_bits(value), value2->u32_14, value3);
  return;
}
