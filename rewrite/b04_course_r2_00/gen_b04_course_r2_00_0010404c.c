/* GT PSP EBOOT 0x0010404c - leaf helper */
#include "b04_course_r2_00.h"
s32 gen_b04_course_r2_00_0010404c(Arg0Object_839ba7 *value, s32 value2, u32 value3)
{
  s32 offset;
  offset = FUN_00103d64(value, value3);
  return value->s32_30 + ((offset + value2) * 0x30);
}
