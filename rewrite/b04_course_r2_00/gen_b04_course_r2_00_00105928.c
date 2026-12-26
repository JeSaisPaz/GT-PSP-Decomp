/* GT PSP EBOOT 0x00105928 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00105928(Arg0Object_32c630 *value, u32 value2)
{
  FUN_0670_002ed2a4(value->u32_4, value2);
  if (value->s32_8 != 0)
  {
    FUN_0670_002ed2a4(value->s32_8, value2);
  }
  if (value->s32_c == 0)
  {
    return;
  }
  FUN_0670_002ed2a4(value->s32_c, value2);
  return;
}
