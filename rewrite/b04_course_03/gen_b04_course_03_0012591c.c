/* GT PSP EBOOT 0x0012591c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_0012591c(Arg0Object_96d5c9 *value)
{
  value->u32_20 = 0;
  value->u32_24 = 0;
  value->u32_28 = 0;
  thunk_FUN_001258a8(((void *) value) + 0x2c);
  value->u32_34 = 0;
  value->u32_38 = 0;
  FUN_00127440(value);
  FUN_001258a8(((void *) value) + 0x2c);
  return;
}
