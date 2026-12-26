/* GT PSP EBOOT 0x00112408 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00112408(Arg0Object_2fbf51 *value, Arg1Object_c76783 *object2)
{
  float value_f;
  float scale_f;
  FUN_003304e0(((void *) value) + 0x38);
  scale_f = object2->f32_4;
  value_f = object2->f32_8;
  value->f32_1c = object2->f32_0;
  value->f32_24 = value_f;
  value->f32_20 = scale_f;
  FUN_0033057c(((void *) value) + 0x38);
  return;
}
