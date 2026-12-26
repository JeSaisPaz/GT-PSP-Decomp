/* GT PSP EBOOT 0x00103a44 - leaf helper */
#include "b04_course_r2_00.h"
float gen_b04_course_r2_00_00103a44(float value_float, u32 value2_word, u32 value3)
{
  u32 value = gt_fpu_bits(value_float);
  u8 value2 = (u8) value3;
  (void) value;
  if (value2 == '\0')
  {
    return FUN_00103874(gt_ptr_from_u32(value2_word), value_float);
  }
  return FUN_00103910(gt_ptr_from_u32(value2_word), value_float);
}
