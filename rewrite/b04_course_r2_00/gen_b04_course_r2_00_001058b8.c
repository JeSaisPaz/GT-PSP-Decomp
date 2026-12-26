/* GT PSP EBOOT 0x001058b8 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001058b8(Arg0Object_32c630 *value, u32 value2)
{
  FUN_0670_002ed28c(*((u32 *) (((u8 *) value) + 4)), value2);
  if (value->s32_8 != 0)
  {
    FUN_0670_002ed28c(value->s32_8, value2);
  }
  if (value->s32_c == 0)
  {
    return;
  }
  FUN_0670_002ed28c(value->s32_c, value2);
  return;
}
