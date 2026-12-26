/* GT PSP EBOOT 0x00116558 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00116558(float value_float, Arg1Object_635591 *value2)
{
  u32 value = gt_fpu_bits(value_float);
  value2->u32_a8 = value;
  return;
}
