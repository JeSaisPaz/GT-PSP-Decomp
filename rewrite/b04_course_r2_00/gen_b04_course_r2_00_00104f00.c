/* GT PSP EBOOT 0x00104f00 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00104f00(Arg0Object_ef968e *value, u32 value2)
{
  FUN_003d1af4(value2, ((void *) value) + 0x1c);
  FUN_003d1b6c(value2, ((void *) value) + 0x20, value->u16_2);
  FUN_003d1c04(value2, ((void *) value) + 0x24, value->u16_4);
  return;
}
