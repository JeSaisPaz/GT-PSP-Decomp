/* GT PSP EBOOT 0x00131f64 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00131f64(Arg0Object_b91aee *value)
{
  u32 result;
  if (value->s8_10 == (-1))
  {
    return 0;
  }
  result = FUN_00131f44(value, (s32) value->s8_10);
  return result;
}
