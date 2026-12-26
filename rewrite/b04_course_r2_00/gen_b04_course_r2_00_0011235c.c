/* GT PSP EBOOT 0x0011235c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0011235c(Arg0Object_a8f25e *value, Arg1Object_dcc0bc *object2)
{
  FUN_003304e0(((void *) value) + 0x38);
  value->f32_28 = object2->f32_0;
  value->f32_2c = object2->f32_4;
  value->f32_30 = object2->f32_8;
  value->f32_34 = object2->f32_c;
  FUN_0033057c(((void *) value) + 0x38);
  return;
}
