/* GT PSP EBOOT 0x00114f70 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00114f70(Arg0Object_485331 *value)
{
  FUN_00114c84(value->f32_40c, value, value->u32_1fc);
  value->f32_40c = GenAddF(value->f32_40c, 1.0f);
  return;
}
