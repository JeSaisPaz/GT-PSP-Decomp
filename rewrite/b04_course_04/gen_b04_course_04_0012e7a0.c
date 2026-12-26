/* GT PSP EBOOT 0x0012e7a0 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012e7a0(Arg0Object_b91aee *value, u32 value2)
{
  u32 result;
  result = 0;
  if (value->s8_10 != (-1))
  {
    result = FUN_0012e798(value, (s32) value->s8_10, value2);
  }
  return result;
}
