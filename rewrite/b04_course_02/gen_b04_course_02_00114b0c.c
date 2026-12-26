/* GT PSP EBOOT 0x00114b0c - leaf helper */
#include "b04_course_02.h"
s32 gen_b04_course_02_00114b0c(Arg0Object_9266ff *value, u32 value2)
{
  s32 offset;
  offset = 0;
  if (value->s32_4 != 0)
  {
    offset = FUN_00113940(value->s32_4, value2);
    offset = offset + 0x2174;
  }
  return offset;
}
